// memcard.cpp: libmc (PS2 memory card library) on a host folder.
// Port 0 slot 0 is an 8 MB PS2 card whose root is a directory: $DPL_PC_MEMCARD, else
// $XDG_DATA_HOME/dpl_pc/mc0, else ~/.local/share/dpl_pc/mc0. Port 1 has no card.
// libmc is asynchronous: a call registers a command (0 = accepted) and sceMcSync(mode, &cmd, &result) later
// returns 1 (sceMcExecFinish) with the command number and its result. Here every command completes at once.
#include <algorithm>
#include <cerrno>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <dirent.h>
#include <fnmatch.h>
#include <string>
#include <sys/stat.h>
#include <unistd.h>
#include <vector>
#include <fcntl.h>

#include "../rt/sys_alloc.h"

#include "../rt/pc_snapshot.h"

// every SDK call runs in a pcrt::SysHeapScope: its containers and temporaries stay out of the game arena (sys_alloc.h)
#define SDK(name)                                                                     \
	static int64_t pcsdk_impl_##name(int argc, const int64_t *argv);                  \
	extern "C" int64_t pcsdk_##name(int argc, const int64_t *argv) {                  \
		pcrt::SysHeapScope sysHeap;                                                   \
		return pcsdk_impl_##name(argc, argv);                                         \
	}                                                                                 \
	static int64_t pcsdk_impl_##name(int argc, const int64_t *argv)
namespace {
template <class T> T *P(int64_t v) { return (T *)(intptr_t)v; }

// libmc function numbers (sceMcSync *cmd) and results
enum { kFuncInfo = 1, kFuncOpen = 2, kFuncClose = 3, kFuncSeek = 4, kFuncRead = 5, kFuncWrite = 6, kFuncMkdir = 0xb,
	   kFuncGetDir = 0xd, kFuncFileInfo = 0xe, kFuncDelete = 0xf, kFuncFormat = 0x10, kFuncEntSpace = 0x12,
	   kFuncRename = 0x13 };
enum { kResOk = 0, kResChangedCard = -1, kResNoEntry = -4, kResNotEmpty = -6, kResUpLimitHandle = -7, kResNoCard = -10 };
enum { kOpenRead = 1, kOpenWrite = 2, kOpenCreate = 0x200 };
constexpr int kClusters = 8000;   // 8 MB card, 1 KB clusters as libmc reports free space

struct McState {
	bool pending = false;
	int cmd = 0, result = 0;
	bool seenCard = false;   // the first GetInfo after power-on reports a new (formatted) card
	FILE *files[32] = {};
};
McState g_mc;

void finish(int cmd, int result) {
	g_mc.pending = true;
	g_mc.cmd = cmd;
	g_mc.result = result;
}

const std::string &root() {
	static std::string r = [] {
		std::string d;
		if (const char *e = getenv("DPL_PC_MEMCARD")) d = e;
		else if (const char *x = getenv("XDG_DATA_HOME")) d = std::string(x) + "/dpl_pc/mc0";
		else d = std::string(getenv("HOME") ? getenv("HOME") : ".") + "/.local/share/dpl_pc/mc0";
		std::string cur;
		for (size_t i = 0; i <= d.size(); i++)   // mkdir -p
			if (i == d.size() || (d[i] == '/' && i)) { cur = d.substr(0, i); mkdir(cur.c_str(), 0755); }
		return d;
	}();
	return r;
}

// A card path ("/BESLES-12345/FILE", "BESLES-12345/*") -> host path; ".." components are dropped.
std::string host_path(const char *name) {
	std::string out = root(), part;
	for (const char *p = name;; p++) {
		if (*p == '/' || *p == '\\' || *p == 0) {
			if (!part.empty() && part != "." && part != "..") out += "/" + part;
			part.clear();
			if (*p == 0) break;
		} else {
			part += *p;
		}
	}
	return out;
}

bool card_present(int64_t port) { return port == 0; }

long used_clusters(const std::string &dir) {
	long n = 0;
	if (DIR *d = opendir(dir.c_str())) {
		while (dirent *e = readdir(d)) {
			if (!strcmp(e->d_name, ".") || !strcmp(e->d_name, "..")) continue;
			std::string p = dir + "/" + e->d_name;
			struct stat st{};
			if (stat(p.c_str(), &st) != 0) continue;
			n += S_ISDIR(st.st_mode) ? 2 + used_clusters(p) : (st.st_size + 1023) / 1024 + 1;
		}
		closedir(d);
	}
	return n;
}

// sceMcTblGetDir (64 bytes): sceMcStDateTime create, modify {u8 resv, sec, min, hour, day, month; u16 year},
// u32 size, u16 attr, u16 resv, u32 resv, u32 PdaAplNo, char name[32]
struct McDirEntry {
	uint8_t create[8], modify[8];
	uint32_t size;
	uint16_t attr, resv1;
	uint32_t resv2, pda;
	char name[32];
};
static_assert(sizeof(McDirEntry) == 64, "sceMcTblGetDir");

void set_time(uint8_t out[8], time_t t) {
	struct tm tm{};
	gmtime_r(&t, &tm);   // the card stores JST; the game only compares and displays it
	out[0] = 0;
	out[1] = (uint8_t)tm.tm_sec;
	out[2] = (uint8_t)tm.tm_min;
	out[3] = (uint8_t)tm.tm_hour;
	out[4] = (uint8_t)tm.tm_mday;
	out[5] = (uint8_t)(tm.tm_mon + 1);
	uint16_t y = (uint16_t)(tm.tm_year + 1900);
	memcpy(out + 6, &y, 2);
}

void fill_entry(McDirEntry &e, const char *name, const struct stat &st) {
	memset(&e, 0, sizeof e);
	// DPL_PC_FIXED_TIME: no host file times (the game keeps and compares them; a replayed run must not see when the
	// card folder was written): 2006-02-06 12:00:00, sdk.cpp's fixed clock at frame 0
	static const bool fixed = getenv("DPL_PC_FIXED_TIME") != nullptr;
	set_time(e.create, fixed ? (time_t)1139227200 : st.st_ctime);
	set_time(e.modify, fixed ? (time_t)1139227200 : st.st_mtime);
	bool dir = S_ISDIR(st.st_mode);
	e.size = dir ? 0 : (uint32_t)st.st_size;
	e.attr = dir ? 0x8427 : 0x8497;   // exists | (subdir | file+closed) | rwx
	snprintf(e.name, sizeof e.name, "%s", name);
}
}  // namespace

SDK(sceMcInit) { (void)argc; (void)argv; root(); return 0; }
SDK(sceMcEnd) {
	(void)argc; (void)argv;
	for (FILE *&f : g_mc.files) if (f) { fclose(f); f = nullptr; }
	return 0;
}

SDK(sceMcSync) {   // (mode, int *cmd, int *result)
	if (!g_mc.pending) return -1;   // sceMcExecIdle
	if (argc > 1 && argv[1]) *P<int>(argv[1]) = g_mc.cmd;
	if (argc > 2 && argv[2]) *P<int>(argv[2]) = g_mc.result;
	g_mc.pending = false;
	return 1;   // sceMcExecFinish
}

SDK(sceMcGetInfo) {   // (port, slot, int *type, int *free, int *format)
	(void)argc;
	int *type = P<int>(argv[2]), *freeClusters = P<int>(argv[3]), *format = P<int>(argv[4]);
	if (!card_present(argv[0])) {
		if (type) *type = 0;
		if (freeClusters) *freeClusters = 0;
		if (format) *format = 0;
		finish(kFuncInfo, kResNoCard);
		return 0;
	}
	if (type) *type = 2;   // PS2 memory card
	if (format) *format = 1;
	long freeC = kClusters - used_clusters(root());
	if (freeClusters) *freeClusters = (int)(freeC < 0 ? 0 : freeC);
	finish(kFuncInfo, g_mc.seenCard ? kResOk : kResChangedCard);
	g_mc.seenCard = true;
	return 0;
}

SDK(sceMcOpen) {   // (port, slot, name, mode)
	(void)argc;
	if (!card_present(argv[0])) { finish(kFuncOpen, kResNoCard); return 0; }
	std::string p = host_path(P<const char>(argv[2]));
	int mode = (int)argv[3];
	struct stat st{};
	bool exists = stat(p.c_str(), &st) == 0;
	if (exists && S_ISDIR(st.st_mode)) { finish(kFuncOpen, kResNoEntry); return 0; }
	if (!exists && !(mode & kOpenCreate)) { finish(kFuncOpen, kResNoEntry); return 0; }
	int fd = -1;
	for (int i = 0; i < 32; i++) if (!g_mc.files[i]) { fd = i; break; }
	if (fd < 0) { finish(kFuncOpen, kResUpLimitHandle); return 0; }
	FILE *f = fopen(p.c_str(), exists ? ((mode & kOpenWrite) ? "r+b" : "rb") : "w+b");
	if (!f) { finish(kFuncOpen, kResNoEntry); return 0; }
	g_mc.files[fd] = f;
	finish(kFuncOpen, fd);
	return 0;
}

SDK(sceMcClose) {   // (fd)
	(void)argc;
	int fd = (int)argv[0];
	if (fd < 0 || fd >= 32 || !g_mc.files[fd]) { finish(kFuncClose, kResNoEntry); return 0; }
	fclose(g_mc.files[fd]);
	g_mc.files[fd] = nullptr;
	finish(kFuncClose, kResOk);
	return 0;
}

SDK(sceMcSeek) {   // (fd, offset, mode)
	(void)argc;
	int fd = (int)argv[0];
	if (fd < 0 || fd >= 32 || !g_mc.files[fd]) { finish(kFuncSeek, kResNoEntry); return 0; }
	fseek(g_mc.files[fd], (long)(int)argv[1], (int)argv[2]);
	finish(kFuncSeek, (int)ftell(g_mc.files[fd]));
	return 0;
}

SDK(sceMcRead) {   // (fd, buf, size)
	(void)argc;
	int fd = (int)argv[0];
	if (fd < 0 || fd >= 32 || !g_mc.files[fd]) { finish(kFuncRead, kResNoEntry); return 0; }
	size_t n = fread(P<void>(argv[1]), 1, (size_t)(int)argv[2], g_mc.files[fd]);
	finish(kFuncRead, (int)n);
	return 0;
}

SDK(sceMcWrite) {   // (fd, buf, size)
	(void)argc;
	int fd = (int)argv[0];
	if (fd < 0 || fd >= 32 || !g_mc.files[fd]) { finish(kFuncWrite, kResNoEntry); return 0; }
	size_t n = fwrite(P<const void>(argv[1]), 1, (size_t)(int)argv[2], g_mc.files[fd]);
	fflush(g_mc.files[fd]);
	finish(kFuncWrite, (int)n);
	return 0;
}

SDK(sceMcMkdir) {   // (port, slot, name)
	(void)argc;
	if (!card_present(argv[0])) { finish(kFuncMkdir, kResNoCard); return 0; }
	std::string p = host_path(P<const char>(argv[2]));
	finish(kFuncMkdir, mkdir(p.c_str(), 0755) == 0 ? kResOk : kResNoEntry);   // -4: exists (or bad path)
	return 0;
}

SDK(sceMcGetDir) {   // (port, slot, name pattern, mode, maxent, sceMcTblGetDir *table)
	(void)argc;
	if (!card_present(argv[0])) { finish(kFuncGetDir, kResNoCard); return 0; }
	std::string pattern = P<const char>(argv[2]);
	// libmc: mode 0 starts a new search, any other mode continues after the entries the previous call returned
	// (CMemoryUnitPS2::FindNextDirectory lists the profiles one per call with mode = 0, 1, 2...)
	static size_t resume = 0;
	int mode = (int)argv[3];
	size_t skip = mode == 0 ? 0 : resume;
	int maxent = (int)argv[4];
	McDirEntry *table = P<McDirEntry>(argv[5]);
	size_t slash = pattern.find_last_of("/\\");
	std::string dirPart = slash == std::string::npos ? "" : pattern.substr(0, slash);
	std::string glob = slash == std::string::npos ? pattern : pattern.substr(slash + 1);
	std::string dir = host_path(dirPart.c_str());
	struct stat st{};
	if (stat(dir.c_str(), &st) != 0 || !S_ISDIR(st.st_mode)) { finish(kFuncGetDir, kResNoEntry); return 0; }
	std::vector<std::string> names;
	if (dirPart.empty() || dirPart == "/") {
		// the root has no . / .. entries
	} else {
		names = {".", ".."};
	}
	if (DIR *d = opendir(dir.c_str())) {
		std::vector<std::string> rest;
		while (dirent *e = readdir(d))
			if (strcmp(e->d_name, ".") && strcmp(e->d_name, "..")) rest.push_back(e->d_name);
		closedir(d);
		std::sort(rest.begin(), rest.end());
		names.insert(names.end(), rest.begin(), rest.end());
	}
	int n = 0;
	size_t matched = 0;
	for (const std::string &name : names) {
		if (n >= maxent) break;
		if (fnmatch(glob.c_str(), name.c_str(), 0) != 0) continue;
		struct stat es{};
		std::string p = name == "." ? dir : name == ".." ? dir + "/.." : dir + "/" + name;
		if (stat(p.c_str(), &es) != 0) continue;
		if (matched++ < skip) continue;
		if (table) fill_entry(table[n], name.c_str(), es);
		n++;
	}
	resume = skip + n;
	finish(kFuncGetDir, n);
	return 0;
}

SDK(sceMcSetFileInfo) {   // (port, slot, name, info, valid): attributes/times are not kept
	(void)argc;
	if (!card_present(argv[0])) { finish(kFuncFileInfo, kResNoCard); return 0; }
	struct stat st{};
	finish(kFuncFileInfo, stat(host_path(P<const char>(argv[2])).c_str(), &st) == 0 ? kResOk : kResNoEntry);
	return 0;
}

SDK(sceMcDelete) {   // (port, slot, name)
	(void)argc;
	if (!card_present(argv[0])) { finish(kFuncDelete, kResNoCard); return 0; }
	std::string p = host_path(P<const char>(argv[2]));
	struct stat st{};
	if (stat(p.c_str(), &st) != 0) { finish(kFuncDelete, kResNoEntry); return 0; }
	int r = S_ISDIR(st.st_mode) ? rmdir(p.c_str()) : unlink(p.c_str());
	finish(kFuncDelete, r == 0 ? kResOk : kResNotEmpty);
	return 0;
}

SDK(sceMcRename) {   // (port, slot, org, new name: a name in the same directory)
	(void)argc;
	if (!card_present(argv[0])) { finish(kFuncRename, kResNoCard); return 0; }
	std::string from = host_path(P<const char>(argv[2]));
	std::string to = from.substr(0, from.find_last_of('/') + 1) + P<const char>(argv[3]);
	finish(kFuncRename, rename(from.c_str(), to.c_str()) == 0 ? kResOk : kResNoEntry);
	return 0;
}

SDK(sceMcFormat) {   // (port, slot): the card folder is kept; formatting a PC card would erase saves
	(void)argc;
	finish(kFuncFormat, card_present(argv[0]) ? kResOk : kResNoCard);
	return 0;
}

SDK(sceMcGetEntSpace) {   // (port, slot, path): free directory entries
	(void)argc;
	finish(kFuncEntSpace, card_present(argv[0]) ? 64 : kResNoCard);
	return 0;
}

// ---- snapshots (pc/rt/pc_snapshot.cpp) ------------------------------------------------------------------------
// The libmc state, the open card files and the card's contents (the game reads the card back: directory listings,
// saves). Loading writes the saved entries into the card folder (and their modification times; the change times the
// directory listings also report cannot be set) and reports entries the snapshot does not have (they are kept).
namespace {
void snap_tree(pcsnap::Writer &w, const std::string &rel) {
	std::string dir = root() + rel;
	std::vector<std::string> names;
	if (DIR *d = opendir(dir.c_str())) {
		while (dirent *e = readdir(d))
			if (strcmp(e->d_name, ".") && strcmp(e->d_name, "..")) names.push_back(e->d_name);
		closedir(d);
	}
	std::sort(names.begin(), names.end());
	for (auto &n : names) {
		std::string r = rel + "/" + n, p = root() + r;
		struct stat st{};
		if (stat(p.c_str(), &st) != 0) continue;
		bool isDir = S_ISDIR(st.st_mode);
		w.put<uint8_t>(1);
		w.str(r);
		w.put(isDir);
		w.put<int64_t>(st.st_mtim.tv_sec);
		w.put<int64_t>(st.st_mtim.tv_nsec);
		std::string data;
		if (!isDir)
			if (FILE *f = fopen(p.c_str(), "rb")) {
				char buf[65536];
				size_t k;
				while ((k = fread(buf, 1, sizeof buf, f)) > 0) data.append(buf, k);
				fclose(f);
			}
		w.str(data);
		if (isDir) snap_tree(w, r);
	}
}
void extra_entries(const std::string &rel, const std::vector<std::string> &known) {
	std::string dir = root() + rel;
	if (DIR *d = opendir(dir.c_str())) {
		while (dirent *e = readdir(d)) {
			if (!strcmp(e->d_name, ".") || !strcmp(e->d_name, "..")) continue;
			std::string r = rel + "/" + e->d_name;
			if (std::find(known.begin(), known.end(), r) == known.end())
				fprintf(stderr, "dpl_pc: snapshot: memory card entry %s is not in the snapshot (kept: the game may see it)\n", r.c_str());
			else {
				struct stat st{};
				if (stat((root() + r).c_str(), &st) == 0 && S_ISDIR(st.st_mode)) extra_entries(r, known);
			}
		}
		closedir(d);
	}
}
}  // namespace

// (g_mc itself is restored raw with the executable's data, pc_snapshot.cpp kPcKeep: its FILE pointers are fixed here)
void pc_snap_save_memcard(pcsnap::Writer &w) {
	for (FILE *f : g_mc.files) pcsnap::put_file(w, f);
	snap_tree(w, "");
	w.put<uint8_t>(0);
}
bool pc_snap_load_memcard(pcsnap::Reader &r) {
	// the files reopen after the card contents are back
	std::vector<std::string> paths;
	std::vector<std::pair<std::string, timespec>> times;
	const uint8_t *filesAt = r.p;
	for (int i = 0; i < 32; i++) {   // skip: read again below
		if (r.get<uint8_t>()) { r.str(); r.get<int>(); r.get<int64_t>(); }
	}
	while (!r.bad && r.get<uint8_t>()) {
		std::string rel = r.str();
		bool isDir = r.get<bool>();
		struct timespec ts[2];
		ts[0].tv_sec = ts[1].tv_sec = (time_t)r.get<int64_t>();
		ts[0].tv_nsec = ts[1].tv_nsec = (long)r.get<int64_t>();
		std::string data = r.str();
		std::string p = root() + rel;
		paths.push_back(rel);
		if (isDir) mkdir(p.c_str(), 0755);
		else if (FILE *f = fopen(p.c_str(), "wb")) { fwrite(data.data(), 1, data.size(), f); fclose(f); }
		else fprintf(stderr, "dpl_pc: snapshot: cannot write memory card file %s\n", p.c_str());
		times.push_back({p, ts[0]});
	}
	for (size_t i = times.size(); i-- > 0;) {   // children first: writing into a folder changes its time
		struct timespec ts[2] = {times[i].second, times[i].second};
		utimensat(AT_FDCWD, times[i].first.c_str(), ts, 0);
	}
	extra_entries("", paths);
	const uint8_t *end = r.p;
	r.p = filesAt;
	for (FILE *&f : g_mc.files) f = pcsnap::get_file(r);   // (the restored pointers were the saving process's)
	r.p = end;
	return !r.bad;
}
