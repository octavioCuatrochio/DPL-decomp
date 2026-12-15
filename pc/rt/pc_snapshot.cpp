// Game-state snapshots for the PC build (PC_PORT.md: DPL_PC_SNAPSHOT_SAVE=frame:path, DPL_PC_SNAPSHOT_LOAD=path).
// Compiled as part of pc_arena.cpp (#include at its end: the build lists no extra file; no dpl.h here, it clashes
// with the POSIX headers).
//
// What a snapshot is. Not a process image: the code may be edited and rebuilt between save and load, so the
// snapshot holds the game's state and finds things in the new executable by symbol:
//   * the game arena (pc_arena.cpp) as raw bytes, [base, high-water mark): used blocks, free blocks with the stale
//     data the game may read back from a fresh allocation, the allocator's in-band headers; and the end sentinel;
//   * the EE scratchpad (0x70000000);
//   * the executable's writable data (.data / .bss) symbol by symbol: every game global and static (the generated
//     globals_pc.cpp storage, statics of the ported files, guard variables), and the pc/ state that lives there and
//     is plain data or owns arena memory (kPcKeep below);
//   * the PS2 ELF's data sections (pc_rt.cpp: secs(), on the system heap; game pointers reach their string
//     literals and tables);
//   * per pc/ module state that holds host resources or system-heap containers (files, the IOP and SPU2, the frame
//     counters, the renderer's pending draw lists), in module chunks.
// Pointers. Arena and scratchpad addresses are fixed (no ASLR, fixed mappings) and stay valid. Every 8-byte aligned
// word of the saved memory that points into the executable is recorded as symbol + offset (code: a function's
// entry exactly; data: inside a sized object; unnamed .rodata: the string literal's text) and rewritten on load
// for the new executable; words into secs() as section + offset. Words that point anywhere else outside the arena
// (system heap, shared libraries, stack) are reported at save: restored as they were, they are only right if the
// target is restored too.
//
// Where. The save happens at the top of IFramework::Run_impl's loop (gl_device.cpp: its COP0 Count read), the first
// time after the asked frame: there the game's C stack is only main -> Run -> Run_impl, whose live locals at that
// point are known (bQuit = bPause = bWasPaused = false, `previous` = the Count value of the last loop read). A load
// restores everything, then calls Run_impl again from main; its first Count read returns that `previous`.
#include "pc_snapshot.h"
#include <unwind.h>
#include "image_bounds.h"
#include "pc_arena.h"

#include <algorithm>
#include <string_view>
#include <cerrno>
#include <elf.h>
#include <fcntl.h>
#include <malloc.h>
#include <unistd.h>

#include "ps2_scratchpad.h"

extern "C" char __executable_start[], _end[];

namespace pcsnap {
namespace {

using sstring = std::basic_string<char, std::char_traits<char>, pcrt::sys_allocator<char>>;   // never in the arena
template <class T> using svec = pcrt::vector<T>;

bool g_loading = false;

// ---- the executable's symbols ----------------------------------------------------------------------------------
struct Sym {
	uintptr_t addr;
	uint64_t size;
	uint8_t type, bind;
	uint16_t shndx;
	sstring name, file;   // file: the STT_FILE a local symbol follows ("" for globals)
	sstring key;          // globals: the name; locals: file:name#n (n-th of that file and name)
	bool pc = false;      // defined by the PC runtime (pc/), not by the game
};
struct SecHdr { sstring name; uintptr_t addr; uint64_t size; uint32_t type; uint64_t flags; };
struct Image {
	bool ok = false;
	svec<Sym> syms;
	svec<SecHdr> secs;
	svec<uint32_t> byAddr;   // indices of syms usable as pointer targets, by address
	pcrt::unordered_map<sstring, uint32_t, std::hash<sstring>> byKey;
	int text = -1, rodata = -1, data = -1, bss = -1;
};
Image g_img;

// the PC runtime's source files (pc/rt, pc/render, pc/platform) and the C runtime's: their locals are not game state
const char *const kPcFiles[] = {"pc_rt.cpp", "pc_alloc.cpp", "pc_arena.cpp", "gl_device.cpp", "gl_hooks.cpp", "ipu.cpp",
		"gl_models.cpp", "gs_memory.cpp", "ps2_texture.cpp", "sdk.cpp", "sdk_dpl.cpp", "hw.cpp", "input.cpp", "iop_servers.cpp",
		"iop.cpp", "spu2.cpp", "memcard.cpp", "pc_record.cpp", "record_hooks.cpp", "pc_coverage.cpp", "crt1.o", "crti.o", "crtn.o", "crtbegin.o", "crtend.o", ""};
// globals of the PC runtime (namespaces pcgl, pcframe, pctex, pcarena, pcrt, pcsnap, spu2, ipu, gsmem, pcimg)
const char *const kPcGlobalPrefixes[] = {"_ZN4pcgl", "_ZN7pcframe", "_ZN5pctex", "_ZN7pcarena", "_ZN4pcrt", "_ZN6pcsnap",
		"_ZN4spu2", "_ZN3ipu", "_ZN5gsmem", "_ZZN4pcgl", "_ZZN7pcframe", "_ZZN5pctex", "_ZZN4spu2", "_ZZN3ipu", "g_pc_",
		"_ZZN5pcimg", "_ZGVZN5pcimg"};   // (image_bounds.h: an inline function's static, shared by the PC files)

bool is_pc_file(const sstring &f) {
	for (const char *p : kPcFiles)
		if (f == p) return true;
	return false;
}

bool read_at(int fd, uint64_t off, void *dst, size_t n) { return pread(fd, dst, n, (off_t)off) == (ssize_t)n; }

bool load_image() {
	if (g_img.ok) return true;
	pcrt::SysHeapScope sysHeap;
	int fd = open("/proc/self/exe", O_RDONLY);
	if (fd < 0) return false;
	Elf64_Ehdr eh;
	bool ok = read_at(fd, 0, &eh, sizeof eh) && !memcmp(eh.e_ident, ELFMAG, SELFMAG);
	svec<Elf64_Shdr> sh(ok ? eh.e_shnum : 0);
	ok = ok && read_at(fd, eh.e_shoff, sh.data(), sh.size() * sizeof(Elf64_Shdr));
	svec<char> shstr;
	if (ok) {
		shstr.resize(sh[eh.e_shstrndx].sh_size);
		ok = read_at(fd, sh[eh.e_shstrndx].sh_offset, shstr.data(), shstr.size());
	}
	int symtab = -1;
	for (size_t i = 0; ok && i < sh.size(); i++) {
		g_img.secs.push_back({sstring(shstr.data() + sh[i].sh_name), (uintptr_t)sh[i].sh_addr, sh[i].sh_size, sh[i].sh_type, sh[i].sh_flags});
		const sstring &n = g_img.secs.back().name;
		if (n == ".text") g_img.text = (int)i;
		else if (n == ".rodata") g_img.rodata = (int)i;
		else if (n == ".data") g_img.data = (int)i;
		else if (n == ".bss") g_img.bss = (int)i;
		if (sh[i].sh_type == SHT_SYMTAB) symtab = (int)i;
	}
	if (!ok || symtab < 0) {
		close(fd);
		fprintf(stderr, "dpl_pc: snapshot: no symbol table in the executable (stripped?)\n");
		return false;
	}
	svec<Elf64_Sym> st(sh[symtab].sh_size / sizeof(Elf64_Sym));
	svec<char> str(sh[sh[symtab].sh_link].sh_size);
	ok = read_at(fd, sh[symtab].sh_offset, st.data(), st.size() * sizeof(Elf64_Sym)) &&
		 read_at(fd, sh[sh[symtab].sh_link].sh_offset, str.data(), str.size());
	close(fd);
	if (!ok) return false;
	sstring file;
	pcrt::unordered_map<sstring, int, std::hash<sstring>> occ;
	for (const Elf64_Sym &s : st) {
		uint8_t type = ELF64_ST_TYPE(s.st_info), bind = ELF64_ST_BIND(s.st_info);
		const char *nm = str.data() + s.st_name;
		if (type == STT_FILE) { file = nm; continue; }
		if (type != STT_OBJECT && type != STT_FUNC && type != STT_NOTYPE) continue;
		if (s.st_shndx == SHN_UNDEF || s.st_shndx >= SHN_LORESERVE || !*nm) continue;
		if (!(sh[s.st_shndx].sh_flags & SHF_ALLOC) || (sh[s.st_shndx].sh_flags & SHF_TLS)) continue;
		Sym y;
		y.addr = (uintptr_t)s.st_value;
		y.size = s.st_size;
		y.type = type;
		y.bind = bind;
		y.shndx = s.st_shndx;
		y.name = nm;
		if (bind == STB_LOCAL) {
			y.file = file;
			sstring k = file + ":" + nm;
			int n = occ[k]++;
			y.key = k + "#" + sstring(std::to_string(n).c_str());
			y.pc = is_pc_file(file);
		} else {
			y.key = nm;
			for (const char *p : kPcGlobalPrefixes)
				if (!strncmp(nm, p, strlen(p))) y.pc = true;
		}
		g_img.syms.push_back(std::move(y));
	}
	for (uint32_t i = 0; i < g_img.syms.size(); i++) {
		const Sym &y = g_img.syms[i];
		g_img.byKey.emplace(y.key, i);   // a duplicate global name keeps the first
		if (y.type == STT_FUNC || (y.type == STT_OBJECT && y.size)) g_img.byAddr.push_back(i);
	}
	std::sort(g_img.byAddr.begin(), g_img.byAddr.end(), [](uint32_t a, uint32_t b) {
		const Sym &x = g_img.syms[a], &y = g_img.syms[b];
		if (x.addr != y.addr) return x.addr < y.addr;
		if (x.bind != y.bind) return x.bind != STB_LOCAL;   // at the same address, a global name first
		return a < b;
	});
	g_img.ok = true;
	return true;
}

const SecHdr *sec_at(uintptr_t a) {
	for (auto &s : g_img.secs)
		if ((s.flags & SHF_ALLOC) && !(s.flags & SHF_TLS) && a >= s.addr && a < s.addr + s.size) return &s;
	return nullptr;
}

// the symbol an executable address belongs to (code: only a function's entry; data: inside an object, or just
// past its end when no other object starts there); -1 if none
long sym_for(uintptr_t a) {
	auto &v = g_img.byAddr;
	size_t lo = 0, hi = v.size();
	while (lo < hi) {   // first entry with addr > a
		size_t mid = (lo + hi) / 2;
		if (g_img.syms[v[mid]].addr <= a) lo = mid + 1; else hi = mid;
	}
	long pastEnd = -1;
	for (size_t i = lo; i-- > 0 && lo - i < 64;) {
		const Sym &y = g_img.syms[v[i]];
		if (y.type == STT_FUNC) {
			if (y.addr == a) return (long)v[i];
			continue;
		}
		if (a >= y.addr && a < y.addr + y.size) {
			// prefer an exact start at the same address (a global alias)
			return (long)v[i];
		}
		if (a == y.addr + y.size && pastEnd < 0) pastEnd = (long)v[i];
	}
	if (pastEnd >= 0) {   // one past the end of an object: only when nothing else starts at a
		if (lo < v.size() && g_img.syms[v[lo]].addr == a) return -1;
		return pastEnd;
	}
	return -1;
}

// the function whose code holds a (-1: none)
long func_containing(uintptr_t a) {
	auto &v = g_img.byAddr;
	size_t lo = 0, hi = v.size();
	while (lo < hi) {
		size_t mid = (lo + hi) / 2;
		if (g_img.syms[v[mid]].addr <= a) lo = mid + 1; else hi = mid;
	}
	for (size_t i = lo; i-- > 0 && lo - i < 64;) {
		const Sym &y = g_img.syms[v[i]];
		if (y.type == STT_FUNC && a >= y.addr && a < y.addr + y.size) return (long)v[i];
	}
	return -1;
}

bool in_exe(uintptr_t a) { return pcimg::in_image(a); }

// ---- snapshot regions ------------------------------------------------------------------------------------------
// pc/ state restored raw from the executable's data (symbol keys or their prefixes): plain data the game can observe.
// (The PC runtime's containers live on the system heap, sys_alloc.h; the modules save those in their chunks.)
const char *const kPcKeep[] = {
	// the arena allocator (the arena's bytes are the "arena" chunk)
	"pc_arena.cpp:_ZN7pcarena12_GLOBAL__N_16g_binsE#", "pc_arena.cpp:_ZN7pcarena12_GLOBAL__N_16g_usedE#",
	"pc_arena.cpp:_ZN7pcarena12_GLOBAL__N_17g_readyE#", "pc_arena.cpp:_ZN7pcarena12_GLOBAL__N_16g_lastE#",
	"pc_arena.cpp:_ZN7pcarena12_GLOBAL__N_16g_highE#",
	"pc_alloc.cpp:_ZZ11HeapInitPS2vE4root#",   // g_pHeapRootBlockHeader points at it
	// frame counter, fixed clock, COP0 reads (gl_device.cpp); the draw sequence number (gl_hooks.cpp)
	"gl_device.cpp:_ZN4pcgl12_GLOBAL__N_17g_frameE#", "_ZN4pcgl13g_fixedCyclesE", "_ZN4pcgl15g_cop0LastFrameE",
	"_ZN4pcgl11g_cop0ReadsE", "_ZN4pcgl14g_cop0LoopPrevE", "_ZN7pcframe5g_seqE",
	// EE / GS registers (hw.cpp)
	"hw.cpp:_ZN12_GLOBAL__N_14g_ioE#", "hw.cpp:_ZN12_GLOBAL__N_14g_gsE#", "hw.cpp:_ZN12_GLOBAL__N_110g_csrFieldE#",
	// SPU2: sound RAM, cores, the IRQ callback (spu2.cpp)
	"spu2.cpp:_ZN4spu212_GLOBAL__N_15g_ramE#", "spu2.cpp:_ZN4spu212_GLOBAL__N_16g_coreE#", "spu2.cpp:_ZN4spu212_GLOBAL__N_15g_irqE#",
	// IOP RAM, INTC mask (sdk.cpp); the newlib rand state (port/include/ps2_libc.h)
	"sdk.cpp:_ZN12_GLOBAL__N_19g_iop_ramE#", "sdk.cpp:_ZN12_GLOBAL__N_114g_intc_enabledE#", "g_ps2_rand_next",
	// libmc state (memcard.cpp; its FILE pointers are reopened by the module)
	"memcard.cpp:_ZN12_GLOBAL__N_14g_mcE#",
	// the IOP's plain state (iop.cpp; its containers are in the module chunk)
	"iop.cpp:_ZN12_GLOBAL__N_18g_bootedE#", "iop.cpp:_ZN12_GLOBAL__N_112g_bootFailedE#", "iop.cpp:_ZN12_GLOBAL__N_15g_ramE#",
	"iop.cpp:_ZN12_GLOBAL__N_18g_lowTopE#", "iop.cpp:_ZN12_GLOBAL__N_14g_gpE#", "iop.cpp:_ZN12_GLOBAL__N_15g_curE#",
	"iop.cpp:_ZN12_GLOBAL__N_15g_nowE#", "iop.cpp:_ZN12_GLOBAL__N_15g_seqE#", "iop.cpp:_ZN12_GLOBAL__N_19g_reschedE#",
	"iop.cpp:_ZN12_GLOBAL__N_110g_executedE#", "iop.cpp:_ZN12_GLOBAL__N_112g_sampleFracE#", "iop.cpp:_ZN12_GLOBAL__N_112g_spuHandlerE#",
	"iop.cpp:_ZN12_GLOBAL__N_18g_spuArgE#", "iop.cpp:_ZN12_GLOBAL__N_114g_transHandlerE#", "iop.cpp:_ZN12_GLOBAL__N_110g_transArgE#",
	nullptr};

bool pc_keep(const Sym &y) {
	for (const char *const *p = kPcKeep; *p; p++)
		if (!strncmp(y.key.c_str(), *p, strlen(*p))) return true;
	return false;
}
// every kPcKeep entry must name something (a renamed variable would silently stop being saved)
void check_keep_list() {
	for (const char *const *p = kPcKeep; *p; p++) {
		bool found = false;
		for (auto &y : g_img.syms)
			if (!strncmp(y.key.c_str(), *p, strlen(*p))) { found = true; break; }
		if (!found) fprintf(stderr, "dpl_pc: snapshot: kPcKeep entry %s matches no symbol (pc_snapshot.cpp is out of date)\n", *p);
	}
}

// the executable's writable data saved symbol by symbol, by address, without overlaps
svec<uint32_t> data_symbols() {
	static bool checked = false;
	if (!checked) { checked = true; check_keep_list(); }
	svec<uint32_t> out;
	for (uint32_t i = 0; i < g_img.syms.size(); i++) {
		const Sym &y = g_img.syms[i];
		if (y.type != STT_OBJECT || !y.size || (y.shndx != g_img.data && y.shndx != g_img.bss)) continue;
		if (y.pc && !pc_keep(y)) continue;
		out.push_back(i);
	}
	std::sort(out.begin(), out.end(), [](uint32_t a, uint32_t b) { return g_img.syms[a].addr < g_img.syms[b].addr; });
	svec<uint32_t> res;
	uintptr_t end = 0;
	for (uint32_t i : out) {
		const Sym &y = g_img.syms[i];
		if (y.addr < end) {
			if (y.addr + y.size > end) fprintf(stderr, "dpl_pc: snapshot: data symbol %s overlaps its neighbour\n", y.key.c_str());
			continue;
		}
		res.push_back(i);
		end = y.addr + y.size;
	}
	return res;
}

// ---- file format -----------------------------------------------------------------------------------------------
constexpr char kMagic[8] = {'D', 'P', 'L', 'S', 'N', 'A', 'P', '1'};
constexpr uint32_t kVersion = 3;
constexpr size_t kPage = 4096;

struct Chunk { char tag[8]; Writer w; };

void put_pages(Writer &w, const uint8_t *p, size_t n) {   // zero pages elided
	w.put<uint64_t>(n);
	static const uint8_t zero[kPage] = {};
	for (size_t o = 0; o < n; o += kPage) {
		size_t k = std::min(kPage, n - o);
		bool z = !memcmp(p + o, zero, k);
		w.put<uint8_t>(z ? 0 : 1);
		if (!z) w.raw(p + o, k);
	}
}
bool get_pages(Reader &r, uint8_t *p, size_t cap) {
	uint64_t n = r.get<uint64_t>();
	if (n > cap) return false;
	for (size_t o = 0; o < n && !r.bad; o += kPage) {
		size_t k = std::min(kPage, (size_t)n - o);
		if (r.get<uint8_t>()) r.raw(p + o, k);
		else memset(p + o, 0, k);
	}
	return !r.bad;
}

// ---- pointer relocation ----------------------------------------------------------------------------------------
enum : uint8_t { kLocAbs = 0, kLocData = 1 };       // where: an absolute address (arena, scratchpad) / data symbol + offset
enum : uint8_t { kToSym = 1, kToStr = 2, kToSec = 3 };   // to: executable symbol + offset / .rodata string / PS2 section
struct Reloc { uint8_t loc, to; uint32_t dataIndex; uint64_t at; uint32_t target; uint64_t off; };

// " (in the arena block 0x... of N bytes, allocated from FUNCTION)" for an arena address, "" otherwise
sstring arena_block_site(uint64_t at) {
	if (at < pcarena::base() || at >= pcarena::end()) return {};
	struct Ctx { uint64_t at; uintptr_t p; uint64_t size; uint64_t site; } ctx{at, 0, 0, 0};
	pcarena::for_each_used([](void *p, size_t usable, void *c) {
		Ctx &x = *(Ctx *)c;
		if (x.at >= (uintptr_t)p && x.at < (uintptr_t)p + usable) {
			uint64_t meta[2];
			memcpy(meta, (uint8_t *)p + usable - 16, 16);
			x.p = (uintptr_t)p;
			x.size = meta[0];
			x.site = meta[1];
		}
	}, &ctx);
	if (!ctx.p) return " (free arena memory)";
	long f = func_containing((uintptr_t)ctx.site);
	char buf[512];
	snprintf(buf, sizeof buf, " (block %#lx+%#llx of %llu bytes, from %s)", (unsigned long)ctx.p, (unsigned long long)(at - ctx.p),
			(unsigned long long)ctx.size, f < 0 ? "?" : g_img.syms[f].key.c_str());
	return buf;
}

struct Scan {
	svec<Reloc> relocs;
	svec<sstring> targets;   // symbol keys and string texts
	pcrt::unordered_map<sstring, uint32_t, std::hash<sstring>> targetIndex;
	uint64_t nSym = 0, nStr = 0, nSec = 0, nBad = 0, nForeign = 0, nLib = 0, nCode32 = 0;
	svec<sstring> examples;
	struct Map { uintptr_t lo, hi; sstring name; };
	svec<Map> maps;

	uint32_t target(const sstring &t) {
		auto it = targetIndex.find(t);
		if (it != targetIndex.end()) return it->second;
		targets.push_back(t);
		targetIndex.emplace(t, (uint32_t)targets.size() - 1);
		return (uint32_t)targets.size() - 1;
	}
	pcrt::unordered_map<sstring, int, std::hash<sstring>> exampleCount;
	void example(const char *what, uint8_t loc, uint32_t di, uint64_t at, uint64_t v, svec<uint32_t> &data) {
		if (exampleCount[sstring(what)]++ >= 6) return;   // a few of each kind
		char buf[768];
		if (loc == kLocData) snprintf(buf, sizeof buf, "%s: %s+0x%llx = 0x%llx", what, g_img.syms[data[di]].key.c_str(), (unsigned long long)at, (unsigned long long)v);
		else snprintf(buf, sizeof buf, "%s: at 0x%llx = 0x%llx%s", what, (unsigned long long)at, (unsigned long long)v, arena_block_site(at).c_str());
		examples.push_back(buf);
	}
};

void read_maps(Scan &sc) {
	FILE *f = fopen("/proc/self/maps", "r");
	if (!f) return;
	char line[1024];
	while (fgets(line, sizeof line, f)) {
		unsigned long lo, hi;
		char name[768] = "";
		if (sscanf(line, "%lx-%lx %*s %*s %*s %*s %767[^\n]", &lo, &hi, name) < 2) continue;
		sc.maps.push_back({lo, hi, name});
	}
	fclose(f);
}

const Scan::Map *map_of(Scan &sc, uintptr_t a) {
	for (auto &m : sc.maps)
		if (a >= m.lo && a < m.hi) return &m;
	return nullptr;
}

// the .rodata string a pointer into unnamed .rodata points at (printable text up to a NUL), or false
bool rodata_string(uintptr_t a, sstring &out) {
	const SecHdr &ro = g_img.secs[g_img.rodata];
	const char *p = (const char *)a, *end = (const char *)(ro.addr + ro.size);
	out.clear();
	for (; p < end && *p; p++) {
		unsigned char c = (unsigned char)*p;
		if (c < 0x20 && c != '\t' && c != '\n' && c != '\r') return false;
		out += (char)c;
		if (out.size() > 4096) return false;
	}
	return p < end;
}

// the movable part of the image: the text segment (code, read-only data, vtables), which code edits move. The game's
// data sits below it at fixed addresses (pc/CMakeLists.txt), so its own addresses need no translation.
bool movable(uintptr_t v) { return v >= (uintptr_t)__executable_start && in_exe(v); }

// what an executable address points at: kToSym (sidx: a function's entry, or inside / just past a data object) or
// kToStr (str: a whole .rodata string literal), 0 when it is taken for plain data. In the movable part a data
// object's address must be 4-aligned within the object: integers that happen to fall in the image's range (short
// pairs like 0x00fb00fb) mostly are not, and relocating them would corrupt them.
uint8_t exe_target(uintptr_t v, long &sidx, sstring &str) {
	sidx = sym_for(v);
	if (sidx >= 0) {
		const Sym &y = g_img.syms[sidx];
		if (y.type == STT_FUNC || !movable(v) || ((v - y.addr) & 3) == 0) return kToSym;
		sidx = -1;
		return 0;
	}
	// a string literal: printable text up to a NUL, starting just after a NUL (a whole string) or after printable text
	// (the linker merges a string into the tail of a longer one: _10ActionMaps_m_actionNames points into such tails)
	const SecHdr *sec = sec_at(v);
	if (sec && sec == &g_img.secs[g_img.rodata] && v > sec->addr && rodata_string(v, str) && !str.empty()) {
		const unsigned char before = *((const unsigned char *)v - 1);
		if (before == 0 || (before >= 0x20 && before < 0x7f)) return kToStr;
	}
	str.clear();
	return 0;
}

void scan_words(Scan &sc, uint8_t loc, uint32_t di, uintptr_t base, const uint8_t *p, size_t n, svec<uint32_t> &data) {
	const uintptr_t arenaLo = pcarena::base(), arenaHi = pcarena::end();
	size_t first = (8 - (base & 7)) & 7;
	for (size_t o = first; o + 8 <= n; o += 8) {
		uint64_t v;
		memcpy(&v, p + o, 8);
		if (v < 0x10000) continue;
		uint64_t at = loc == kLocAbs ? base + o : o;
		if (v >= arenaLo && v < arenaHi) continue;
		if (v - DPL_PS2_SCRATCHPAD_ADDR < DPL_PS2_SCRATCHPAD_SIZE) continue;
		if (in_exe((uintptr_t)v)) {
			long s;
			sstring str;
			uint8_t to = exe_target((uintptr_t)v, s, str);
			if (to == kToSym) {
				const Sym &y = g_img.syms[s];
				sc.relocs.push_back({loc, kToSym, di, at, sc.target(y.key), v - y.addr});
				sc.nSym++;
				continue;
			}
			if (to == kToStr) {
				sc.relocs.push_back({loc, kToStr, di, at, sc.target(str), v});   // (off: the address in the saving build)
				sc.nStr++;
				continue;
			}
			const SecHdr *sec = sec_at((uintptr_t)v);
			sc.nBad++;
			sc.example(sec ? sec->name.c_str() : "executable (no section)", loc, di, at, v, data);
			continue;
		}
		bool sec = false;
		for (uint32_t k = 0; k < ps2_section_count(); k++) {
			size_t sz;
			uint32_t pa;
			uintptr_t lo = (uintptr_t)ps2_section(k, &sz, &pa);
			if (v >= lo && v < lo + sz) {   // (one past the end would be ambiguous: not taken)
				sc.relocs.push_back({loc, kToSec, di, at, k, v - lo});
				sc.nSec++;
				sec = true;
				break;
			}
		}
		if (sec) continue;
		const Scan::Map *m = map_of(sc, (uintptr_t)v);
		if (!m) continue;   // not an address: data
		if (m->name.find(".so") != sstring::npos) {
			sc.nLib++;
			sc.example(m->name.c_str(), loc, di, at, v, data);
		} else {
			sc.nForeign++;
			sc.example(m->name.empty() ? "anonymous mapping" : m->name.c_str(), loc, di, at, v, data);
		}
	}
	// 32-bit fields holding a function's entry address: not relocated, reported. (Relocating 32-bit values was tried:
	// the game's packed file data, compressed keys and VIF packets are full of 32-bit words in any address range, and
	// even exact function entries (0x7a680000) came up by chance. Their pointers into the game's data need nothing: pinned.)
	for (size_t o = (4 - (base & 3)) & 3; o + 4 <= n; o += 4) {
		uint32_t v;
		memcpy(&v, p + o, 4);
		if (v < 0x10000 || !movable(v)) continue;
		if (((base + o) & 7) == 0) {
			uint32_t hi;
			if (o + 8 <= n) { memcpy(&hi, p + o + 4, 4); if (hi == 0) continue; }   // an 8-byte word: done above
		}
		long s = sym_for(v);
		if (s >= 0 && g_img.syms[s].type == STT_FUNC) {
			sc.nCode32++;
			sc.example("32-bit function address", loc, di, loc == kLocAbs ? base + o : o, v, data);
		}
	}
}

// ---- host files ------------------------------------------------------------------------------------------------
sstring fd_path(int fd) {
	char link[64], buf[4096];
	snprintf(link, sizeof link, "/proc/self/fd/%d", fd);
	ssize_t n = readlink(link, buf, sizeof buf - 1);
	if (n <= 0) return {};
	buf[n] = 0;
	return buf;
}

svec<Chunk> *g_chunks = nullptr;

}  // namespace

// ---- module helpers (pc_snapshot.h) ----------------------------------------------------------------------------
bool loading() { return g_loading; }

std::string code_ref(const void *p) {
	if (!p) return "";
	if (!load_image()) return "?";
	long s = sym_for((uintptr_t)p);
	if (s < 0) {
		fprintf(stderr, "dpl_pc: snapshot: host pointer %p has no symbol\n", p);
		return "?";
	}
	char off[32];
	snprintf(off, sizeof off, "+%llu", (unsigned long long)((uintptr_t)p - g_img.syms[s].addr));
	return std::string(g_img.syms[s].key.c_str()) + off;
}
void *code_addr(const std::string &ref) {
	if (ref.empty()) return nullptr;
	if (!load_image()) return nullptr;
	size_t plus = ref.rfind('+');
	if (plus == std::string::npos) return nullptr;
	auto it = g_img.byKey.find(sstring(ref.substr(0, plus).c_str()));
	if (it == g_img.byKey.end()) {
		fprintf(stderr, "dpl_pc: snapshot: symbol %s is gone from this build\n", ref.c_str());
		return nullptr;
	}
	return (void *)(g_img.syms[it->second].addr + strtoull(ref.c_str() + plus + 1, nullptr, 10));
}

void put_file(Writer &w, FILE *f) {
	w.put<uint8_t>(f ? 1 : 0);
	if (!f) return;
	fflush(f);
	int fd = fileno(f);
	sstring p = fd_path(fd);
	w.str(std::string(p.c_str()));
	w.put<int>(fcntl(fd, F_GETFL));
	w.put<int64_t>((int64_t)ftell(f));
}
FILE *get_file(Reader &r) {
	if (!r.get<uint8_t>()) return nullptr;
	std::string p = r.str();
	int fl = r.get<int>();
	int64_t pos = r.get<int64_t>();
	FILE *f = fopen(p.c_str(), (fl & O_ACCMODE) == O_RDONLY ? "rb" : "r+b");
	if (!f) { fprintf(stderr, "dpl_pc: snapshot: cannot reopen %s: %s\n", p.c_str(), strerror(errno)); return nullptr; }
	fseek(f, (long)pos, SEEK_SET);
	return f;
}
void put_fd(Writer &w, int fd) {
	w.put<uint8_t>(fd >= 0 ? 1 : 0);
	if (fd < 0) return;
	sstring p = fd_path(fd);
	w.str(std::string(p.c_str()));
	w.put<int>(fcntl(fd, F_GETFL));
	w.put<int64_t>((int64_t)lseek(fd, 0, SEEK_CUR));
}
int get_fd(Reader &r) {
	if (!r.get<uint8_t>()) return -1;
	std::string p = r.str();
	int fl = r.get<int>();
	int64_t pos = r.get<int64_t>();
	int fd = open(p.c_str(), fl & (O_ACCMODE | O_APPEND));
	if (fd < 0) { fprintf(stderr, "dpl_pc: snapshot: cannot reopen %s: %s\n", p.c_str(), strerror(errno)); return -1; }
	lseek(fd, (off_t)pos, SEEK_SET);
	return fd;
}

}  // namespace pcsnap

// ---- the pc/ modules' chunks -------------------------------------------------------------------------------------
void pc_snap_save_iop(pcsnap::Writer &w);
bool pc_snap_load_iop(pcsnap::Reader &r);
void pc_snap_save_sdk(pcsnap::Writer &w);
bool pc_snap_load_sdk(pcsnap::Reader &r);
void pc_snap_save_memcard(pcsnap::Writer &w);
bool pc_snap_load_memcard(pcsnap::Reader &r);
void pc_snap_save_gl(pcsnap::Writer &w);
bool pc_snap_load_gl(pcsnap::Reader &r);
void pc_snap_save_frame(pcsnap::Writer &w);
bool pc_snap_load_frame(pcsnap::Reader &r);

namespace pcsnap {
namespace {
struct Module { const char *tag; void (*save)(Writer &); bool (*load)(Reader &); };
const Module kModules[] = {
	{"m.iop", pc_snap_save_iop, pc_snap_load_iop},
	{"m.sdk", pc_snap_save_sdk, pc_snap_load_sdk},
	{"m.mcard", pc_snap_save_memcard, pc_snap_load_memcard},
	{"m.gl", pc_snap_save_gl, pc_snap_load_gl},
	{"m.frame", pc_snap_save_frame, pc_snap_load_frame},
};

sstring g_savePath;
uint64_t g_saveFrame = ~0ull;
uintptr_t g_loopLo = 0, g_loopHi = 0;
uintptr_t g_loopCfa = 0;   // load: Run_impl's CFA in the saving run

// save: IFramework::Run_impl's CFA (its caller's stack pointer at the call), by unwinding from here. In libgcc's
// _Unwind_Backtrace a callback's context still holds the CFA of the frame below it (the callee's): Run_impl's own
// CFA is the one seen at the next frame up, its caller's.
struct CfaFind { uintptr_t lo, hi, cfa; bool found; };
_Unwind_Reason_Code cfa_step(_Unwind_Context *c, void *p) {
	CfaFind &x = *(CfaFind *)p;
	if (x.found) {
		x.cfa = (uintptr_t)_Unwind_GetCFA(c);
		return _URC_END_OF_STACK;
	}
	uintptr_t ip = (uintptr_t)_Unwind_GetIP(c);
	if (ip > x.lo && ip <= x.hi) x.found = true;   // (a return address: just after the call)
	return _URC_NO_REASON;
}
uintptr_t loop_frame_cfa() {
	CfaFind x{g_loopLo, g_loopHi, 0, false};
	_Unwind_Backtrace(cfa_step, &x);
	return x.cfa;
}

void parse_save_env() {
	static bool done = false;
	if (done) return;
	done = true;
	const char *e = getenv("DPL_PC_SNAPSHOT_SAVE");
	if (!e) return;
	char *colon = nullptr;
	unsigned long long f = strtoull(e, &colon, 10);
	if (!colon || *colon != ':' || !colon[1]) {
		fprintf(stderr, "dpl_pc: DPL_PC_SNAPSHOT_SAVE=frame:path, got '%s'\n", e);
		return;
	}
	if (!getenv("DPL_PC_FIXED_TIME")) {
		fprintf(stderr, "dpl_pc: DPL_PC_SNAPSHOT_SAVE needs DPL_PC_FIXED_TIME=1 (a real-time run cannot be replayed)\n");
		return;
	}
	if (!load_image()) return;
	auto it = g_img.byKey.find("_ZN10IFramework8Run_implEv");
	if (it == g_img.byKey.end()) {
		fprintf(stderr, "dpl_pc: snapshot: IFramework::Run_impl not found\n");
		return;
	}
	g_loopLo = g_img.syms[it->second].addr;
	g_loopHi = g_loopLo + g_img.syms[it->second].size;
	g_saveFrame = f;
	g_savePath = colon + 1;
}

void add_chunk(svec<Chunk> &cs, const char *tag) {
	cs.emplace_back();
	memset(cs.back().tag, 0, 8);
	strncpy(cs.back().tag, tag, 8);
}

bool write_file(const sstring &path, svec<Chunk> &cs) {
	sstring tmp = path + ".tmp";
	FILE *f = fopen(tmp.c_str(), "wb");
	if (!f) { fprintf(stderr, "dpl_pc: snapshot: cannot write %s: %s\n", tmp.c_str(), strerror(errno)); return false; }
	bool ok = fwrite(kMagic, 1, 8, f) == 8 && fwrite(&kVersion, 4, 1, f) == 1;
	uint32_t n = (uint32_t)cs.size();
	ok = ok && fwrite(&n, 4, 1, f) == 1;
	for (auto &c : cs) {
		uint64_t len = c.w.b.size();
		ok = ok && fwrite(c.tag, 1, 8, f) == 8 && fwrite(&len, 8, 1, f) == 1 && fwrite(c.w.b.data(), 1, len, f) == len;
	}
	ok = fclose(f) == 0 && ok;
	if (ok) ok = rename(tmp.c_str(), path.c_str()) == 0;
	if (!ok) fprintf(stderr, "dpl_pc: snapshot: writing %s failed\n", path.c_str());
	return ok;
}

// debug (DPL_PC_SNAPSHOT_DUMP=dir): the arena [base, high-water) and every saved data symbol, as the save sees them
// and as the load leaves them, for diffing a save against its load (dir/save_*.bin, dir/load_*.bin)
void debug_dump(const char *which) {
	const char *dir = getenv("DPL_PC_SNAPSHOT_DUMP");
	if (!dir) return;
	char path[1024];
	snprintf(path, sizeof path, "%s/%s_arena.bin", dir, which);
	if (FILE *f = fopen(path, "wb")) {
		fwrite((const void *)pcarena::base(), 1, pcarena::high_water() - pcarena::base(), f);
		fclose(f);
	}
	snprintf(path, sizeof path, "%s/%s_data.bin", dir, which);
	if (FILE *f = fopen(path, "wb")) {
		for (uint32_t i : data_symbols()) {
			const Sym &y = g_img.syms[i];
			uint32_t kl = (uint32_t)y.key.size();
			uint64_t sz = y.size;
			fwrite(&kl, 4, 1, f);
			fwrite(y.key.data(), 1, kl, f);
			fwrite(&sz, 8, 1, f);
			fwrite((const void *)y.addr, 1, sz, f);
		}
		fclose(f);
	}
	snprintf(path, sizeof path, "%s/%s_spr.bin", dir, which);
	if (FILE *f = fopen(path, "wb")) {
		fwrite((const void *)(uintptr_t)DPL_PS2_SCRATCHPAD_ADDR, 1, DPL_PS2_SCRATCHPAD_SIZE, f);
		fclose(f);
	}
}

}  // namespace

void save(const char *path, unsigned int loopPrevious) {
	pcrt::SysHeapScope sysHeap;   // nothing of this may land in the arena: the run goes on after the save
	if (!load_image()) return;
	svec<Chunk> cs;
	cs.reserve(32);
	Scan sc;
	read_maps(sc);
	svec<uint32_t> data = data_symbols();

	add_chunk(cs, "meta");
	cs.back().w.put<uint64_t>(frame_now());
	cs.back().w.put<uint32_t>(loopPrevious);

	// game arena
	add_chunk(cs, "arena");
	{
		Writer &w = cs.back().w;
		uintptr_t lo = pcarena::base(), hi = pcarena::high_water();
		w.put<uint64_t>(lo);
		w.raw((const void *)(pcarena::end() - 16), 16);   // the end sentinel
		put_pages(w, (const uint8_t *)lo, hi - lo);
		scan_words(sc, kLocAbs, 0, lo, (const uint8_t *)lo, hi - lo, data);
	}
	// the game stack above the game loop's frame (main, Run: their locals stay where the game may point at them)
	add_chunk(cs, "stack");
	{
		Writer &w = cs.back().w;
		uintptr_t cfa = loop_frame_cfa(), top = game_stack_top();
		if (getenv("DPL_PC_SNAPSHOT_DEBUG")) fprintf(stderr, "dpl_pc: snapshot: Run_impl CFA %#lx\n", (unsigned long)cfa);
		if (!cfa || cfa >= top || cfa < top - (64u << 20)) {
			fprintf(stderr, "dpl_pc: snapshot: the game loop's frame is not on the game stack (CFA %#lx): not restorable\n", (unsigned long)cfa);
			cfa = 0;
		}
		w.put<uint64_t>(cfa);
		w.put<uint64_t>(top);
		if (cfa) w.raw((const void *)cfa, top - cfa);
	}
	add_chunk(cs, "spr");
	put_pages(cs.back().w, (const uint8_t *)(uintptr_t)DPL_PS2_SCRATCHPAD_ADDR, DPL_PS2_SCRATCHPAD_SIZE);
	scan_words(sc, kLocAbs, 0, DPL_PS2_SCRATCHPAD_ADDR, (const uint8_t *)(uintptr_t)DPL_PS2_SCRATCHPAD_ADDR, DPL_PS2_SCRATCHPAD_SIZE, data);

	// writable data of the executable
	add_chunk(cs, "data");
	{
		Writer &w = cs.back().w;
		w.put<uint64_t>(data.size());
		for (uint32_t di = 0; di < data.size(); di++) {
			const Sym &y = g_img.syms[data[di]];
			w.str(std::string(y.key.c_str()));
			w.put<uint64_t>(y.addr);   // (load: game data must not have moved, see there)
			w.put<uint64_t>(y.size);
			w.raw((const void *)y.addr, y.size);
			scan_words(sc, kLocData, di, y.addr, (const uint8_t *)y.addr, y.size, data);
		}
	}
	// the PS2 image's sections
	add_chunk(cs, "ps2secs");
	{
		Writer &w = cs.back().w;
		w.put<uint64_t>(ps2_section_count());
		for (size_t k = 0; k < ps2_section_count(); k++) {
			size_t sz;
			uint32_t pa;
			uint8_t *b = ps2_section(k, &sz, &pa);
			w.put<uint32_t>(pa);
			w.put<uint64_t>(sz);
			w.raw(b, sz);
		}
	}
	// relocations
	add_chunk(cs, "relocs");
	{
		Writer &w = cs.back().w;
		w.put<uint64_t>(sc.targets.size());
		for (auto &t : sc.targets) w.str(std::string(t.data(), t.size()));
		w.vec(sc.relocs);
	}
	// modules
	for (const Module &m : kModules) {
		add_chunk(cs, m.tag);
		m.save(cs.back().w);
	}
	size_t total = 0;
	for (auto &c : cs) total += c.w.b.size();
	debug_dump("save");
	bool ok = write_file(path, cs);
	fprintf(stderr, "dpl_pc: snapshot %s at frame %llu: %.1f MB (arena %.1f MB to 0x%lx, %zu data symbols); pointers relocated: "
			"%llu by symbol, %llu string literals, %llu into PS2 sections; not relocatable: %llu into the executable, %llu into "
			"other memory, %llu into shared libraries, %llu 32-bit function addresses%s\n",
			path, (unsigned long long)frame_now(), total / 1048576.0, (pcarena::high_water() - pcarena::base()) / 1048576.0,
			(unsigned long)pcarena::high_water(), data.size(), (unsigned long long)sc.nSym, (unsigned long long)sc.nStr,
			(unsigned long long)sc.nSec, (unsigned long long)sc.nBad, (unsigned long long)sc.nForeign, (unsigned long long)sc.nLib,
			(unsigned long long)sc.nCode32, ok ? "" : " (WRITE FAILED)");
	for (auto &e : sc.examples) fprintf(stderr, "dpl_pc: snapshot:   %s\n", e.c_str());
	if (getenv("DPL_PC_SNAPSHOT_SITES")) {   // debug: arena blocks allocated by the PC runtime or std:: code, by site
		struct Agg { uint64_t n = 0, bytes = 0; };
		pcrt::unordered_map<sstring, Agg, std::hash<sstring>> agg;
		struct Ctx { decltype(agg) *a; } ctx{&agg};
		pcarena::for_each_used([](void *p, size_t usable, void *c) {
			uint64_t meta[2];
			memcpy(meta, (uint8_t *)p + usable - 16, 16);
			long f = func_containing((uintptr_t)meta[1]);
			if (f < 0) return;
			const Sym &y = g_img.syms[f];
			if (!y.pc && strncmp(y.name.c_str(), "_ZNSt", 5) && strncmp(y.name.c_str(), "_ZSt", 4) && strncmp(y.name.c_str(), "_ZNKSt", 6) &&
				strncmp(y.name.c_str(), "_ZN9__gnu_cxx", 13) && strncmp(y.name.c_str(), "_ZNSa", 5))
				return;
			auto &e = (*((Ctx *)c)->a)[y.key];
			e.n++;
			e.bytes += meta[0];
		}, &ctx);
		for (auto &e : agg) fprintf(stderr, "dpl_pc: snapshot: site %s: %llu blocks, %llu bytes\n", e.first.c_str(), (unsigned long long)e.second.n, (unsigned long long)e.second.bytes);
	}
}

bool load(const char *path) {
	pcrt::SysHeapScope sysHeap;
	g_loading = true;
	FILE *f = fopen(path, "rb");
	if (!f) { fprintf(stderr, "dpl_pc: snapshot: cannot open %s: %s\n", path, strerror(errno)); exit(1); }
	svec<uint8_t> all;
	{
		fseek(f, 0, SEEK_END);
		all.resize((size_t)ftell(f));
		fseek(f, 0, SEEK_SET);
		size_t got = fread(all.data(), 1, all.size(), f);
		fclose(f);
		if (got != all.size() || all.size() < 16 || memcmp(all.data(), kMagic, 8)) {
			fprintf(stderr, "dpl_pc: snapshot: %s is not a snapshot\n", path);
			exit(1);
		}
	}
	uint32_t version, n;
	memcpy(&version, all.data() + 8, 4);
	memcpy(&n, all.data() + 12, 4);
	if (version != kVersion) { fprintf(stderr, "dpl_pc: snapshot: %s has version %u, this build reads %u\n", path, version, kVersion); exit(1); }
	if (!load_image()) exit(1);
	pcrt::unordered_map<sstring, Reader, std::hash<sstring>> chunks;
	size_t o = 16;
	for (uint32_t i = 0; i < n && o + 16 <= all.size(); i++) {
		char tag[9] = {};
		memcpy(tag, all.data() + o, 8);
		uint64_t len;
		memcpy(&len, all.data() + o + 8, 8);
		o += 16;
		if (o + len > all.size()) break;
		Reader r;
		r.p = all.data() + o;
		r.end = r.p + len;
		chunks[tag] = r;
		o += len;
	}
	unsigned problems = 0;
	auto chunk = [&](const char *tag) -> Reader * {
		auto it = chunks.find(tag);
		if (it == chunks.end()) { fprintf(stderr, "dpl_pc: snapshot: chunk %s missing\n", tag); problems++; return nullptr; }
		return &it->second;
	};
	uint64_t frame = 0;
	uint32_t loopPrevious = 0;
	if (Reader *r = chunk("meta")) { frame = r->get<uint64_t>(); loopPrevious = r->get<uint32_t>(); }

	// arena: nothing of the loading process may stay in it (every block it holds now is overwritten)
	if (Reader *r = chunk("arena")) {
		uintptr_t lo = r->get<uint64_t>();
		uint8_t sentinel[16];
		r->raw(sentinel, 16);
		uintptr_t before = pcarena::high_water();
		// whatever the loading process allocated before this point is overwritten: whoever holds it would dangle
		{
			struct Ctx { unsigned n; } ctx{0};
			pcarena::for_each_used([](void *p, size_t usable, void *c) {
				uint64_t meta[2];
				memcpy(meta, (uint8_t *)p + usable - 16, 16);
				long fi = func_containing((uintptr_t)meta[1]);
				if (((Ctx *)c)->n++ < 10)
					fprintf(stderr, "dpl_pc: snapshot: arena block %p (%llu bytes, from %s) allocated before the load is lost\n", p,
							(unsigned long long)meta[0], fi < 0 ? "?" : g_img.syms[fi].key.c_str());
			}, &ctx);
			if (ctx.n) problems++;
		}
		if (lo != pcarena::base() || !get_pages(*r, (uint8_t *)lo, pcarena::end() - 16 - lo)) {
			fprintf(stderr, "dpl_pc: snapshot: arena chunk does not fit this arena\n");
			exit(1);
		}
		memcpy((void *)(pcarena::end() - 16), sentinel, 16);
		(void)before;   // (above the saved high-water mark: the allocator's restored state never reaches it untouched)
	}
	if (Reader *r = chunk("stack")) {
		uintptr_t cfa = r->get<uint64_t>(), top = r->get<uint64_t>();
		if (!cfa || top != game_stack_top() || cfa >= top) {
			fprintf(stderr, "dpl_pc: snapshot: no usable game stack (CFA %#lx, top %#lx): stack addresses the game holds differ\n",
					(unsigned long)cfa, (unsigned long)top);
			problems++;
		} else {
			r->raw((void *)cfa, top - cfa);
			g_loopCfa = cfa;
		}
	}
	if (Reader *r = chunk("spr")) get_pages(*r, (uint8_t *)(uintptr_t)DPL_PS2_SCRATCHPAD_ADDR, DPL_PS2_SCRATCHPAD_SIZE);

	// executable data, by symbol
	svec<uintptr_t> dataAddr;
	svec<uint64_t> dataSize;
	{
		pcrt::unordered_map<sstring, int, std::hash<sstring>> restored;
		Reader *r = chunk("data");
		uint64_t count = r ? r->get<uint64_t>() : 0;
		unsigned missing = 0, resized = 0, moved = 0;
		for (uint64_t i = 0; r && i < count && !r->bad; i++) {
			std::string key = r->str();
			uint64_t oldAddr = r->get<uint64_t>();
			uint64_t size = r->get<uint64_t>();
			const uint8_t *bytes = r->p;
			r->p += size;
			auto it = g_img.byKey.find(sstring(key.c_str()));
			if (it == g_img.byKey.end()) {
				if (missing++ < 20) fprintf(stderr, "dpl_pc: snapshot: data symbol %s is gone from this build (not restored)\n", key.c_str());
				dataAddr.push_back(0);
				dataSize.push_back(0);
				continue;
			}
			const Sym &y = g_img.syms[it->second];
			if (!y.pc && y.addr != oldAddr && moved++ < 5)
				fprintf(stderr, "dpl_pc: snapshot: game data %s moved: %#llx -> %#lx\n", key.c_str(), (unsigned long long)oldAddr, (unsigned long)y.addr);
			if (y.size != size && resized++ < 20)
				fprintf(stderr, "dpl_pc: snapshot: data symbol %s changed size %llu -> %llu (restored partly)\n", key.c_str(),
						(unsigned long long)size, (unsigned long long)y.size);
			memcpy((void *)y.addr, bytes, std::min<uint64_t>(size, y.size));
			dataAddr.push_back(y.addr);
			dataSize.push_back(std::min<uint64_t>(size, y.size));
			restored[y.key] = 1;
		}
		if (missing || resized) problems++;
		// The game keeps some pointers to its own globals in 32-bit fields (the PS2 renderer's data: dpl_ptr32, e.g.
		// PS2ModelContainerData::privateData_m -> modelContainerPrivate_g); such a word cannot be told from an integer,
		// so it cannot be relocated: a snapshot loads exactly only while the game's data stays where it was (code may
		// move: with -no-pie the data segment follows .text and .rodata, page-aligned, so it moves once they grow past
		// a page boundary). Then the load stops (DPL_PC_SNAPSHOT_FORCE=1 goes on anyway: not exact, may crash).
		if (moved) {
			fprintf(stderr, "dpl_pc: snapshot: %u game data symbols are at other addresses in this build: 32-bit pointers to them "
					"cannot be relocated, %s\n", moved,
					getenv("DPL_PC_SNAPSHOT_FORCE") ? "loading anyway (DPL_PC_SNAPSHOT_FORCE)" : "make a new snapshot (or DPL_PC_SNAPSHOT_FORCE=1)");
			if (!getenv("DPL_PC_SNAPSHOT_FORCE")) exit(1);
			problems++;
		}
		// game data this build has and the snapshot does not: keeps its start-up value
		unsigned fresh = 0;
		for (uint32_t i : data_symbols())
			if (!restored.count(g_img.syms[i].key) && fresh++ < 20)
				fprintf(stderr, "dpl_pc: snapshot: data symbol %s is new in this build (start-up value)\n", g_img.syms[i].key.c_str());
	}
	if (Reader *r = chunk("ps2secs")) {
		uint64_t count = r->get<uint64_t>();
		if (count != ps2_section_count()) { fprintf(stderr, "dpl_pc: snapshot: PS2 image sections differ\n"); problems++; }
		for (uint64_t i = 0; i < count && !r->bad; i++) {
			uint32_t addr = r->get<uint32_t>();
			uint64_t size = r->get<uint64_t>();
			const uint8_t *bytes = r->p;
			r->p += size;
			size_t sz = 0;
			uint32_t pa = 0;
			uint8_t *b = i < ps2_section_count() ? ps2_section(i, &sz, &pa) : nullptr;
			if (i < ps2_section_count() && pa == addr && sz == size) { if (size) memcpy(b, bytes, size); }
			else {
				fprintf(stderr, "dpl_pc: snapshot: PS2 section %llu at 0x%x size 0x%llx differs (this build: 0x%x size 0x%zx)\n",
						(unsigned long long)i, addr, (unsigned long long)size, pa, sz);
				problems++;
			}
		}
	}
	// relocations
	if (Reader *r = chunk("relocs")) {
		svec<sstring> targets;
		for (uint64_t k = r->get<uint64_t>(); k-- && !r->bad;) { std::string t = r->str(); targets.push_back(sstring(t.data(), t.size())); }
		svec<Reloc> relocs;
		r->vec(relocs);
		svec<uintptr_t> resolved(targets.size(), 0);
		svec<uint8_t> done(targets.size(), 0);
		const SecHdr &ro = g_img.secs[g_img.rodata];
		unsigned bad = 0;
		for (const Reloc &rl : relocs) {
			if (rl.target >= targets.size()) { bad++; continue; }
			const uint8_t to = rl.to;
			uint64_t v = 0;
			if (to == kToSec) {
				if (rl.target >= ps2_section_count()) { bad++; continue; }
				size_t sz;
				uint32_t pa;
				v = (uintptr_t)ps2_section(rl.target, &sz, &pa) + rl.off;
			} else if (to == kToStr && rl.off > ro.addr && rl.off + targets[rl.target].size() < ro.addr + ro.size &&
					   ((const char *)rl.off)[targets[rl.target].size()] == 0 &&
					   !memcmp((const char *)rl.off, targets[rl.target].data(), targets[rl.target].size())) {
				v = rl.off;   // the same string at the same address in this build
			} else {
				if (!done[rl.target]) {
					done[rl.target] = 1;
					const sstring &t = targets[rl.target];
					if (to == kToSym) {
						auto it = g_img.byKey.find(t);
						if (it != g_img.byKey.end()) resolved[rl.target] = g_img.syms[it->second].addr;
						else fprintf(stderr, "dpl_pc: snapshot: pointer target %s is gone from this build\n", t.c_str());
					} else {   // a string literal that moved: the same whole string (NUL before and after) in this build's
							   // .rodata, else the same text as the tail of a longer one
						sstring needle(1, '\0');
						needle += t;
						needle += '\0';
						const char *base = (const char *)ro.addr;
						const void *hit = memmem(base, ro.size, needle.data(), needle.size());
						if (hit) resolved[rl.target] = (uintptr_t)hit + 1;
						else if ((hit = memmem(base + 1, ro.size - 1, needle.data() + 1, needle.size() - 1)))
							resolved[rl.target] = (uintptr_t)hit;
						else fprintf(stderr, "dpl_pc: snapshot: string literal \"%.60s\" is gone from this build\n", t.c_str());
					}
				}
				if (!resolved[rl.target]) { bad++; continue; }
				v = resolved[rl.target] + (to == kToSym ? rl.off : 0);
			}
			uintptr_t at;
			if (rl.loc == kLocAbs) at = rl.at;
			else {
				if (rl.dataIndex >= dataAddr.size() || !dataAddr[rl.dataIndex] || rl.at + 8 > dataSize[rl.dataIndex]) { bad++; continue; }
				at = dataAddr[rl.dataIndex] + rl.at;
			}
			memcpy((void *)at, &v, 8);
		}
		if (bad) { fprintf(stderr, "dpl_pc: snapshot: %u pointers could not be relocated\n", bad); problems++; }
	}
	for (const Module &m : kModules) {
		Reader *r = chunk(m.tag);
		if (r && !m.load(*r)) { fprintf(stderr, "dpl_pc: snapshot: module %s did not restore cleanly\n", m.tag); problems++; }
	}
	g_loading = false;
	fprintf(stderr, "dpl_pc: snapshot %s loaded: frame %llu%s\n", path, (unsigned long long)frame,
			problems ? " (WITH PROBLEMS: see above)" : "");
	debug_dump("load");
	resume_cop0(loopPrevious);
	return problems == 0;
}

}  // namespace pcsnap

// DPL_PC_HASH_ARENA=portable (gl_device.cpp): the arena's hash with the 8-byte words a snapshot relocates taken as
// what they point at (executable symbol + offset, string literal text, PS2 section + offset), every other value in
// the text segment's range (32-bit fields; misaligned or unnamed addresses; the 80 MB reserved for it) as one
// constant, the rest raw, and each block's allocation-site record (pc_alloc.cpp: its last 16 bytes, PC bookkeeping)
// left out. Two builds whose code or read-only data sit elsewhere (a snapshot loaded in a rebuilt executable) then
// give equal hashes for equal game states, blind to the values in that range: the snapshot leaves those as they are
// (the allocators' 32-bit records of their callers' return addresses, values derived from code addresses, packed
// data that happens to fall there). DPL_PC_HASH_ARENA=1 hashes the bytes.
extern "C" uint64_t pcsnap_portable_arena_hash() {
	using namespace pcsnap;
	if (!load_image()) return 0;
	static uintptr_t secLo = ~(uintptr_t)0, secHi = 0;   // the PS2 sections' span (fixed after start-up)
	if (secLo > secHi)
		for (uint32_t k = 0; k < ps2_section_count(); k++) {
			size_t sz;
			uint32_t pa;
			uintptr_t lo = (uintptr_t)ps2_section(k, &sz, &pa);
			secLo = std::min(secLo, lo);
			secHi = std::max(secHi, lo + sz);
		}
	// debug: DPL_PC_HASH_BLOCKS=file appends each block's own hash (address, size, hash) to file
	static FILE *blocks = getenv("DPL_PC_HASH_BLOCKS") ? fopen(getenv("DPL_PC_HASH_BLOCKS"), "a") : nullptr;
	struct Ctx { uint64_t h; } ctx{1469598103934665603ull};
	pcarena::for_each_used([](void *payload, size_t usable, void *c) {
		uint64_t &total = ((Ctx *)c)->h;
		uint64_t h = blocks ? 1469598103934665603ull : total;
		const uint8_t *p = (const uint8_t *)payload;
		size_t n = usable >= 16 ? usable - 16 : 0;
		static const uintptr_t words = getenv("DPL_PC_HASH_WORDS") ? strtoull(getenv("DPL_PC_HASH_WORDS"), nullptr, 16) : 0;
		const bool dbg = blocks && words == (uintptr_t)payload;   // debug: that block's hashed values, one per line
		size_t o = 0;
		auto mix = [&](uint64_t v) {
			h = (h ^ v) * 1099511628211ull;
			if (dbg) fprintf(blocks, "  +%zx %llx\n", o, (unsigned long long)v);
		};
		// an executable address as its target (true), or false
		auto exe = [&](uint64_t v, bool w32) {
			// the range the text segment may take (pc/CMakeLists.txt: 80 MB from its start), not this build's image end:
			// the same value must hash the same in a larger build
			const bool range = v >= (uintptr_t)__executable_start && v < (uintptr_t)__executable_start + 0x5000000;
			if (v < 0x10000 || !(range || in_exe((uintptr_t)v))) return false;
			long sidx = -1;
			sstring str;
			uint8_t to = w32 || !in_exe((uintptr_t)v) ? 0 : exe_target((uintptr_t)v, sidx, str);
			if (to == kToSym) {
				const Sym &y = g_img.syms[sidx];
				mix(std::hash<std::string_view>()(std::string_view(y.key.data(), y.key.size())));
				mix(v - y.addr);
			} else if (to == kToStr) {
				mix(std::hash<std::string_view>()(std::string_view(str.data(), str.size())) ^ 0x5157);
			} else if (range) {
				mix(0xc0de);
			} else
				return false;
			return true;
		};
		while (o + 4 <= n) {
			uint32_t lo, hi = 1;
			memcpy(&lo, p + o, 4);
			if ((o & 7) == 0 && o + 8 <= n) memcpy(&hi, p + o + 4, 4);
			if (hi == 0) {   // an 8-byte word below 4 GB: a pointer, maybe
				const uint64_t v = lo;
				o += 8;
				if (exe(v, false)) continue;
				if (v >= secLo && v < secHi) {
					bool done = false;
					for (uint32_t k = 0; k < ps2_section_count() && !done; k++) {
						size_t sz;
						uint32_t pa;
						uintptr_t b = (uintptr_t)ps2_section(k, &sz, &pa);
						if (v >= b && v < b + sz) { mix(0x5ec0000ull + k); mix(v - b); done = true; }
					}
					if (done) continue;
				}
				mix(v);
				continue;
			}
			o += 4;
			if (!exe(lo, true)) mix(lo);
		}
		for (; o < n; o++) mix(p[o]);
		if (blocks) {
			fprintf(blocks, "%p %zu %016llx\n", payload, usable, (unsigned long long)h);
			total = (total ^ h) * 1099511628211ull;
		} else
			total = h;
	}, &ctx);
	if (blocks) fflush(blocks);
	return ctx.h;
}

extern "C" uint64_t pcsnap_save_frame() {
	pcsnap::parse_save_env();
	return pcsnap::g_saveFrame;
}
extern "C" bool pcsnap_loop_caller(const void *ra) { return (uintptr_t)ra >= pcsnap::g_loopLo && (uintptr_t)ra < pcsnap::g_loopHi; }
extern "C" void pcsnap_save_now(unsigned int loopPrevious) { pcsnap::save(pcsnap::g_savePath.c_str(), loopPrevious); }

namespace pcsnap {
uintptr_t loop_cfa() { return g_loopCfa; }
void *loop_function() {
	if (!load_image()) return nullptr;
	auto it = g_img.byKey.find("_ZN10IFramework8Run_implEv");
	return it == g_img.byKey.end() ? nullptr : (void *)g_img.syms[it->second].addr;
}
}  // namespace pcsnap
