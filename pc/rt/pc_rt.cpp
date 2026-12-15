// PC build runtime (see PC_PORT.md, P0):
//  * traps for functions no ported file defines (pc/gen/pc_glue.cpp);
//  * the PS2 program image: the ELF's initialised data copied into the PC globals (PS2 layout -> PC layout with
//    the tester's type tables, pointers relocated), then the PS2 static constructors (.ctors) in gcc2 order.
// The type tables (kTypes/kGlobals) and the function table (dpl_all_fns) are the tester's generated ones.
#include "pc_fpmode.h"
#include "dpl.h"
#include "dpl_test.h"
#include "pc_rt.h"
#include "sys_alloc.h"
#include "pc_arena.h"
#undef main   // the game's main is dpl_ps2_main (-Dmain=dpl_ps2_main, like the tester)

#include <cstdio>
#include <sys/mman.h>
#include "ps2_scratchpad.h"
#include <cstdlib>
#include <cstring>
#include <string>
#include <unordered_map>
#include <vector>

using dpl::kGlobals;
using dpl::kNumGlobals;
using dpl::kNumTypes;
using dpl::kTypes;
using dpl::NField;
using dpl::NGlobal;
using dpl::NType;
using dpl::TR;

extern "C" const dpl::FnRef dpl_all_fns[];

[[noreturn]] void dpl_pc_unimpl(uint32_t ps2_addr, const char *signature) {
	fprintf(stderr, "dpl_pc: unimplemented PS2 function 0x%x %s\n", ps2_addr, signature);
	fflush(stderr);
	abort();
}

[[noreturn]] void dpl_pc_pure(const char *signature) {
	fprintf(stderr, "dpl_pc: pure virtual called: %s\n", signature);
	fflush(stderr);
	abort();
}

// tables.cpp needs these from the tester's runtime (dpl_test.h)
namespace dpl {
[[noreturn]] void unsupported(const char *what) {
	fprintf(stderr, "dpl_pc: unsupported: %s\n", what);
	abort();
}
}

namespace {

// The PS2 image's section copies live at a fixed address, below the game's pinned .data (pc/CMakeLists.txt, "Image
// layout"): the game's DMA chains hold 32-bit addresses into them (the VU code, static packets), which a snapshot
// cannot relocate, and on the system heap they would move with the executable's size (brk starts after it).
// About 0x7a000 bytes today; not freed. If the range cannot be mapped (vm.mmap_min_addr), the system heap.
constexpr uintptr_t kSecLo = 0x40000, kSecHi = 0xe0000;
struct SecRegion { uintptr_t next = 0; bool tried = false; };
SecRegion &sec_region() { static SecRegion r; return r; }
template <class T> struct SecAlloc {
	using value_type = T;
	SecAlloc() = default;
	template <class U> SecAlloc(const SecAlloc<U> &) {}
	T *allocate(size_t n) {
		SecRegion &r = sec_region();
		if (!r.tried) {
			r.tried = true;
			void *p = mmap((void *)kSecLo, kSecHi - kSecLo, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
			if (p == (void *)kSecLo) r.next = kSecLo;
			else fprintf(stderr, "dpl_pc: cannot map the PS2 sections at %#lx: on the heap (snapshots then depend on the build)\n", (unsigned long)kSecLo);
		}
		size_t bytes = (n * sizeof(T) + 127) & ~(size_t)127;
		if (r.next && r.next + bytes <= kSecHi) {
			T *p = (T *)r.next;
			r.next += bytes;
			return p;
		}
		if (r.next) fprintf(stderr, "dpl_pc: the PS2 sections do not fit at %#lx: on the heap\n", (unsigned long)kSecLo);
		void *p = __real_malloc(n * sizeof(T));
		if (!p) throw std::bad_alloc();
		return (T *)p;
	}
	void deallocate(T *p, size_t) {
		if ((uintptr_t)p < kSecLo || (uintptr_t)p >= kSecHi) __real_free(p);
	}
	template <class U> bool operator==(const SecAlloc<U> &) const { return true; }
	template <class U> bool operator!=(const SecAlloc<U> &) const { return false; }
};
struct Section {   // PC-only data: not in the game arena (sys_alloc.h)
	uint32_t addr;
	std::vector<uint8_t, SecAlloc<uint8_t>> bytes;
	std::string name;
};

// function-local statics: the loader runs at constructor priority 101, before this file's own globals are built
pcrt::vector<Section> &secs() { static pcrt::vector<Section> v; return v; }
pcrt::unordered_map<uint32_t, const void *> &fn_by_ps2() { static pcrt::unordered_map<uint32_t, const void *> m; return m; }
#define g_secs secs()
#define g_fn_by_ps2 fn_by_ps2()
unsigned g_unmapped = 0;
static uint32_t g_loading_global = 0;   // PS2 address of the global being initialised (DPL_PC_VERBOSE report)
uint32_t g_ctor_list = 0, g_ctor_size = 0;   // __CTOR_LIST__ (in .data on the PS2)

uint64_t rd(const uint8_t *p, unsigned n) {
	uint64_t v = 0;
	memcpy(&v, p, n > 8 ? 8 : n);
	return v;
}

bool load_elf(const char *path) {
	FILE *f = fopen(path, "rb");
	if (!f) return false;
	pcrt::vector<uint8_t> e;
	fseek(f, 0, SEEK_END);
	e.resize(ftell(f));
	fseek(f, 0, SEEK_SET);
	bool ok = fread(e.data(), 1, e.size(), f) == e.size();
	fclose(f);
	if (!ok || e.size() < 52 || memcmp(e.data(), "\x7f" "ELF", 4)) return false;
	auto u16 = [&](size_t o) { return (uint32_t)(e[o] | e[o + 1] << 8); };
	auto u32 = [&](size_t o) { return (uint32_t)(e[o] | e[o + 1] << 8 | e[o + 2] << 16 | (uint32_t)e[o + 3] << 24); };
	uint32_t shoff = u32(32), shentsize = u16(46), shnum = u16(48), shstrndx = u16(50);
	uint32_t stroff = u32(shoff + shstrndx * shentsize + 16);
	for (uint32_t i = 0; i < shnum; i++) {
		size_t h = shoff + (size_t)i * shentsize;
		uint32_t name = u32(h), type = u32(h + 4), addr = u32(h + 12), off = u32(h + 16), size = u32(h + 20);
		if (type != 1 || !addr || (size_t)off + size > e.size()) continue;   // PROGBITS, loaded
		std::string nm = (const char *)e.data() + stroff + name;
		if (nm == ".text") continue;   // functions map through dpl_all_fns; .vutext (the VU code DMA chains) is data
		g_secs.push_back({addr, std::vector<uint8_t, SecAlloc<uint8_t>>(e.begin() + off, e.begin() + off + size), nm});
	}
	for (uint32_t i = 0; i < shnum; i++) {                // .symtab: __CTOR_LIST__
		size_t h = shoff + (size_t)i * shentsize;
		if (u32(h + 4) != 2) continue;                    // SHT_SYMTAB
		uint32_t off = u32(h + 16), size = u32(h + 20), link = u32(h + 24);
		uint32_t strs = u32(shoff + link * shentsize + 16);
		for (uint32_t o = off; o + 16 <= off + size; o += 16) {
			const char *nm = (const char *)e.data() + strs + u32(o);
			if (!strcmp(nm, "__CTOR_LIST__")) { g_ctor_list = u32(o + 4); g_ctor_size = u32(o + 8); }
		}
	}
	return true;
}

const Section *sec_of(uint32_t a) {
	for (auto &s : g_secs)
		if (a >= s.addr && a - s.addr < s.bytes.size()) return &s;
	return nullptr;
}

// PS2 offset inside an object of type t -> PC offset (-1: no PC counterpart). Same rules as port/test/rt.cpp.
long pc_p2n(const TR *t, uint32_t d, size_t nsize) {
	if (t->k == 's') {
		const NType &T = kTypes[t->t];
		if (d == 0) return 0;
		if (d == T.psize) return (long)T.nsize;
		for (int i = 0; i < T.nf; i++) {
			const NField &f = T.f[i];
			if (f.skip || f.get) continue;
			uint32_t ps = f.base ? kTypes[f.t->t].psize : f.t->s;
			if (d >= f.poff && d < f.poff + ps) {
				long r = pc_p2n(f.t, d - f.poff, f.nsize);
				if (r >= 0) return (long)f.noff + r;
			}
		}
		return -1;
	}
	if (t->k == 'a') {
		uint32_t es = t->of->s;
		size_t ne = nsize / (t->n ? t->n : 1);
		if (!es) return -1;
		uint32_t i = d / es;
		if (i >= t->n) return d == t->n * es ? (long)nsize : -1;
		long r = pc_p2n(t->of, d - i * es, ne);
		return r < 0 ? -1 : (long)(i * ne) + r;
	}
	return d < nsize ? (long)d : (d == t->s ? (long)nsize : -1);
}

// a PS2 address stored in the program's data -> the PC address of the same thing
void *pc_ps2_to_native(uint32_t v) {
	if (!v) return nullptr;
	// the EE scratchpad is mapped at its PS2 address (static_inst::g_batch_memory_storage = 0x70000000)
	if (v - DPL_PS2_SCRATCHPAD_ADDR < DPL_PS2_SCRATCHPAD_SIZE) return (void *)(uintptr_t)v;
	// EE / GS hardware register addresses (_dmaBaseAddr = the Dn_CHCR addresses) stay PS2 addresses: the code reads
	// them back with dpl_word32 and hands them to dpl_hw_* (pc/platform/hw.cpp)
	if (v - 0x10000000u < 0x10000u || v - 0x12000000u < 0x2000u) return (void *)(uintptr_t)v;
	for (int gi = 0; gi < kNumGlobals; gi++) {             // a global (or a field / element of one)
		const NGlobal &G = kGlobals[gi];
		if (!G.t || G.ps2 == 0xFFFFFFFFu || !G.ps2) continue;
		if (v >= G.ps2 && v < G.ps2 + G.t->s) {
			long r = pc_p2n(G.t, v - G.ps2, G.nsize);
			if (r >= 0) return (uint8_t *)G.addr + r;
		}
	}
	auto f = g_fn_by_ps2.find(v);                         // a function
	if (f != g_fn_by_ps2.end()) return (void *)f->second;
	if (const Section *s = sec_of(v))                     // anything else in the image: string literals, tables
		return (void *)(s->bytes.data() + (v - s->addr));
	g_unmapped++;
	if (g_loading_global && getenv("DPL_PC_VERBOSE"))
		fprintf(stderr, "dpl_pc: global 0x%x: PS2 pointer 0x%x has no PC counterpart\n", g_loading_global, v);
	return nullptr;
}

void pc_marshal_in(const TR *t, const uint8_t *ps2, void *nat, size_t nsize) {
	uint8_t *n = (uint8_t *)nat;
	switch (t->k) {
	case 'i': case 'e': {
		uint64_t v = rd(ps2, t->s);
		if (!t->u && t->s < 8 && (v >> (t->s * 8 - 1)) & 1) v |= ~0ull << (t->s * 8);
		memcpy(n, &v, nsize > 8 ? 8 : nsize);
		break;
	}
	case 'b': n[0] = ps2[0]; break;
	case 'f': case 'q': case 'o': memcpy(n, ps2, t->s < nsize ? t->s : nsize); break;
	case 'p': case 'r': {
		void *q = pc_ps2_to_native((uint32_t)rd(ps2, 4));
		memcpy(n, &q, sizeof q);
		break;
	}
	case 'a': {
		size_t ne = nsize / (t->n ? t->n : 1);
		for (uint32_t i = 0; i < t->n; i++) pc_marshal_in(t->of, ps2 + i * t->of->s, n + i * ne, ne);
		break;
	}
	case 's': {
		const NType &T = kTypes[t->t];
		for (int i = 0; i < T.nf; i++) {
			const NField &f = T.f[i];
			if (f.skip) continue;
			if (f.get) {
				uint64_t v = (rd(ps2 + f.poff, 8) >> f.bfoff) & (f.bfw >= 64 ? ~0ull : ((1ull << f.bfw) - 1));
				f.set(n, v);
			} else {
				pc_marshal_in(f.t, ps2 + f.poff, n + f.noff, f.nsize);
			}
			if (T.is_union) break;
		}
		break;
	}
	default: break;
	}
}

const char *elf_path() {
	if (const char *p = getenv("DPL_PS2_ELF")) return p;
	return "SLES_535.56";                                // run from the disc folder
}

// PS2 static constructors that are not game functions in dpl.h: the physics library's (no source file in the
// port) and the C library's / SN debugger's (no PC meaning).
void ctor_physics_model() {   // 0x342628 -> 0x342530: g_staticBigInitialiser = {1e6, 1e6, 1e6, 0} (asm: x = 0x49742400)
	uint32_t x = 0x49742400u, z = 0;
	memcpy(&g_staticBigInitialiser[0], &x, 4);
	memcpy(&g_staticBigInitialiser[1], &x, 4);
	memcpy(&g_staticBigInitialiser[2], &x, 4);
	memcpy(&g_staticBigInitialiser[3], &z, 4);
}
void ctor_nothing() {}
const struct { uint32_t ps2; void (*fn)(); } kExtraCtors[] = {
	{0x342628, ctor_physics_model},   // _GLOBAL_$I$...model.cpp
	{0x33f690, ctor_nothing},         // _GLOBAL_$I$...maininterface.cpp (empty __static_initialization_and_destruction_0)
	{0x373040, ctor_nothing},         // libio streambuf
	{0x376b60, ctor_nothing},         // libio _IO_stdin_
	{0x38b444, ctor_nothing},         // sn_reg_frame (SN exception-frame registration)
};

void run_ps2_ctors() {
	for (auto &x : kExtraCtors) g_fn_by_ps2.emplace(x.ps2, (const void *)x.fn);
	// gcc2 __do_global_ctors: .ctors = {count or -1, f1, f2, ..., 0}; called from the last entry to the first
	const Section *ctors = g_ctor_list ? sec_of(g_ctor_list) : nullptr;
	if (!ctors) {
		fprintf(stderr, "dpl_pc: no __CTOR_LIST__\n");
		return;
	}
	std::vector<uint32_t> list;
	const uint8_t *base = ctors->bytes.data() + (g_ctor_list - ctors->addr);
	for (size_t o = 4; o + 4 <= g_ctor_size; o += 4) {
		uint32_t a = (uint32_t)rd(base + o, 4);
		if (!a) break;
		list.push_back(a);
	}
	unsigned missing = 0;
	for (size_t i = list.size(); i-- > 0;) {
		auto f = g_fn_by_ps2.find(list[i]);
		if (f == g_fn_by_ps2.end()) {
			fprintf(stderr, "dpl_pc: static constructor 0x%x has no PC function\n", list[i]);
			missing++;
			continue;
		}
		((void (*)())f->second)();
	}
	if (getenv("DPL_PC_VERBOSE"))
		fprintf(stderr, "dpl_pc: ran %zu PS2 static constructors (%u missing)\n", list.size() - missing, missing);
}

}  // namespace

// Before the PC's own static initialisers of the game files (none depend on PS2 data) and before main.
__attribute__((constructor(101))) static void dpl_pc_load_image() {
	// the EE scratchpad at its PS2 address (ps2_scratchpad.h)
	void *spr = mmap((void *)(uintptr_t)DPL_PS2_SCRATCHPAD_ADDR, DPL_PS2_SCRATCHPAD_SIZE, PROT_READ | PROT_WRITE,
			MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
	if (spr != (void *)(uintptr_t)DPL_PS2_SCRATCHPAD_ADDR) {
		fprintf(stderr, "dpl_pc: cannot map the scratchpad at 0x%x\n", DPL_PS2_SCRATCHPAD_ADDR);
		exit(1);
	}
	// the game arena next, before the system heap (brk, right after the executable) can grow into its fixed range
	(void)pcarena::high_water();
	for (const dpl::FnRef *f = dpl_all_fns; f->nat; f++) g_fn_by_ps2.emplace(f->ps2, f->nat);
	bool elfOk;
	{
		pcrt::SysHeapScope sysHeap;   // the section copies and names: not in the game arena
		elfOk = load_elf(elf_path());
	}
	if (!elfOk) {
		fprintf(stderr, "dpl_pc: cannot read the PS2 ELF '%s' (set DPL_PS2_ELF)\n", elf_path());
		exit(1);
	}
	unsigned loaded = 0;
	for (int gi = 0; gi < kNumGlobals; gi++) {
		const NGlobal &G = kGlobals[gi];
		if (!G.t || G.ps2 == 0xFFFFFFFFu || !G.ps2) continue;
		const Section *s = sec_of(G.ps2);
		if (!s || G.ps2 + G.t->s > s->addr + s->bytes.size()) continue;   // .bss: stays zero
		g_loading_global = G.ps2;
		pc_marshal_in(G.t, s->bytes.data() + (G.ps2 - s->addr), G.addr, G.nsize);
		g_loading_global = 0;
		loaded++;
	}
	if (getenv("DPL_PC_VERBOSE"))
		fprintf(stderr, "dpl_pc: %u globals initialised from the ELF, %u pointers unmapped\n", loaded, g_unmapped);
	// `size_t sizeof_x = sizeof(X);` in the original source (Source_Vehicles.cpp, CVehicle.cpp, CHandling.cpp...):
	// the ELF holds the PS2 sizes; the vehicle object pools (cVehicleObjectBufferHolder, CVehicleManager) placement-
	// construct the PC classes in slots of these sizes. sizeof_clampstateholder is uninitialised (.bss) on the PS2.
	sizeof_cvehiclesoundspecification = sizeof(CVehicleSoundSpec);
	sizeof_CTowTruck = sizeof(CTowTruck);
	sizeof_CTank = sizeof(CTank);
	sizeof_cbikehandling = sizeof(CBikeHandling);
	sizeof_ccarhandling = sizeof(CCarHandling);
	sizeof_catruck = sizeof(CATruck);
	sizeof_catrailer = sizeof(CATrailer);
	sizeof_sbulletholder = sizeof(sBulletHolder);
	sizeof_cdamagesectionholder = sizeof(CVehicle__cDamageSectionHolder);
	sizeof_cmovingpartholder = sizeof(CVehicle__cMovingPartHolder);
	sizeof_cmutablecollisionshape = sizeof(cMutableCollisionShape);
	sizeof_canimatingpanelmanager = sizeof(CVehicle__sAnimatingPanelManager);
	sizeof_cvehicle = sizeof(CVehicle);
	sizeof_cvehiclespecification = sizeof(CVehicleSpecification);
}

int dpl_ps2_main(int argc, char **argv);

#include "pc_snapshot.h"
// the PS2 image's sections for snapshots (pc_snapshot.cpp)
namespace pcsnap {
size_t ps2_section_count() { return g_secs.size(); }
uint8_t *ps2_section(size_t i, size_t *size, uint32_t *addr) {
	*size = g_secs[i].bytes.size();
	*addr = g_secs[i].addr;
	return g_secs[i].bytes.data();
}
}  // namespace pcsnap

// The PS2 crt0 (_start 0x1001a8): HeapInitPS2, _InitSys (SDK), then main; main's prologue calls __main, which runs
// __CTOR_LIST__ once.
// DPL_PC_SNAPSHOT_LOAD=path: instead, the game's state comes from a snapshot (pc_snapshot.cpp) taken at the top of
// IFramework::Run_impl's loop, and the game goes on from there: main -> Run -> Run_impl in the saving run, here
// main -> Run_impl (Run only creates the game before the loop and ends it after).
// The game runs on its own stack, at a fixed address: the game keeps stack addresses (pointers to locals, some stale)
// in its memory, and with the process stack they would move with the environment's size (DPL_PC_PRESS, any variable)
// and differ between a run and a snapshot load. pc_run_on_stack(top, fn, arg): fn(arg) with the stack pointer at top
// (16-aligned: fn's CFA is top), back on the caller's stack after.
namespace {
constexpr uintptr_t kGameStackLo = 0x7e0000000000ull;
constexpr uintptr_t kGameStackSize = 256ull << 20;
uintptr_t map_game_stack() {
	void *p = mmap((void *)kGameStackLo, kGameStackSize, PROT_READ | PROT_WRITE,
			MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE | MAP_FIXED_NOREPLACE, -1, 0);
	if (p != (void *)kGameStackLo) {
		fprintf(stderr, "dpl_pc: cannot map the game stack at %#lx\n", (unsigned long)kGameStackLo);
		exit(1);
	}
	mprotect(p, 4096, PROT_NONE);   // guard page
	return kGameStackLo + kGameStackSize;
}
struct MainArgs { int argc; char **argv; int ret; };
void game_main(void *p) {
	MainArgs &a = *(MainArgs *)p;
	pcfp::enter_ps2_mode();   // the PS2 FPU's rounding toward zero, no denormals (pc_fpmode.h)
	run_ps2_ctors();
	a.ret = dpl_ps2_main(a.argc, a.argv);
}
}  // namespace
asm(R"(
	.text
	.globl pc_run_on_stack
	.type pc_run_on_stack, @function
pc_run_on_stack:
	.cfi_startproc
	push %rbp
	.cfi_def_cfa_offset 16
	.cfi_offset %rbp, -16
	mov %rsp, %rbp
	.cfi_def_cfa_register %rbp
	mov %rdi, %rsp
	mov %rdx, %rdi
	call *%rsi
	mov %rbp, %rsp
	pop %rbp
	.cfi_def_cfa %rsp, 8
	ret
	.cfi_endproc
	.size pc_run_on_stack, .-pc_run_on_stack
)");
extern "C" void pc_run_on_stack(uintptr_t top, void (*fn)(void *), void *arg);
namespace pcsnap { uintptr_t game_stack_top() { return kGameStackLo + kGameStackSize; } }

int main(int argc, char **argv) {
	HeapInitPS2();
	uintptr_t top = map_game_stack();
	if (const char *snap = getenv("DPL_PC_SNAPSHOT_LOAD")) {
		pcsnap::load(snap);   // (the game stack above the loop's frame too)
		IFramework *fw = (IFramework *)_7hamster_g_aSingletons[EObjectType_Framework];
		void *runImpl = pcsnap::loop_function();
		if (!fw || !runImpl) { fprintf(stderr, "dpl_pc: snapshot: no framework object / IFramework::Run_impl\n"); return 1; }
		// Run_impl (this = fw) with the saving run's stack pointer: every frame below it, the game's, at the same address
		uintptr_t cfa = pcsnap::loop_cfa();
		pcfp::enter_ps2_mode();   // as game_main: the loaded game runs in the PS2 FPU mode too (pc_fpmode.h)
		pc_run_on_stack(cfa ? cfa : top - 65536, (void (*)(void *))runImpl, fw);
		fprintf(stderr, "dpl_pc: the game loop ended (after a snapshot load: IFramework::Run's and main's ends are not run)\n");
		return 0;
	}
	MainArgs a{argc, argv, 0};
	pc_run_on_stack(top, game_main, &a);
	return a.ret;
}
