// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Hamster/02.28_D4/Hamster/Memory/common/HeapSmall.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/Memory/common/HeapSmall.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// The PS2 globals g_uiHeapSmall*Start/End hold 32-bit PS2 addresses: g_HeapSmallTable sat at 0x47b4c0 (flags at
// 0x484ac0). On the PC the tables are real arrays, so a pointer inside g_HeapSmallTable is mapped to / from the
// same PS2 address value (base + byte offset) to keep every global and comparison identical.
static const uint32_t HS_BASE = 0x47b4c0;
static inline uint32_t hs_addr(const void *p) {
	return HS_BASE + (uint32_t)(intptr_t)((const char *)p - (const char *)&g_HeapSmallTable);
}
static inline void *hs_ptr(uint32_t a) { return (char *)&g_HeapSmallTable + (int32_t)(a - HS_BASE); }

// 0x2bff50 HeapSmallInit
void HeapSmallInit() {
	memset(&g_HeapSmallTableFlags, 0, 0x98);
	g_uiHeapSmallTable64Start = hs_addr(&g_HeapSmallTable);
	g_uiHeapSmallTableStart = hs_addr(&g_HeapSmallTable);
	g_uiHeapSmallTable16Start = 0x4834c0;
	g_uiHeapSmallTable32Start = 0x480cc0;
	g_uiHeapSmallTable48End = 0x480cc0;
	g_uiHeapSmallTable64End = 0x47f4c0;
	g_uiHeapSmallTable08Start = 0x4844c0;
	g_uiHeapSmallTable48Start = 0x47f4c0;
	g_uiHeapSmallTableEnd = 0x484ac0;  // &g_HeapSmallTableFlags
	g_uiHeapSmallTable04CachedIndex = 0xffffffff;
	g_uiHeapSmallTable08CachedIndex = 0xffffffff;
	g_uiHeapSmallTable16CachedIndex = 0xffffffff;
	g_uiHeapSmallTable32CachedIndex = 0xffffffff;
	g_uiHeapSmallTable48CachedIndex = 0xffffffff;
	g_uiHeapSmallTable04End = 0x484ac0;  // &g_HeapSmallTableFlags
	g_uiHeapSmallTable08End = 0x4848c0;
	g_uiHeapSmallTable16End = 0x4844c0;
	g_uiHeapSmallTable32End = 0x4834c0;
	g_uiHeapSmallTable64CachedIndex = 0xffffffff;
	g_uiHeapSmallTable04Start = 0x4848c0;
}

// shared walk of the block-size ranges (both functions have the same shape)
static int hs_class(void *pBlock) {
	uint32_t a = hs_addr(pBlock);
	if (a < g_uiHeapSmallTableStart) return -1;
	if (!(a < g_uiHeapSmallTableEnd)) return -1;
	if (g_uiHeapSmallTable04Start <= a && a < g_uiHeapSmallTable04End) return 4;
	if (g_uiHeapSmallTable08Start <= a && a < g_uiHeapSmallTable08End) return 8;
	if (g_uiHeapSmallTable16Start <= a && a < g_uiHeapSmallTable16End) return 0x10;
	if (g_uiHeapSmallTable32Start <= a && a < g_uiHeapSmallTable32End) return 0x20;
	if (g_uiHeapSmallTable48Start <= a && a < g_uiHeapSmallTable48End) return 0x30;
	if (a < g_uiHeapSmallTable64Start) return -1;
	if (a < g_uiHeapSmallTable64End) return 0x40;
	return -1;
}

// 0x2c0098 HeapSmallGetBlockSize
int HeapSmallGetBlockSize(void *pBlock) {
	return hs_class(pBlock);
}

// 0x2c01d0 HeapSmallGetBlockAlignment
int HeapSmallGetBlockAlignment(void *pBlock) {
	return hs_class(pBlock);
}

// one size class of HeapSmallMalloc: cached free slot first, then first clear bit of the first non-full flag word.
// Returns true and sets *out when a block was found.
static bool hs_take(unsigned *flags, unsigned nwords, unsigned *cached, unsigned elem, void *table, void **out) {
	if (*cached != 0xffffffff) {
		unsigned idx = *cached;
		flags[idx >> 5] = flags[idx >> 5] | (1u << (idx & 0x1f));
		*cached = 0xffffffff;
		*out = (char *)table + idx * elem;
		return true;
	}
	for (unsigned w = 0; w < nwords; w++) {
		if (flags[w] != 0xffffffff) {
			for (unsigned bit = 0; bit < 32; bit++) {
				if ((flags[w] & (1u << bit)) == 0) {
					flags[w] = flags[w] | (1u << bit);
					*out = (char *)table + (w * 0x20 + bit) * elem;
					return true;
				}
			}
		}
	}
	return false;
}

// 0x2c0308 HeapSmallMalloc
void *HeapSmallMalloc(int size) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int ulIndex;
	// unsigned int i;
	// unsigned int j;
	// unsigned int ulFlag;
	void *out;
	if (!g_bHeapSmallAllow) {
		// PS2: break instruction
		return 0;
	}
	if (size < 5 && hs_take(g_HeapSmallTableFlags.HeapSmall04TableFlags, 4, &g_uiHeapSmallTable04CachedIndex, 4, g_HeapSmallTable.HeapSmall04Table, &out)) return out;
	if (size < 9 && hs_take(g_HeapSmallTableFlags.HeapSmall08TableFlags, 4, &g_uiHeapSmallTable08CachedIndex, 8, g_HeapSmallTable.HeapSmall08Table, &out)) return out;
	if (size < 0x11 && hs_take(g_HeapSmallTableFlags.HeapSmall16TableFlags, 8, &g_uiHeapSmallTable16CachedIndex, 0x10, g_HeapSmallTable.HeapSmall16Table, &out)) return out;
	if (size < 0x21 && hs_take(g_HeapSmallTableFlags.HeapSmall32TableFlags, 10, &g_uiHeapSmallTable32CachedIndex, 0x20, g_HeapSmallTable.HeapSmall32Table, &out)) return out;
	if (size < 0x31 && hs_take(g_HeapSmallTableFlags.HeapSmall48TableFlags, 4, &g_uiHeapSmallTable48CachedIndex, 0x30, g_HeapSmallTable.HeapSmall48Table, &out)) return out;
	if (size < 0x41 && hs_take(g_HeapSmallTableFlags.HeapSmall64TableFlags, 8, &g_uiHeapSmallTable64CachedIndex, 0x40, g_HeapSmallTable.HeapSmall64Table, &out)) return out;
	return 0;
}

// 0x2c08d8 HeapSmallFree
int HeapSmallFree(void *pBlock) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int ulIndex;
	if (!g_bHeapSmallAllow) {
		// PS2: break instruction
		return -1;
	}
	uint32_t a = hs_addr(pBlock);
	if (a < g_uiHeapSmallTableStart || g_uiHeapSmallTableEnd <= a) return -1;
	unsigned *flags;
	if (g_uiHeapSmallTable04Start <= a && a < g_uiHeapSmallTable04End) {
		flags = g_HeapSmallTableFlags.HeapSmall04TableFlags + ((a - g_uiHeapSmallTable04Start) >> 7);
		g_uiHeapSmallTable04CachedIndex = (a - g_uiHeapSmallTable04Start) >> 2;
		*flags = *flags & ~(1u << (g_uiHeapSmallTable04CachedIndex & 0x1f));
	} else if (g_uiHeapSmallTable08Start <= a && a < g_uiHeapSmallTable08End) {
		flags = g_HeapSmallTableFlags.HeapSmall08TableFlags + ((a - g_uiHeapSmallTable08Start) >> 8);
		g_uiHeapSmallTable08CachedIndex = (a - g_uiHeapSmallTable08Start) >> 3;
		*flags = *flags & ~(1u << (g_uiHeapSmallTable08CachedIndex & 0x1f));
	} else if (g_uiHeapSmallTable16Start <= a && a < g_uiHeapSmallTable16End) {
		flags = g_HeapSmallTableFlags.HeapSmall16TableFlags + ((a - g_uiHeapSmallTable16Start) >> 9);
		g_uiHeapSmallTable16CachedIndex = (a - g_uiHeapSmallTable16Start) >> 4;
		*flags = *flags & ~(1u << (g_uiHeapSmallTable16CachedIndex & 0x1f));
	} else if (g_uiHeapSmallTable32Start <= a && a < g_uiHeapSmallTable32End) {
		flags = g_HeapSmallTableFlags.HeapSmall32TableFlags + ((a - g_uiHeapSmallTable32Start) >> 10);
		g_uiHeapSmallTable32CachedIndex = (a - g_uiHeapSmallTable32Start) >> 5;
		*flags = *flags & ~(1u << (g_uiHeapSmallTable32CachedIndex & 0x1f));
	} else if (g_uiHeapSmallTable48Start <= a && a < g_uiHeapSmallTable48End) {
		g_uiHeapSmallTable48CachedIndex = (a - g_uiHeapSmallTable48Start) / 0x30;
		g_HeapSmallTableFlags.HeapSmall48TableFlags[g_uiHeapSmallTable48CachedIndex >> 5] =
			g_HeapSmallTableFlags.HeapSmall48TableFlags[g_uiHeapSmallTable48CachedIndex >> 5] & ~(1u << (g_uiHeapSmallTable48CachedIndex & 0x1f));
	} else if (a < g_uiHeapSmallTable64Start) {
		return -1;
	} else if (a < g_uiHeapSmallTable64End) {
		g_uiHeapSmallTable64CachedIndex = (a - g_uiHeapSmallTable64Start) >> 6;
		g_HeapSmallTableFlags.HeapSmall64TableFlags[(a - g_uiHeapSmallTable64Start) >> 0xb] =
			g_HeapSmallTableFlags.HeapSmall64TableFlags[(a - g_uiHeapSmallTable64Start) >> 0xb] & ~(1u << (g_uiHeapSmallTable64CachedIndex & 0x1f));
	} else {
		return -1;
	}
	return 0;
}
