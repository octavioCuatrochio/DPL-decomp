// STATUS: PORTED
// bucket: platform   PS2 file: Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/fiddlez.cpp
// Bodies: python3 -I tools/agent.py body Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/fiddlez.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// one A+D GIF register write (data in the low 64 bits, register address in the high 64)
static void fzSetAD(union A_D *ad, uint64 data, uint64 addr) {
	ad->_anon0.data = data;
	ad->_anon0.addr = addr;
}
static uint64 fzFloatBits(float f) {
	uint32_t b;
	memcpy(&b, &f, 4);
	return b;
}

// 0x32e128 FiddleZ::init
void FiddleZ::init() {
	// locals in the PS2 build (incl. inlined callees):
	// uint64 tag;
	// uint64 low;
	// unsigned int i;
	unsigned int width = screenWidth_g;
	unsigned int height = screenHeight_g;
	// GIF tag: NLOOP 0xae, EOP, NREG 1, REGS = A+D
	this->tag_m = ((uint128)0xe << 64) | (uint128)0x10000000000080aeull;
	fzSetAD(&this->xyoffset, 0, 0x18);
	fzSetAD(&this->copyGToA.texflush, 0, 0x3f);
	uint64 scissor = ((uint64)(int64_t)(int32_t)(width - 1) << 16) | ((uint64)(int64_t)(int32_t)(height * 2 - 1) << 48);
	fzSetAD(&this->copyGToA.scissor, scissor, 0x40);
	unsigned int zbuf = getZBufferAddress();
	uint64 frame = (uint64)((zbuf >> 11) | ((width >> 6) << 16) | 0x2000000u) | 0x3fff00000000ull;
	fzSetAD(&this->copyGToA.frame, frame, 0x4c);
	fzSetAD(&this->copyGToA.dthe, 0, 0x45);
	fzSetAD(&this->copyGToA.fba, 0, 0x4a);
	fzSetAD(&this->copyGToA.test, 0x31001, 0x47);
	fzSetAD(&this->copyGToA.texa, 0x8000000000ull, 0x3b);
	unsigned int zbuf2 = getZBufferAddress();
	uint64 tex0 = (uint64)((zbuf2 >> 6) | ((width >> 6) << 14) | 0x3200000u | 0x28000000u) | 0x280000000ull | 0x400000000ull | 0x800000000ull;
	fzSetAD(&this->copyGToA.tex0, tex0, 0x06);
	fzSetAD(&this->copyGToA.tex1, 1, 0x14);
	fzSetAD(&this->copyGToA.prim, 0x16, 0x00);
	fzSetAD(&this->copyGToA.rgbaq, (fzFloatBits(1.0f) << 32) | 0x80808080ull, 0x01);
	// one 16-pixel-wide sprite per column strip; the PS2 writes width/16 of them (no bound on the 40-entry array)
	unsigned int strips = width >> 4;
	union A_D *regs = &this->copyGToA.sprite[0].vertex[0].uv;
	uint64 tTop = fzFloatBits(BITCAST(float, 0x3a000000u)) << 32;
	uint64 yBottom = (uint64)((height << 5) & 0xffff) << 16;
	for (unsigned int i = 0; i < strips; i++) {
		unsigned int u0 = i * 16, u1 = i * 16 + 8;
		float s0 = ((float)u0 + 0.5f) * BITCAST(float, 0x3a800000u);
		float s1 = ((float)u1 + 0.5f) * BITCAST(float, 0x3a800000u);
		float t1 = ((float)(height * 2) + 0.5f) * BITCAST(float, 0x3a800000u);
		union A_D *sp = regs + i * 4;
		fzSetAD(&sp[0], fzFloatBits(s0) | tTop, 2);
		fzSetAD(&sp[1], (uint64)((0x80 + 0x100 * i) & 0xffff), 5);
		fzSetAD(&sp[2], fzFloatBits(s1) | (fzFloatBits(t1) << 32), 2);
		fzSetAD(&sp[3], (uint64)((0x100 + 0x100 * i) & 0xffff) | yBottom, 5);
	}
	unsigned int fbuf = getFrameBufferAddress();
	fzSetAD(&this->frameRestore, (uint64)((fbuf >> 11) | ((width >> 6) << 16)), 0x4c);
	uint64 offX = (uint64)(int64_t)(int32_t)((0x800 - (width >> 1)) << 4);
	uint64 offY = (uint64)(uint32_t)((0x800 - (height >> 1)) << 4) << 32;
	fzSetAD(&this->xyoffsetRestore, offX | offY, 0x18);
}

// 0x32e530 initFiddleZ
void initFiddleZ() {
                    /* end of inlined section */
  ((FiddleZ *)(&fiddleZ_g))->init();
  return;
}

// 0x32e550 getFiddleZ
struct GifPacket *getFiddleZ() {
  return (GifPacket *)&fiddleZ_g;
}

