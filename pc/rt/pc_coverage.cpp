// Function-call coverage for the PC build (option DPL_PC_COVERAGE, separate build dir pc/build-cov).
// The game sources (src/) are compiled with -finstrument-function-entry-bare: clang inserts, after inlining, a call
// to __cyg_profile_func_enter_bare() at the entry of every function that survived as a real function. The hook keys
// a fixed-size open-addressing table by its return address (a code address inside the instrumented function, just
// after the prologue call) and counts calls; the first frame (pcgl::frame_number()) is recorded on insertion.
// pc/tools/coverage_report.py maps the return addresses to functions (symbol table), then to PS2 addresses
// (dpl_all_fns, dumped below, or DWARF + the `// 0xADDR Name` markers of src/).
//
// All game code runs on the main thread (the IOP interpreter and audio push run on it too), so no locking.
// Dump: env DPL_PC_COVERAGE_OUT (default dpl_pc_coverage.txt). Written when exit() is called (the link wraps exit:
// before any atexit handler / static destructor runs), at abort/segfault, and as a last resort from an atexit
// handler registered first (so it runs last), e.g. when main returns.
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <csignal>
#include <cstring>

namespace pcgl { uint64_t frame_number(); }
namespace dpl { struct FnRef { const void *nat; uint32_t ps2; }; }
extern "C" const dpl::FnRef dpl_all_fns[];

#define NOINSTR __attribute__((no_instrument_function))

namespace {

// 65536 slots (1 MB): ~13k instrumented functions. Kept small: .bss must end below the game arena at 0x1800000
// (pc_arena.cpp, non-PIE binary); the key is 32-bit for the same reason (code is below 4 GB in a -no-pie link).
constexpr unsigned kBits = 16;
constexpr unsigned kSize = 1u << kBits;
struct Slot { uint32_t key; uint32_t first_frame; uint64_t calls; };
Slot g_tab[kSize];
unsigned g_used = 0;
bool g_overflow = false;
bool g_dumped = false;
bool g_in_frame = false;                     // guards against re-entry while reading the frame counter

NOINSTR uint32_t current_frame() {
	if (g_in_frame) return 0;
	g_in_frame = true;
	uint32_t f = (uint32_t)pcgl::frame_number();
	g_in_frame = false;
	return f;
}

NOINSTR void dump(const char *why) {
	if (g_dumped) return;
	g_dumped = true;
	const char *path = getenv("DPL_PC_COVERAGE_OUT");
	if (!path || !*path) path = "dpl_pc_coverage.txt";
	FILE *f = fopen(path, "w");
	if (!f) { fprintf(stderr, "dpl_pc: coverage: cannot write %s\n", path); return; }
	fprintf(f, "# dpl_pc coverage v1 why=%s frame=%llu slots_used=%u overflow=%d\n", why,
	        (unsigned long long)pcgl::frame_number(), g_used, (int)g_overflow);
	for (unsigned i = 0; i < kSize; i++)
		if (g_tab[i].key) fprintf(f, "C %lx %llu %u\n", (unsigned long)g_tab[i].key, (unsigned long long)g_tab[i].calls,
		                          g_tab[i].first_frame);
	for (const dpl::FnRef *r = dpl_all_fns; r->nat; r++) fprintf(f, "F %lx %x\n", (unsigned long)(uintptr_t)r->nat, r->ps2);
	fclose(f);
	fprintf(stderr, "dpl_pc: coverage: %u functions written to %s (%s)\n", g_used, path, why);
}

NOINSTR void at_exit_dump() { dump("atexit"); }

NOINSTR void on_signal(int sig) {
	dump(sig == SIGABRT ? "SIGABRT" : sig == SIGSEGV ? "SIGSEGV" : "signal");
	signal(sig, SIG_DFL);
	raise(sig);
}

__attribute__((constructor(101))) NOINSTR void coverage_init() {
	atexit(at_exit_dump);   // registered before every static destructor: runs last
	signal(SIGABRT, on_signal);
	signal(SIGSEGV, on_signal);
	signal(SIGTERM, on_signal);
}

}  // namespace

extern "C" {

NOINSTR void __cyg_profile_func_enter_bare() {
	uint32_t key = (uint32_t)(uintptr_t)__builtin_return_address(0);
	unsigned h = (unsigned)(((uint64_t)key * 0x9E3779B97F4A7C15ull) >> (64 - kBits));
	for (unsigned n = 0; n < kSize; n++, h = (h + 1) & (kSize - 1)) {
		Slot &s = g_tab[h];
		if (s.key == key) { s.calls++; return; }
		if (!s.key) {
			if (g_used >= kSize - kSize / 8) { g_overflow = true; return; }
			s.key = key;
			s.calls = 1;
			g_used++;
			s.first_frame = current_frame();
			return;
		}
	}
}

// keep the regular hooks too, in case some objects are built with -finstrument-functions
NOINSTR void __cyg_profile_func_enter(void *, void *) {}
NOINSTR void __cyg_profile_func_exit(void *, void *) {}

void __real_exit(int) __attribute__((noreturn));
NOINSTR __attribute__((noreturn)) void __wrap_exit(int code) {
	char why[32];
	snprintf(why, sizeof why, "exit(%d)", code);
	dump(why);
	__real_exit(code);
}

}  // extern "C"
