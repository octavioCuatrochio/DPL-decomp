// SPU2 emulation, see spu2.h. Voice behaviour follows the documented SPU/SPU2 hardware (PS-ADPCM blocks of 16
// bytes: shift/filter, loop flags, 28 nibbles; ADSR in the hardware's rate/step form; 0x1000 pitch = 48 kHz).
// Interpolation is 4-point cubic. Reverb: the SPU (PSX-documented) algorithm on the core's work area, libsd presets.
#include "spu2.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace spu2 {
namespace {

bool verbose() { static int v = getenv("DPL_PC_VERBOSE") ? 1 : 0; return v; }

uint8_t g_ram[2 * 1024 * 1024];
inline uint16_t ram16(uint32_t wordAddr) {   // halfword address
	uint32_t a = (wordAddr & 0xfffff) * 2;
	return (uint16_t)(g_ram[a] | g_ram[a + 1] << 8);
}

enum Phase { OFF, ATTACK, DECAY, SUSTAIN, RELEASE };

struct Volume {
	uint16_t reg = 0;
	int32_t level = 0;   // current, signed 16 bit (-0x8000..0x7fff)
	void write(uint16_t v) {
		reg = v;
		if (!(v & 0x8000)) level = (int16_t)(v << 1);   // fixed: 15-bit signed volume
		else if (verbose()) { static bool once; if (!once) { once = true; fprintf(stderr, "dpl_pc: spu2 volume sweep 0x%04x (held)\n", v); } }
	}
};

struct Voice {
	Volume vol[2];
	uint16_t pitch = 0, adsr1 = 0, adsr2 = 0;
	uint32_t ssa = 0, lsa = 0, nax = 0;   // halfword addresses
	bool lsaWritten = false, lsaManual = false;
	// envelope
	Phase phase = OFF;
	int32_t env = 0;
	uint32_t envCounter = 0;
	// decoder
	int16_t buf[28];
	int32_t prev1 = 0, prev2 = 0;
	uint32_t blockAddr = 0;
	uint8_t flags = 0;
	int pos = 0;            // sample within buf
	uint32_t counter = 0;   // pitch counter, 12-bit fraction
	int16_t hist[4] = {0, 0, 0, 0};   // last 4 output samples for interpolation (hist[3] newest)
	int32_t outEnv = 0;     // last enveloped sample (ENVX / PMON source)
};

struct Core {
	Voice v[24];
	uint32_t pmon = 0, non = 0, vmixl = 0, vmixel = 0, vmixr = 0, vmixer = 0, endx = 0;
	uint16_t mmix = 0;
	Volume mvol[2];
	int16_t evol[2] = {0, 0}, avol[2] = {0, 0}, bvol[2] = {0, 0};
	uint32_t esa = 0, eea = 0, tsa = 0, irqa = 0;   // halfword addresses
	bool effect = false, irqEnable = false, mute = false, irqLatched = false;
	uint32_t noiseClk = 0;
	// reverb (sceSdSetEffectMode): preset registers, work area [rvBase, rvEnd] (halfword addresses), position
	int rvMode = 0;
	uint16_t rv[32] = {};
	uint32_t rvBase = 0, rvEnd = 0, rvPos = 0;
	int32_t rvInL = 0, rvInR = 0, rvOutL = 0, rvOutR = 0;
	bool rvTick = false;
};

Core g_core[2];
void (*g_irq)(int) = nullptr;

const int kFilter[5][2] = {{0, 0}, {60, 0}, {115, -52}, {98, -55}, {122, -60}};

bool trace_kon() { static int v = getenv("DPL_PC_TRACE_SPU") ? 1 : 0; return v; }

void check_irq(uint32_t addr, uint32_t len) {
	for (int c = 0; c < 2; c++) {
		Core &k = g_core[c];
		if (!k.irqEnable || k.irqLatched) continue;
		if (k.irqa >= addr && k.irqa < addr + len) {
			k.irqLatched = true;
			if (trace_kon()) fprintf(stderr, "dpl_pc: spu2 IRQ core %d at 0x%x\n", c, k.irqa << 1);
			if (g_irq) g_irq(1 << c);
		}
	}
}

void decode_block(Voice &v) {
	v.blockAddr = v.nax & 0xffff8;
	check_irq(v.blockAddr, 8);
	uint16_t h = ram16(v.blockAddr);
	int shift = h & 0xf, filter = (h >> 4) & 0x7;
	if (shift > 12) shift = 9;
	if (filter > 4) filter = 4;
	v.flags = (uint8_t)(h >> 8);
	if ((v.flags & 4) && !v.lsaManual) v.lsa = v.blockAddr;
	int f0 = kFilter[filter][0], f1 = kFilter[filter][1];
	for (int i = 0; i < 28; i++) {
		uint16_t w = ram16(v.blockAddr + 1 + i / 4);
		int nib = (w >> ((i & 3) * 4)) & 0xf;
		int32_t s = (int16_t)(nib << 12) >> shift;
		s += (v.prev1 * f0 + v.prev2 * f1 + 32) >> 6;
		s = std::clamp(s, -0x8000, 0x7fff);
		v.prev2 = v.prev1;
		v.prev1 = s;
		v.buf[i] = (int16_t)s;
	}
	v.pos = 0;
}


void key_on(Core &k, int i) {
	Voice &v = k.v[i];
	if (trace_kon())
		fprintf(stderr, "dpl_pc: spu2 KON core %d voice %d ssa 0x%x lsa 0x%x pitch 0x%x adsr %04x/%04x vol %04x/%04x vmix %d%d\n", (int)(&k - g_core), i,
				v.ssa * 2, v.lsa * 2, v.pitch, v.adsr1, v.adsr2, v.vol[0].reg, v.vol[1].reg, (int)(k.vmixl >> i & 1), (int)(k.vmixr >> i & 1));
	v.nax = v.ssa;
	v.lsaManual = v.lsaWritten;
	v.lsaWritten = false;
	v.phase = ATTACK;
	v.env = 0;
	v.envCounter = 0;
	v.prev1 = v.prev2 = 0;
	v.counter = 0;
	memset(v.hist, 0, sizeof v.hist);
	k.endx &= ~(1u << i);
	decode_block(v);
}

void key_off(Core &k, int i) {
	if (k.v[i].phase != OFF) {
		k.v[i].phase = RELEASE;
		k.v[i].envCounter = 0;
	}
}

// one envelope tick (per output sample)
void envelope(Voice &v) {
	int rate;
	bool expo, dec;
	switch (v.phase) {
	case ATTACK: rate = (v.adsr1 >> 8) & 0x7f; expo = v.adsr1 & 0x8000; dec = false; break;
	case DECAY: rate = ((v.adsr1 >> 4) & 0xf) << 2; expo = true; dec = true; break;
	case SUSTAIN: rate = (v.adsr2 >> 6) & 0x7f; expo = v.adsr2 & 0x8000; dec = v.adsr2 & 0x4000; break;
	case RELEASE: rate = (v.adsr2 & 0x1f) << 2; expo = v.adsr2 & 0x20; dec = true; break;
	default: return;
	}
	int shift = rate >> 2;
	int32_t step = dec ? -8 + (rate & 3) : 7 - (rate & 3);
	uint32_t cycles = 1u << std::max(0, shift - 11);
	step = step << std::max(0, 11 - shift);
	if (expo && !dec && v.env > 0x6000) cycles *= 4;
	if (expo && dec) step = (int32_t)((int64_t)step * v.env >> 15);
	if (++v.envCounter >= cycles) {
		v.envCounter = 0;
		v.env = std::clamp(v.env + step, 0, 0x7fff);
	}
	switch (v.phase) {
	case ATTACK:
		if (v.env >= 0x7fff) { v.env = 0x7fff; v.phase = DECAY; v.envCounter = 0; }
		break;
	case DECAY: {
		int32_t sl = ((v.adsr1 & 0xf) + 1) * 0x800;
		if (v.env <= sl) { v.phase = SUSTAIN; v.envCounter = 0; }
		break;
	}
	case RELEASE:
		if (v.env <= 0) { v.env = 0; v.phase = OFF; }
		break;
	default: break;
	}
}

// the next decoded sample of voice i (advancing by pitch), enveloped
int32_t voice_sample(Core &k, int i, int32_t prevVoiceOut) {
	Voice &v = k.v[i];
	if (v.phase == OFF) { v.outEnv = 0; return 0; }
	uint32_t step = v.pitch;
	if (i > 0 && (k.pmon >> i & 1)) {   // pitch modulation by the previous voice's output
		int32_t f = (int32_t)step * (prevVoiceOut + 0x8000) >> 15;
		step = (uint32_t)std::clamp(f, 0, 0x3fff);
	}
	if (step > 0x3fff) step = 0x3fff;
	v.counter += step;
	while (v.counter >= 0x1000) {
		v.counter -= 0x1000;
		v.hist[0] = v.hist[1]; v.hist[1] = v.hist[2]; v.hist[2] = v.hist[3];
		v.hist[3] = v.buf[v.pos];
		if (++v.pos >= 28) {   // block done: loop flags of this block
			uint8_t fl = v.flags;
			v.nax = v.blockAddr + 8;
			if (fl & 1) {
				k.endx |= 1u << i;
				if (fl & 2) v.nax = v.lsa;
				else { v.phase = OFF; v.env = 0; }
			}
			if (v.phase == OFF) { v.outEnv = 0; return 0; }
			decode_block(v);
		}
	}
	// cubic (Catmull-Rom) between hist[1] and hist[2] ... using the fraction of the counter
	float t = (float)v.counter / 4096.0f;
	float p0 = v.hist[0], p1 = v.hist[1], p2 = v.hist[2], p3 = v.hist[3];
	float s = p1 + 0.5f * t * (p2 - p0 + t * (2.0f * p0 - 5.0f * p1 + 4.0f * p2 - p3 + t * (3.0f * (p1 - p2) + p3 - p0)));
	int32_t smp = std::clamp((int32_t)s, -0x8000, 0x7fff);
	envelope(v);
	v.outEnv = smp * v.env >> 15;
	return v.outEnv;
}

inline int32_t apply(int32_t s, int32_t vol) { return s * vol >> 15; }
inline int32_t clamp16(int32_t s) { return std::clamp(s, -0x8000, 0x7fff); }

// one core's sample: voices (and the external input) through the dry gates; master volume applied by the caller
// ---- reverb: the SPU's (PSX-documented) algorithm, run at half rate (24 kHz) on the core's work area, with the
// preset registers libsd's sceSdSetEffectMode writes (table copied from the disc's MODULES/LIBSD.IRX, 0x4e94:
// 0x44-byte records, the 32 registers dAPF1, dAPF2, vIIR, vCOMB1-4, vWALL, vAPF1-2, mLSAME, mRSAME, mLCOMB1,
// mRCOMB1, mLCOMB2, mRCOMB2, dLSAME, dRSAME, mLDIFF, mRDIFF, mLCOMB3, mRCOMB3, mLCOMB4, mRCOMB4, dLDIFF, dRDIFF,
// mLAPF1, mRAPF1, mLAPF2, mRAPF2, vLIN, vRIN; addresses in 8-byte units; work area sizes at 0x4e68)
const uint16_t kReverbPresets[10][32] = {
		{0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0001, 0x0001, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0001, 0x0001, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000},
		{0x007d, 0x005b, 0x6d80, 0x54b8, 0xbed0, 0x0000, 0x0000, 0xba80, 0x5800, 0x5300, 0x04d6, 0x0333, 0x03f0, 0x0227, 0x0374, 0x01ef, 0x0336, 0x01b7, 0x0335, 0x01b6, 0x0334, 0x01b5, 0x0334, 0x01b5, 0x0334, 0x01b5, 0x01b4, 0x0136, 0x00b8, 0x005c, 0x8000, 0x8000},
		{0x0033, 0x0025, 0x70f0, 0x4fa8, 0xbce0, 0x4410, 0xc0f0, 0x9c00, 0x5280, 0x4ec0, 0x03e4, 0x031b, 0x03a4, 0x02af, 0x0372, 0x0266, 0x031c, 0x025d, 0x025c, 0x018e, 0x022f, 0x0135, 0x01d2, 0x00b7, 0x018f, 0x00b5, 0x00b4, 0x0080, 0x004c, 0x0026, 0x8000, 0x8000},
		{0x00b1, 0x007f, 0x70f0, 0x4fa8, 0xbce0, 0x4510, 0xbef0, 0xb4c0, 0x5280, 0x4ec0, 0x0904, 0x076b, 0x0824, 0x065f, 0x07a2, 0x0616, 0x076c, 0x05ed, 0x05ec, 0x042e, 0x050f, 0x0305, 0x0462, 0x02b7, 0x042f, 0x0265, 0x0264, 0x01b2, 0x0100, 0x0080, 0x8000, 0x8000},
		{0x00e3, 0x00a9, 0x6f60, 0x4fa8, 0xbce0, 0x4510, 0xbef0, 0xa680, 0x5680, 0x52c0, 0x0dfb, 0x0b58, 0x0d09, 0x0a3c, 0x0bd9, 0x0973, 0x0b59, 0x08da, 0x08d9, 0x05e9, 0x07ec, 0x04b0, 0x06ef, 0x03d2, 0x05ea, 0x031d, 0x031c, 0x0238, 0x0154, 0x00aa, 0x8000, 0x8000},
		{0x01a5, 0x0139, 0x6000, 0x5000, 0x4c00, 0xb800, 0xbc00, 0xc000, 0x6000, 0x5c00, 0x15ba, 0x11bb, 0x14c2, 0x10bd, 0x11bc, 0x0dc1, 0x11c0, 0x0dc3, 0x0dc0, 0x09c1, 0x0bc4, 0x07c1, 0x0a00, 0x06cd, 0x09c2, 0x05c1, 0x05c0, 0x041a, 0x0274, 0x013a, 0x8000, 0x8000},
		{0x033d, 0x0231, 0x7e00, 0x5000, 0xb400, 0xb000, 0x4c00, 0xb000, 0x6000, 0x5400, 0x1ed6, 0x1a31, 0x1d14, 0x183b, 0x1bc2, 0x16b2, 0x1a32, 0x15ef, 0x15ee, 0x1055, 0x1334, 0x0f2d, 0x11f6, 0x0c5d, 0x1056, 0x0ae1, 0x0ae0, 0x07a2, 0x0464, 0x0232, 0x8000, 0x8000},
		{0x0003, 0x0003, 0x7fff, 0x7fff, 0x0000, 0x0000, 0x0000, 0x8100, 0x0000, 0x0000, 0x1ffd, 0x0ffd, 0x1009, 0x0009, 0x0000, 0x0000, 0x1009, 0x0009, 0x1fff, 0x1fff, 0x1ffe, 0x1ffe, 0x1ffe, 0x1ffe, 0x1ffe, 0x1ffe, 0x1008, 0x1004, 0x0008, 0x0004, 0x8000, 0x8000},
		{0x0003, 0x0003, 0x7fff, 0x7fff, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x1ffd, 0x0ffd, 0x1009, 0x0009, 0x0000, 0x0000, 0x1009, 0x0009, 0x1fff, 0x1fff, 0x1ffe, 0x1ffe, 0x1ffe, 0x1ffe, 0x1ffe, 0x1ffe, 0x1008, 0x1004, 0x0008, 0x0004, 0x8000, 0x8000},
		{0x0017, 0x0013, 0x70f0, 0x4fa8, 0xbce0, 0x4510, 0xbef0, 0x8500, 0x5f80, 0x54c0, 0x0371, 0x02af, 0x02e5, 0x01df, 0x02b0, 0x01d7, 0x0358, 0x026a, 0x01d6, 0x011e, 0x012d, 0x00b1, 0x011f, 0x0059, 0x01a0, 0x00e3, 0x0058, 0x0040, 0x0028, 0x0014, 0x8000, 0x8000},
};
const uint32_t kReverbSizes[10] = {0x2, 0x4d8, 0x3e8, 0x908, 0xdfc, 0x15bc, 0x1ed8, 0x3008, 0x3008, 0x780};   // 8-byte units
enum { dAPF1, dAPF2, vIIR, vCOMB1, vCOMB2, vCOMB3, vCOMB4, vWALL, vAPF1, vAPF2, mLSAME, mRSAME, mLCOMB1, mRCOMB1, mLCOMB2,
	mRCOMB2, dLSAME, dRSAME, mLDIFF, mRDIFF, mLCOMB3, mRCOMB3, mLCOMB4, mRCOMB4, dLDIFF, dRDIFF, mLAPF1, mRAPF1, mLAPF2,
	mRAPF2, vLIN, vRIN };

inline void ram_w16(uint32_t wordAddr, int16_t v) {
	uint32_t a = (wordAddr & 0xfffff) * 2;
	g_ram[a] = (uint8_t)v;
	g_ram[a + 1] = (uint8_t)((uint16_t)v >> 8);
}
// halfword address of a work-area offset in halfwords, wrapping inside [rvBase, rvEnd]
inline uint32_t rv_addr(const Core &k, int32_t off) {
	const int64_t size = (int64_t)k.rvEnd - k.rvBase + 1;
	int64_t a = ((int64_t)k.rvPos - k.rvBase + off) % size;
	if (a < 0) a += size;
	return k.rvBase + (uint32_t)a;
}
inline int32_t rv_rd(const Core &k, int reg, int extra = 0) { return (int16_t)ram16(rv_addr(k, (int32_t)k.rv[reg] * 4 + extra)); }
inline void rv_wr(const Core &k, int reg, int32_t v) { ram_w16(rv_addr(k, (int32_t)k.rv[reg] * 4), (int16_t)clamp16(v)); }
inline int32_t mul(int32_t a, int reg_or_coef) { return a * (int16_t)reg_or_coef >> 15; }

void reverb(Core &k, int32_t inL, int32_t inR) {
	// two 48 kHz samples per reverb tick: the input is their average, the output held
	k.rvInL += inL;
	k.rvInR += inR;
	k.rvTick = !k.rvTick;
	if (k.rvTick) return;
	const int32_t lin = mul(k.rvInL >> 1, k.rv[vLIN]), rin = mul(k.rvInR >> 1, k.rv[vRIN]);
	k.rvInL = k.rvInR = 0;
	if (k.rvMode == 0 || !k.effect || k.rvEnd <= k.rvBase) { k.rvOutL = k.rvOutR = 0; return; }
	const int16_t *v = (const int16_t *)k.rv;
	// same side reflection
	int32_t ls1 = rv_rd(k, mLSAME, -1), rs1 = rv_rd(k, mRSAME, -1);
	rv_wr(k, mLSAME, mul(lin + mul(rv_rd(k, dLSAME), v[vWALL]) - ls1, v[vIIR]) + ls1);
	rv_wr(k, mRSAME, mul(rin + mul(rv_rd(k, dRSAME), v[vWALL]) - rs1, v[vIIR]) + rs1);
	// different side reflection
	int32_t ld1 = rv_rd(k, mLDIFF, -1), rd1 = rv_rd(k, mRDIFF, -1);
	rv_wr(k, mLDIFF, mul(lin + mul(rv_rd(k, dRDIFF), v[vWALL]) - ld1, v[vIIR]) + ld1);
	rv_wr(k, mRDIFF, mul(rin + mul(rv_rd(k, dLDIFF), v[vWALL]) - rd1, v[vIIR]) + rd1);
	// early echo (combs)
	int32_t lout = mul(rv_rd(k, mLCOMB1), v[vCOMB1]) + mul(rv_rd(k, mLCOMB2), v[vCOMB2]) + mul(rv_rd(k, mLCOMB3), v[vCOMB3]) +
			mul(rv_rd(k, mLCOMB4), v[vCOMB4]);
	int32_t rout = mul(rv_rd(k, mRCOMB1), v[vCOMB1]) + mul(rv_rd(k, mRCOMB2), v[vCOMB2]) + mul(rv_rd(k, mRCOMB3), v[vCOMB3]) +
			mul(rv_rd(k, mRCOMB4), v[vCOMB4]);
	// late reverb: two all-pass filters
	auto apf = [&](int32_t x, int mReg, int dReg, int vReg) {
		int32_t d = (int16_t)ram16(rv_addr(k, ((int32_t)k.rv[mReg] - (int32_t)k.rv[dReg]) * 4));
		x = clamp16(x - mul(d, v[vReg]));
		rv_wr(k, mReg, x);
		return clamp16(mul(x, v[vReg]) + d);
	};
	lout = apf(clamp16(lout), mLAPF1, dAPF1, vAPF1);
	rout = apf(clamp16(rout), mRAPF1, dAPF1, vAPF1);
	lout = apf(lout, mLAPF2, dAPF2, vAPF2);
	rout = apf(rout, mRAPF2, dAPF2, vAPF2);
	k.rvOutL = lout;
	k.rvOutR = rout;
	k.rvPos = k.rvPos + 1 > k.rvEnd ? k.rvBase : k.rvPos + 1;
}

void mix_core(int c, int32_t extL, int32_t extR, int32_t &outL, int32_t &outR) {
	Core &k = g_core[c];
	int32_t dryL = 0, dryR = 0, wetL = 0, wetR = 0, prev = 0;
	for (int i = 0; i < 24; i++) {
		int32_t s = voice_sample(k, i, prev);
		prev = s;
		Voice &v = k.v[i];
		if (!s) continue;
		int32_t l = apply(s, v.vol[0].level), r = apply(s, v.vol[1].level);
		if (k.vmixl >> i & 1) dryL += l;
		if (k.vmixr >> i & 1) dryR += r;
		if (k.vmixel >> i & 1) wetL += l;
		if (k.vmixer >> i & 1) wetR += r;
	}
	// MMIX: 0x800/0x400 voices dry L/R, 0x200/0x100 voices wet, 0x8/0x4 external dry, 0x2/0x1 external wet
	uint16_t m = k.mmix;
	int32_t L = 0, R = 0, inL = 0, inR = 0;
	if (m & 0x800) L += dryL;
	if (m & 0x400) R += dryR;
	if (m & 0x008) L += extL;
	if (m & 0x004) R += extR;
	if (m & 0x200) inL += wetL;
	if (m & 0x100) inR += wetR;
	if (m & 0x002) inL += extL;
	if (m & 0x001) inR += extR;
	reverb(k, clamp16(inL), clamp16(inR));
	L += apply(k.rvOutL, k.evol[0]);
	R += apply(k.rvOutR, k.evol[1]);
	outL = clamp16(L);
	outR = clamp16(R);
}

}  // namespace

uint8_t *ram() { return g_ram; }

void reset() {
	for (auto &k : g_core) k = Core{};
}

void set_irq_callback(void (*cb)(int)) { g_irq = cb; }

void set_param(uint32_t entry, uint32_t value) {
	Core &k = g_core[entry & 1];
	int vi = (entry >> 1) & 0x1f;
	uint32_t reg = (entry >> 8) & 0xff;
	uint16_t v16 = (uint16_t)value;
	if (reg <= 7 && vi >= 24) return;
	switch (reg) {
	case 0x00: k.v[vi].vol[0].write(v16); break;
	case 0x01: k.v[vi].vol[1].write(v16); break;
	case 0x02: k.v[vi].pitch = v16; break;
	case 0x03: k.v[vi].adsr1 = v16; break;
	case 0x04: k.v[vi].adsr2 = v16; break;
	case 0x05: k.v[vi].env = v16 & 0x7fff; break;
	case 0x06: case 0x07: break;   // VOLXL/R: read only
	case 0x08: k.mmix = v16; break;
	case 0x09: k.mvol[0].write(v16); break;
	case 0x0a: k.mvol[1].write(v16); break;
	case 0x0b: k.evol[0] = (int16_t)v16; break;
	case 0x0c: k.evol[1] = (int16_t)v16; break;
	case 0x0d: k.avol[0] = (int16_t)v16; break;
	case 0x0e: k.avol[1] = (int16_t)v16; break;
	case 0x0f: k.bvol[0] = (int16_t)v16; break;
	case 0x10: k.bvol[1] = (int16_t)v16; break;
	default:
		if (verbose()) fprintf(stderr, "dpl_pc: spu2 set_param 0x%x = 0x%x (ignored)\n", entry, value);
	}
}

uint32_t get_param(uint32_t entry) {
	Core &k = g_core[entry & 1];
	int vi = (entry >> 1) & 0x1f;
	uint32_t reg = (entry >> 8) & 0xff;
	if (reg <= 7 && vi >= 24) return 0;
	Voice &v = k.v[vi < 24 ? vi : 0];
	switch (reg) {
	case 0x00: return v.vol[0].reg;
	case 0x01: return v.vol[1].reg;
	case 0x02: return v.pitch;
	case 0x03: return v.adsr1;
	case 0x04: return v.adsr2;
	case 0x05: return (uint32_t)v.env;
	case 0x06: return (uint16_t)(v.vol[0].level >> 1 & 0x7fff);
	case 0x07: return (uint16_t)(v.vol[1].level >> 1 & 0x7fff);
	case 0x08: return k.mmix;
	case 0x09: return k.mvol[0].reg;
	case 0x0a: return k.mvol[1].reg;
	case 0x0b: return (uint16_t)k.evol[0];
	case 0x0c: return (uint16_t)k.evol[1];
	case 0x0d: return (uint16_t)k.avol[0];
	case 0x0e: return (uint16_t)k.avol[1];
	case 0x0f: return (uint16_t)k.bvol[0];
	case 0x10: return (uint16_t)k.bvol[1];
	case 0x11: return (uint16_t)(k.mvol[0].level >> 1 & 0x7fff);
	case 0x12: return (uint16_t)(k.mvol[1].level >> 1 & 0x7fff);
	}
	return 0;
}

void set_switch(uint32_t entry, uint32_t value) {
	Core &k = g_core[entry & 1];
	value &= 0xffffff;
	switch ((entry >> 8) & 0xff) {
	case 0x13: k.pmon = value & ~1u; break;
	case 0x14:
		k.non = value;
		if (value && verbose()) { static bool once; if (!once) { once = true; fprintf(stderr, "dpl_pc: spu2 noise voices 0x%x (played as ADPCM)\n", value); } }
		break;
	case 0x15: for (int i = 0; i < 24; i++) if (value >> i & 1) key_on(k, i); break;
	case 0x16: for (int i = 0; i < 24; i++) if (value >> i & 1) key_off(k, i); break;
	case 0x17: k.endx = 0; break;   // writing ENDX clears it
	case 0x18: k.vmixl = value; break;
	case 0x19: k.vmixel = value; break;
	case 0x1a: k.vmixr = value; break;
	case 0x1b: k.vmixer = value; break;
	default:
		if (verbose()) fprintf(stderr, "dpl_pc: spu2 set_switch 0x%x = 0x%x (ignored)\n", entry, value);
	}
}

uint32_t get_switch(uint32_t entry) {
	Core &k = g_core[entry & 1];
	switch ((entry >> 8) & 0xff) {
	case 0x13: return k.pmon;
	case 0x14: return k.non;
	case 0x15: case 0x16: return 0;
	case 0x17: return k.endx;
	case 0x18: return k.vmixl;
	case 0x19: return k.vmixel;
	case 0x1a: return k.vmixr;
	case 0x1b: return k.vmixer;
	}
	return 0;
}

void set_addr(uint32_t entry, uint32_t value) {
	Core &k = g_core[entry & 1];
	int vi = (entry >> 1) & 0x1f;
	uint32_t a = (value >> 1) & 0xfffff;
	switch ((entry >> 8) & 0xff) {
	case 0x1c: k.esa = a; break;
	case 0x1d: k.eea = a; break;
	case 0x1e: k.tsa = a; break;
	case 0x1f: k.irqa = a; break;
	case 0x20: if (vi < 24) k.v[vi].ssa = a; break;
	case 0x21: if (vi < 24) { k.v[vi].lsa = a; k.v[vi].lsaWritten = true; if (k.v[vi].phase != OFF) k.v[vi].lsaManual = true; } break;
	case 0x22: if (vi < 24) k.v[vi].nax = a; break;
	default:
		if (verbose()) fprintf(stderr, "dpl_pc: spu2 set_addr 0x%x = 0x%x (ignored)\n", entry, value);
	}
}

uint32_t get_addr(uint32_t entry) {
	Core &k = g_core[entry & 1];
	int vi = (entry >> 1) & 0x1f;
	switch ((entry >> 8) & 0xff) {
	case 0x1c: return k.esa << 1;
	case 0x1d: return k.eea << 1;
	case 0x1e: return k.tsa << 1;
	case 0x1f: return k.irqa << 1;
	case 0x20: return vi < 24 ? k.v[vi].ssa << 1 : 0;
	case 0x21: return vi < 24 ? k.v[vi].lsa << 1 : 0;
	case 0x22:   // NAX: the address the voice reads next (within the current block)
		if (vi >= 24) return 0;
		return (k.v[vi].phase == OFF ? k.v[vi].nax : k.v[vi].blockAddr + 1 + k.v[vi].pos / 4) << 1;
	}
	return 0;
}

void set_core_attr(uint32_t entry, uint32_t value) {
	Core &k = g_core[entry & 1];
	switch ((entry >> 1) & 0x7) {
	case 1: k.effect = value != 0; break;
	case 2:
		if (trace_kon()) fprintf(stderr, "dpl_pc: spu2 core %u IRQ enable %u (irqa 0x%x)\n", entry & 1, value, k.irqa << 1);
		k.irqEnable = value != 0;
		if (!value) k.irqLatched = false;
		break;
	case 3: k.mute = value != 0; break;
	case 4: k.noiseClk = value; break;
	case 5: break;   // SPDIF mode
	}
}

uint32_t get_core_attr(uint32_t entry) {
	Core &k = g_core[entry & 1];
	switch ((entry >> 1) & 0x7) {
	case 1: return k.effect;
	case 2: return k.irqEnable;
	case 3: return k.mute;
	case 4: return k.noiseClk;
	}
	return 0;
}

// sceSdSetEffectMode: preset registers, work area ending at the core's EEA, effect volume = depth
// (delay / feedback only matter for the echo and delay modes 7 and 8: their presets are used as they are)
void set_effect_mode(int core, uint32_t mode, int depthL, int depthR, int delay, int feedback) {
	Core &k = g_core[core & 1];
	mode &= 0xff;
	if (mode > 9) mode = 0;
	k.rvMode = (int)mode;
	memcpy(k.rv, kReverbPresets[mode], sizeof k.rv);
	// EEA: the end of the work area (libsd's default 0x1fffff for core 1, 0x1dffff for core 0)
	uint32_t end = k.eea ? k.eea : (core & 1 ? 0xfffff : 0xeffff);
	k.rvEnd = end;
	k.rvBase = end + 1 - kReverbSizes[mode] * 4;
	k.rvPos = k.rvBase;
	k.evol[0] = (int16_t)depthL;
	k.evol[1] = (int16_t)depthR;
	if (verbose()) fprintf(stderr, "dpl_pc: spu2 core %d reverb mode %u depth %d/%d delay %d feedback %d work 0x%x-0x%x\n", core, mode,
			depthL, depthR, delay, feedback, k.rvBase * 2, k.rvEnd * 2 + 1);
}
void set_effect_params(int core, int depthL, int depthR, int delay, int feedback) {
	Core &k = g_core[core & 1];
	k.evol[0] = (int16_t)depthL;
	k.evol[1] = (int16_t)depthR;
	if (verbose()) fprintf(stderr, "dpl_pc: spu2 core %d reverb depth %d/%d delay %d feedback %d\n", core, depthL, depthR, delay, feedback);
}

void mix(int16_t *out, int n) {
	for (int s = 0; s < n; s++) {
		int32_t l0, r0, l1, r1;
		mix_core(0, 0, 0, l0, r0);
		if (g_core[0].mute) l0 = r0 = 0;
		l0 = clamp16(apply(l0, g_core[0].mvol[0].level));
		r0 = clamp16(apply(r0, g_core[0].mvol[1].level));
		// core 0's output is core 1's external input (AVOL)
		mix_core(1, apply(l0, g_core[1].avol[0]), apply(r0, g_core[1].avol[1]), l1, r1);
		if (g_core[1].mute) l1 = r1 = 0;
		out[2 * s] = (int16_t)clamp16(apply(l1, g_core[1].mvol[0].level));
		out[2 * s + 1] = (int16_t)clamp16(apply(r1, g_core[1].mvol[1].level));
	}
}

}  // namespace spu2
