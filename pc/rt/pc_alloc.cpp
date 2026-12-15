// The game heap in the PC build (replaces Memory/common/HeapBig.cpp, HeapSmall.cpp and Memory/PS2/HeapPS2.cpp,
// which the PC build leaves out: their block headers mix the PC sizeof with the PS2's literal 16-byte header).
//
// On the PS2, HeapInitPS2 patches newlib so malloc/realloc/memalign/free run on the big heap. The PC build does the
// same for the game's objects: the link wraps malloc & co (-Wl,--wrap=...) and the global operator new/delete (C++
// `new`/`delete` in our objects) come here, onto the low arena (pc_arena.cpp). Shared libraries (libc internals,
// SDL, the GL driver) keep the system allocator.
//
// Blocks carry an overrun canary (see game_alloc). Sub-heaps (HeapBig with a root block) are independent
// allocations: the PC has no memory budget to keep.
#include "dpl.h"
#include "pc_arena.h"

#include <cstddef>
#include <dlfcn.h>
#include <new>
#include <unistd.h>

extern "C" void *__real_malloc(size_t);
extern "C" void __real_free(void *);
extern "C" void *__real_memalign(size_t, size_t);

namespace pcrt { int g_sysHeapDepth = 0; }

// Game memory comes from the fixed low arena (pc_arena.cpp: below 256 MB, see there for why).
// Each block: the payload, then a canary (at least 16 bytes of 0xcd), then the requested size and the allocation
// site in its last 16 bytes. Freeing a block whose canary changed reports the overrun with that site: a PS2-sized
// allocation for a bigger PC object shows up here instead of corrupting its neighbour silently.
namespace {
constexpr size_t kTail = 32;
constexpr uint8_t kCanary = 0xcd;

// Objects are still allocated with their PS2 sizes in places (operator_new(0x14, ...) for a CRPCClient that is
// bigger on the PC): requests below 64 KB, object-sized, get room for twice their size. Data buffers (chunk
// data, pools) are exact, which keeps the arena low (see pc_arena.cpp).
inline size_t with_slack(size_t n) { return n < 0x10000 ? n * 2 + 64 : n; }

void *game_alloc(size_t n, size_t align, void *site) {
	if (pcrt::g_sysHeapDepth) {   // pcrt::SysHeapScope (snapshot save / load): PC work that must leave the arena as it is
		void *p = align > 16 ? __real_memalign(align, n ? n : 1) : __real_malloc(n ? n : 1);
		if (!p) throw std::bad_alloc();
		return p;
	}
	n = with_slack(n);
	void *p = pcarena::alloc(n + kTail, align);
	if (!p) {
		fprintf(stderr, "dpl_pc: game arena full (%zu bytes requested, %zu in use)\n", n, pcarena::used_bytes());
		abort();
	}
	size_t u = pcarena::usable(p);
	uint8_t *b = (uint8_t *)p;
	memset(b + n, kCanary, u - 16 - n);
	uint64_t meta[2] = {n, (uint64_t)(uintptr_t)site};
	memcpy(b + u - 16, meta, 16);
	return p;
}
size_t game_size(void *p) {
	if (!p || !pcarena::contains(p)) return 0;
	uint64_t n;
	memcpy(&n, (uint8_t *)p + pcarena::usable(p) - 16, 8);
	return (size_t)n;
}
void check_canary(void *p) {
	size_t u = pcarena::usable(p);
	uint64_t meta[2];
	memcpy(meta, (uint8_t *)p + u - 16, 16);
	const uint8_t *b = (const uint8_t *)p;
	for (size_t i = meta[0]; i < u - 16; i++)
		if (b[i] != kCanary) {
			static int reported = 0;
			if (reported++ < 32) {
				Dl_info info{};
				dladdr((void *)(uintptr_t)meta[1], &info);
				fprintf(stderr, "dpl_pc: heap overrun: block %p of %llu bytes written at +%zu (allocated from %s+0x%lx)\n", p,
						(unsigned long long)meta[0], i, info.dli_sname ? info.dli_sname : "?",
						(unsigned long)((uintptr_t)meta[1] - (uintptr_t)info.dli_saddr));
			}
			return;
		}
}
void game_free(void *p) {
	if (!p) return;
	if (pcarena::contains(p)) {
		check_canary(p);
		pcarena::free(p);
	} else {
		__real_free(p);   // a libc block (allocated by libc itself before the wrap applied)
	}
}
void *game_realloc(void *p, size_t n, void *site) {
	if (!p) return game_alloc(n, 16, site);
	void *q = game_alloc(n, 16, site);
	size_t old = pcarena::contains(p) ? game_size(p) : n;
	memcpy(q, p, old < n ? old : n);
	game_free(p);
	return q;
}
// The game runs on the main thread only (pc/platform creates no threads). Other threads are the GL driver's and
// SDL's: with -rdynamic, libstdc++ and the driver bind operator new to the definitions below, so their allocations
// come here too and must stay on the system heap (the arena is neither thread-safe nor meant for them). Frees route
// by address (game_free), so blocks can cross threads and libstdc++'s out-of-line string code mixes safely.
bool game_thread() {
	static thread_local int t = 0;
	if (!t) t = gettid() == getpid() ? 1 : 2;
	return t == 1;
}
// Only code linked into dpl_pc (the game, its STL instances, the PC glue) allocates from the arena. The GL driver
// also runs C++ on the main thread (radeonsi's ACO compiles a shader there on a shader-cache miss), and whether it
// does depends on the host: its blocks would shift every later game address, and the game hashes / orders by
// address (BPCache % 97), so runs stopped replaying. Callers outside the executable keep the system heap.
extern "C" char __executable_start[], etext[];
bool game_caller(const void *site) { return site >= (const void *)__executable_start && site < (const void *)etext; }
void *any_alloc(size_t n, size_t align, void *site) {
	if (game_thread() && game_caller(site) && !pcrt::g_sysHeapDepth) return game_alloc(n, align, site);
	void *p = align > 16 ? __real_memalign(align, n ? n : 1) : __real_malloc(n ? n : 1);
	if (!p) throw std::bad_alloc();
	return p;
}
}  // namespace
#define SITE __builtin_return_address(0)

// ---- the PS2 heap API ------------------------------------------------------------------------------------
void HeapInitPS2() {
	static MEMORY_BLOCK_HEADER root{};   // code that checks "is there a heap" sees one
	g_pHeapRootBlockHeader = &root;
}
void *HeapMallocPS2(void *, int iSize) { return game_alloc((size_t)(iSize < 0 ? 0 : iSize), 16, SITE); }
void *HeapMemAlignPS2(void *, int iAlignment, int iSize) { return game_alloc((size_t)(iSize < 0 ? 0 : iSize), (size_t)iAlignment, SITE); }
void *HeapReallocPS2(void *, void *pOldBlock, int iSize) { return game_realloc(pOldBlock, (size_t)(iSize < 0 ? 0 : iSize), SITE); }
void HeapFreePS2(void *, void *pBlock) { game_free(pBlock); }
void *HeapBigMalloc(void *, int iSize) { return game_alloc((size_t)(iSize < 0 ? 0 : iSize), 16, SITE); }
void *HeapBigMemAlign(void *, int iAlignment, int iSize) { return game_alloc((size_t)(iSize < 0 ? 0 : iSize), (size_t)iAlignment, SITE); }
void HeapBigFree(void *pBlock) { game_free(pBlock); }
int HeapBigRemoveSubHeap(void *) { return 1; }
void HeapBigDumpStats() {}
void HeapSmallInit() {}
int HeapSmallGetBlockSize(void *pBlock) { return (int)game_size(pBlock); }
int HeapSmallGetBlockAlignment(void *) { return 16; }
void *HeapSmallMalloc(int size) { return game_alloc((size_t)(size < 0 ? 0 : size), 16, SITE); }
int HeapSmallFree(void *pBlock) { game_free(pBlock); return 1; }
void *HeapBigAllocBlock(MEMORY_BLOCK_HEADER *, int iAlignment, int iSize) { return game_alloc((size_t)iSize, (size_t)iAlignment, SITE); }
MEMORY_BLOCK_HEADER *HeapBigFreeBlock(MEMORY_BLOCK_HEADER *) { return nullptr; }

// ---- malloc & co. of the game's objects --------------------------------------------------------------------
extern "C" void *__wrap_malloc(size_t n) { return game_alloc(n, 16, SITE); }
extern "C" void __wrap_free(void *p) { game_free(p); }
extern "C" void *__wrap_realloc(void *p, size_t n) { return game_realloc(p, n, SITE); }
extern "C" void *__wrap_memalign(size_t a, size_t n) { return game_alloc(n, a, SITE); }
extern "C" void *__wrap_calloc(size_t c, size_t n) {
	void *p = game_alloc(c * n, 16, SITE);
	memset(p, 0, c * n);
	return p;
}

void *operator new(size_t n) { return any_alloc(n, 16, SITE); }
void *operator new[](size_t n) { return any_alloc(n, 16, SITE); }
void *operator new(size_t n, const std::nothrow_t &) noexcept { return game_thread() && game_caller(SITE) ? game_alloc(n, 16, SITE) : __real_malloc(n ? n : 1); }
void *operator new[](size_t n, const std::nothrow_t &) noexcept { return game_thread() && game_caller(SITE) ? game_alloc(n, 16, SITE) : __real_malloc(n ? n : 1); }
void operator delete(void *p) noexcept { game_free(p); }
void operator delete[](void *p) noexcept { game_free(p); }
void operator delete(void *p, size_t) noexcept { game_free(p); }
void operator delete[](void *p, size_t) noexcept { game_free(p); }
