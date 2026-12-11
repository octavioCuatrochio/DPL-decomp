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

constexpr uintptr_t kBase = 0x01800000;   // just above the image (it ends near 0x1270000) and libc's first brk pages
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
bool contains(const void *p) { return (uintptr_t)p >= kBase && (uintptr_t)p < kEnd; }
size_t used_bytes() { return g_used; }

}  // namespace pcarena
