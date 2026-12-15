// The game's memory arena. PS2 code keeps addresses in narrow fields: 32-bit in-place pointers in data blobs
// (ps2_data.h) and, in the renderer, DMA addresses packed into 28 bits (SubstancePrivateData::routineSetsHigh/Low,
// decompressionEntry*, nextSubstance*: 8 + 16 bits of a qword address) - lossless on the console's 32 MB. Every
// game allocation therefore comes from one fixed range below 0x10000000, mapped at start-up whatever the address
// randomisation does with brk and mmap. Tighter still: Substance chains pack 26-bit addresses
// (nextSubstanceHigh << 18 | Low << 2), so model/texture data must sit below 64 MB; the allocator fills the arena
// from the bottom.
//
// Allocator: boundary tags (each block's header has its size and the previous block's size), segregated free
// lists (4 sub-bins per power of two), first fit within a bin, immediate coalescing on free.
#include "pc_arena.h"

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <sys/mman.h>
#include <sys/personality.h>
#include <unistd.h>

// Fixed addresses (this arena, the EE scratchpad at 0x70000000) need a predictable address space: before anything
// else runs, the program re-executes itself once with address randomisation off (as emulators do). The brk heap
// then starts right after the image and the shared libraries stay high.
__attribute__((constructor(99))) static void pc_no_aslr(int argc, char **argv, char **envp) {
	(void)argc;
	int pers = personality(0xffffffff);
	if (pers == -1 || (pers & ADDR_NO_RANDOMIZE)) return;
	if (personality((unsigned long)pers | ADDR_NO_RANDOMIZE) == -1) return;
	execve("/proc/self/exe", argv, envp);
	// exec failed: carry on randomised (the arena mapping reports it if it collides)
}

namespace pcarena {
namespace {

#ifndef DPL_PC_ARENA_BASE
#define DPL_PC_ARENA_BASE 0x01800000   // above the game data (.bss ends near 0x600000); the text segment is far above (pc/CMakeLists.txt)
#endif
// the recorder build (CMake DPL_PC_RECORD) sets a higher base; game data must stay below 64 MB (26-bit Substance
// chain addresses, above)
constexpr uintptr_t kBase = DPL_PC_ARENA_BASE;
constexpr uintptr_t kEnd = 0x10000000;
constexpr size_t kHdr = 16;
constexpr size_t kMinBlock = 32;
constexpr uint64_t kUsed = 1;

struct Header {
	uint64_t sizeFlags;   // block size (header included, multiple of 16) | kUsed
	uint64_t prevSize;    // size of the block just before (0 for the first)
	size_t size() const { return (size_t)(sizeFlags & ~(uint64_t)15); }
	bool used() const { return sizeFlags & kUsed; }
};
struct FreeNode { FreeNode *next, *prev; };   // in the payload of a free block

constexpr int kBins = 64 * 4;
FreeNode *g_bins[kBins];
bool g_ready = false;
size_t g_used = 0;
Header *g_last = nullptr;   // the end sentinel
uintptr_t g_high = 0;       // everything the allocator ever wrote lies below (snapshots save [kBase, g_high))

inline Header *hdr(void *p) { return (Header *)((uint8_t *)p - kHdr); }
inline void *payload(Header *h) { return (uint8_t *)h + kHdr; }
inline Header *next_of(Header *h) { return (Header *)((uint8_t *)h + h->size()); }
inline Header *prev_of(Header *h) { return (Header *)((uint8_t *)h - h->prevSize); }

int bin_of(size_t size) {
	int msb = 63 - __builtin_clzll(size);
	int sub = msb >= 2 ? (int)((size >> (msb - 2)) & 3) : 0;
	return msb * 4 + sub;
}
void bin_insert(Header *h) {
	FreeNode *n = (FreeNode *)payload(h);
	int b = bin_of(h->size());
	n->prev = nullptr;
	n->next = g_bins[b];
	if (g_bins[b]) g_bins[b]->prev = n;
	g_bins[b] = n;
}
void bin_remove(Header *h) {
	FreeNode *n = (FreeNode *)payload(h);
	int b = bin_of(h->size());
	if (n->prev) n->prev->next = n->next;
	else g_bins[b] = n->next;
	if (n->next) n->next->prev = n->prev;
}
void set_size(Header *h, size_t size, bool used) {
	h->sizeFlags = size | (used ? kUsed : 0);
	next_of(h)->prevSize = size;
}

void init() {
	if (g_ready) return;
	void *m = mmap((void *)kBase, kEnd - kBase, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE | MAP_NORESERVE, -1, 0);
	if (m != (void *)kBase) {
		fprintf(stderr, "dpl_pc: cannot map the game arena at 0x%lx (%p)\n", (unsigned long)kBase, m);
		abort();
	}
	Header *first = (Header *)kBase;
	g_last = (Header *)(kEnd - kHdr);
	g_last->sizeFlags = kUsed;   // size 0, used: never merged into
	first->prevSize = 0;
	set_size(first, (size_t)((uint8_t *)g_last - (uint8_t *)first), false);
	bin_insert(first);
	g_high = kBase + kMinBlock;
	g_ready = true;
}

// split the used block h so it keeps `size` bytes; the rest becomes free
void trim(Header *h, size_t size) {
	size_t total = h->size();
	if (total - size < kMinBlock) return;
	Header *rest = (Header *)((uint8_t *)h + size);
	rest->prevSize = size;
	set_size(h, size, true);
	set_size(rest, total - size, false);
	Header *after = next_of(rest);
	if (!after->used()) {   // keep free blocks coalesced
		bin_remove(after);
		set_size(rest, rest->size() + after->size(), false);
	}
	bin_insert(rest);
}

}  // namespace

void *alloc(size_t n, size_t align) {
	init();
	if (align < 16) align = 16;
	size_t need = ((n + 15) & ~(size_t)15) + kHdr;
	if (need < kMinBlock) need = kMinBlock;
	size_t search = need + (align > 16 ? align + kMinBlock : 0);
	for (int b = bin_of(search); b < kBins; b++) {
		for (FreeNode *f = g_bins[b]; f; f = f->next) {
			Header *h = hdr(f);
			if (h->size() < search) continue;
			bin_remove(h);
			set_size(h, h->size(), true);
			if (align > 16) {   // move the start up to an aligned payload, the front becomes a free block
				uintptr_t p = (uintptr_t)payload(h);
				uintptr_t a = (p + align - 1) & ~(uintptr_t)(align - 1);
				if (a != p) {
					while (a - p < kMinBlock) a += align;
					size_t front = a - p, total = h->size();
					Header *nh = (Header *)((uint8_t *)h + front);
					nh->prevSize = front;
					set_size(h, front, false);
					set_size(nh, total - front, true);
					Header *before = h;
					if (before->prevSize && !prev_of(before)->used()) {
						Header *pb = prev_of(before);
						bin_remove(pb);
						set_size(pb, pb->size() + before->size(), false);
						before = pb;
					}
					bin_insert(before);
					h = nh;
				}
			}
			trim(h, need);
			g_used += h->size();
			if ((uintptr_t)next_of(h) + kMinBlock > g_high) g_high = (uintptr_t)next_of(h) + kMinBlock;   // + a free remainder's header and links
			return payload(h);
		}
	}
	return nullptr;
}

void free(void *p) {
	if (!p) return;
	Header *h = hdr(p);
	if (!h->used()) {
		fprintf(stderr, "dpl_pc: arena double free %p\n", p);
		abort();
	}
	g_used -= h->size();
	set_size(h, h->size(), false);
	Header *after = next_of(h);
	if (!after->used()) {
		bin_remove(after);
		set_size(h, h->size() + after->size(), false);
	}
	if (h->prevSize && !prev_of(h)->used()) {
		Header *before = prev_of(h);
		bin_remove(before);
		set_size(before, before->size() + h->size(), false);
		h = before;
	}
	bin_insert(h);
}

size_t usable(void *p) { return hdr(p)->size() - kHdr; }
size_t block_usable(const void *p) {
	uintptr_t a = (uintptr_t)p;
	if (!g_ready || (a & 15) || a < kBase + kHdr || !g_last || a >= (uintptr_t)g_last) return 0;
	Header *h = hdr((void *)p);
	size_t sz = h->size();
	if (!h->used() || sz < kMinBlock || (uintptr_t)h + sz > (uintptr_t)g_last + kHdr) return 0;
	if (next_of(h)->prevSize != sz) return 0;
	if (h->prevSize) {
		if ((uintptr_t)h - h->prevSize < kBase || prev_of(h)->size() != h->prevSize) return 0;
	} else if ((uintptr_t)h != kBase) return 0;
	return sz - kHdr;
}
bool contains(const void *p) { return (uintptr_t)p >= kBase && (uintptr_t)p < kEnd; }
size_t used_bytes() { return g_used; }

// debug (run-to-run diffing): FNV-1a over the payload of every used block, and a raw image of the arena up to the
// last used block (block headers are in-band, so a dump can be walked offline)
uint64_t hash_used() {
	if (!g_ready) return 0;
	uint64_t h = 1469598103934665603ull;
	for (Header *b = (Header *)kBase; b != g_last; b = next_of(b)) {
		if (!b->used()) continue;
		const uint64_t *w = (const uint64_t *)payload(b);
		for (size_t i = 0, n = (b->size() - kHdr) / 8; i < n; i++) h = (h ^ w[i]) * 1099511628211ull;
	}
	return h;
}
void dump(const char *path) {
	if (!g_ready) return;
	uintptr_t top = kBase;
	for (Header *b = (Header *)kBase; b != g_last; b = next_of(b))
		if (b->used()) top = (uintptr_t)next_of(b);
	if (FILE *f = fopen(path, "wb")) {
		fwrite((const void *)kBase, 1, top - kBase, f);
		fclose(f);
	}
}

// snapshots (pc/rt/pc_snapshot.cpp saves and restores the bytes of [base(), high_water()) and the sentinel)
uintptr_t base() { return kBase; }
uintptr_t end() { return kEnd; }
uintptr_t high_water() { init(); return g_high; }
void for_each_used(void (*fn)(void *payload, size_t usable, void *ctx), void *ctx) {
	if (!g_ready) return;
	for (Header *b = (Header *)kBase; b != g_last; b = next_of(b))
		if (b->used()) fn(payload(b), b->size() - kHdr, ctx);
}
void get_state(State &st) {
	init();
	memcpy(st.bins, g_bins, sizeof g_bins);
	st.used = g_used;
	st.high = g_high;
}
void set_state(const State &st) {
	init();
	memcpy(g_bins, st.bins, sizeof g_bins);
	g_used = st.used;
	g_high = st.high;
}

}  // namespace pcarena

#include "pc_snapshot.cpp"   // (part of this file: the build lists no other source for it)
