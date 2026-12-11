// STATUS: PORTED
// bucket: platform   PS2 file: Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/motionblur.cpp
// Bodies: python3 -I tools/agent.py body Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/motionblur.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

static void mbSetAD(union A_D *ad, uint64 data, uint64 addr) {
	ad->_anon0.data = data;
	ad->_anon0.addr = addr;
}
// cvt.w.s: truncate toward zero, saturate out of range
static int32_t mbCvtW(float f) {
	if (f >= 2147483648.0f) return 0x7fffffff;
	if (f <= -2147483648.0f) return (int32_t)0x80000000u;
	if (f != f) return 0x7fffffff;
	return (int32_t)f;
}
// a 32-bit register value as the 64-bit register holds it (sign-extended)
static uint64 mbSext(unsigned int v) { return (uint64)(int64_t)(int32_t)v; }

// 0x330828 MotionBlurPacket::init
void MotionBlurPacket::init(struct Rect screenRect, float amount) {
	// locals in the PS2 build (incl. inlined callees):
	// uint64 tag;
	// uint64 low;
	// unsigned int i;
	// int u;
	// int v;
	// GIF tag: NLOOP 0x74, EOP, NREG 1 (A+D)
	tag_m = ((uint128)0xe << 64) | (uint128)0x1000000000008074ull;
	mbSetAD(&scissor1, (mbSext(screenWidth_g - 1) << 16) | (mbSext(screenHeight_g - 1) << 48), 0x40);
	mbSetAD(&colclamp, 0, 0x46);
	mbSetAD(&clamp, 0, 8);
	mbSetAD(&xyoffset, 0, 0x18);
	mbSetAD(&tex1, 1, 0x14);
	mbSetAD(&dthe, 0, 0x45);
	mbSetAD(&texflush, 0, 0x3f);
	unsigned int frameBuffer = getFrameBufferAddress();
	mbSetAD(&frame, (uint64)(frameBuffer >> 11) | ((uint64)(displayWidth_g >> 6) << 16), 0x4c);
	unsigned int zBuffer = getZBufferAddress();
	mbSetAD(&zbuf, (uint64)((zBuffer >> 11) | 0x1000000), 0x4e);
	mbSetAD(&test, 0x31001, 0x47);
	unsigned int alphaFix = (unsigned int)mbCvtW(amount * 128.0f);
	mbSetAD(&alpha, ((uint64)alphaFix << 32) | 0x64, 0x42);
	unsigned int displayBuffer = getDisplayBufferAddress();
	mbSetAD(&tex0, (uint64)(displayBuffer >> 6) | ((uint64)(screenWidth_g >> 6) << 14) | 0xa00000ull | 0x28000000ull
		| 0x280000000ull | 0x400000000ull | 0x1000000000ull, 6);
	mbSetAD(&prim, 0x156, 0);
	uint64 rgbaq = (mbSext(motionBlurBias_g) << 24) | 0x808080ull | ((uint64)0x3f800000u << 32);
	unsigned int displayWidth16 = displayWidth_g << 4;
	unsigned int screenWidth16 = screenWidth_g << 4;
	for (unsigned int i = 0; i < 20; i++) {
		struct TexturedSpriteRegs &strip = sprite[i];
		mbSetAD(&strip.rgba, rgbaq, 1);
		unsigned int u0 = (i * displayWidth16) / 20 + 8;
		unsigned int x0 = (i * screenWidth16) / 20;
		unsigned int u1 = ((i + 1) * displayWidth16) / 20 + 8;
		unsigned int x1 = ((i + 1) * screenWidth16) / 20;
		mbSetAD(&strip.vertex[0].uv, (uint64)(u0 & 0xffff) | ((uint64)((screenRect.y0 * 16 + 8) & 0xffff) << 16), 3);
		mbSetAD(&strip.vertex[0].xyz, (uint64)(x0 & 0xffff) | ((uint64)((screenRect.y0 * 16) & 0xffff) << 16), 5);
		mbSetAD(&strip.vertex[1].uv, (uint64)(u1 & 0xffff) | ((uint64)((screenRect.y1 * 16 + 8) & 0xffff) << 16), 3);
		mbSetAD(&strip.vertex[1].xyz, (uint64)(x1 & 0xffff) | ((uint64)((screenRect.y1 * 16) & 0xffff) << 16), 5);
	}
	mbSetAD(&clampRestore, 0, 8);
	frameBuffer = getFrameBufferAddress();
	mbSetAD(&frameRestore, (uint64)(frameBuffer >> 11) | ((uint64)(screenWidth_g >> 6) << 16) | 0xa000000ull, 0x4c);
	unsigned int offsetX = (0x800 - (screenWidth_g >> 1)) << 4;
	unsigned int offsetY = (0x800 - (screenHeight_g >> 1)) << 4;
	mbSetAD(&xyoffsetRestore, mbSext(offsetX) | ((uint64)offsetY << 32), 0x18);
	motionBlurBias_g = 8 - motionBlurBias_g;
}

// 0x330c48 initMotionBlur
void initMotionBlur(unsigned int which, struct Rect &screenRect, float amount) {
	if (which == 1) motionBlurPacket_g.init(screenRect, amount);
}

// 0x330c98 getMotionBlurPacket
struct GifPacket *getMotionBlurPacket(unsigned int which) {
  return (GifPacket *)&motionBlurPacket_g;
}

