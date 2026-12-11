// The game heap in the PC build (replaces Memory/common/HeapBig.cpp, HeapSmall.cpp and Memory/PS2/HeapPS2.cpp,
// which the PC build leaves out: their block headers mix the PC sizeof with the PS2's literal 16-byte header).
//
// On the PS2, HeapInitPS2 patches newlib so malloc/realloc/memalign/free run on the big heap. The PC build does the
// same for the game's objects: the link wraps malloc & co (-Wl,--wrap=...) and the global operator new/delete (C++
// `new`/`delete` in ported code) come here. libc and libstdc++ keep their own internal allocations.
//
// Every game block gets twice the requested size plus 64 bytes: a few allocations are still sized for the 32-bit
// layout (PS2 sizeof constants) and the slack keeps their PC objects inside their own block. Sub-heaps (HeapBig with
// a root block) are independent allocations: the PC has no memory budget to keep.
#include "dpl.h"

#include <cstddef>
#include <new>

extern "C" void *__real_malloc(size_t);
extern "C" void __real_free(void *);
extern "C" void *__real_memalign(size_t, size_t);

namespace {
constexpr uint32_t kMagic = 0x484c5044u;   // "DPLH"
struct BlockHeader {                            // just before the block
	void *raw;
	uint32_t size;
	uint32_t magic;
};
static_assert(sizeof(BlockHeader) == 16);

void *game_alloc(size_t n, size_t align = 16) {
	if (align < 16) align = 16;
	size_t total = n * 2 + 64 + align + sizeof(BlockHeader);
	unsigned char *raw = (unsigned char *)__real_memalign(16, total);
	if (!raw) {
		fprintf(stderr, "dpl_pc: out of memory (%zu bytes)\n", n);
		abort();
	}
	uintptr_t at = ((uintptr_t)raw + sizeof(BlockHeader) + align - 1) & ~(uintptr_t)(align - 1);
	BlockHeader *h = (BlockHeader *)at - 1;
	h->raw = raw;
	h->size = (uint32_t)n;
	h->magic = kMagic;
	return (void *)at;
}
BlockHeader *header(void *p) {
	BlockHeader *h = (BlockHeader *)p - 1;
	return h->magic == kMagic ? h : nullptr;
}
void game_free(void *p) {
	if (!p) return;
	if (BlockHeader *h = header(p)) {
		h->magic = 0;
		__real_free(h->raw);
	} else {
		__real_free(p);   // allocated by libc before the game heap existed
	}
}
void *game_realloc(void *p, size_t n) {
	if (!p) return game_alloc(n);
	void *q = game_alloc(n);
	BlockHeader *h = header(p);
	size_t old = h ? h->size : n;
	memcpy(q, p, old < n ? old : n);
	game_free(p);
	return q;
}
}  // namespace

// ---- the PS2 heap API ------------------------------------------------------------------------------------
void HeapInitPS2() {
	static MEMORY_BLOCK_HEADER root{};   // code that checks "is there a heap" sees one
	g_pHeapRootBlockHeader = &root;
}
void *HeapMallocPS2(void *, int iSize) { return game_alloc((size_t)(iSize < 0 ? 0 : iSize)); }
void *HeapMemAlignPS2(void *, int iAlignment, int iSize) { return game_alloc((size_t)(iSize < 0 ? 0 : iSize), (size_t)iAlignment); }
void *HeapReallocPS2(void *, void *pOldBlock, int iSize) { return game_realloc(pOldBlock, (size_t)(iSize < 0 ? 0 : iSize)); }
void HeapFreePS2(void *, void *pBlock) { game_free(pBlock); }
void *HeapBigMalloc(void *, int iSize) { return game_alloc((size_t)(iSize < 0 ? 0 : iSize)); }
void *HeapBigMemAlign(void *, int iAlignment, int iSize) { return game_alloc((size_t)(iSize < 0 ? 0 : iSize), (size_t)iAlignment); }
void HeapBigFree(void *pBlock) { game_free(pBlock); }
int HeapBigRemoveSubHeap(void *) { return 1; }
void HeapBigDumpStats() {}
void HeapSmallInit() {}
int HeapSmallGetBlockSize(void *pBlock) { BlockHeader *h = header(pBlock); return h ? (int)h->size : 0; }
int HeapSmallGetBlockAlignment(void *) { return 16; }
void *HeapSmallMalloc(int size) { return game_alloc((size_t)(size < 0 ? 0 : size)); }
int HeapSmallFree(void *pBlock) { game_free(pBlock); return 1; }
void *HeapBigAllocBlock(MEMORY_BLOCK_HEADER *, int iAlignment, int iSize) { return game_alloc((size_t)iSize, (size_t)iAlignment); }
MEMORY_BLOCK_HEADER *HeapBigFreeBlock(MEMORY_BLOCK_HEADER *) { return nullptr; }

// ---- malloc & co. of the game's objects --------------------------------------------------------------------
extern "C" void *__wrap_malloc(size_t n) { return game_alloc(n); }
extern "C" void __wrap_free(void *p) { game_free(p); }
extern "C" void *__wrap_realloc(void *p, size_t n) { return game_realloc(p, n); }
extern "C" void *__wrap_memalign(size_t a, size_t n) { return game_alloc(n, a); }
extern "C" void *__wrap_calloc(size_t c, size_t n) {
	void *p = game_alloc(c * n);
	memset(p, 0, c * n);
	return p;
}

void *operator new(size_t n) { return game_alloc(n); }
void *operator new[](size_t n) { return game_alloc(n); }
void *operator new(size_t n, const std::nothrow_t &) noexcept { return game_alloc(n); }
void *operator new[](size_t n, const std::nothrow_t &) noexcept { return game_alloc(n); }
void operator delete(void *p) noexcept { game_free(p); }
void operator delete[](void *p) noexcept { game_free(p); }
void operator delete(void *p, size_t) noexcept { game_free(p); }
void operator delete[](void *p, size_t) noexcept { game_free(p); }
