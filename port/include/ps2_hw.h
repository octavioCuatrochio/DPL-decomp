// ps2_hw.h: PS2 hardware registers as seen by the ported game code.
// The PS2-only functions (port/ps2_only.txt) are translated, not dropped: a store to an EE register
// (0x10000000-0x1000FFFF: timers, IPU, GIF, VIF, DMAC, INTC...) or a GS privileged register (0x12000000-0x12001FFF)
// goes through these helpers. Default: a memory-backed register file. A read gives the last value written
// (0 at start). That matches the behaviour tester's emulator, which also keeps the EE I/O page as plain memory.
// A PC backend (IPU movie decoder, GS display setup...) defines DPL_HW_BACKEND and supplies these functions.
#pragma once
#include <cstdint>
#include <cstring>

#if !defined(DPL_HW_BACKEND) && !defined(DPL_PC_BUILD)   // the standalone PC build: pc/platform/hw.cpp
inline uint8_t *dpl_hw_mem(uint32_t addr, unsigned n) {
	static uint8_t io[0x10000];     // EE I/O page
	static uint8_t gs[0x2000];      // GS privileged registers
	static uint8_t sink[16];
	if (addr >= 0x10000000u && addr - 0x10000000u + n <= sizeof io) return io + (addr - 0x10000000u);
	if (addr >= 0x12000000u && addr - 0x12000000u + n <= sizeof gs) return gs + (addr - 0x12000000u);
	memset(sink, 0, sizeof sink);   // unmapped: reads 0, writes are dropped
	return sink;
}
inline uint32_t dpl_hw_r32(uint32_t addr) { uint32_t v; memcpy(&v, dpl_hw_mem(addr, 4), 4); return v; }
inline void dpl_hw_w32(uint32_t addr, uint32_t v) { memcpy(dpl_hw_mem(addr, 4), &v, 4); }
inline uint64_t dpl_hw_r64(uint32_t addr) { uint64_t v; memcpy(&v, dpl_hw_mem(addr, 8), 8); return v; }
inline void dpl_hw_w64(uint32_t addr, uint64_t v) { memcpy(dpl_hw_mem(addr, 8), &v, 8); }
// 128-bit register / FIFO store (`sq` to the IPU/VIF/GIF FIFOs): lo = bits 0-63, hi = bits 64-127
inline void dpl_hw_w128(uint32_t addr, uint64_t lo, uint64_t hi) {
	uint8_t *p = dpl_hw_mem(addr, 16);
	memcpy(p, &lo, 8);
	memcpy(p + 8, &hi, 8);
}
// EE `sync` / `sync.p`: orders the register accesses around it (no effect in the register file)
inline void dpl_hw_sync() {}
#else
uint32_t dpl_hw_r32(uint32_t addr);
void dpl_hw_w32(uint32_t addr, uint32_t v);
uint64_t dpl_hw_r64(uint32_t addr);
void dpl_hw_w64(uint32_t addr, uint64_t v);
void dpl_hw_w128(uint32_t addr, uint64_t lo, uint64_t hi);
void dpl_hw_sync();
#endif
