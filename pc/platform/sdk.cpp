// PC implementation of the Sony SDK entry points (port/include/ps2_sdk.h, DPL_PC_BUILD branch).
//   * CD (libcdvd): a virtual disc over the folder holding the PS2 disc files (env DPL_DISC_DIR, default the
//     current directory). Every top-level file gets a range of 2048-byte sectors, so sceCdSearchFile / sceCdRead
//     by LSN read the same bytes as on the console.
//   * sifdev files: "cdrom0:\X;1" -> the disc folder, "host0:x" -> ./host/x.
//   * IOP / SIF / RPC: modules "load", the IOP heap is PC memory, RPC binds succeed. The IOP servers (sound,
//     streaming) are emulated later (PC_PORT.md P4); until then calls complete with no reply data.
//   * anything else: the call is logged once and returns 0 (the PS2 SDK's usual success value).
// No dpl.h here (it clashes with POSIX headers): the game structs are filled in sdk_dpl.cpp.
#include <cstdint>

#include <algorithm>
#include <cctype>
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <dirent.h>
#include <iterator>
#include <map>
#include <fcntl.h>
#include <mutex>
#include <string>
#include <sys/stat.h>
#include <unistd.h>
#include <unordered_set>
#include <vector>

extern "C" void pc_sdk_fill_cdlfile(void *fp, uint32_t lsn, uint32_t size, const char *name);
extern "C" void pc_sdk_bind_client(void *client);

namespace {

void log_once(const char *name) {
	static std::mutex mu;
	static std::unordered_set<std::string> seen;
	std::lock_guard<std::mutex> lk(mu);
	if (seen.insert(name).second && getenv("DPL_PC_VERBOSE")) fprintf(stderr, "dpl_pc: sdk %s (stub)\n", name);
}

template <class T> T *P(int64_t v) { return (T *)(intptr_t)v; }

// ---- virtual disc ----------------------------------------------------------------------------------------
struct DiscFile {
	std::string name;   // upper case, as ISO 9660 names
	std::string path;
	uint32_t lsn, sectors, size;
};

const std::string &disc_dir() {
	static std::string d = getenv("DPL_DISC_DIR") ? getenv("DPL_DISC_DIR") : ".";
	return d;
}

std::vector<DiscFile> &disc() {
	static std::vector<DiscFile> files;
	static bool built = false;
	if (built) return files;
	built = true;
	DIR *d = opendir(disc_dir().c_str());
	if (!d) return files;
	std::vector<std::string> names;
	while (dirent *e = readdir(d)) names.push_back(e->d_name);
	closedir(d);
	std::sort(names.begin(), names.end());
	// The game image is split at the ISO 9660 4 GB file limit: DRIVER4.IMG, then DRIVER4.IM0 continuing it directly
	// (the IMG directory addresses sectors past the end of the IMG). Put each .IM0 right after its .IMG.
	auto upper = [](std::string s) { for (auto &c : s) c = (char)toupper((unsigned char)c); return s; };
	std::stable_sort(names.begin(), names.end(), [&](const std::string &a, const std::string &b) {
		auto key = [&](const std::string &n) {
			std::string u = upper(n);
			if (u.size() > 4 && u.compare(u.size() - 4, 4, ".IM0") == 0) return u.substr(0, u.size() - 4) + ".IMG~";
			return u;
		};
		return key(a) < key(b);
	});
	uint32_t lsn = 0x400;   // after the volume descriptors / system area
	for (auto &n : names) {
		std::string path = disc_dir() + "/" + n;
		struct stat st;
		if (stat(path.c_str(), &st) != 0 || !S_ISREG(st.st_mode)) continue;
		std::string up = n;
		for (auto &c : up) c = (char)toupper((unsigned char)c);
		uint32_t sectors = (uint32_t)((st.st_size + 2047) / 2048);
		bool continued = up.size() > 4 && up.compare(up.size() - 4, 4, ".IM0") == 0 && !files.empty() &&
				files.back().name == up.substr(0, up.size() - 4) + ".IMG";
		if (continued) lsn -= 16;   // no gap after the .IMG
		files.push_back({up, path, lsn, sectors, (uint32_t)st.st_size});
		lsn += sectors + 16;
	}
	return files;
}

// "\DRIVER4.IMG;1", "cdrom0:\MODULES\X.IRX;1" -> the disc file (top level only: the game reads DRIVER4.IMG)
const DiscFile *disc_find(const char *ps2name) {
	std::string s = ps2name ? ps2name : "";
	if (s.rfind("cdrom0:", 0) == 0) s = s.substr(7);
	auto semi = s.find(';');
	if (semi != std::string::npos) s = s.substr(0, semi);
	while (!s.empty() && (s[0] == '\\' || s[0] == '/')) s = s.substr(1);
	for (auto &c : s) c = (char)toupper((unsigned char)(c == '\\' ? '/' : c));
	for (auto &f : disc())
		if (f.name == s) return &f;
	return nullptr;
}

bool disc_read(uint32_t lsn, uint32_t sectors, void *buf) {
	static std::vector<int> fds;
	auto &files = disc();
	if (fds.size() != files.size()) fds.assign(files.size(), -1);
	unsigned char *out = (unsigned char *)buf;
	memset(out, 0, (size_t)sectors * 2048);
	while (sectors > 0) {                  // a read may run from one file into the next (DRIVER4.IMG -> .IM0)
		size_t i = 0;
		while (i < files.size() && !(lsn >= files[i].lsn && lsn < files[i].lsn + files[i].sectors)) i++;
		if (i == files.size()) {
			fprintf(stderr, "dpl_pc: cd read of lsn %u: no file\n", lsn);
			return false;
		}
		const DiscFile &f = files[i];
		if (fds[i] < 0) fds[i] = open(f.path.c_str(), O_RDONLY);
		if (fds[i] < 0) {
			fprintf(stderr, "dpl_pc: cannot open %s: %s\n", f.path.c_str(), strerror(errno));
			return false;
		}
		uint32_t n = f.lsn + f.sectors - lsn;
		if (n > sectors) n = sectors;
		ssize_t got = pread(fds[i], out, (size_t)n * 2048, (off_t)(lsn - f.lsn) * 2048);
		(void)got;
		if (getenv("DPL_PC_TRACE_CD")) fprintf(stderr, "dpl_pc: cd read %s +0x%llx x%u\n", f.name.c_str(), (unsigned long long)(lsn - f.lsn) * 2048, n);
		out += (size_t)n * 2048;
		lsn += n;
		sectors -= n;
	}
	return true;
}

// ---- IOP memory: 2 MB, addressed by offset (sceSifAllocIopHeap results, sceCdReadIOPm targets) ------------
unsigned char g_iop_ram[2 * 1024 * 1024];

// ---- sifdev files ----------------------------------------------------------------------------------------
std::string host_path(const char *ps2name) {
	std::string s = ps2name ? ps2name : "";
	if (s.rfind("host0:", 0) == 0 || s.rfind("host:", 0) == 0) {
		s = s.substr(s.find(':') + 1);
		for (auto &c : s) c = c == '\\' ? '/' : c;
		mkdir("host", 0755);
		return "host/" + s;
	}
	if (const DiscFile *f = disc_find(ps2name)) return f->path;
	return "";
}

}  // namespace

#define SDK(name) extern "C" int64_t pcsdk_##name(int argc, const int64_t *argv)
#define STUB(name, value) SDK(name) { (void)argc; (void)argv; log_once(#name); return value; }
#define QUIET(name, value) SDK(name) { (void)argc; (void)argv; return value; }

// ---- EE kernel -----------------------------------------------------------------------------------------
QUIET(FlushCache, 0)
// INTC handlers: kept here, raised by the PC frame pump (pc_raise_intc: vsync from real time, see pc/render).
namespace {
struct IntcHandler { int cause; int (*fn)(int); bool live; };
std::vector<IntcHandler> &intc_handlers() { static std::vector<IntcHandler> v; return v; }
uint32_t g_intc_enabled = 0;
}  // namespace
SDK(AddIntcHandler) {
	auto &v = intc_handlers();
	v.push_back({(int)argv[0], P<int(int)>(argv[1]), true});
	(void)argc;
	return (int64_t)v.size();   // handler id (> 0)
}
SDK(RemoveIntcHandler) {
	auto &v = intc_handlers();
	int64_t id = argc > 1 ? argv[1] : 0;
	if (id > 0 && (size_t)id <= v.size()) v[id - 1].live = false;
	return 0;
}
SDK(EnableIntc) { (void)argc; g_intc_enabled |= 1u << (argv[0] & 31); return 1; }
SDK(DisableIntc) { (void)argc; g_intc_enabled &= ~(1u << (argv[0] & 31)); return 1; }
extern "C" void pc_raise_intc(int cause) {
	if (!(g_intc_enabled & (1u << (cause & 31)))) return;
	auto &v = intc_handlers();
	for (size_t i = 0; i < v.size(); i++)
		if (v[i].live && v[i].cause == cause) v[i].fn(cause);
}
QUIET(DIntr, 1)
QUIET(EIntr, 1)
QUIET(CreateSema, 1)
QUIET(EI, 0)
// ---- libdma / libgraph / libipu: the GS / DMA side is replaced by the OpenGL renderer -------------------------
QUIET(sceDmaReset, 0)
QUIET(sceGsResetPath, 0)
QUIET(sceGsResetGraph, 0)
QUIET(sceGsSetDefDispEnv, 0)
STUB(sceIpuInit, 0)
STUB(sceIpuSync, 0)

// ---- libcdvd ---------------------------------------------------------------------------------------------
QUIET(sceCdInit, 1)
QUIET(sceCdMmode, 1)
QUIET(sceCdSync, 0)           // 0: the last command has completed
QUIET(sceCdDiskReady, 2)      // SCECdComplete
QUIET(sceCdGetError, 0)       // SCECdErNO
QUIET(sceCdGetDiskType, 0x14) // SCECdPS2DVD
QUIET(sceCdBreak, 1)
QUIET(sceCdSeek, 1)
SDK(sceCdReadClock) {         // sceCdCLOCK: stat, second, minute, hour, pad, day, month, year (BCD)
	unsigned char *c = argc > 0 ? P<unsigned char>(argv[0]) : nullptr;
	if (!c) return 0;
	time_t t = time(nullptr);
	struct tm tm;
	localtime_r(&t, &tm);
	auto bcd = [](int v) { return (unsigned char)(((v / 10) << 4) | (v % 10)); };
	c[0] = 0;
	c[1] = bcd(tm.tm_sec);
	c[2] = bcd(tm.tm_min);
	c[3] = bcd(tm.tm_hour);
	c[4] = 0;
	c[5] = bcd(tm.tm_mday);
	c[6] = bcd(tm.tm_mon + 1);
	c[7] = bcd(tm.tm_year % 100);
	return 1;
}
SDK(sceCdSearchFile) {
	void *fp = P<void>(argv[0]);
	const DiscFile *f = disc_find(P<const char>(argv[1]));
	if (!f || !fp) {
		fprintf(stderr, "dpl_pc: sceCdSearchFile: '%s' not in %s\n", P<const char>(argv[1]), disc_dir().c_str());
		return 0;
	}
	pc_sdk_fill_cdlfile(fp, f->lsn, f->size, f->name.c_str());
	return 1;
}
SDK(sceCdRead) { return disc_read((uint32_t)argv[0], (uint32_t)argv[1], P<void>(argv[2])) ? 1 : 0; }
SDK(sceCdReadIOPm) {
	uint32_t at = (uint32_t)argv[2], n = (uint32_t)argv[1] * 2048;
	if ((uint64_t)at + n > sizeof g_iop_ram) return 0;
	return disc_read((uint32_t)argv[0], (uint32_t)argv[1], g_iop_ram + at) ? 1 : 0;
}

// ---- sifdev files ----------------------------------------------------------------------------------------
SDK(sceOpen) {
	std::string p = host_path(P<const char>(argv[0]));
	int flag = argc > 1 ? (int)argv[1] : 1;   // SCE_RDONLY 1, SCE_WRONLY 2, SCE_RDWR 3, SCE_CREAT 0x200, SCE_TRUNC 0x400
	int f = (flag & 3) == 1 ? O_RDONLY : (flag & 3) == 2 ? O_WRONLY : O_RDWR;
	if (flag & 0x200) f |= O_CREAT;
	if (flag & 0x400) f |= O_TRUNC;
	if (flag & 0x100) f |= O_APPEND;
	if (p.empty()) return -1;
	int fd = open(p.c_str(), f, 0644);
	return fd < 0 ? -1 : fd;
}
SDK(sceClose) { return close((int)argv[0]); }
SDK(sceRead) { return read((int)argv[0], P<void>(argv[1]), (size_t)(uint32_t)argv[2]); }
SDK(sceWrite) { return write((int)argv[0], P<const void>(argv[1]), (size_t)(uint32_t)argv[2]); }
SDK(sceLseek) { return lseek((int)argv[0], (off_t)(int32_t)argv[1], (int)argv[2]); }
SDK(sceRemove) {
	std::string p = host_path(P<const char>(argv[0]));
	return p.empty() ? -1 : unlink(p.c_str());
}
QUIET(sceFsReset, 0)

// ---- SIF / IOP -------------------------------------------------------------------------------------------
QUIET(sceSifInitRpc, 0)
QUIET(sceSifSyncIop, 1)
extern "C" unsigned char *pc_iop_ram() { return g_iop_ram; }

QUIET(sceSifRebootIop, 1)
QUIET(sceSifInitIopHeap, 0)
SDK(sceSifLoadModule) {
	if (getenv("DPL_PC_VERBOSE")) fprintf(stderr, "dpl_pc: IOP module %s (emulated)\n", P<const char>(argv[0]));
	return 1;   // module id > 0
}
QUIET(sceSifLoadModuleBuffer, 1)
// IOP heap: first fit over [1 MB, 2 MB) (the lower MB stands for the resident modules), freed blocks coalesce.
namespace {
std::map<uint32_t, uint32_t> &iop_free() {     // start -> size
	static std::map<uint32_t, uint32_t> m = {{0x100000u, (uint32_t)sizeof(g_iop_ram) - 0x100000u}};
	return m;
}
std::map<uint32_t, uint32_t> g_iop_used;
}  // namespace
SDK(sceSifAllocIopHeap) {
	(void)argc;
	uint32_t size = ((uint32_t)argv[0] + 63) & ~63u;
	if (size == 0) size = 64;
	auto &fr = iop_free();
	for (auto it = fr.begin(); it != fr.end(); ++it) {
		if (it->second < size) continue;
		uint32_t at = it->first, left = it->second - size;
		fr.erase(it);
		if (left) fr[at + size] = left;
		g_iop_used[at] = size;
		return at;   // an IOP address (an offset into g_iop_ram), as on the console
	}
	fprintf(stderr, "dpl_pc: IOP heap exhausted (%u bytes)\n", size);
	return 0;
}
SDK(sceSifFreeIopHeap) {
	(void)argc;
	auto u = g_iop_used.find((uint32_t)argv[0]);
	if (u == g_iop_used.end()) return -1;
	uint32_t at = u->first, size = u->second;
	g_iop_used.erase(u);
	auto &fr = iop_free();
	auto next = fr.lower_bound(at);
	if (next != fr.end() && at + size == next->first) { size += next->second; next = fr.erase(next); }
	if (next != fr.begin()) {
		auto prev = std::prev(next);
		if (prev->first + prev->second == at) { prev->second += size; return 0; }
	}
	fr[at] = size;
	return 0;
}
SDK(sceSifSetDma) {             // sceSifDmaData {data (EE), addr (IOP), size, mode} x count: copied at once
	struct DmaData { uint32_t data, addr, size, mode; };
	const DmaData *d = P<const DmaData>(argv[0]);
	int n = argc > 1 ? (int)argv[1] : 1;
	for (int i = 0; d && i < n; i++) {
		if ((uint64_t)(d[i].addr & 0x1fffff) + d[i].size > sizeof g_iop_ram) continue;
		memcpy(g_iop_ram + (d[i].addr & 0x1fffff), (const void *)(uintptr_t)d[i].data, d[i].size);
	}
	return 1;   // a non-zero transfer id
}
QUIET(sceSifDmaStat, -1)        // < 0: the transfer has finished
// RPC: the IOP servers the game binds are emulated in pc/platform/iop_servers.cpp, by request id. A call runs to
// completion at once (the reply in `recv`), then the end function runs, as the SIF callback did.
namespace { std::map<const void *, uint32_t> g_rpc_clients; }   // client data -> request id
extern "C" int pc_iop_rpc(uint32_t server, uint32_t fno, const void *send, int ssize, void *recv, int rsize);
SDK(sceSifBindRpc) {
	(void)argc;
	if (!argv[0]) return -1;
	g_rpc_clients[P<void>(argv[0])] = (uint32_t)argv[1];
	pc_sdk_bind_client(P<void>(argv[0]));
	return 0;
}
SDK(sceSifCallRpc) {   // (client, fno, mode, send, ssize, recv, rsize, endfunc, endpara)
	auto it = g_rpc_clients.find(P<void>(argv[0]));
	uint32_t server = it == g_rpc_clients.end() ? 0 : it->second;
	void *recv = argc > 5 ? P<void>(argv[5]) : nullptr;
	int rsize = argc > 6 ? (int)argv[6] : 0;
	pc_iop_rpc(server, (uint32_t)argv[1], argc > 3 ? P<const void>(argv[3]) : nullptr, argc > 4 ? (int)argv[4] : 0, recv, rsize);
	if (argc > 7 && argv[7]) P<void(void *)>(argv[7])(argc > 8 ? P<void>(argv[8]) : nullptr);
	return 0;
}
QUIET(sceSifCheckStatRpc, 0)    // 0: not busy

// ---- memory card: none inserted yet (P4) ---------------------------------------------------------------------
STUB(sceMcInit, 0)
STUB(sceMcEnd, 0)
STUB(sceMcOpen, -1)
STUB(sceMcClose, 0)
STUB(sceMcRead, -1)
STUB(sceMcWrite, -1)
SDK(sceMcSync) {                // the command completed, result in *result
	if (argc > 2 && argv[2]) *P<int>(argv[2]) = -1;
	if (argc > 1 && argv[1]) *P<int>(argv[1]) = 0;
	log_once("sceMcSync");
	return 1;                   // sceMcExecFinish
}
STUB(sceMcMkdir, -1)
STUB(sceMcGetDir, -1)
STUB(sceMcFormat, -1)
STUB(sceMcDelete, -1)
STUB(sceMcRename, -1)
STUB(sceMcSetFileInfo, -1)
STUB(sceMcGetInfo, -1)
STUB(sceMcGetEntSpace, -1)

// ---- pads: P4 (SDL) -----------------------------------------------------------------------------------------
// ---- libpad2: pads from pc/platform/input.cpp (keyboard, SDL gamepads, scripted presses) ---------------------
// A socket is 1 + its port (scePad2SocketParam: int option, port, slot, number; char name[16]). Read data = one byte per button
// index (input.cpp), so scePad2GetButtonInfo(socket, data, index) = data[index].
extern "C" bool pc_input_read(int port, uint8_t out[32]);
QUIET(scePad2Init, 1)
QUIET(scePad2End, 1)
SDK(scePad2CreateSocket) {
	(void)argc;
	const int32_t *param = P<const int32_t>(argv[0]);
	return param ? 1 + (param[1] & 1) : 1;
}
QUIET(scePad2DeleteSocket, 1)
SDK(scePad2GetState) {       // 1: stable (connected and ready), 0: disconnected
	(void)argc;
	uint8_t data[32];
	return pc_input_read((int)argv[0] - 1, data) ? 1 : 0;
}
SDK(scePad2GetButtonProfile) {   // every DualShock 2 button: 4 bytes of profile bits
	(void)argc;
	uint8_t *profile = P<uint8_t>(argv[1]);
	if (profile) memset(profile, 0xff, 4);
	return 4;
}
SDK(scePad2Read) {
	(void)argc;
	uint8_t *data = P<uint8_t>(argv[1]);
	if (!data) return 0;
	return pc_input_read((int)argv[0] - 1, data) ? 32 : 0;
}
SDK(scePad2GetButtonInfo) {
	(void)argc;
	const uint8_t *data = P<const uint8_t>(argv[1]);
	int index = (int)argv[2];
	return data && index >= 0 && index < 32 ? data[index] : 0;
}
STUB(sceVibGetProfile, 0)
STUB(sceVibSetActParam, 0)
STUB(sceDbcInit, 1)
STUB(sceDbcEnd, 1)

// ---- libscf ------------------------------------------------------------------------------------------------
QUIET(sceScfGetLanguage, 1)     // SCE_ENGLISH_LANGUAGE
QUIET(sceScfGetAspect, 0)       // SCE_ASPECT_43
SDK(sceScfGetLocalTimefromRTC) { return pcsdk_sceCdReadClock(argc, argv); }
