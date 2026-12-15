#include <fcntl.h>
#include <execinfo.h>
#include <ucontext.h>
#include <sys/prctl.h>
#include <sys/mman.h>
#include <elf.h>
#include <algorithm>
// Behaviour tester: native runtime. Reads a world file written by tools/difftest-rs, runs every trial
// in a forked child (crashes are results), writes the final state back in PS2 layout.
#include "dpl_test.h"
#include "ps2_libc.h"
#include "ps2_scratchpad.h"
#include <map>
#include <unordered_map>
#include <string>
#include <vector>
#include <stdio.h>
#include <signal.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <setjmp.h>
#include <cfenv>

namespace dpl {

static const uint64_t kForeign = 0xF00D000000000000ull;   // PS2 pointer with no native object

struct Obj {
	int id;
	uint32_t ps2, psize;
	int tid;                    // -1: plain bytes; -2: global (t below)
	const TR *t;
	uint8_t *nat;
	size_t nsize;
	std::vector<uint8_t> image; // PS2 bytes
	int gi = -1;
	size_t tail = 0;            // replay: raw bytes right behind the object on both sides (TAIL line)
};

static std::vector<Obj> g_objs;
static unsigned g_cop0 = 0;   // COP0 Count, as the emulator counts it (tester.rs ps2_trial)
static bool g_rec = false;
struct Call { uint32_t addr; std::string args; const void *self; std::vector<int> res; bool ctor; };
static std::vector<Call> g_calls;
static int g_depth = 0;
struct Res { uint32_t addr; char kind; uint64_t v; std::vector<uint8_t> bytes; bool used; };
static std::vector<Res> g_res;
// ALIAS lines: a callee with the same code as another (const/non-const overloads...) -> the group's address
static std::unordered_map<uint32_t, uint32_t> g_alias;
struct Alloc { uint32_t ps2, size; };
static std::vector<Alloc> g_allocs;      // PS2 heap allocations, in order
static size_t g_alloc_next = 0;

// ---- the object arena -------------------------------------------------------------------------------
// World objects and the port's allocations come from one zeroed region below 2 GB (MAP_32BIT): a pointer the
// port squeezes into a 32-bit int (SetCallback(fn, (int)this), AddTask(task, (int)&obj)) keeps its value, and
// the tester maps that int back to the PS2 object like a pointer (arena_int). Each trial runs in a fresh fork,
// so a bump allocator that never frees is enough.
static uint8_t *g_arena = nullptr, *g_arena_cur = nullptr, *g_arena_end = nullptr;
static void *arena_alloc(size_t n, size_t align = 64) {
	if (!g_arena) {
		const size_t kSize = 1ull << 30;
		void *m = MAP_FAILED;
		for (uintptr_t hint : {0x40000000ul, 0x20000000ul, 0x60000000ul, 0x10000000ul})   // below 2 GB: a positive int
			if ((m = mmap((void *)hint, kSize, PROT_READ | PROT_WRITE,
			              MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE | MAP_FIXED_NOREPLACE, -1, 0)) != MAP_FAILED) break;
		if (m == MAP_FAILED) m = mmap(nullptr, kSize, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0);
		if (m == MAP_FAILED) { perror("arena"); _exit(4); }
		g_arena = g_arena_cur = (uint8_t *)m;
		g_arena_end = g_arena + kSize;
	}
	uintptr_t a = ((uintptr_t)g_arena_cur + align - 1) & ~(uintptr_t)(align - 1);
	if (a + n > (uintptr_t)g_arena_end) {               // full: the C heap (such ints then stay unmapped)
		void *p = aligned_alloc(align, (n + align - 1) & ~(align - 1));
		memset(p, 0, n);
		return p;
	}
	g_arena_cur = (uint8_t *)(a + n);
	return (void *)a;
}
static bool in_arena(uint64_t u) { return g_arena && u >= (uintptr_t)g_arena && u < (uintptr_t)g_arena_cur; }

// g_in_track: registering the block grows g_objs, and that growth comes back here through the global operator
// new; the nested call must neither take the next PS2 ALLOC nor push into g_objs in the middle of its reallocation
// (it did: a moved-from Obj with an empty image, then marshal_out wrote through a null image - CMemoryUnitPS2)
static bool g_in_track = false;
static void *track_alloc(size_t n) {
	// +16 slack: the next block never starts at this one's end (a one-past-the-end pointer maps to this block)
	void *p = arena_alloc((n ? n : 1) + 16, 16);
	if (g_rec && !g_in_track && g_alloc_next < g_allocs.size()) {
		Alloc a = g_allocs[g_alloc_next++];
		Obj o; o.id = -3; o.ps2 = a.ps2; o.psize = a.size; o.tid = -3; o.t = nullptr;
		o.nat = (uint8_t *)p; o.nsize = n;
		g_in_track = true;
		g_objs.push_back(std::move(o));
		g_in_track = false;
	}
	return p;
}
void *alloc_like_ps2(size_t n) { return track_alloc(n); }   // the PS2 heap allocators, below

// ---- sizes ----------------------------------------------------------------------------------------
static size_t nat_size_of(const TR *t) {     // native size where it is fixed by the PS2 type
	switch (t->k) {
	case 's': return kTypes[t->t].nsize;
	case 'p': case 'r': return sizeof(void *);
	case 'a': return t->n * nat_size_of(t->of);
	default: return t->s;
	}
}

const TR *struct_tr(int id) {
	static std::map<int, TR> cache;
	if (id < 0 || id >= kNumTypes) unsupported("struct type without id");
	auto it = cache.find(id);
	if (it == cache.end()) it = cache.emplace(id, TR{'s', 0, kTypes[id].psize, id, 0, nullptr}).first;
	return &it->second;
}

// ---- offset translation (PS2 offset <-> native offset inside one object) ------------------------
static bool raw_cell_any(const NType &T);
// an array of raw storage cells (raw_cell_any): addressed by byte on both sides (the port uses the PS2 strides in a
// PC-widened buffer), so offset d is offset d while inside the PS2 bytes
static bool raw_array(const TR *t) { return t->k == 'a' && t->of->k == 's' && raw_cell_any(kTypes[t->of->t]); }
static long p2n(const TR *t, uint32_t d, size_t nsize) {
	if (t->k == 's') {
		const NType &T = kTypes[t->t];
		if (d == 0) return 0;
		if (d == T.psize) return (long)T.nsize;
		for (int i = 0; i < T.nf; i++) {
			const NField &f = T.f[i];
			if (f.skip || f.get) continue;
			uint32_t ps = f.base ? kTypes[f.t->t].psize : f.t->s;
			if (d >= f.poff && d < f.poff + ps) {
				long r = p2n(f.t, d - f.poff, f.nsize);
				if (r >= 0) return (long)f.noff + r;   // else: try the other fields
			}
		}
		return -1;
	}
	if (raw_array(t)) return d < t->n * t->of->s ? (long)d : (d == t->n * t->of->s ? (long)nsize : -1);
	if (t->k == 'a') {
		uint32_t es = t->of->s; size_t ne = nsize / (t->n ? t->n : 1);
		if (!es) return -1;
		uint32_t i = d / es;
		if (i >= t->n) return d == t->n * es ? (long)nsize : -1;
		long r = p2n(t->of, d - i * es, ne);
		return r < 0 ? -1 : (long)(i * ne) + r;
	}
	return d < nsize ? (long)d : (d == t->s ? (long)nsize : -1);
}

static long n2p(const TR *t, size_t d, size_t nsize) {
	if (t->k == 's') {
		const NType &T = kTypes[t->t];
		if (d == 0) return 0;
		if (d == T.nsize) return T.psize;
		for (int i = 0; i < T.nf; i++) {
			const NField &f = T.f[i];
			if (f.skip || f.get) continue;
			if (d >= f.noff && d < f.noff + f.nsize) {
				long r = n2p(f.t, d - f.noff, f.nsize);
				if (r >= 0) return (long)f.poff + r;   // else: try the other fields (a base can sit in an earlier base's tail padding)
			}
		}
		return -1;
	}
	if (raw_array(t)) return d < t->n * t->of->s ? (long)d : (d == nsize ? (long)(t->n * t->of->s) : -1);
	if (t->k == 'a') {
		size_t ne = nsize / (t->n ? t->n : 1); uint32_t es = t->of->s;
		if (!ne) return -1;
		size_t i = d / ne;
		if (i >= t->n) return d == nsize ? (long)(t->n * es) : -1;
		long r = n2p(t->of, d - i * ne, ne);
		return r < 0 ? -1 : (long)(i * es) + r;
	}
	return d < t->s ? (long)d : (d == nsize ? (long)t->s : -1);
}

// Like n2p, but only a subobject of struct type `want` starting exactly at native offset d. Native offset 0
// can be both an object and a base subobject the PS2 keeps elsewhere (the PC compiler puts a polymorphic base
// first, the PS2 at +4): with the pointer's type known, map to that base's PS2 offset, not the object's.
static long n2p_typed(const TR *t, size_t d, size_t nsize, int want) {
	if (t->k == 's') {
		const NType &T = kTypes[t->t];
		if (t->t == want && d == 0) return 0;
		for (int i = 0; i < T.nf; i++) {
			const NField &f = T.f[i];
			if (f.skip || f.get || f.t->k != 's' && f.t->k != 'a') continue;
			if (d >= f.noff && d < f.noff + (f.nsize ? f.nsize : 1)) {
				long r = n2p_typed(f.t, d - f.noff, f.nsize, want);
				if (r >= 0) return (long)f.poff + r;
			}
		}
		return -1;
	}
	if (t->k == 'a') {
		size_t ne = nsize / (t->n ? t->n : 1); uint32_t es = t->of->s;
		if (!ne) return -1;
		size_t i = d / ne;
		if (i >= t->n) return -1;
		long r = n2p_typed(t->of, d - i * ne, ne, want);
		return r < 0 ? -1 : (long)(i * es) + r;
	}
	return -1;
}

// Like p2n, but only a subobject of struct type `want` starting exactly at PS2 offset d. PS2 offset 0 can be both
// an object and its first member (gcc 2 puts the vptr after the first data members: CMenuElement_Base starts with
// m_BaseExpData), while the PC puts the vptr first and the member at +8/+16: a `SMenuBaseExpData *` to PS2 offset
// 0 must map to the member, not to the native object start (CMenuElement_Button::ResetToOriginalState replay).
static long p2n_typed(const TR *t, uint32_t d, size_t nsize, int want) {
	if (t->k == 's') {
		const NType &T = kTypes[t->t];
		if (t->t == want && d == 0) return 0;
		for (int i = 0; i < T.nf; i++) {
			const NField &f = T.f[i];
			if (f.skip || f.get || f.t->k != 's' && f.t->k != 'a') continue;
			uint32_t ps = f.base ? kTypes[f.t->t].psize : f.t->s;
			if (d >= f.poff && d < f.poff + (ps ? ps : 1)) {
				long r = p2n_typed(f.t, d - f.poff, f.nsize, want);
				if (r >= 0) return (long)f.noff + r;
			}
		}
		return -1;
	}
	if (t->k == 'a') {
		uint32_t es = t->of->s; size_t ne = nsize / (t->n ? t->n : 1);
		if (!es) return -1;
		uint32_t i = d / es;
		if (i >= t->n) return -1;
		long r = p2n_typed(t->of, d - i * es, ne, want);
		return r < 0 ? -1 : (long)(i * ne) + r;
	}
	return -1;
}

static const TR *obj_tr(const Obj &o) {
	if (o.t) return o.t;
	if (o.tid >= 0) return struct_tr(o.tid);
	return nullptr;
}

// A mock's out-parameter (a local of the code under test) holds pointers into itself (a fixed_list's links):
// while its PS2 bytes are marshalled in, its PS2 frame address maps to the native local (ps2 -> native only).
void out_map_push(uint32_t ps2, size_t psize, int tid, void *nat, size_t nsize) {
	Obj o;
	o.id = -6; o.ps2 = ps2; o.psize = (uint32_t)psize; o.tid = tid; o.t = nullptr;
	o.nat = (uint8_t *)nat; o.nsize = nsize;
	g_objs.insert(g_objs.begin(), std::move(o));
}
void out_map_pop() {
	if (!g_objs.empty() && g_objs.front().id == -6) g_objs.erase(g_objs.begin());
}

static std::vector<uint32_t> g_foreign;   // PS2 addresses handed to the port that have no native object
static std::vector<uint32_t> g_intargs;   // integer arguments: may be PS2 addresses (relocation `ptr + base`)

struct Ps2Sec;
static std::vector<Ps2Sec> *ps2_data();
static void *ps2_rodata_native(uint32_t v);
static uint32_t native_rodata_ps2(const void *p);

static void *ps2_fn_native(uint32_t v);
void *ps2_to_native(uint32_t v) {
	if (!v) return nullptr;
	if (v >= 0x70000000u && v < 0x70004000u) return g_ps2_scratchpad + (v - 0x70000000u);   // ps2_scratchpad.h
	// replay: the raw data behind an object (a header followed by its data) - same bytes on both sides, its start
	// is the object's end (`this + 1`)
	for (auto &o : g_objs)
		if (o.tail && v >= o.ps2 + o.psize && v < o.ps2 + o.psize + o.tail) return o.nat + o.nsize + (v - o.ps2 - o.psize);
	// one-past-the-end: heap objects first (a real `p + 1`), globals last (adjacent in the ELF)
	for (int pass = 0; pass < 2; pass++)
		for (auto &o : g_objs) {
			bool global = o.gi >= 0;
			if (v >= o.ps2 && (v < o.ps2 + o.psize || (v == o.ps2 + o.psize && global == (pass == 1)))) {
				const TR *t = obj_tr(o);
				long r = t ? p2n(t, v - o.ps2, o.nsize) : (long)(v - o.ps2);
				if (r >= 0) return o.nat + r;
			}
		}
	// a global the PS2 code doesn't read or write in this trial (so not in the world) whose address is handed in
	// (replay: `A 0 p g 2185`, FragmentCBHandler::HandleObject on &g_post_collision_CB_handler): the native
	// global, same layout mapping as native_to_ps2_exact's reverse lookup
	for (int gi = 0; gi < kNumGlobals; gi++) {
		const NGlobal &G = kGlobals[gi];
		if (G.ps2 == 0xFFFFFFFFu || !G.ps2 || !G.t || !G.addr) continue;
		if (v >= G.ps2 && v < G.ps2 + G.t->s) {
			long r = p2n(G.t, v - G.ps2, G.nsize);
			if (r >= 0) return (uint8_t *)G.addr + r;
		}
	}
	// a function's PS2 address (a callback recorded from the game: SpoolCentre::VisitNearbySpoolableEntitiesCalling
	// gets &resetTTN): the native function fn_to_ps2 maps to that address
	if (void *f = ps2_fn_native(v)) return f;
	// the PS2's read-only data (a string-table entry: ActionMaps::m_buttonNames): its native copy, so the port
	// reads the same bytes the PS2 reads (libc strcasecmp runs for real on both sides)
	if (void *r = ps2_rodata_native(v)) return r;
	if (g_foreign.size() < 4096) g_foreign.push_back(v);
	return (void *)(kForeign | v);
}

// ps2_to_native for a pointer whose pointee struct type is known: a member subobject of that type at the address
// wins over the enclosing object's start (see p2n_typed); anything else is ps2_to_native.
static void *ps2_to_native_typed(uint32_t v, int want) {
	if (v && want >= 0 && want < kNumTypes)
		for (auto &o : g_objs) {
			if (v < o.ps2 || v >= o.ps2 + o.psize) continue;
			const TR *t = obj_tr(o);
			if (!t || t->k != 's' || t->t == want) continue;
			long r = p2n_typed(t, v - o.ps2, o.nsize, want);
			if (r > 0) return o.nat + r;   // r == 0: same address as ps2_to_native gives
		}
	return ps2_to_native(v);
}

static uint32_t native_to_ps2_typed(const void *p, int want) {
	if (!p || want < 0 || want >= kNumTypes) return 0xFFFFFFFFu;
	for (auto &o : g_objs) {
		if (o.id == -5) continue;   // mocked-constructor temporary: PS2 -> native only
		if ((const uint8_t *)p >= o.nat && (const uint8_t *)p < o.nat + o.nsize) {
			const TR *t = obj_tr(o);
			if (!t) continue;
			long r = n2p_typed(t, (const uint8_t *)p - o.nat, o.nsize, want);
			if (r >= 0) return o.ps2 + (uint32_t)r;
		}
	}
	return 0xFFFFFFFFu;
}

static uint32_t native_to_ps2_exact(const void *p) {
	uint64_t u = (uint64_t)p;
	if (!u) return 0;
	if ((const unsigned char *)p >= g_ps2_scratchpad && (const unsigned char *)p < g_ps2_scratchpad + sizeof g_ps2_scratchpad)
		return 0x70000000u + (uint32_t)((const unsigned char *)p - g_ps2_scratchpad);   // the PC scratchpad stand-in
	if ((u & 0xFFFF000000000000ull) == kForeign) return (uint32_t)u;
	if (uint32_t r = native_rodata_ps2(p); r != 0xFFFFFFFFu) return r;
	for (auto &o : g_objs)   // replay: the raw data behind an object (see ps2_to_native)
		if (o.tail && (const uint8_t *)p >= o.nat + o.nsize && (const uint8_t *)p < o.nat + o.nsize + o.tail)
			return o.ps2 + o.psize + (uint32_t)((const uint8_t *)p - o.nat - o.nsize);
	// One-past-the-end: a heap object's end is a real `p + 1` (fixed_node_allocator's next free node) and wins as
	// before; globals sit back to back in the ELF, so a global's end is matched only after every object and
	// global that contains p (`&AI::Cop::manager` used to map to the end of the global before it).
	for (int pass = 0; pass < 2; pass++) {
		for (auto &o : g_objs) {
			if (o.id == -5) continue;   // mocked-constructor temporary: maps PS2 -> native only (a stack pointer stays kNativeStack)
			const uint8_t *end = o.nat + o.nsize;
			bool global = o.gi >= 0;
			bool hit = (const uint8_t *)p >= o.nat &&
			           ((const uint8_t *)p < end || ((const uint8_t *)p == end && global == (pass == 1)));
			if (hit) {
				size_t d = (const uint8_t *)p - o.nat;
				const TR *t = obj_tr(o);
				long r = t ? n2p(t, d, o.nsize) : (long)d;
				if (r >= 0) return o.ps2 + (uint32_t)r;
			}
		}
		// A global the PS2 code didn't read or write in this trial (so not in the world), whose address is handed
		// on: e.g. a function-static array passed to a mocked callee. Same layout mapping as a world global.
		for (int gi = 0; gi < kNumGlobals; gi++) {
			const NGlobal &G = kGlobals[gi];
			if (G.ps2 == 0xFFFFFFFFu || !G.ps2 || !G.t) continue;
			const uint8_t *a = (const uint8_t *)G.addr;
			const uint8_t *end = a + G.nsize;
			if ((const uint8_t *)p >= a && (pass ? (const uint8_t *)p == end : (const uint8_t *)p < end)) {
				long r = n2p(G.t, (const uint8_t *)p - a, G.nsize);
				if (r >= 0) return G.ps2 + (uint32_t)r;
			}
		}
	}
	return 0xFFFFFFFFu;
}

// ---- string literals --------------------------------------------------------------------------------
// The port's literals live in this program's static data, which no test-world object covers. The PS2 passes
// the address of its own copy, so map a literal to the PS2 address of the same string (the first copy: the
// tester compares pointers to identical literals as equal). The PS2 data sections come from the ELF that
// difftest names in DPL_PS2_ELF.
struct Ps2Sec { uint32_t addr; std::vector<uint8_t> bytes; bool ro = false; };
static std::vector<Ps2Sec> *ps2_data() {
	static std::vector<Ps2Sec> *secs = nullptr;
	if (secs) return secs;
	secs = new std::vector<Ps2Sec>();
	const char *path = getenv("DPL_PS2_ELF");
	FILE *f = path ? fopen(path, "rb") : nullptr;
	if (!f) return secs;
	std::vector<uint8_t> e;
	fseek(f, 0, SEEK_END); e.resize(ftell(f)); fseek(f, 0, SEEK_SET);
	if (fread(e.data(), 1, e.size(), f) != e.size()) e.clear();
	fclose(f);
	auto u16 = [&](size_t o) { return o + 2 <= e.size() ? (uint32_t)(e[o] | e[o + 1] << 8) : 0u; };
	auto u32 = [&](size_t o) { return o + 4 <= e.size() ? (uint32_t)(e[o] | e[o + 1] << 8 | e[o + 2] << 16 | (uint32_t)e[o + 3] << 24) : 0u; };
	if (e.size() < 52 || memcmp(e.data(), "\x7f" "ELF", 4)) return secs;
	uint32_t shoff = u32(32), shentsize = u16(46), shnum = u16(48), shstrndx = u16(50);
	uint32_t stroff = u32(shoff + shstrndx * shentsize + 16);
	for (uint32_t i = 0; i < shnum; i++) {
		size_t h = shoff + (size_t)i * shentsize;
		uint32_t name = u32(h), type = u32(h + 4), addr = u32(h + 12), off = u32(h + 16), size = u32(h + 20);
		if (type != 1 || !addr || (size_t)stroff + name >= e.size()) continue;        // PROGBITS, loaded
		const char *nm = (const char *)e.data() + stroff + name;
		if (!strstr(nm, "data") || (size_t)off + size > e.size()) continue;              // .rodata .data .sdata
		secs->push_back({addr, std::vector<uint8_t>(e.begin() + off, e.begin() + off + size), strstr(nm, "rodata") != nullptr});
	}
	return secs;
}

static void *ps2_rodata_native(uint32_t v) {
	for (auto &sec : *ps2_data())
		if (sec.ro && v >= sec.addr && v - sec.addr < sec.bytes.size()) return sec.bytes.data() + (v - sec.addr);
	return nullptr;
}
static uint32_t native_rodata_ps2(const void *p) {
	for (auto &sec : *ps2_data()) {
		const uint8_t *b = sec.bytes.data();
		if (sec.ro && (const uint8_t *)p >= b && (const uint8_t *)p <= b + sec.bytes.size())
			return sec.addr + (uint32_t)((const uint8_t *)p - b);
	}
	return 0xFFFFFFFFu;
}

// A pointer to a local of the code under test (the PS2 passes its own stack address): kNativeStack, which
// difftest matches with any PS2 stack address.
static const char *g_stack_hi = nullptr;
static const uint32_t kNativeStack = 0xFFFFFFFEu;

static bool on_native_stack(const void *p) {
	const char *c = (const char *)p, *lo = (const char *)__builtin_frame_address(0);
	return g_stack_hi && c >= lo && c < g_stack_hi;
}

extern "C" char etext[], edata[];          // this program's read-only + initialised data: where literals live

static uint32_t ps2_literal(const void *p) {
	const char *s = (const char *)p;
	if (s < etext || s >= edata) return 0xFFFFFFFFu;                        // not this program's static data
	size_t n = strnlen(s, 1024);
	if (n >= 1024 || s + n >= edata) return 0xFFFFFFFFu;
	for (size_t i = 0; i < n; i++)
		if (((unsigned char)s[i] < 32 && !strchr("\t\n\r", s[i])) || (unsigned char)s[i] >= 127) return 0xFFFFFFFFu;
	for (auto &sec : *ps2_data()) {
		const uint8_t *b = sec.bytes.data(), *end = b + sec.bytes.size();
		for (const uint8_t *q = b; q + n < end; q++) {
			q = (const uint8_t *)memchr(q, (unsigned char)(n ? s[0] : 0), end - q);
			if (!q || q + n >= end) break;
			if ((q == b || q[-1] == 0) && !memcmp(q, s, n) && q[n] == 0) return sec.addr + (uint32_t)(q - b);
		}
	}
	return 0xFFFFFFFFu;
}

extern "C" const dpl::FnRef dpl_fns[] __attribute__((weak));
extern "C" const dpl::FnRef dpl_all_fns[] __attribute__((weak));   // mocks.cpp: every free/static function

// A function pointer (callback): the file's own functions (thunks.cpp) and every free or static function with a
// mock (a ported file's definition replaces the mock, so its address is the one the port takes).
static uint32_t fn_to_ps2(const void *p) {
	// a small value is no code address (a pointer to a virtual member is `vtable offset + 1`: 17 for slot 2, so the
	// integer 17 matched a virtual method's table entry and became its PS2 address 0x2019c0)
	if ((uintptr_t)p < 0x10000) return 0xFFFFFFFFu;
	if (dpl_fns)
		for (const FnRef *f = dpl_fns; f->nat; f++)
			if (f->nat == p) return f->ps2;
	static std::unordered_map<const void *, uint32_t> *all = nullptr;
	if (!all) {
		all = new std::unordered_map<const void *, uint32_t>();
		if (dpl_all_fns)
			for (const FnRef *f = dpl_all_fns; f->nat; f++) all->emplace(f->nat, f->ps2);
	}
	auto it = all->find(p);
	return it == all->end() ? 0xFFFFFFFFu : it->second;
}

// the reverse of fn_to_ps2: the file's own functions first (thunks.cpp), then every free/static function
static void *ps2_fn_native(uint32_t v) {
	if (dpl_fns)
		for (const FnRef *f = dpl_fns; f->nat; f++)
			if (f->ps2 == v) return (void *)f->nat;
	static std::unordered_map<uint32_t, const void *> *all = nullptr;
	if (!all) {
		all = new std::unordered_map<uint32_t, const void *>();
		if (dpl_all_fns)
			for (const FnRef *f = dpl_all_fns; f->nat; f++) all->emplace(f->ps2, f->nat);
	}
	auto it = all->find(v);
	return it == all->end() ? nullptr : (void *)it->second;
}

uint32_t native_to_ps2(const void *p) {
	// below the PS2's 1 MB of kernel memory no test object lives: a small integer kept as a pointer
	// (phGetModel's garbage 0x30) is the same value on both sides
	if ((uint64_t)(uintptr_t)p < 0x100000u) return (uint32_t)(uintptr_t)p;
	uint32_t exact = native_to_ps2_exact(p);
	if (exact != 0xFFFFFFFFu) return exact;
	if (uint32_t fn = fn_to_ps2(p); fn != 0xFFFFFFFFu) return fn;
	if (on_native_stack(p)) return kNativeStack;
	uint64_t u = (uint64_t)p;
	// relocation: an integer added to a pointer that came from the PS2 world (null or an object: `ptr + base`)
	for (uint32_t b : g_intargs)
		for (int sgn = -1; sgn <= 1; sgn += 2)
			for (auto &o : g_objs) {
		if (o.id == -5) continue;   // mocked-constructor temporary: PS2 -> native only
				const uint8_t *q = (const uint8_t *)(u - (uint64_t)(int64_t)sgn * b);
				if (q >= o.nat && q <= o.nat + o.nsize) {
					const TR *t = obj_tr(o);
					long r = t ? n2p(t, q - o.nat, o.nsize) : (long)(q - o.nat);
					if (r >= 0) return o.ps2 + (uint32_t)r + (uint32_t)(sgn * (int64_t)b);
				}
			}
	// a literal of this program (the image sits below 4 GB: linked -no-pie, see native.rs)
	uint32_t lit = ps2_literal(p);
	if (lit != 0xFFFFFFFFu) return lit;
	// null + base: not a native object (the object arena is below 4 GB too, so the relocation goes first)
	if (u < (1ull << 32) && !((const char *)p >= etext && (const char *)p < edata)) return (uint32_t)u;
	// outside every object: array arithmetic past a typed object (element-wise, nearest object wins)
	long best = -1; uint32_t res = 0xFFFFFFFFu;
	for (auto &o : g_objs) {
		if (o.id == -5) continue;   // mocked-constructor temporary: PS2 -> native only
		if (o.tid < 0) continue;
		size_t ns = kTypes[o.tid].nsize; uint32_t ps = kTypes[o.tid].psize;
		if (!ns || !ps) continue;
		long d = (long)((const uint8_t *)p - o.nat);
		if (d % (long)ns) continue;
		long ad = d < 0 ? -d : d;
		if (ad < (1L << 24) && (best < 0 || ad < best)) { best = ad; res = o.ps2 + (uint32_t)((d / (long)ns) * (long)ps); }
	}
	return res;   // 0xFFFFFFFF: native pointer the PS2 world doesn't know (reported as a mismatch)
}

// An integer the port made from a pointer ((int)this, (int)&callback): the PS2 value is the PS2 address. Only
// values that are exactly a native address the tester knows map: an arena object (allocated below 2 GB, see
// arena_alloc), a function, or a local of the code under test (its low 32 bits). Anything else stays as is.
uint64_t int_arg(uint64_t v) {
	uint32_t lo = (uint32_t)v;
	if (!lo) return v;
	uint64_t hi = (uint64_t)v >> 32;
	if (hi && hi != 0xFFFFFFFFull) return v;                         // a 64-bit value: not a truncated pointer
	uint64_t ar = ((uint64_t)(uintptr_t)g_arena & ~0xFFFFFFFFull) | lo;   // the arena's own upper half (see arena_alloc)
	// objects there are at least 4-byte aligned: an unaligned value inside a big replay world is data that happens
	// to fall in the arena's range (a random-number state word), not a squeezed pointer
	if ((lo & 3) == 0 && in_arena(ar)) {
		uint32_t r = native_to_ps2_exact((const void *)(uintptr_t)ar);
		if (r != 0xFFFFFFFFu) return r;
	}
	// this program's code and data (functions, globals: &g_handler) share the upper half of their addresses
	static const uint64_t text_hi = (uint64_t)(uintptr_t)&fn_to_ps2 & ~0xFFFFFFFFull;
	if (uint32_t fn = fn_to_ps2((const void *)(uintptr_t)(text_hi | lo)); fn != 0xFFFFFFFFu) return fn;
	if ((lo & 3) == 0 && (const char *)(uintptr_t)(text_hi | lo) >= etext) {   // data: aligned (see above)
		uint32_t r = native_to_ps2_exact((const void *)(uintptr_t)(text_hi | lo));
		if (r != 0xFFFFFFFFu) return r;
	}
	uint64_t st = ((uint64_t)(uintptr_t)g_stack_hi & ~0xFFFFFFFFull) | lo;
	if (on_native_stack((const void *)(uintptr_t)st)) return kNativeStack;
	return v;
}

// A pointer to element type `tid` outside every object: array arithmetic from an object of that type (or from
// null), e.g. `theRoadArray + i` with a garbage/null base. Converted element-wise (native stride -> PS2 stride),
// so a wrong index or stride still mismatches.
uint32_t native_to_ps2_elem(const void *p, int tid) {
	if ((uint64_t)(uintptr_t)p < 0x100000u) return (uint32_t)(uintptr_t)p;   // see native_to_ps2
	uint32_t r = native_to_ps2_typed(p, tid);
	if (r != 0xFFFFFFFFu) return r;
	r = native_to_ps2_exact(p);
	if (r != 0xFFFFFFFFu) return r;
	// a PS2 code address in a pointer field (ps2_fn_native mapped it in: a list array recorded past its end into
	// an object holding a function pointer) maps back to it, before the element arithmetic below guesses
	if (uint32_t fn = fn_to_ps2(p); fn != 0xFFFFFFFFu) return fn;
	// A local of the code under test: before the element arithmetic below, which has no distance limit and
	// would map a stack address to whichever same-typed object it happens to be a whole stride away from.
	if (on_native_stack(p)) return kNativeStack;
	if (tid < 0 || tid >= kNumTypes) return native_to_ps2(p);
	size_t ns = kTypes[tid].nsize;
	uint32_t ps = kTypes[tid].psize;
	if (!ns || !ps) return r;
	for (auto &o : g_objs) {
		if (o.id == -5) continue;   // mocked-constructor temporary: PS2 -> native only
		if (o.tid != tid) continue;
		long d = (long)((const uint8_t *)p - o.nat);
		if (d % (long)ns == 0) return o.ps2 + (uint32_t)((d / (long)ns) * (long)ps);
	}
	uint64_t u = (uint64_t)p;
	// A field of type tid in a struct reached through a null pointer (`&((Node *)0)->value`): the native field
	// offset maps to the PS2 one when every struct with a tid-typed field at that native offset agrees on it.
	if (u && u < 0x10000u) {
		long found = -1; bool clash = false;
		for (int k = 0; k < kNumTypes && !clash; k++)
			for (int i = 0; i < kTypes[k].nf; i++) {
				const NField &f = kTypes[k].f[i];
				if (f.skip || f.get || !f.t || f.t->k != 's' || f.t->t != tid || f.noff != u) continue;
				if (found >= 0 && found != (long)f.poff) { clash = true; break; }
				found = (long)f.poff;
			}
		if (found >= 0 && !clash && (uint64_t)found != u) return (uint32_t)found;
	}
	if (u % ns == 0 && u / ns < 0x1000000u && !in_arena(u)) return (uint32_t)((u / ns) * ps);   // null base
	for (uint32_t b : g_foreign) {                                        // garbage base from the PS2 world
		long d = (long)(u - (kForeign | b));
		if (d % (long)ns == 0 && d / (long)ns > -(1L << 20) && d / (long)ns < (1L << 20))
			return b + (uint32_t)((d / (long)ns) * (long)ps);
	}
	return native_to_ps2(p);
}

// ---- marshalling -----------------------------------------------------------------------------------
static uint64_t rd(const uint8_t *p, unsigned n) { uint64_t v = 0; memcpy(&v, p, n > 8 ? 8 : n); return v; }

// 4-byte ints the tester itself wrote (world setup, mock replay of PS2 results): PS2 values, never a native
// pointer squeezed into an int, so marshal_out leaves them alone (a random PS2 int can look like an arena address)
struct P32 { char kind; int owner; uint32_t off, target; };
struct P32Val { uint32_t nat, ps2; };
static std::unordered_map<uintptr_t, P32Val> g_p32;   // native field address -> (native value set, PS2 value)
static std::unordered_map<uint32_t, int> g_vt_tid;   // replay: PS2 vtable -> class (world VT lines)
static bool guarded_create(bool (*create)(void *), void *p);
// the native vtable pointer of class tid: what its default constructor puts at offset 0 (cached)
static const void *native_vptr(int tid) {
	static std::unordered_map<int, const void *> cache;
	auto it = cache.find(tid);
	if (it != cache.end()) return it->second;
	const void *vp = nullptr;
	const NType &T = kTypes[tid];
	if (T.create && T.nsize >= 8) {
		void *buf = aligned_alloc(64, (T.nsize + 63) & ~(size_t)63);
		memset(buf, 0, T.nsize);
		if (guarded_create(T.create, buf)) memcpy(&vp, buf, 8);
		// (the temporary is not destroyed: a destructor could touch the test world)
	}
	cache[tid] = vp;
	return vp;
}
static std::unordered_map<uintptr_t, uint32_t> g_ps2_ints;

// A native vtable pointer the port wrote into raw bytes (placement new into a byte buffer: CreateInPlace_*):
// the class's PS2 vtable. The value must be a primary vtable of this binary (offset-to-top 0, RTTI pointer in
// the image) whose RTTI name is a flattened dpl.h class ("<len><name>") listed in the world's VT/VTN lines.
static std::unordered_map<std::string, uint32_t> g_vt_by_name;   // dpl.h class name -> PS2 vtable
static std::unordered_map<std::string, int> g_tid_by_name;       // dpl.h class name -> type id (same lines)
extern "C" char __executable_start[], _end[];
static uint32_t native_vptr_ps2(uint64_t v, int *tid = nullptr) {
	if (g_vt_by_name.empty()) return 0;
	const uint64_t lo = (uintptr_t)__executable_start, hi = (uintptr_t)_end;
	// inside the image AND mapped: the image has unmapped gaps between its segments, and the candidate is any
	// word the port wrote (a free-list link can look like an image address)
	auto in_image = [&](uint64_t a, uint64_t n) {
		if (!(a >= lo && a + n <= hi)) return false;
		const uint64_t pg = (uint64_t)sysconf(_SC_PAGESIZE);
		unsigned char vec[4];
		const uint64_t p0 = a & ~(pg - 1), p1 = (a + n - 1) & ~(pg - 1);
		return mincore((void *)(uintptr_t)p0, (size_t)(p1 - p0 + pg), vec) == 0;
	};
	if ((v & 7) || !in_image(v - 16, 16)) return 0;
	int64_t top; memcpy(&top, (const void *)(uintptr_t)(v - 16), 8);
	uint64_t ti; memcpy(&ti, (const void *)(uintptr_t)(v - 8), 8);
	if (top || (ti & 7) || !in_image(ti, 16)) return 0;
	uint64_t np; memcpy(&np, (const void *)(uintptr_t)(ti + 8), 8);   // std::type_info::__name
	if (!in_image(np, 1)) return 0;
	const char *nm = (const char *)(uintptr_t)np;
	if (*nm == '*') nm++;
	size_t len = 0;
	while (*nm >= '0' && *nm <= '9' && len < 100000) len = len * 10 + (size_t)(*nm++ - '0');
	if (!len || !in_image((uintptr_t)nm, len + 1) || nm[len] != 0) return 0;   // nested/template names: not ours
	auto it = g_vt_by_name.find(std::string(nm, len));
	if (it == g_vt_by_name.end()) return 0;
	if (tid) { auto jt = g_tid_by_name.find(it->first); *tid = jt == g_tid_by_name.end() ? -1 : jt->second; }
	return it->second;
}

// A real native vtable pointer of this binary: 8-aligned, offset-to-top 0, RTTI object and name in the image
// (what native_vptr() returns for a polymorphic class; for another class it is whatever its constructor
// stored first, which must not be taken for a vptr).
static bool is_native_vtable(const void *p) {
	const uint64_t v = (uintptr_t)p, lo = (uintptr_t)__executable_start, hi = (uintptr_t)_end;
	auto in_image = [&](uint64_t a, uint64_t n) {
		if (!(a >= lo && a + n <= hi)) return false;
		const uint64_t pg = (uint64_t)sysconf(_SC_PAGESIZE);
		unsigned char vec[4];
		const uint64_t p0 = a & ~(pg - 1), p1 = (a + n - 1) & ~(pg - 1);
		return mincore((void *)(uintptr_t)p0, (size_t)(p1 - p0 + pg), vec) == 0;
	};
	if (!v || (v & 7) || !in_image(v - 16, 16)) return false;
	int64_t top; memcpy(&top, (const void *)(uintptr_t)(v - 16), 8);
	uint64_t ti; memcpy(&ti, (const void *)(uintptr_t)(v - 8), 8);
	if (top || (ti & 7) || !in_image(ti, 16)) return false;
	uint64_t np; memcpy(&np, (const void *)(uintptr_t)(ti + 8), 8);
	return in_image(np, 1);
}

// A zero-length trailing array (`unsigned int pixmap_m[0]`) has native size 0, but the PS2 layout counts its
// elements that sit inside the struct's padding (Texture: pixmap_m[0] at 0x1c of 0x20): marshal those elements
// at their native size when they also fit inside the native struct.
static size_t flex_nsize(const NType &T, const NField &f) {
	if (f.nsize || f.t->k != 'a' || !f.t->n) return f.nsize;
	size_t ne = nat_size_of(f.t->of);
	return f.noff + f.t->n * ne <= T.nsize ? f.t->n * ne : 0;
}

// Raw aligned storage (`struct type__N { alignas(16) char a; }`, the cells of fuz/ri buffers that allocators
// placement-new objects into): its one declared byte stands for the whole cell, which holds the same bytes on
// both sides. Marshalled whole; before, only byte 0 of each cell crossed and the objects placed in them were lost.
static bool raw_cell_any(const NType &T) {   // also a PC-widened cell (alignas(8) for a PS2 4-byte cell)
	return T.nf == 1 && !T.is_union && T.psize > 1 && T.nsize >= T.psize && T.f[0].poff == 0 && T.f[0].noff == 0 &&
	       !T.f[0].get && T.f[0].t->k == 'i' && T.f[0].t->s == 1;
}
static bool raw_cell(const NType &T) { return raw_cell_any(T) && T.psize == T.nsize; }

void marshal_in(const TR *t, const uint8_t *ps2, void *nat, size_t nsize) {
	uint8_t *n = (uint8_t *)nat;
	switch (t->k) {
	case 'i': case 'e': {
		uint64_t v = rd(ps2, t->s);
		if (t->k == 'i' && t->s == 4 && nsize == 4) g_ps2_ints[(uintptr_t)n] = (uint32_t)v;
		if (!t->u && t->s < 8 && (v >> (t->s * 8 - 1)) & 1) v |= ~0ull << (t->s * 8);
		memcpy(n, &v, nsize > 8 ? 8 : nsize);
		break;
	}
	case 'b': n[0] = ps2[0]; break;
	case 'f': case 'q': case 'o': memcpy(n, ps2, t->s < nsize ? t->s : nsize); break;
	case 'p': case 'r': {
		uint32_t v = (uint32_t)rd(ps2, 4);
		void *q = t->of && t->of->k == 's' ? ps2_to_native_typed(v, t->of->t) : ps2_to_native(v);
		memcpy(n, &q, sizeof q);
		break;
	}
	case 'a': {
		size_t ne = nsize / (t->n ? t->n : 1);
		if (t->of->k == 's' && raw_cell_any(kTypes[t->of->t]) && ne >= t->of->s) {
			// raw storage: its bytes at the same byte offsets (a PC-widened buffer, alignas(8) cells, is addressed
			// by the port with the PS2 strides: byte k is byte k; the PC slack past the PS2 size stays zero), and (replay) an object of a known polymorphic class placed in it (its PS2
			// vtable at a cell start) rebuilt in the native layout with the native vtable, as the port would
			const size_t cs = t->of->s, total = (size_t)t->n * cs, ntotal = ne * t->n;
			memcpy(n, ps2, total);
			for (size_t w = 0; !g_vt_tid.empty() && w + 4 <= total; w += cs) {
				auto it = g_vt_tid.find((uint32_t)rd(ps2 + w, 4));
				if (it == g_vt_tid.end()) continue;
				const NType &C = kTypes[it->second];
				if (w + C.psize > total || w + C.nsize > ntotal) continue;
				memset(n + w, 0, C.nsize);
				if (const void *vp = native_vptr(it->second)) memcpy(n + w, &vp, 8);
				marshal_in(struct_tr(it->second), ps2 + w, n + w, C.nsize);
				w += ((C.psize > C.nsize ? C.psize : C.nsize) + cs - 1) / cs * cs - cs;
			}
			break;
		}
		for (uint32_t i = 0; i < t->n; i++) marshal_in(t->of, ps2 + i * t->of->s, n + i * ne, ne);
		break;
	}
	case 's': {
		const NType &T = kTypes[t->t];
		if (raw_cell(T) && nsize >= T.psize) { memcpy(n, ps2, T.psize); break; }
		// replay: a polymorphic object of exactly this class in raw storage (fixed_node_allocator arrays: no native
		// constructor ran, its vtable pointer is null): the PS2 bytes start with this class's vtable
		if (!g_vt_tid.empty() && nsize >= 8) {
			void *cur; memcpy(&cur, n, 8);
			auto it = g_vt_tid.find((uint32_t)rd(ps2, 4));
			if (!cur && it != g_vt_tid.end() && it->second == t->t)
				if (const void *vp = native_vptr(t->t)) memcpy(n, &vp, 8);
		} else if (g_vt_tid.empty() && nsize >= 8 && rd(ps2, 4)) {
			// random worlds: the same for an object in raw storage no native constructor reached
			// (CContainedNonHamsterObject<X>::m_buffer, described as X): the PS2 side has a vtable word there
			void *cur; memcpy(&cur, n, 8);
			if (!cur)
				if (const void *vp = native_vptr(t->t); is_native_vtable(vp)) memcpy(n, &vp, 8);
		}
		for (int i = 0; i < T.nf; i++) {
			const NField &f = T.f[i];
			if (f.skip) continue;
			if (f.get) {
				uint64_t v = (rd(ps2 + f.poff, 8) >> f.bfoff) & (f.bfw >= 64 ? ~0ull : ((1ull << f.bfw) - 1));
				f.set(n, v);
			} else {
				marshal_in(f.t, ps2 + f.poff, n + f.noff, flex_nsize(T, f));
			}
			if (T.is_union) break;
		}
		break;
	}
	default: break;
	}
}

void marshal_out(const TR *t, uint8_t *ps2, const void *nat, size_t nsize) {
	const uint8_t *n = (const uint8_t *)nat;
	switch (t->k) {
	case 'i': case 'e': {
		if (t->k == 'i' && t->s == 4 && nsize == 4 && !g_p32.empty()) {
			auto pit = g_p32.find((uintptr_t)n);
			uint32_t now; memcpy(&now, n, 4);
			if (pit != g_p32.end() && pit->second.nat == now) { memcpy(ps2, &pit->second.ps2, 4); break; }
		}
		if (t->k == 'i' && t->s == 4 && nsize == 4) {
			// an int field the port changed: it may hold a pointer squeezed into it ((int)this), see int_arg
			uint32_t was, now; memcpy(&was, ps2, 4); memcpy(&now, n, 4);
			auto it = g_ps2_ints.find((uintptr_t)n);
			if (now != was && !(it != g_ps2_ints.end() && it->second == now)) {
				uint32_t m = (uint32_t)int_arg(now);
				if (m == now && was != 0) {
					// in-place relocation of PS2 data (ps2_data.h dpl_reloc32): the field's old value is an
					// offset and the new one is exactly <a world object's native address> + offset (32-bit
					// wrap, like the PS2's addu). Its PS2 value is that object's PS2 address + offset; a wrong
					// base or offset maps elsewhere and still mismatches.
					for (auto &o : g_objs) {
						if (o.id == -5) continue;
						if ((uint32_t)(uintptr_t)o.nat + was == now) { m = o.ps2 + was; break; }
					}
				}
				memcpy(ps2, &m, 4); break;
			}
		}
		memcpy(ps2, n, t->s < nsize ? t->s : nsize);
		break; }
	case 'b': ps2[0] = n[0]; break;
	case 'f': case 'q': case 'o': memcpy(ps2, n, t->s < nsize ? t->s : nsize); break;
	case 'p': case 'r': {
		void *q; memcpy(&q, n, sizeof q);
		uint32_t v = t->of && t->of->k == 's' ? native_to_ps2_elem(q, t->of->t) : native_to_ps2(q);
		memcpy(ps2, &v, 4); break; }
	case 'a': {
		size_t ne = nsize / (t->n ? t->n : 1);
		if (t->of->k == 's' && raw_cell_any(kTypes[t->of->t]) && ne >= t->of->s) {
			// raw storage: its bytes, by byte offset (see marshal_in); an object the port placed in it (a native vtable pointer it wrote at a cell
			// start) is output in the PS2 layout of its class over the PS2 bytes that were there
			const size_t cs = t->of->s, total = (size_t)t->n * cs, ntotal = ne * t->n;
			std::vector<uint8_t> was(ps2, ps2 + total);
			memcpy(ps2, n, total);
			for (size_t w = 0; w + 8 <= total; w += cs) {
				uint64_t now, before; memcpy(&now, n + w, 8); memcpy(&before, was.data() + w, 8);
				if (!now || now == before) continue;            // only words the port wrote (input bytes are data)
				int tid = -1;
				uint32_t r = native_vptr_ps2(now, &tid);
				if (!r) continue;
				if (tid < 0) { memcpy(ps2 + w, &r, 4); memcpy(ps2 + w + 4, was.data() + w + 4, 4); continue; }
				const NType &C = kTypes[tid];
				if (w + C.psize > total || w + C.nsize > ntotal) { memcpy(ps2 + w, &r, 4); continue; }
				// the PS2 bytes over the object's whole native extent (a PC object larger than its PS2 layout runs
				// into the next cells: those bytes are its own fields, already output in the PS2 layout)
				{ size_t ext = C.psize > C.nsize ? C.psize : C.nsize; if (w + ext > total) ext = total - w;
				  memcpy(ps2 + w, was.data() + w, ext); }
				memcpy(ps2 + w, &r, 4);
				marshal_out(struct_tr(tid), ps2 + w, n + w, C.nsize);
				w += ((C.psize > C.nsize ? C.psize : C.nsize) + cs - 1) / cs * cs - cs;
			}
			break;
		}
		for (uint32_t i = 0; i < t->n; i++) marshal_out(t->of, ps2 + i * t->of->s, n + i * ne, ne);
		break;
	}
	case 's': {
		const NType &T = kTypes[t->t];
		if (raw_cell(T) && nsize >= T.psize) {
			// the cell's bytes; a native vtable pointer the port placed there (8 bytes) becomes the class's PS2
			// vtable (4 bytes), the next 4 bytes keep their PS2 value (the PS2 object has its next member there or
			// padding: the layouts of placed objects differ past the vtable pointer anyway)
			uint8_t was[64];
			const size_t m = T.psize < sizeof was ? T.psize : sizeof was;
			memcpy(was, ps2, m);
			memcpy(ps2, n, T.psize);
			for (size_t w = 0; w + 8 <= m; w += 8) {
				uint64_t now, before; memcpy(&now, n + w, 8); memcpy(&before, was + w, 8);
				if (!now || now == before) continue;            // only words the port wrote (input bytes are data)
				if (uint32_t r = native_vptr_ps2(now)) { memcpy(ps2 + w, &r, 4); memcpy(ps2 + w + 4, was + w + 4, 4); }
			}
			break;
		}
		for (int i = 0; i < T.nf; i++) {
			const NField &f = T.f[i];
			if (f.skip) continue;
			if (f.get) {
				uint64_t v = f.get((void *)n), mask = f.bfw >= 64 ? ~0ull : ((1ull << f.bfw) - 1);
				uint64_t w = rd(ps2 + f.poff, 8);
				w = (w & ~(mask << f.bfoff)) | ((v & mask) << f.bfoff);
				unsigned bytes = (f.bfoff + f.bfw + 7) / 8;
				memcpy(ps2 + f.poff, &w, bytes > 8 ? 8 : bytes);
			} else {
				marshal_out(f.t, ps2 + f.poff, n + f.noff, flex_nsize(T, f));
			}
			if (T.is_union) break;
		}
		break;
	}
	default: break;
	}
}

void *Args::v(int k, int id) const {
	const NType &T = kTypes[id];
	void *p = arena_alloc(T.nsize ? T.nsize : 1);
	memset(p, 0, T.nsize);
	if (T.create) T.create(p);   // no default constructor: plain bytes (marshal_in fills every field)
	marshal_in(struct_tr(id), bytes[k], p, T.nsize);
	return p;
}

// ---- calls -------------------------------------------------------------------------------------------
bool recording() { return g_rec; }
void stop_recording() { g_rec = false; }
static std::string g_cur;
static const void *g_cur_self = nullptr;     // the outermost recorded call's first pointer argument
static bool g_cur_self_set = false;
static std::vector<int> g_cur_res;           // results it took (indices into g_res)
static bool g_cur_ctor = false, g_next_ctor = false;   // it is a mocked constructor (ctor_mocked)
static const char *g_dying_lo = nullptr, *g_dying_hi = nullptr;   // see dtor_mocked
bool in_mocked_dtor(const void *self);
void dtor_mocked(const void *self, size_t n) {
	if (!g_rec || in_mocked_dtor(self)) return;      // a subobject of the object being destroyed: keep its range
	g_dying_lo = (const char *)self;
	g_dying_hi = g_dying_lo + n;
}
bool in_mocked_dtor(const void *self) {
	return g_rec && (const char *)self >= g_dying_lo && (const char *)self < g_dying_hi;
}
void call_begin(uint32_t addr) {
	if (!g_rec) return;
	if (g_depth++ == 0) {
		g_dying_lo = g_dying_hi = nullptr;
		char b[32]; snprintf(b, sizeof b, "%x", addr); g_cur = b;
		g_cur_self = nullptr; g_cur_self_set = false; g_cur_res.clear();
		g_cur_ctor = g_next_ctor;
	}
	g_next_ctor = false;
}
void ctor_mocked(const void *self, size_t n) {
	if (!g_rec || g_depth != 0 || !self) return;
	const char *lo = (const char *)self, *hi = lo + n;
	while (!g_calls.empty()) {
		Call &c = g_calls.back();
		// only member/base constructors (a dead stack frame's object can sit at the same address)
		if (!c.ctor || !c.self || (const char *)c.self < lo || (const char *)c.self >= hi) break;
		for (int i : c.res) g_res[i].used = false;
		g_calls.pop_back();
	}
	g_next_ctor = true;
}
// The PS2 stub of a constructor built its object (a 'b' result: v = PS2 address, bytes = PS2 image). A temporary
// (the stack) is no world object: register it, so pointers into it (a list's own sentinel) map both ways, then
// write the state in. An object inside a world object already maps.
void ctor_replay(uint32_t addr, void *self, int tid) {
	if (!g_rec || g_depth != 1 || !self || tid < 0 || tid >= kNumTypes) return;
	Replay r = take_result(addr);
	if (!r.found || r.kind != 'b' || !r.bytes || r.n < kTypes[tid].psize) return;
	uint32_t ps2 = (uint32_t)r.v;
	const uint8_t *s = (const uint8_t *)self;
	bool known = false;
	for (auto &o : g_objs)
		if (o.id != -5 && s >= o.nat && s < o.nat + o.nsize) { known = true; break; }
	if (!known) {
		// a stack slot (native or PS2) reused by an earlier temporary: that one is dead, drop its registration
		uint32_t pe = ps2 + kTypes[tid].psize;
		for (size_t i = g_objs.size(); i-- > 0;) {
			Obj &o = g_objs[i];
			if (o.id != -5) continue;
			bool nat_overlap = s < o.nat + o.nsize && o.nat < s + kTypes[tid].nsize;
			bool ps2_overlap = ps2 < o.ps2 + o.psize && o.ps2 < pe;
			if (nat_overlap || ps2_overlap) g_objs.erase(g_objs.begin() + i);
		}
		Obj o;
		o.id = -5; o.ps2 = ps2; o.psize = kTypes[tid].psize; o.tid = tid; o.t = nullptr;
		o.nat = (uint8_t *)self; o.nsize = kTypes[tid].nsize;
		o.image.assign(r.bytes, r.bytes + kTypes[tid].psize);
		g_objs.push_back(std::move(o));
	}
	marshal_in(struct_tr(tid), r.bytes, self, kTypes[tid].nsize);
}
void call_self(const void *x) {
	if (!g_rec || g_depth != 1 || g_cur_self_set) return;
	g_cur_self = x; g_cur_self_set = true;
}
void call_arg(char kind, uint64_t v) {
	if (!g_rec || g_depth != 1) return;
	char b[40]; snprintf(b, sizeof b, " %c:%llx", kind, (unsigned long long)v); g_cur += b;
}
void call_end() {
	if (!g_rec || g_depth == 0) return;
	if (--g_depth == 0) g_calls.push_back({0, g_cur, g_cur_self, g_cur_res, g_cur_ctor});
}
Replay take_result(uint32_t addr) {
	if (!g_rec) return {0, 0, nullptr, 0, false};
	if (auto it = g_alias.find(addr); it != g_alias.end()) addr = it->second;
	for (auto &r : g_res)
		if (!r.used && r.addr == addr && r.kind != 'o') {
			r.used = true;
			if (g_depth == 1) g_cur_res.push_back((int)(&r - g_res.data()));
			return {r.kind, r.v, r.bytes.empty() ? nullptr : r.bytes.data(), r.bytes.size(), true};
		}
	return {0, 0, nullptr, 0, false};
}
// the next out-parameter record of a mocked call to addr (ps2.rs mock_call): n = 0 when the PS2 stub left it
Replay take_out(uint32_t addr) {
	if (!g_rec) return {0, 0, nullptr, 0, false};
	if (auto it = g_alias.find(addr); it != g_alias.end()) addr = it->second;
	for (auto &r : g_res)
		if (!r.used && r.addr == addr && r.kind == 'o') {
			r.used = true;
			if (g_depth == 1) g_cur_res.push_back((int)(&r - g_res.data()));
			return {r.kind, r.v, r.bytes.empty() ? nullptr : r.bytes.data(), r.bytes.size(), true};
		}
	return {0, 0, nullptr, 0, false};
}
static void create_unsupported();   // below: inside world building, a failed construction instead
[[noreturn]] void unsupported(const char *what) {
	create_unsupported();
	printf("STATUS unsupported %s\nEND\n", what);
	fflush(stdout);
	_exit(3);
}

// ---- world file ----------------------------------------------------------------------------------------
static std::vector<uint8_t> unhex(const char *s) {
	std::vector<uint8_t> v;
	// by hand: sscanf("%2x") strlen()s the whole rest of the line on every call (quadratic: a large object
	// took over a second, and the trial alarm reported the function as hanging)
	auto h = [](char c) -> unsigned {
		return c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : c >= 'A' && c <= 'F' ? c - 'A' + 10 : 0;
	};
	for (; s[0] && s[1] && s[0] != '\n'; s += 2) v.push_back((uint8_t)(h(s[0]) << 4 | h(s[1])));
	return v;
}
static void hexout(const char *tag, const std::vector<uint8_t> &v) {
	// by hand: one printf per byte made a world of large objects take over a second to write (the trial
	// alarm then fired after the function had returned)
	static const char hx[] = "0123456789abcdef";
	std::string line(tag);
	line += ' ';
	line.reserve(line.size() + 2 * v.size() + 1);
	for (uint8_t b : v) { line += hx[b >> 4]; line += hx[b & 15]; }
	line += '\n';
	fwrite(line.data(), 1, line.size(), stdout);
}

struct Trial {
	int n = 0;
	uint32_t target = 0;
	std::vector<std::string> lines;
};

// Objects are made with their class's default constructor (vtables, native-only members), then every field is
// overwritten from the PS2 image. The constructor may be real ported code that faults on the test world (it reads
// a singleton the world leaves null); the PS2 side ignores a constructor crash too (Tester.run_ctor). Keep the
// partly constructed object: its vtable pointers are in place once the constructor body runs.
// Function-local statics of the code under test (`static int __tmp_1_2518` guarding ri::singleton<T>::get,
// `_ZGVZ...` C++ guards, local caches) start each trial with their load-time values, like the PS2's (its local
// statics are ELF data no world writes). World setup runs real constructors (guarded_create, native_vptr) whose
// side effects set such guards natively - while the world then writes the PS2 value (often 0) into the global the
// guard protects (the singleton node): get() returned *nullptr (CLifeSystem_AIChaseCoordinator::GetPursuer).
// Snapshot (main, before any trial) every local-static object symbol of this binary outside the tester (dpl::)
// and the C++ library, and restore them once the world is in place.
static std::vector<std::pair<void *, std::vector<uint8_t>>> g_lstatics;
static void snapshot_local_statics() {
	FILE *f = fopen("/proc/self/exe", "rb");
	if (!f) return;
	std::vector<uint8_t> img;
	uint8_t buf[1 << 16]; size_t n;
	while ((n = fread(buf, 1, sizeof buf, f)) > 0) img.insert(img.end(), buf, buf + n);
	fclose(f);
	if (img.size() < sizeof(Elf64_Ehdr)) return;
	const Elf64_Ehdr *eh = (const Elf64_Ehdr *)img.data();
	if (memcmp(eh->e_ident, ELFMAG, SELFMAG) || eh->e_shoff + (size_t)eh->e_shnum * sizeof(Elf64_Shdr) > img.size()) return;
	const Elf64_Shdr *sh = (const Elf64_Shdr *)(img.data() + eh->e_shoff);
	for (int i = 0; i < eh->e_shnum; i++) {
		if (sh[i].sh_type != SHT_SYMTAB || sh[i].sh_link >= eh->e_shnum) continue;
		const Elf64_Shdr &strs = sh[sh[i].sh_link];
		if (sh[i].sh_offset + sh[i].sh_size > img.size() || strs.sh_offset + strs.sh_size > img.size()) continue;
		const Elf64_Sym *sym = (const Elf64_Sym *)(img.data() + sh[i].sh_offset);
		size_t ns = sh[i].sh_size / sizeof(Elf64_Sym);
		for (size_t k = 0; k < ns; k++) {
			const Elf64_Sym &S = sym[k];
			if (ELF64_ST_TYPE(S.st_info) != STT_OBJECT || !S.st_size || S.st_shndx == SHN_UNDEF || S.st_shndx >= SHN_LORESERVE) continue;
			if (S.st_name >= strs.sh_size) continue;
			const char *nm = (const char *)img.data() + strs.sh_offset + S.st_name;
			bool local = !strncmp(nm, "_ZZ", 3) || !strncmp(nm, "_ZGVZ", 5);
			if (!local) continue;
			const char *q = nm + (nm[2] == 'Z' ? 3 : 5);   // past _ZZ / _ZGVZ: the enclosing function's name
			if (!strncmp(q, "N3dpl", 5) || !strncmp(q, "NK3dpl", 6) || !strncmp(q, "NSt", 3) || !strncmp(q, "NKSt", 4) ||
			    !strncmp(q, "St", 2) || !strncmp(q, "N9__gnu", 7) || !strncmp(q, "NK9__gnu", 8) || !strncmp(q, "N10__cxxabi", 11) ||
			    !strncmp(q, "4main", 5))   // the harness's own main (its 64 MB output buffer)
				continue;
			if ((sh[S.st_shndx].sh_flags & SHF_WRITE) == 0) continue;
			void *a = (void *)(uintptr_t)S.st_value;
			std::vector<uint8_t> v((const uint8_t *)a, (const uint8_t *)a + S.st_size);
			g_lstatics.emplace_back(a, std::move(v));
		}
	}
}
static void restore_local_statics() {
	// only the changed ones: RELRO data (.data.rel.ro: SHF_WRITE, read-only after start-up) never changes
	for (auto &ls : g_lstatics)
		if (memcmp(ls.first, ls.second.data(), ls.second.size())) memcpy(ls.first, ls.second.data(), ls.second.size());
}

static sigjmp_buf g_create_jb;
static volatile sig_atomic_t g_in_create = 0;
// a constructor run to build a world object (a ticked file's real ctor) that reaches a mock with nothing to
// replay (no trial is recorded yet): the object stays as built so far, like a crashing constructor
static void create_unsupported() { if (g_in_create) siglongjmp(g_create_jb, 1); }

static void create_fault(int sig) {
	if (g_in_create) siglongjmp(g_create_jb, 1);
	signal(sig, SIG_DFL);
	raise(sig);
}

static bool guarded_create(bool (*create)(void *), void *p) {
	// SIGILL/SIGABRT too: a constructor still an AUTOPORT_FAIL stub traps (its vtable pointer is already set)
	struct sigaction sa, old_segv, old_bus, old_ill, old_abrt;
	memset(&sa, 0, sizeof sa);
	sa.sa_handler = create_fault;
	sa.sa_flags = SA_NODEFER;
	sigemptyset(&sa.sa_mask);
	sigaction(SIGSEGV, &sa, &old_segv);
	sigaction(SIGBUS, &sa, &old_bus);
	sigaction(SIGILL, &sa, &old_ill);
	sigaction(SIGABRT, &sa, &old_abrt);
	bool ok = true;
	if (sigsetjmp(g_create_jb, 1) == 0) {
		g_in_create = 1;
		ok = create(p);
	}
	g_in_create = 0;
	sigaction(SIGSEGV, &old_segv, nullptr);
	sigaction(SIGBUS, &old_bus, nullptr);
	sigaction(SIGILL, &old_ill, nullptr);
	sigaction(SIGABRT, &old_abrt, nullptr);
	return ok;
}

// A trial's port code faulting on an UNMAPPED address (not null, not a protection fault): it followed a pointer or
// index made from garbage input into memory nothing native owns (the PS2 side, with its flat 32 MB, read some
// other test object instead). The parent reports it as "crash wild"; the tester skips such trials while they
// are a minority of the function's trials (user decision 2026-12-11), so a real port bug still FAILs.
static const int kWildExit = 97;
static int g_fault_report = -1;   // DPL_TRIAL_FAULT=FILE: a faulting trial appends where it faulted (debugging the port)
static void wild_fault(int sig, siginfo_t *si, void *uc) {
	uintptr_t a = (uintptr_t)si->si_addr;
	if (g_fault_report >= 0) {
		char b[96];
		int n = snprintf(b, sizeof b, "FAULT sig %d addr %#lx pc %#lx\n", sig, (unsigned long)a,
		                 (unsigned long)((ucontext_t *)uc)->uc_mcontext.gregs[REG_RIP]);
		if (write(g_fault_report, b, n) < 0) {}
		void *bt[32];
		int k = backtrace(bt, 32);
		// a call through a null function pointer: pc 0, no frames; the return address is at the stack top
		const greg_t *gr = ((ucontext_t *)uc)->uc_mcontext.gregs;
		if (gr[REG_RIP] == 0 && k < 32) { bt[k++] = *(void **)gr[REG_RSP]; }
		backtrace_symbols_fd(bt, k, g_fault_report);
		// the binary is deleted after the run: name the frames now (debug only, not async-signal-safe)
		char cmd[2048];
		int m = snprintf(cmd, sizeof cmd, "addr2line -f -C -i -e /proc/%d/exe", (int)getpid());
		for (int j = 0; j < k && m < (int)sizeof cmd - 24; j++) m += snprintf(cmd + m, sizeof cmd - m, " %p", bt[j]);
		m += snprintf(cmd + m, sizeof cmd - m, " >> %s 2>&1", getenv("DPL_TRIAL_FAULT"));
		prctl(PR_SET_DUMPABLE, 1);   // /proc/PID/exe is unreadable while not dumpable
		if (system(cmd) < 0) {}
		prctl(PR_SET_DUMPABLE, 0);   // and back: the raise() below must not leave a core dump (they filled the disk)
	}
	if (sig == SIGSEGV && si->si_code == SEGV_MAPERR && a >= 0x10000) _exit(kWildExit);
	signal(sig, SIG_DFL);
	raise(sig);
}
static void install_wild_handler() {
	static char altstack[1 << 16];
	stack_t ss; ss.ss_sp = altstack; ss.ss_size = sizeof altstack; ss.ss_flags = 0;
	sigaltstack(&ss, nullptr);
	struct sigaction sa; memset(&sa, 0, sizeof sa);
	sa.sa_sigaction = wild_fault;
	sa.sa_flags = SA_SIGINFO | SA_ONSTACK | SA_NODEFER;
	sigemptyset(&sa.sa_mask);
	sigaction(SIGSEGV, &sa, nullptr);
	if (const char *fp = getenv("DPL_TRIAL_FAULT")) g_fault_report = open(fp, O_WRONLY | O_CREAT | O_APPEND, 0644);
	if (g_fault_report >= 0) { sigaction(SIGBUS, &sa, nullptr); sigaction(SIGABRT, &sa, nullptr); }
}


static unsigned g_alarm_s = 1;
static void run_trial(const Trial &tr) {
	std::vector<P32> p32;
	g_p32.clear();
	g_vt_tid.clear();
	g_vt_by_name.clear();
	g_stack_hi = (const char *)__builtin_frame_address(0);   // everything below: frames of the code under test
	Args a; memset(&a, 0, sizeof a);
	std::vector<std::vector<uint8_t>> argbytes(kMaxArgs);
	for (auto &L : tr.lines) {
		char tag[8]; sscanf(L.c_str(), "%7s", tag);
		const char *rest = L.c_str() + strlen(tag);
		if (!strcmp(tag, "OBJ")) {
			Obj o;
			int id, tid; unsigned ps2, psize;
			int off = 0;
			sscanf(rest, " %d %x %d %u %n", &id, &ps2, &tid, &psize, &off);
			o.id = id; o.ps2 = ps2; o.psize = psize; o.tid = tid; o.t = nullptr;
			o.image = unhex(rest + off);
			o.image.resize(psize);
			size_t count = 1;
			if (tid >= 0 && kTypes[tid].psize && psize > kTypes[tid].psize && psize % kTypes[tid].psize == 0) {
				count = psize / kTypes[tid].psize;          // an array of `count` elements of type tid
				o.t = new TR{'a', 0, psize, -1, (uint32_t)count, struct_tr(tid)};
			}
			o.nsize = tid >= 0 ? kTypes[tid].nsize * count : psize;
			if (tid == -4) {                // a pointer cell (T** / T*& argument): one pointer, converted
				static const TR kPtrCell = {'p', 0, 4, -1, 0, nullptr};
				o.t = &kPtrCell;
				o.nsize = psize < 8 ? 8 : psize;
			}
			// zero slack past the PS2 bytes: marshal_in reads the whole type (an object may be smaller than
			// its type) and rd() reads 8 bytes for a bitfield near the end
			// a type can end in a variable-length array (Model::lod_m[1] at offset == its PS2 size): its fields then
			// run past psize. The port size bounds the PS2 extent (PC layouts are never smaller), so cover it too.
			o.image.resize(std::max<size_t>(std::max<size_t>(psize, tid >= 0 ? (size_t)kTypes[tid].psize * count : 0), o.nsize) + 16);
			o.nat = (uint8_t *)arena_alloc(o.nsize + 64);   // >= 64 bytes slack: no object ends where another starts
			memset(o.nat, 0, o.nsize);
			for (size_t e = 0; e < count; e++)
				if (tid >= 0 && kTypes[tid].create && !guarded_create(kTypes[tid].create, o.nat + e * kTypes[tid].nsize))
					unsupported("object of a class without default constructor");
			g_objs.push_back(std::move(o));
		} else if (!strcmp(tag, "TAIL")) {
			// replay (difftest --replay): raw bytes recorded right behind object id (a header followed by its
			// data), placed right behind the native object too
			int id, off = 0;
			sscanf(rest, " %d %n", &id, &off);
			std::vector<uint8_t> tail = unhex(rest + off);
			for (auto &o : g_objs) {
				if (o.id != id || o.gi >= 0) continue;
				uint8_t *n = (uint8_t *)arena_alloc(o.nsize + tail.size() + 64);
				memcpy(n, o.nat, o.nsize);
				memcpy(n + o.nsize, tail.data(), tail.size());
				o.nat = n;
				o.tail = tail.size();
				break;
			}
		} else if (!strcmp(tag, "VT") || !strcmp(tag, "VTN")) {
			unsigned v; int t; char cname[512] = "";
			int n = sscanf(rest, " %x %d %511s", &v, &t, cname);
			if (n >= 2 && tag[2] == 0) g_vt_tid[v] = t;          // VT (replay): also the forward map, see marshal_in
			if (n == 3 && strcmp(cname, "-")) { g_vt_by_name[cname] = v; g_tid_by_name[cname] = t; }
		} else if (!strcmp(tag, "P32")) {
			char kind; int owner; unsigned off, target;
			if (sscanf(rest, " %c %d %x %x", &kind, &owner, &off, &target) == 4) p32.push_back({kind, owner, off, target});
		} else if (!strcmp(tag, "GLB")) {
			Obj o; int gi, off = 0;
			sscanf(rest, " %d %n", &gi, &off);
			const NGlobal &G = kGlobals[gi];
			o.id = -1; o.gi = gi; o.ps2 = G.ps2; o.t = G.t; o.psize = G.t->s; o.tid = -2;
			o.nat = (uint8_t *)G.addr; o.nsize = G.nsize;
			o.image = unhex(rest + off);
			o.image.resize(std::max<size_t>(o.psize, o.nsize) + 16);   // zero slack: rd() reads 8 bytes for a bitfield near the end; trailing variable-length arrays (see OBJ)
			g_objs.push_back(std::move(o));
		} else if (!strcmp(tag, "ARG")) {
			int k, off = 0; char kind; unsigned long long v;
			sscanf(rest, " %d %c %llx %n", &k, &kind, &v, &off);
			if (k < 0 || k >= kMaxArgs) unsupported("more arguments than Args holds (kMaxArgs)");
			a.iv[k] = (int64_t)v; a.pv[k] = (uint32_t)v;
			if (kind == 'i' && (uint32_t)v) g_intargs.push_back((uint32_t)v);
			if (kind == 's' || kind == 'q') {
				argbytes[k] = unhex(rest + off); a.bytes[k] = argbytes[k].data(); a.nb[k] = argbytes[k].size();
			}
		} else if (!strcmp(tag, "ALLOC")) {
			unsigned addr, size;
			sscanf(rest, " %x %u", &addr, &size);
			g_allocs.push_back({addr, size});
		} else if (!strcmp(tag, "RES")) {
			Res r; unsigned addr; char kind; unsigned long long v; int off = 0;
			sscanf(rest, " %x %c %llx %n", &addr, &kind, &v, &off);
			r.addr = addr; r.kind = kind; r.v = v; r.used = false;
			if (kind == 'b' || kind == 'o') r.bytes = unhex(rest + off);   // 'o': a mock's out-parameter bytes
			g_res.push_back(std::move(r));
		} else if (!strcmp(tag, "ALIAS")) {
			unsigned from, to;
			sscanf(rest, " %x %x", &from, &to);
			g_alias[from] = to;
		}
	}
	for (auto &o : g_objs) {
		if (const TR *t = obj_tr(o)) marshal_in(t, o.image.data(), o.nat, o.nsize);
		else memcpy(o.nat, o.image.data(), o.psize);
	}
	restore_local_statics();   // undo the world constructors' side effects on local statics (see snapshot)
	// replay: uint32 fields holding a PS2 in-place pointer (ps2_data.h dpl_ptr32) get this side's address of the
	// target; marshal_out writes the PS2 address back while the field still holds it
	for (auto &e : p32) {
		for (auto &o : g_objs) {
			if (e.kind == 'O' ? o.id != e.owner || o.gi >= 0 : o.gi != e.owner) continue;
			const TR *t = obj_tr(o);
			long r = t ? p2n(t, e.off, o.nsize) : (long)e.off;
			void *target = ps2_to_native(e.target);
			if (r < 0 || (uintptr_t)target >> 32) break;
			uint32_t nv = (uint32_t)(uintptr_t)target;
			memcpy(o.nat + r, &nv, 4);
			g_p32[(uintptr_t)(o.nat + r)] = {nv, e.target};
			break;
		}
	}
	Ret r;
	g_dying_lo = g_dying_hi = nullptr;
	g_cop0 = 0;
	g_ps2_rand_next = 1;            // newlib rand state: the PS2 side starts every trial at the ELF's 1 too (tester.rs)
	g_rec = true;
	// the PS2 FPU rounds toward zero and has no denormals: run the port's float maths as the PC game does
	// (pc/include/pc_fpmode.h kPs2Mxcsr: round toward zero, FTZ, DAZ; the emulator flushes the same way)
	__builtin_ia32_ldmxcsr(0x1f80 | 0x6000 | 0x8000 | 0x40);
	{                               // the CPU-time limit starts here: building a large recorded world is not the function
		struct itimerval it = {{0, 0}, {(time_t)g_alarm_s, 0}};
		setitimer(ITIMER_VIRTUAL, &it, nullptr);
	}
	int ok = dpl_call(tr.target, a, r);
	{                               // the limit times the function only, not the result output below
		struct itimerval off = {{0, 0}, {0, 0}};
		setitimer(ITIMER_VIRTUAL, &off, nullptr);
		alarm(0);
	}
	__builtin_ia32_ldmxcsr(0x1f80);   // host mode: round to nearest, no FTZ / DAZ
	g_rec = false;
	if (!ok) unsupported("function not callable from the harness");
	printf("STATUS ok\n");
	if (r.kind == 'b') {
		std::vector<uint8_t> v(r.bytes, r.bytes + r.n);
		printf("RET b 0 "); for (uint8_t b : v) printf("%02x", b); printf("\n");
	} else {
		printf("RET %c %llx\n", r.kind, (unsigned long long)r.v);
	}
	for (auto &o : g_objs) {
		if (o.tid == -3 || o.id == -5) continue;      // heap allocations, mocked-constructor temporaries: identity only
		std::vector<uint8_t> img = o.image;
		const TR *t = obj_tr(o);
		if (t) marshal_out(t, img.data(), o.nat, o.nsize);
		else {
			memcpy(img.data(), o.nat, o.psize);
			// raw memory the port filled with a PS2-layout record (utMem blocks: 32-bit pointer words written
			// with dpl_word32): a changed aligned word that is exactly a native arena object address is that
			// object's PS2 address
			for (size_t w = 0; w + 4 <= o.psize; w += 4) {
				uint32_t now, was = 0;
				memcpy(&now, img.data() + w, 4);
				if (w + 4 <= o.image.size()) memcpy(&was, o.image.data() + w, 4);
				if (!now || now == was) continue;
				uint64_t ar = ((uint64_t)(uintptr_t)g_arena & ~0xFFFFFFFFull) | now;
				if (!in_arena(ar)) continue;
				uint32_t r = native_to_ps2_exact((const void *)(uintptr_t)ar);
				if (r != 0xFFFFFFFFu) memcpy(img.data() + w, &r, 4);
			}
			// a native vtable pointer the port wrote (placement new into the bytes): the PS2 vtable
			for (size_t w = 0; w + 8 <= o.psize && w + 8 <= o.nsize; w += 8) {
				uint64_t now, was = 0;
				memcpy(&now, o.nat + w, 8);
				if (w + 8 <= o.image.size()) memcpy(&was, o.image.data() + w, 8);
				if (!now || now == was) continue;
				if (uint32_t r = native_vptr_ps2(now)) memcpy(img.data() + w, &r, 4);
			}
		}
		img.resize(o.psize);            // drop the zero slack (see OBJ): only the PS2 bytes are compared
		char tag[32];
		if (o.gi >= 0) snprintf(tag, sizeof tag, "GLB %d", o.gi); else snprintf(tag, sizeof tag, "OBJ %d", o.id);
		hexout(tag, img);
	}
	for (auto &c : g_calls) printf("CALL %s\n", c.args.c_str());
	printf("END\n");
}

}  // namespace dpl

// The PS2 heap allocators (tester.rs ALLOC / FREE): the PS2 side runs them as a real allocation (ps2.rs
// stub_hook, no recorded call), so the native side does too: a fresh zeroed block, mapped to the PS2 block
// of the same allocation (ALLOC lines, in order). Strong definitions: they replace the generated weak mocks.
// The port passes its native size (sizeof of a native type); the PS2 block keeps the PS2 size.
__attribute__((weak)) void *__builtin_new(unsigned int n) { return dpl::alloc_like_ps2(n); }
__attribute__((weak)) void *__builtin_vec_new(unsigned int n) { return dpl::alloc_like_ps2(n); }
__attribute__((weak)) void __builtin_delete(void *) {}        // PS2 side: ignored too (StubKind::Free); never reused in a trial
__attribute__((weak)) void __builtin_vec_delete(void *) {}
// MemoryRedirection.cpp's heap entry points (tester.rs ALLOC / ALLOC_ALIGNED / FREE): the same
__attribute__((weak)) void *malloc_dbg(unsigned int n, char *, int) { return dpl::alloc_like_ps2(n); }
__attribute__((weak)) void *memalign_dbg(unsigned int, unsigned int n, char *, int) { return dpl::alloc_like_ps2(n); }
__attribute__((weak)) void free_dbg(void *) {}

// Allocations made by the code under test are paired with the PS2 run's allocations, in order.
void *operator new(size_t n) { return dpl::track_alloc(n); }
void *operator new[](size_t n) { return dpl::track_alloc(n); }
void operator delete(void *) noexcept {}
void operator delete[](void *) noexcept {}
void operator delete(void *, size_t) noexcept {}
void operator delete[](void *, size_t) noexcept {}

int main(int argc, char **argv) {
	using namespace dpl;
	if (argc < 2) { fprintf(stderr, "usage: %s WORLD\n", argv[0]); return 2; }
	snapshot_local_statics();
	FILE *f = fopen(argv[1], "r");
	if (!f) { perror(argv[1]); return 2; }
	std::vector<Trial> trials;
	char *line = nullptr; size_t cap = 0;
	while (getline(&line, &cap, f) > 0) {
		if (!strncmp(line, "TRIAL", 5)) { trials.push_back({}); sscanf(line + 5, "%d", &trials.back().n); }
		else if (!strncmp(line, "CALL", 4)) sscanf(line + 4, " %x", &trials.back().target);
		else if (!trials.empty()) trials.back().lines.push_back(line);
	}
	// A port that never returns: SIGALRM after DPL_TRIAL_ALARM seconds (default 1); the function's
	// remaining trials are reported the same way without running them.
	const char *al = getenv("DPL_TRIAL_ALARM");
	unsigned alarm_s = al ? (unsigned)atoi(al) : 1;
	std::vector<unsigned> hung;
	for (auto &t : trials) {
		printf("TRIAL %d\n", t.n);
		fflush(stdout);
		if (std::find(hung.begin(), hung.end(), t.target) != hung.end()) {
			printf("\nSTATUS crash %d\nEND\n", SIGALRM); fflush(stdout);
			continue;
		}
		pid_t pid = fork();
		if (pid == 0) {
			// Keep the whole trial's output in memory: a crash (heap corruption -> abort, alarm) then loses
			// it all instead of leaving a half-written line for the parent's STATUS to be glued onto.
			static char outbuf[1 << 26];
			setvbuf(stdout, outbuf, _IOFBF, sizeof outbuf);
			prctl(PR_SET_DUMPABLE, 0);   // crashing trials are expected: no core dump (systemd-coredump: ~0.5 s each)
			// the limit is the trial's own CPU time (SIGVTALRM), not wall time: with other tests and compiles
			// running a quick trial could wait past one second and be reported as hanging. A wall-clock alarm
			// stays as a backstop (30x).
			g_alarm_s = alarm_s;   // the CPU-time limit (SIGVTALRM) is armed in run_trial, around the call only
			alarm(alarm_s * 30);
			install_wild_handler();
			run_trial(t);
			fflush(stdout);
			_exit(0);
		}
		int st = 0;
		waitpid(pid, &st, 0);
		if (WIFEXITED(st) && WEXITSTATUS(st) == kWildExit) {
			printf("\nSTATUS crash wild\nEND\n"); fflush(stdout);
		} else if (WIFSIGNALED(st)) {
			int sig = WTERMSIG(st) == SIGVTALRM ? SIGALRM : WTERMSIG(st);   // both are "hangs" for the report
			printf("\nSTATUS crash %d\nEND\n", sig); fflush(stdout);
			if (sig == SIGALRM) hung.push_back(t.target);
		}
	}
	return 0;
}

// AP_COP0_COUNT (port/include/autoport_extra.h) in the test build
extern "C" unsigned int dpl_cop0_count() { return dpl::g_cop0 += 1000; }
