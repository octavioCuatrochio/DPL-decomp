// STATUS: PORTED
// bucket: platform   PS2 file: Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/trippy.cpp
// Bodies: python3 -I tools/agent.py body Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/trippy.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"

static void trSetAD(union A_D *ad, uint64 data, uint64 addr) {
	ad->_anon0.data = data;
	ad->_anon0.addr = addr;
}
static uint128 trTag(uint64 lo, uint64 hi) { return ((uint128)hi << 64) | (uint128)lo; }
static uint64 trSext(unsigned int v) { return (uint64)(int64_t)(int32_t)v; }
// cvt.w.s: truncate toward zero, saturate out of range
static int32_t trCvtW(float f) {
	if (f >= 2147483648.0f) return 0x7fffffff;
	if (f <= -2147483648.0f) return (int32_t)0x80000000u;
	if (f != f) return 0x7fffffff;
	return (int32_t)f;
}
// unsigned int -> float as the PS2 compiler emits it
static float trU2F(unsigned int v) {
	if ((int32_t)v >= 0) return (float)(int32_t)v;
	float f = (float)(int32_t)((v >> 1) | (v & 1));
	return f + f;
}
static uint64 trFloatBits(float f) { uint32_t v; memcpy(&v, &f, 4); return v; }

// 0x331640 TrippyPacket::init
void TrippyPacket::init(struct Rect &screenRect, float amount) {
	// locals in the PS2 build (incl. inlined callees):
	// uint64 tag;
	// uint64 low;
	// unsigned int i;
	// int u;
	// int v;
	// int x;
	// int y;
	// unsigned int p;
	// float angle;
	// float dx;
	// float dy;
	// MAreal x;
	// float result;
	// int128_t vec1;
	unsigned int width = screenWidth_g;
	unsigned int height = screenHeight_g;
	trSetAD(&scissor, (trSext(width - 1) << 16) | (trSext(height - 1) << 48), 0x40);
	trSetAD(&xyoffset, 0, 0x18);
	tag_m = trTag(0x1000000000008009ull, 0xe);
	trSetAD(&copy.texflush, 0, 0x3f);
	// copy: frame buffer -> texture buffer (bin 0x33)
	unsigned int textureBuffer = getTextureBufferAddress(0x33);
	trSetAD(&copy.frame, (uint64)(textureBuffer >> 11) | ((uint64)(screenWidth_g >> 6) << 16) | 0x2000000, 0x4c);
	unsigned int frameBuffer = getFrameBufferAddress();
	width = screenWidth_g;
	trSetAD(&copy.tex0, (uint64)(frameBuffer >> 6) | ((uint64)(width >> 6) << 14) | 0x28000000ull | 0x280000000ull
		| 0x800000000ull, 6);
	trSetAD(&copy.tex1, 0, 0x14);
	trSetAD(&copy.test, 0x31001, 0x47);
	trSetAD(&copy.dthe, 0, 0x45);
	trSetAD(&copy.prim, 0x116, 0);
	copy.spriteTag = trTag(0x4400000000008014ull, 0x5353);
	unsigned int width16 = width << 4;
	unsigned int height16 = screenHeight_g << 4;
	for (unsigned int k = 0; k < 20; k++) {
		unsigned int x0 = (k * width16) / 20, x1 = ((k + 1) * width16) / 20;
		copy.sprite[k].vertex[0].uv = (uint64)((x0 + 8) & 0xffff) | 0x80000;
		copy.sprite[k].vertex[0].xyz = (uint64)(x0 & 0xffff);
		copy.sprite[k].vertex[1].uv = (uint64)((x1 + 8) & 0xffff) | ((uint64)((height16 + 8) & 0xffff) << 16);
		copy.sprite[k].vertex[1].xyz = (uint64)(x1 & 0xffff) | ((uint64)(height16 & 0xffff) << 16);
	}
	// border: clear the texture buffer edge with a line strip
	border.tag = trTag(0x1000000000008012ull, 0xe);
	textureBuffer = getTextureBufferAddress(0x33);
	width = screenWidth_g;
	height = screenHeight_g;
	trSetAD(&border.frame, (uint64)(textureBuffer >> 11) | ((uint64)(width >> 6) << 16) | 0x2000000, 0x4c);
	trSetAD(&border.test, 0x31001, 0x47);
	trSetAD(&border.dthe, 0, 0x45);
	trSetAD(&border.prim, 0x102, 0);
	uint64 one = trFloatBits(1.0f) << 32;
	trSetAD(&border.rgba, one | 0x80000000u, 1);
	uint64 right = (uint64)(((width << 4) - 0x10) & 0xffff);
	uint64 bottom = (uint64)(((height << 4) - 0x10) & 0xffff) << 16;
	trSetAD(&border.lines[0], 0, 5);
	trSetAD(&border.lines[1], right, 5);
	trSetAD(&border.lines[2], right | bottom, 5);
	trSetAD(&border.lines[3], bottom, 5);
	trSetAD(&border.lines[4], 0, 5);
	// apply: three offset copies, one per colour channel
	trSetAD(&apply.texflush, 0, 0x3f);
	frameBuffer = getFrameBufferAddress();
	trSetAD(&apply.frame, (uint64)(frameBuffer >> 11) | ((uint64)(screenWidth_g >> 6) << 16), 0x4c);
	textureBuffer = getTextureBufferAddress(0x33);
	width = screenWidth_g;
	trSetAD(&apply.tex0, (uint64)(textureBuffer >> 6) | ((uint64)(width >> 6) << 14) | 0x200000 | 0x28000000ull
		| 0x280000000ull, 6);
	trSetAD(&apply.tex1, 0x60, 0x14);
	trSetAD(&apply.clamp, (trSext(width - 1) << 14) | 0xa | (trSext(screenHeight_g - 1) << 34), 8);
	trSetAD(&apply.test, 0x31001, 0x47);
	trSetAD(&apply.dthe, 0, 0x45);
	trSetAD(&apply.prim, 0x56, 0);
	uint64 alpha = (uint64)((int64_t)trCvtW(amount * 128.0f) << 24);
	trSetAD(&apply.pass[0].rgba, alpha | 0x80 | one, 1);
	trSetAD(&apply.pass[0].alpha, 0x44, 0x42);
	trSetAD(&apply.pass[1].rgba, alpha | 0x8000 | one, 1);
	trSetAD(&apply.pass[1].alpha, 0x48, 0x42);
	trSetAD(&apply.pass[2].rgba, alpha | 0x800000 | one, 1);
	trSetAD(&apply.pass[2].alpha, 0x48, 0x42);
	struct PS2Renderer *renderer = renderer_g;
	for (unsigned int i = 0; i < 3; i++) {
		float angle = trU2F(renderer->frameNumber_m) * trippySpeed_g[i];
		angle = angle * (1.0f / 30.0f);
		float sinAngle = vu0_sin(angle);
		float size = trippySize_g[i] * amount;
		float dx = size * sinAngle;
		float cosAngle = vu0_cos(angle);
		apply.pass[i].tag = trTag(0x1000000000008002ull, 0xe);
		unsigned int w = screenWidth_g;
		float dy = size * cosAngle;
		apply.pass[i].spriteTag = trTag(0x4400000000008014ull, 0x5252);
		unsigned int w16 = w << 4;
		for (unsigned int k = 0; k < 20; k++) {
			struct PackedUncolouredTexturedSpriteRegs &sprite = apply.pass[i].sprite[k];
			float u0 = (trU2F((k * w) / 20) + 0.5f + dx) * (1.0f / 1024.0f);
			float v0 = ((trU2F(screenRect.y0) + 0.5f) + dy) * (1.0f / 1024.0f);
			sprite.vertex[0].uv = trFloatBits(u0) | (trFloatBits(v0) << 32);
			sprite.vertex[0].xyz = (uint64)(((k * w16) / 20) & 0xffff) | ((uint64)((screenRect.y0 << 4) & 0xffff) << 16);
			float u1 = (trU2F(((k + 1) * w) / 20) + 0.5f + dx) * (1.0f / 1024.0f);
			float v1 = ((trU2F(screenRect.y1) + 0.5f) + dy) * (1.0f / 1024.0f);
			sprite.vertex[1].uv = trFloatBits(u1) | (trFloatBits(v1) << 32);
			sprite.vertex[1].xyz = (uint64)((((k + 1) * w16) / 20) & 0xffff) | ((uint64)((screenRect.y1 << 4) & 0xffff) << 16);
		}
	}
}

// 0x331e80 initTrippy
void initTrippy(struct Rect &screenRect, float amount) {
	auto *screenRect__p = &screenRect;
  ((TrippyPacket *)(&trippy_g))->TrippyPacket::init(*(screenRect__p), amount);
  return;
}

// 0x331ea8 getTrippyPacket
struct GifPacket *getTrippyPacket() {
  return (GifPacket *)&trippy_g;
}

// 0x331eb8 getTrippyPacketSize
unsigned int getTrippyPacketSize() {
  return 0xca;
}

