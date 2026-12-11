// PC build runtime (see PC_PORT.md, P0):
//  * traps for functions no ported file defines (pc/gen/pc_glue.cpp);
//  * the PS2 program image: the ELF's initialised data copied into the PC globals (PS2 layout -> PC layout with
//    the tester's type tables, pointers relocated), then the PS2 static constructors (.ctors) in gcc2 order.
// The type tables (kTypes/kGlobals) and the function table (dpl_all_fns) are the tester's generated ones.
#include "dpl.h"
#include "dpl_test.h"
#include "pc_rt.h"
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

struct Section {
	uint32_t addr;
	std::vector<uint8_t> bytes;
	std::string name;
};

// function-local statics: the loader runs at constructor priority 101, before this file's own globals are built
std::vector<Section> &secs() { static std::vector<Section> v; return v; }
std::unordered_map<uint32_t, const void *> &fn_by_ps2() { static std::unordered_map<uint32_t, const void *> m; return m; }
#define g_secs secs()
#define g_fn_by_ps2 fn_by_ps2()
unsigned g_unmapped = 0;
uint32_t g_ctor_list = 0, g_ctor_size = 0;   // __CTOR_LIST__ (in .data on the PS2)

uint64_t rd(const uint8_t *p, unsigned n) {
	uint64_t v = 0;
	memcpy(&v, p, n > 8 ? 8 : n);
	return v;
}

bool load_elf(const char *path) {
	FILE *f = fopen(path, "rb");
	if (!f) return false;
	std::vector<uint8_t> e;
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
		if (nm == ".text" || nm.rfind(".vutext", 0) == 0) continue;
		g_secs.push_back({addr, std::vector<uint8_t>(e.begin() + off, e.begin() + off + size), nm});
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
	for (const dpl::FnRef *f = dpl_all_fns; f->nat; f++) g_fn_by_ps2.emplace(f->ps2, f->nat);
	if (!load_elf(elf_path())) {
		fprintf(stderr, "dpl_pc: cannot read the PS2 ELF '%s' (set DPL_PS2_ELF)\n", elf_path());
		exit(1);
	}
	unsigned loaded = 0;
	for (int gi = 0; gi < kNumGlobals; gi++) {
		const NGlobal &G = kGlobals[gi];
		if (!G.t || G.ps2 == 0xFFFFFFFFu || !G.ps2) continue;
		const Section *s = sec_of(G.ps2);
		if (!s || G.ps2 + G.t->s > s->addr + s->bytes.size()) continue;   // .bss: stays zero
		pc_marshal_in(G.t, s->bytes.data() + (G.ps2 - s->addr), G.addr, G.nsize);
		loaded++;
	}
	if (getenv("DPL_PC_VERBOSE"))
		fprintf(stderr, "dpl_pc: %u globals initialised from the ELF, %u pointers unmapped\n", loaded, g_unmapped);
}

int dpl_ps2_main(int argc, char **argv);

// The PS2 crt0 (_start 0x1001a8): HeapInitPS2, _InitSys (SDK), then main; main's prologue calls __main, which runs
// __CTOR_LIST__ once.
int main(int argc, char **argv) {
	HeapInitPS2();
	run_ps2_ctors();
	return dpl_ps2_main(argc, argv);
}
