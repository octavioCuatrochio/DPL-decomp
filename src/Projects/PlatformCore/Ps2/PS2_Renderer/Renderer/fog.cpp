// STATUS: PORTED untested: 0x32eb60(initFog: mocked getFogClutPixmap buffer too small for the 1 KB CLUT write) | 0x32eb60 asm-reviewed line by line 2026-12-12
// bucket: platform   PS2 file: Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/fog.cpp
// Bodies: python3 -I tools/agent.py body Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/fog.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// one A+D GIF register write (data in the low 64 bits, register address in the high 64)
static void fogSetAD(union A_D *ad, uint64 data, uint64 addr) {
	ad->_anon0.data = data;
	ad->_anon0.addr = addr;
}
static uint64 fogFloatBits(float f) {
	uint32_t b;
	memcpy(&b, &f, 4);
	return b;
}
// cvt.w.s: truncate toward zero, saturate out of range
static int32_t fogCvtW(float f) {
	if (f >= 2147483648.0f) return 0x7fffffff;
	if (f <= -2147483648.0f) return (int32_t)0x80000000u;
	if (f != f) return 0x7fffffff;
	return (int32_t)f;
}
// CLUT index swizzle (CSM1): swap bits 3 and 4
static unsigned int fogClutIndex(unsigned int i) {
	return (i & 0xe7) | ((i & 0x8) << 1) | ((i & 0x10) >> 1);
}

// 0x32e560 FogPacket::init
void FogPacket::init(struct Rect &screenRect, struct MAv4 colour) {
	// locals in the PS2 build (incl. inlined callees):
	// uint64 tag;
	// uint64 low;
	// unsigned int i;
	// int v;
	unsigned int width = screenWidth_g;
	unsigned int height = screenHeight_g;
	// GIF tag: NLOOP 0xb9, EOP, NREG 1, REGS = A+D
	this->tag_m = ((uint128)0xe << 64) | (uint128)0x10000000000080b9ull;
	fogSetAD(&this->xyoffset, 0, 0x18);
	uint64 scissor = ((uint64)(int64_t)(int32_t)(width - 1) << 16) | ((uint64)height << 48);
	fogSetAD(&this->scissor, scissor, 0x40);
	unsigned int fbuf = getFrameBufferAddress();
	fogSetAD(&this->frame, (uint64)((fbuf >> 11) | ((displayWidth_g >> 6) << 16)), 0x4c);
	fogSetAD(&this->fog.texflush, 0, 0x3f);
	fogSetAD(&this->clearAlpha.test, 0x31001, 0x47);
	fogSetAD(&this->clearAlpha.alpha, 0x6a, 0x42);
	fogSetAD(&this->clearAlpha.prim, 0x146, 0x00);
	fogSetAD(&this->clearAlpha.rgba, (fogFloatBits(1.0f) << 32) | 0x8000, 0x01);
	// clear destination alpha: 20 full-height strips
	uint64 yFull = (uint64)((height << 4) & 0xffff) << 16;
	unsigned int width16 = width << 4;
	for (unsigned int i = 0; i < 20; i++) {
		unsigned int x0 = (i * width16) / 20;
		unsigned int x1 = ((i + 1) * width16) / 20;
		fogSetAD(&this->clearAlpha.sprite[i].vertex[0].xyz, (uint64)(x0 & 0xffff) | 0x1000000000ull, 5);
		fogSetAD(&this->clearAlpha.sprite[i].vertex[1].xyz, (uint64)(x1 & 0xffff) | yFull | 0x1000000000ull, 5);
	}
	unsigned int step = (width / 20) << 4;
	fogSetAD(&this->setAlpha.texflush, 0, 0x3f);
	fogSetAD(&this->setAlpha.test, 0x51001, 0x47);
	fogSetAD(&this->setAlpha.alpha, 0x45, 0x42);
	fogSetAD(&this->setAlpha.fba, 0, 0x4a);
	fogSetAD(&this->setAlpha.prim, 0x46, 0x00);
	fogSetAD(&this->setAlpha.rgba, (fogFloatBits(1.0f) << 32) | 0x80000000ull, 0x01);
	for (unsigned int i = 0; i < 20; i++) {
		unsigned int x0 = i * step, x1 = (i + 1) * step;
		uint64 y0 = (uint64)((screenRect.y0 << 4) & 0xffff) << 16;
		fogSetAD(&this->setAlpha.sprite[i].vertex[0].xyz, (uint64)(x0 & 0xffff) | y0 | 0x1000000000000ull, 5);
		uint64 y1 = (uint64)((screenRect.y1 << 4) & 0xffff) << 16;
		fogSetAD(&this->setAlpha.sprite[i].vertex[1].xyz, (uint64)(x1 & 0xffff) | y1 | 0x1000000000000ull, 5);
	}
	unsigned int fbuf2 = getFrameBufferAddress();
	fogSetAD(&this->fog.frame, (uint64)((fbuf2 >> 11) | ((screenWidth_g >> 6) << 16)) | 0xff00000000000000ull, 0x4c);
	unsigned int zbuf = getZBufferAddress();
	unsigned int texWidth = screenWidth_g >> 6;
	unsigned int clut = getFogClutAddr();
	uint64 tex0 = (uint64)(zbuf >> 6) | ((uint64)texWidth << 14) | 0x1b00000ull | 0x28000000ull | 0x280000000ull | 0x400000000ull |
	              0x800000000ull | ((uint64)(clut >> 6) << 37) | 0x2000000000000000ull;
	fogSetAD(&this->fog.tex0, tex0, 0x06);
	fogSetAD(&this->fog.test, 0x3f001, 0x47);
	fogSetAD(&this->fog.alpha, 0x44, 0x42);
	fogSetAD(&this->fog.dthe, 0, 0x45);
	fogSetAD(&this->fog.dimx, getDIMX(0x28), 0x44);
	fogSetAD(&this->fog.prim, 0x156, 0x00);
	fogSetAD(&this->fog.rgba, (fogFloatBits(1.0f) << 32) | 0xff000000ull, 0x01);
	for (unsigned int i = 0; i < 20; i++) {
		unsigned int x0 = i * step, x1 = (i + 1) * step;
		struct UncolouredTexturedSpriteRegs *sp = &this->fog.sprite[i];
		uint64 v0 = (uint64)(((screenRect.y0 << 4) + 8) & 0xffff) << 16;
		fogSetAD(&sp->vertex[0].uv, (uint64)((x0 + 8) & 0xffff) | v0, 3);
		uint64 y0 = (uint64)((screenRect.y0 << 4) & 0xffff) << 16;
		fogSetAD(&sp->vertex[0].xyz, (uint64)(x0 & 0xffff) | y0, 5);
		uint64 v1 = (uint64)(((screenRect.y1 << 4) + 8) & 0xffff) << 16;
		fogSetAD(&sp->vertex[1].uv, (uint64)((x1 + 8) & 0xffff) | v1, 3);
		uint64 y1 = (uint64)((screenRect.y1 << 4) & 0xffff) << 16;
		fogSetAD(&sp->vertex[1].xyz, (uint64)(x1 & 0xffff) | y1, 5);
	}
	uint64 offX = (uint64)(int64_t)(int32_t)((0x800 - (screenWidth_g >> 1)) << 4);
	uint64 offY = (uint64)(uint32_t)((0x800 - (screenHeight_g >> 1)) << 4) << 32;
	fogSetAD(&this->xyoffsetRestore, offX | offY, 0x18);
	fogSetAD(&this->testRestore, 0x5360d, 0x47);
	int64_t r = fogCvtW(AP_F4(colour.m_Vector)[0] * 255.0f);
	int64_t g = fogCvtW(AP_F4(colour.m_Vector)[1] * 255.0f);
	int64_t b = fogCvtW(AP_F4(colour.m_Vector)[2] * 255.0f);
	fogSetAD(&this->fogReg, (uint64)(r | (g << 8) | (b << 16)), 0x3d);
}

// 0x32eb60 initFog
void initFog(unsigned int which, struct FogParameters &parameters) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 *fogColour;
	// uint8 *fogAlpha;
	// unsigned int r;
	// unsigned int g;
	// unsigned int b;
	// uint32 c;
	// unsigned int nearDistance;
	// float nearValue;
	// float farValue;
	// unsigned int i;
	// int j;
	// int b;
	// float distance;
	uint8 *clut = getFogClutPixmap();
	uint8 *fogAlpha = clut + 3;
	unsigned int r = (unsigned int)fogCvtW(AP_F4(parameters.colour.m_Vector)[0] * 255.0f) & 0xff;
	unsigned int g = (unsigned int)fogCvtW(AP_F4(parameters.colour.m_Vector)[1] * 255.0f) & 0xff;
	unsigned int b = (unsigned int)fogCvtW(AP_F4(parameters.colour.m_Vector)[2] * 255.0f) & 0xff;
	uint32 c = r | (g << 8) | (b << 16);
	for (unsigned int i = 0; i < 0x100; i++) {
		memcpy(clut + i * 4, &c, 4);
	}
	fogAlpha[0] = 0;
	treeFogValues[0] = 0xff;
	for (unsigned int i = 1; i < parameters.farDistance; i++) {
		fogAlpha[fogClutIndex(i) * 4] = (uint8)parameters.farValue;
		treeFogValues[i] = (unsigned char)(0xff - (parameters.farValue << 1));
	}
	unsigned int nearDistance = (int)parameters.nearDistance < 0xfe ? parameters.nearDistance : 0xfe; // pminw (signed)
	float nearValue = (float)parameters.nearValue;
	float farValue = (float)parameters.farValue;
	unsigned int j = parameters.farDistance;
	if (!(nearDistance < j)) {
		do {
			unsigned int idx = fogClutIndex(j);
			float distance = (float)(j - parameters.farDistance) / ((float)parameters.nearDistance - (float)parameters.farDistance);
			float p = power(distance, parameters.gamma);
			unsigned int v = (unsigned int)fogCvtW(p * nearValue + (1.0f - p) * farValue) & 0xff;
			fogAlpha[idx * 4] = (uint8)v;
			treeFogValues[j] = (unsigned char)~(v << 1);
			j++;
		} while (!(nearDistance < j));
	}
	for (unsigned int k = nearDistance; k < 0x100; k++) {
		fogAlpha[fogClutIndex(k) * 4] = 0;
		treeFogValues[k] = 0xff;
	}
	fog.init(parameters.screenRect, parameters.colour);
}

// 0x32ef00 getFogPacket
struct GifPacket *getFogPacket(unsigned int which) {
  return (GifPacket *)&fog;
}

// 0x32ef10 getFogValue
uint64 getFogValue(float distance) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int middle;
  if (distance < 0.0f) {
    return 0xff00000000000000;
  }
  unsigned int middle = (unsigned int)fogCvtW(distance) >> 8;
  if (middle < 0x100) {
    return (uint64)treeFogValues[middle] << 0x38;
  }
  return 0xff00000000000000;
}

