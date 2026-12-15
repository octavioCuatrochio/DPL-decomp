// STATUS: PORTED untested: 0x3307b8(initFullScreenGlow: PS2 writes via the 0x30000000 uncached alias the tester cannot map) | asm-reviewed line by line 2026-12-12
// bucket: platform   PS2 file: Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/glow.cpp
// Bodies: python3 -I tools/agent.py body Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/glow.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

static void glSetAD(union A_D *ad, uint64 data, uint64 addr) {
	ad->_anon0.data = data;
	ad->_anon0.addr = addr;
}
static uint128 glTag(uint64 lo, uint64 hi) {
	return ((uint128)hi << 64) | (uint128)lo;
}
// cvt.w.s: truncate toward zero, saturate out of range
static int32_t glCvtW(float f) {
	if (f >= 2147483648.0f) return 0x7fffffff;
	if (f <= -2147483648.0f) return (int32_t)0x80000000u;
	if (f != f) return 0x7fffffff;
	return (int32_t)f;
}
// FRAME register: base pointer in 2048-word units, width in 64-pixel units
static uint64 glFrame(unsigned int address, unsigned int width) {
	return (uint64)(address >> 11) | ((uint64)((width + 0x3f) >> 6) << 16);
}
// TEX0 (PSMCT32, 32x32-ish, RGBA, modulate) for a buffer with width in 64-pixel units
static const uint64 glTex0Bits = 0x28000000ull | 0x280000000ull | 0x400000000ull | 0x800000000ull;
static uint64 glTex0(unsigned int address, unsigned int tbw) {
	return (uint64)(address >> 6) | ((uint64)tbw << 14) | glTex0Bits;
}
// CLAMP: region clamp to [0, width-1] x [0, height-1]
static uint64 glClamp(unsigned int width, unsigned int height) {
	return ((uint64)(int64_t)(int32_t)(width - 1) << 14) | 10 | ((uint64)(int64_t)(int32_t)(height - 1) << 34);
}
// page count rounded up (signed, as the PS2 code divides)
static int glPages(unsigned int size, int round) {
	int n = (int)(size + round - 1) / round;
	return n > 1 ? n : 1;
}

// 0x32ef78 FullScreenGlowPacket::init
void FullScreenGlowPacket::init(struct Rect screenRect, float *amount) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int copySourceStripWidth;
	// unsigned int copyDestStripWidth;
	// uint64 tag;
	// uint64 low;
	// int result;
	// int v;
	// unsigned int p;
	// int redT;
	// int greenT;
	// int blueT;
	// int r;
	// int g;
	// int b;
	// float q;
	// unsigned int blurPass;
	// float radius;
	// unsigned int xOffset;
	// unsigned int yOffset;
	// float result;
	// int128_t vec1;
	// int y;
	unsigned int screenW = screenWidth_g;
	this->tag_m = glTag(0x100000000000800cull, 0xe);
	glSetAD(&this->scissor, ((uint64)(int64_t)(int32_t)(screenW - 1) << 16) | ((uint64)(screenHeight_g - 1) << 48), 0x40);
	glSetAD(&this->xyoffset, 0, 0x18);
	glSetAD(&this->colclamp, 1, 0x46);
	glSetAD(&this->clamp, 0, 8);
	glSetAD(&this->tex1, 0x60, 0x14);
	glSetAD(&this->dthe, 0, 0x45);
	glSetAD(&this->test, 0x33001, 0x47);
	bufferWidth[0] = screenW >> 2;
	bufferHeight[0] = (screenRect.y1 - screenRect.y0) >> 2;
	unsigned int base = getTextureBufferAddress(0);
	unsigned int w0 = bufferWidth[0], h0 = bufferHeight[0];
	unsigned int w2 = w0 >> 1, h2 = h0 >> 1, w4 = w0 >> 2, h4 = h0 >> 2;
	unsigned int size0 = (unsigned int)(glPages(w0, 64) * glPages(h0, 32)) << 11;
	unsigned int size2 = (unsigned int)(glPages(w2, 64) * glPages(h2, 32)) << 11;
	unsigned int size4 = (unsigned int)(glPages(w4, 64) * glPages(h4, 32)) << 11;
	bufferAddr[0] = base;
	bufferAddr[1] = base + size0;
	bufferAddr[2] = bufferAddr[1] + size0;
	bufferAddr[3] = bufferAddr[2] + size2;
	bufferAddr[4] = bufferAddr[3] + size2;
	bufferAddr[5] = bufferAddr[4] + size4;
	bufferWidth[1] = w0;
	bufferHeight[1] = h0;
	bufferWidth[2] = bufferWidth[3] = w2;
	bufferHeight[2] = bufferHeight[3] = h2;
	bufferWidth[4] = bufferWidth[5] = w4;
	bufferHeight[4] = bufferHeight[5] = h4;
	// shrink the screen into buffer 1
	glSetAD(&this->shrink.texflush, 0, 0x3f);
	glSetAD(&this->shrink.frame, (uint64)(bufferAddr[1] >> 11) | ((uint64)((bufferWidth[1] + 0x1f) >> 5) << 16), 0x4c);
	uint64 tex0;
	if (glowPrevScreen_g) {
		unsigned int display = getDisplayBufferAddress();
		tex0 = (uint64)(display >> 6) | ((uint64)(screenWidth_g >> 6) << 14) | 0xa00000ull | glTex0Bits;
	} else {
		unsigned int frame = getFrameBufferAddress();
		tex0 = (uint64)(frame >> 6) | ((uint64)(screenWidth_g >> 6) << 14) | glTex0Bits;
	}
	glSetAD(&this->shrink.tex0, tex0, 6);
	unsigned int screenStrip = screenWidth_g / 10;
	unsigned int shrinkStrip = bufferWidth[1] / 10;
	glSetAD(&this->shrink.clamp, glClamp(screenWidth_g, screenHeight_g), 8);
	glSetAD(&this->shrink.prim, 0x116, 0);
	this->shrink.spriteTag = glTag(0x440000000000800aull, 0x5353);
	{
		unsigned int du = screenStrip << 4, dx = shrinkStrip << 5;
		for (unsigned int i = 0; i < 10; i++) {
			struct PackedUncolouredTexturedSpriteRegs &sp = this->shrink.sprite[i];
			sp.vertex[0].uv = (uint64)((0x20 + i * du) & 0xffff) | ((uint64)(((screenRect.y0 << 4) + 0x20) & 0xffff) << 16);
			sp.vertex[0].xyz = (uint64)((i * dx) & 0xffff);
			sp.vertex[1].uv = (uint64)((0x20 + du + i * du) & 0xffff) | ((uint64)(((screenRect.y1 << 4) + 0x20) & 0xffff) << 16);
			sp.vertex[1].xyz = (uint64)(((i + 1) * dx) & 0xffff) | ((uint64)((bufferHeight[1] << 5) & 0xffff) << 16);
		}
	}
	const uint64 one = (uint64)0x3f800000u << 32; // 1.0f in the Q half of RGBAQ
	for (unsigned int pass = 0; pass < 3; pass++) {
		struct Pass &ps = this->pass[pass];
		unsigned int src = pass * 2;      // buffer this pass reads its threshold into
		unsigned int dst = pass * 2 + 1;  // buffer the blur writes into
		ps.copy.tag = glTag(0x1000000000008005ull, 0xe);
		glSetAD(&ps.copy.texflush, 0, 0x3f);
		glSetAD(&ps.copy.frame, glFrame(bufferAddr[src], bufferWidth[src]), 0x4c);
		if (pass == 0) {
			glSetAD(&ps.copy.tex0, glTex0(bufferAddr[1], bufferWidth[1] >> 5), 6);
			glSetAD(&ps.copy.clamp,
			        ((uint64)(int64_t)(int32_t)(bufferWidth[1] * 2 - 1) << 14) | 10 |
			            ((uint64)(int64_t)(int32_t)(bufferHeight[1] * 2 - 1) << 34),
			        8);
		} else {
			unsigned int prev = src - 1;
			glSetAD(&ps.copy.tex0, glTex0(bufferAddr[prev], (bufferWidth[prev] + 0x3f) >> 6), 6);
			glSetAD(&ps.copy.clamp, glClamp(bufferWidth[prev], bufferHeight[prev]), 8);
		}
		glSetAD(&ps.copy.prim, 0x116, 0);
		ps.copy.spriteTag = glTag(0x440000000000800aull, 0x5353);
		unsigned int dx = (bufferWidth[src] / 10) << 4;
		if (pass == 0) {
			unsigned int du = (bufferWidth[1] / 10) << 5;
			for (unsigned int i = 0; i < 10; i++) {
				struct PackedUncolouredTexturedSpriteRegs &sp = ps.copy.sprite[i];
				sp.vertex[0].uv = (uint64)((0x10 + i * du) & 0xffff) | 0x100000;
				sp.vertex[0].xyz = (uint64)((i * dx) & 0xffff);
				sp.vertex[1].uv = (uint64)((0x10 + du + i * du) & 0xffff) | ((uint64)((bufferHeight[1] * 0x20 + 0x10) & 0xffff) << 16);
				sp.vertex[1].xyz = (uint64)(((i + 1) * dx) & 0xffff) | ((uint64)((bufferHeight[0] << 4) & 0xffff) << 16);
			}
		} else {
			unsigned int prev = src - 1;
			unsigned int du = (bufferWidth[prev] / 10) << 4;
			for (unsigned int i = 0; i < 10; i++) {
				struct PackedUncolouredTexturedSpriteRegs &sp = ps.copy.sprite[i];
				sp.vertex[0].uv = (uint64)((0x10 + i * du) & 0xffff) | 0x100000;
				sp.vertex[0].xyz = (uint64)((i * dx) & 0xffff);
				sp.vertex[1].uv = (uint64)((0x10 + du + i * du) & 0xffff) | ((uint64)((bufferHeight[prev] * 0x10 + 0x10) & 0xffff) << 16);
				sp.vertex[1].xyz = (uint64)(((i + 1) * dx) & 0xffff) | ((uint64)((bufferHeight[src] << 4) & 0xffff) << 16);
			}
		}
		// subtract the colour threshold
		float green = glowGreenThreshold_g[pass] * 255.0f;
		float blue = glowBlueThreshold_g[pass] * 255.0f;
		float red = glowRedThreshold_g[pass] * 255.0f;
		ps.applyThreshold.tag = glTag(0x1000000000008005ull, 0xe);
		glSetAD(&ps.applyThreshold.texflush, 0, 0x3f);
		glSetAD(&ps.applyThreshold.frame, glFrame(bufferAddr[src], bufferWidth[src]), 0x4c);
		int64_t r = glCvtW(red), g = glCvtW(green), b = glCvtW(blue);
		glSetAD(&ps.applyThreshold.alpha, 0x8000000062ull, 0x42);
		glSetAD(&ps.applyThreshold.prim, 0x146, 0);
		glSetAD(&ps.applyThreshold.rgba,
		        (uint64)r | ((uint64)g << 8) | ((uint64)b << 16) | 0x80000000ull | one, 1);
		ps.applyThreshold.spriteTag = glTag(0x240000000000800aull, 0x55);
		for (unsigned int i = 0; i < 10; i++) {
			ps.applyThreshold.sprite[i].vertex[0].xyz = (uint64)((i * dx) & 0xffff);
			ps.applyThreshold.sprite[i].vertex[1].xyz =
			    (uint64)(((i + 1) * dx) & 0xffff) | ((uint64)((bufferHeight[src] << 4) & 0xffff) << 16);
		}
		// clear the blur target
		ps.clear.tag = glTag(0x1000000000008003ull, 0xe);
		unsigned int cx = (bufferWidth[dst] / 10) << 4;
		glSetAD(&ps.clear.frame, glFrame(bufferAddr[dst], bufferWidth[dst]), 0x4c);
		glSetAD(&ps.clear.prim, 0x106, 0);
		glSetAD(&ps.clear.rgba, one, 1);
		ps.clear.spriteTag = glTag(0x240000000000800aull, 0x55);
		for (unsigned int i = 0; i < 10; i++) {
			ps.clear.sprite[i].vertex[0].xyz = (uint64)((i * cx) & 0xffff);
			ps.clear.sprite[i].vertex[1].xyz =
			    (uint64)(((i + 1) * cx) & 0xffff) | ((uint64)((bufferHeight[dst] << 4) & 0xffff) << 16);
		}
		ps.tag = glTag(0x1000000000008001ull, 0xe);
		glSetAD(&ps.preBlurXyoffset, 0x40000000400ull, 0x18);
		unsigned int numPasses = numGlowBlurPasses;
		if (numPasses != 0) {
			unsigned int du = (bufferWidth[src] / 10) << 4;
			unsigned int bx = (bufferWidth[dst] / 10) << 4;
			uint64 alpha = ((uint64)glowBlurAmount << 32) | 0x68;
			float radius = glowRingRadius;
			unsigned int blurPass = 0;
			do {
				struct Blur &bl = ps.blur[blurPass];
				bl.tag = glTag(0x1000000000008006ull, 0xe);
				glSetAD(&bl.texflush, 0, 0x3f);
				glSetAD(&bl.frame, glFrame(bufferAddr[dst], bufferWidth[dst]), 0x4c);
				glSetAD(&bl.alpha, alpha, 0x42);
				glSetAD(&bl.tex0, glTex0(bufferAddr[src], (bufferWidth[src] + 0x3f) >> 6), 6);
				glSetAD(&bl.clamp, glClamp(bufferWidth[src], bufferHeight[src]), 8);
				glSetAD(&bl.prim, 0x156, 0);
				float angle = ((float)blurPass + (float)blurPass) * BITCAST(float, 0x40490fdbu) / (float)numPasses;
				unsigned int xOffset = (unsigned int)glCvtW(radius * (vu0_sin(angle) * 16.0f)) + 0x400;
				float angle2 = ((float)blurPass + (float)blurPass) * BITCAST(float, 0x40490fdbu) / (float)numPasses;
				unsigned int yOffset = (unsigned int)glCvtW(radius * (vu0_cos(angle2) * 16.0f)) + 0x400;
				bl.spriteTag = glTag(0x440000000000800aull, 0x5353);
				for (unsigned int i = 0; i < 10; i++) {
					struct PackedUncolouredTexturedSpriteRegs &sp = bl.sprite[i];
					sp.vertex[0].uv = (uint64)((8 + i * du) & 0xffff) | 0x80000;
					sp.vertex[0].xyz = (uint64)((xOffset + i * bx) & 0xffff) | ((uint64)(yOffset & 0xffff) << 16);
					sp.vertex[1].uv = (uint64)((8 + du + i * du) & 0xffff) | ((uint64)((bufferHeight[src] * 0x10 + 8) & 0xffff) << 16);
					sp.vertex[1].xyz = (uint64)((xOffset + bx + i * bx) & 0xffff) |
					                   ((uint64)((bufferHeight[dst] * 0x10 + yOffset) & 0xffff) << 16);
				}
				blurPass++;
			} while (blurPass < numPasses);
		}
		ps.postBlurTag = glTag(0x1000000000008001ull, 0xe);
		glSetAD(&ps.postBlurXyoffset, 0, 0x18);
		// add the blurred glow onto the previous level (the screen for the last pass)
		struct Apply &ap = this->apply[pass];
		ap.tag = glTag(0x1000000000008007ull, 0xe);
		glSetAD(&ap.texflush, 0, 0x3f);
		if (pass == 2) {
			unsigned int frame = getFrameBufferAddress();
			glSetAD(&ap.frame, (uint64)(frame >> 11) | ((uint64)(displayWidth_g >> 6) << 16), 0x4c);
		} else {
			unsigned int target = (1 - pass) * 2 + 1;
			glSetAD(&ap.frame, glFrame(bufferAddr[target], bufferWidth[target]), 0x4c);
		}
		unsigned int from = (2 - pass) * 2 + 1;
		int32_t strength = glCvtW(amount[pass] * 128.0f);
		glSetAD(&ap.alpha, ((uint64)(uint32_t)strength << 32) | 0x68, 0x42);
		glSetAD(&ap.tex0, glTex0(bufferAddr[from], (bufferWidth[from] + 0x3f) >> 6), 6);
		glSetAD(&ap.tex1, 0x60, 0x14);
		glSetAD(&ap.clamp, glClamp(bufferWidth[from], bufferHeight[from]), 8);
		glSetAD(&ap.prim, 0x156, 0);
		ap.spriteTag = glTag(0x4400000000008014ull, 0x5353);
		unsigned int su = (bufferWidth[from] / 20) << 4;
		if (pass == 2) {
			unsigned int ax = (screenWidth_g / 20) << 4;
			for (unsigned int i = 0; i < 20; i++) {
				struct PackedUncolouredTexturedSpriteRegs &sp = ap.sprite[i];
				sp.vertex[0].xyz = (uint64)((i * ax) & 0xffff) | ((uint64)((screenRect.y0 << 4) & 0xffff) << 16);
				sp.vertex[1].xyz = (uint64)(((i + 1) * ax) & 0xffff) | ((uint64)((screenRect.y1 << 4) & 0xffff) << 16);
				sp.vertex[0].uv = (uint64)((2 + i * su) & 0xffff) | 0x20000;
				sp.vertex[1].uv = (uint64)((2 + su + i * su) & 0xffff) | ((uint64)((bufferHeight[1] * 0x10 + 2) & 0xffff) << 16);
			}
		} else {
			unsigned int target = (1 - pass) * 2 + 1;
			unsigned int ax = (bufferWidth[target] / 20) << 4;
			for (unsigned int i = 0; i < 20; i++) {
				struct PackedUncolouredTexturedSpriteRegs &sp = ap.sprite[i];
				sp.vertex[0].xyz = (uint64)((i * ax) & 0xffff);
				sp.vertex[1].xyz = (uint64)(((i + 1) * ax) & 0xffff) | ((uint64)((bufferHeight[target] << 4) & 0xffff) << 16);
				sp.vertex[0].uv = (uint64)((4 + i * su) & 0xffff) | 0x40000;
				sp.vertex[1].uv = (uint64)((4 + su + i * su) & 0xffff) | ((uint64)((bufferHeight[from] * 0x10 + 4) & 0xffff) << 16);
			}
		}
	}
	glSetAD(&this->clampRestore, 0, 8);
	this->restoreTag = glTag(0x1000000000008003ull, 0xe);
	unsigned int frame = getFrameBufferAddress();
	glSetAD(&this->frameRestore, (uint64)(frame >> 11) | ((uint64)(screenWidth_g >> 6) << 16), 0x4c);
	uint32_t offX = (0x800 - (screenWidth_g >> 1)) << 4;
	uint32_t offY = (0x800 - (screenHeight_g >> 1)) << 4;
	glSetAD(&this->xyoffsetRestore, (uint64)(int64_t)(int32_t)offX | ((uint64)offY << 32), 0x18);
}

// 0x3307b8 initFullScreenGlow
void initFullScreenGlow(unsigned int which, struct Rect &screenRect, float amount) {
	glowAmount_g[2] = amount;
	// the PS2 writes through the uncached-accelerated alias (| 0x30000000) of the packet
	fullScreenGlowPacket_g.init(screenRect, glowAmount_g);
}

// 0x330810 getFullScreenGlowPacket
struct GifPacket *getFullScreenGlowPacket(unsigned int which) {
  return (GifPacket *)&fullScreenGlowPacket_g;
}

// 0x330820 getGlowPacketSize
unsigned int getGlowPacketSize() {
  return 0x31a;
}

