// PC implementation of the PS2 hardware registers (port/include/ps2_hw.h, DPL_PC_BUILD).
// The renderer is native OpenGL (PC_PORT.md P3), so nothing is emulated behind the registers: they are a register
// file whose status bits say "done", so the game's busy-waits finish:
//   * DMAC channel CHCR (Dn_CHCR, STR = bit 8): a started transfer completes at once (STR reads back 0);
//   * GS CSR (0x12001000): SIGNAL (bit 0) and FINISH (bit 1) set, FIELD (bit 13) toggles on each read;
//   * IPU (movies) is P4: reads give 0 (idle, no data).
// Exception: the scratchpad DMAs (SPR_FROM channel 8, SPR_TO channel 9) are memory copies the game relies on
// (copyToScratchpad: drawEnvMap's source image and palette), so a normal-mode start does the copy at once.
#include <cstdint>
#include <cstdio>
#include <cstring>

namespace {
uint8_t g_io[0x10000];   // EE I/O page 0x10000000
uint8_t g_gs[0x2000];    // GS privileged registers 0x12000000
uint8_t g_sink[16];

uint8_t *mem(uint32_t addr, unsigned n) {
	if (addr >= 0x10000000u && addr - 0x10000000u + n <= sizeof g_io) return g_io + (addr - 0x10000000u);
	if (addr >= 0x12000000u && addr - 0x12000000u + n <= sizeof g_gs) return g_gs + (addr - 0x12000000u);
	memset(g_sink, 0, sizeof g_sink);
	return g_sink;
}

// Dn_CHCR: 0x10008000 (VIF0), 0x10009000 (VIF1), 0x1000a000 (GIF), 0x1000b000 (IPU_FROM), 0x1000b400 (IPU_TO),
// 0x1000c000 (SIF0), 0x1000c400 (SIF1), 0x1000c800 (SIF2), 0x1000d000 (SPR_FROM), 0x1000d400 (SPR_TO)
bool is_chcr(uint32_t a) {
	switch (a) {
	case 0x10008000: case 0x10009000: case 0x1000a000: case 0x1000b000: case 0x1000b400:
	case 0x1000c000: case 0x1000c400: case 0x1000c800: case 0x1000d000: case 0x1000d400: return true;
	default: return false;
	}
}

// main memory is identity-mapped below 0x10000000 (64 MB arena, no ASLR); the scratchpad sits at 0x70000000
// (port/include/ps2_scratchpad.h), SADR is its 14-bit offset
void spr_transfer(uint32_t chcr, uint32_t base, bool toSpr) {
	uint32_t qwc, madr, sadr;
	memcpy(&qwc, g_io + (base + 0x20 - 0x10000000u), 4);
	memcpy(&madr, g_io + (base + 0x10 - 0x10000000u), 4);
	memcpy(&sadr, g_io + (base + 0x80 - 0x10000000u), 4);
	if (((chcr >> 2) & 3) != 0) {   // chain / interleave modes: not used by the game so far
		fprintf(stderr, "dpl_pc: SPR %s DMA mode %u not implemented\n", toSpr ? "to" : "from", (chcr >> 2) & 3);
		return;
	}
	qwc &= 0xffff;
	uint8_t *mainMem = (uint8_t *)(uintptr_t)(madr & 0x0ffffff0u);
	uint8_t *spr = (uint8_t *)(uintptr_t)0x70000000u;
	for (uint32_t q = 0; q < qwc; q++) {
		uint32_t s = (sadr + q * 16) & 0x3ff0u;   // the scratchpad address wraps at 16 KB
		if (toSpr) memcpy(spr + s, mainMem + q * 16, 16);
		else memcpy(mainMem + q * 16, spr + s, 16);
	}
	madr += qwc * 16;
	sadr = (sadr + qwc * 16) & 0x3fffu;
	qwc = 0;
	memcpy(g_io + (base + 0x20 - 0x10000000u), &qwc, 4);
	memcpy(g_io + (base + 0x10 - 0x10000000u), &madr, 4);
	memcpy(g_io + (base + 0x80 - 0x10000000u), &sadr, 4);
}

uint64_t g_csrField = 0;
uint64_t gs_csr() {
	g_csrField ^= 1;
	return 0x3u | (g_csrField << 13);
}
}  // namespace

uint32_t dpl_hw_r32(uint32_t addr) {
	if (addr == 0x12001000u) return (uint32_t)gs_csr();
	uint32_t v;
	memcpy(&v, mem(addr, 4), 4);
	return v;
}
void dpl_hw_w32(uint32_t addr, uint32_t v) {
	if ((addr == 0x1000d000u || addr == 0x1000d400u) && (v & 0x100u)) spr_transfer(v, addr, addr == 0x1000d400u);
	if (is_chcr(addr)) v &= ~0x100u;   // the transfer is complete as soon as it starts
	memcpy(mem(addr, 4), &v, 4);
}
uint64_t dpl_hw_r64(uint32_t addr) {
	if (addr == 0x12001000u) return gs_csr();
	uint64_t v;
	memcpy(&v, mem(addr, 8), 8);
	return v;
}
void dpl_hw_w64(uint32_t addr, uint64_t v) {
	if (addr == 0x12001000u) return;   // CSR writes acknowledge events
	memcpy(mem(addr, 8), &v, 8);
}
void dpl_hw_w128(uint32_t addr, uint64_t lo, uint64_t hi) {
	uint8_t *p = mem(addr, 16);
	memcpy(p, &lo, 8);
	memcpy(p + 8, &hi, 8);
}
void dpl_hw_sync() {}
