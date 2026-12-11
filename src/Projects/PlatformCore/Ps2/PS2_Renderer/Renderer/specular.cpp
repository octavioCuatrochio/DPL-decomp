// STATUS: PORTED untested: 0x3311c8(update: random viewport/this pointers crash the PS2 side; reviewed twice against asm)
// bucket: platform   PS2 file: Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/specular.cpp
// Bodies: python3 -I tools/agent.py body Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/specular.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

static void spSetAD(union A_D *ad, uint64 data, uint64 addr) {
	ad->_anon0.data = data;
	ad->_anon0.addr = addr;
}
static uint128 spTag(uint64 lo, uint64 hi) { return ((uint128)hi << 64) | (uint128)lo; }
static uint64 spSext(unsigned int v) { return (uint64)(int64_t)(int32_t)v; }
// cvt.w.s / vftoi0: truncate toward zero, saturate out of range
static int32_t spCvtW(float f) {
	if (f >= 2147483648.0f) return 0x7fffffff;
	if (f <= -2147483648.0f) return (int32_t)0x80000000u;
	if (f != f) return 0x7fffffff;
	return (int32_t)f;
}
// unsigned int -> float as the PS2 compiler emits it (halve, convert, double when the top bit is set)
static float spU2F(unsigned int v) {
	if ((int32_t)v >= 0) return (float)(int32_t)v;
	float f = (float)(int32_t)((v >> 1) | (v & 1));
	return f + f;
}
static uint64 spFloatBits(float f) { uint32_t v; memcpy(&v, &f, 4); return v; }

// 0x330ca8 PreRoadPacket::init
void PreRoadPacket::init() {
	// locals in the PS2 build (incl. inlined callees):
	// uint64 tag;
	// uint64 low;
	// unsigned int i;
	tag_m = spTag(0x1000000000008007ull, 0xe);
	unsigned int lighting = getLightingBufferAddress();
	unsigned int width = screenWidth_g;
	unsigned int height = screenHeight_g;
	spSetAD(&frame_m, (uint64)(lighting >> 11) | ((uint64)(width >> 6) << 16) | 0xa000000 | 0xffffff00000000ull, 0x4c);
	spSetAD(&test_m, 0x33001, 0x47);
	spSetAD(&scissor_m, (spSext(width - 1) << 16) | (spSext(height - 1) << 48), 0x40);
	spSetAD(&xyoffset_m, 0, 0x18);
	spSetAD(&dthe_m, 0, 0x45);
	spSetAD(&rgba_m, (spFloatBits(1.0f) << 32) | 0x80000000u, 1);
	spSetAD(&prim_m, 6, 0);
	spriteTag_m = spTag(0x1400000000008028ull, 5);
	unsigned int width16 = width << 4;
	uint64 bottom = (uint64)((height << 4) & 0xffff) << 16;
	for (unsigned int i = 0; i < 20; i++) {
		xyz2[i * 2] = (uint64)(((i * width16) / 20) & 0xffff);
		xyz2[i * 2 + 1] = (uint64)((((i + 1) * width16) / 20) & 0xffff) | bottom;
	}
}

// 0x330e60 SpecularPacket::init
void SpecularPacket::init(struct PS2Viewport *viewport) {
	// locals in the PS2 build (incl. inlined callees):
	// float blockHeight;
	// uint64 tag;
	// uint64 low;
	// unsigned int x;
	// unsigned int y;
	// unsigned int dx;
	tag_m = spTag(0x1000000000008008ull, 0xe);
	unsigned int lighting = getLightingBufferAddress();
	spSetAD(&frame_m, (uint64)(lighting >> 11) | ((uint64)(screenWidth_g >> 6) << 16) | 0xa000000
		| 0x8000000000000000ull, 0x4c);
	unsigned int zBuffer = getZBufferAddress();
	spSetAD(&zbuf_m, (uint64)((zBuffer >> 11) | 0x1000000) | 0x100000000ull, 0x4e);
	uint64 scissor = viewport->getScissor();
	spSetAD(&dimx, 0x6475203175643120ull, 0x44);
	spSetAD(&test, 0x37001, 0x47);
	spSetAD(&alpha, 0x48, 0x42);
	spSetAD(&xyoffset_m, 0, 0x18);
	spSetAD(&dthe, 1, 0x45);
	unsigned int dx = screenWidth_g / 20;
	unsigned int height = screenHeight_g;
	spSetAD(&scissor_m, scissor, 0x40);
	float blockHeight = spU2F(height) * 0.1f;
	uint64 white = (spFloatBits(1.0f) << 32) | 0x80000000u;
	dx <<= 4;
	for (unsigned int strip = 0; strip < 20; strip++) {
		struct SpecularStrip &s = strips[strip];
		s.tag1 = spTag(0x1000000000008001ull, 0xe);
		spSetAD(&s.prim, 0x4c, 0);
		s.tag2 = spTag(0x2400000000008016ull, 0x51);
		for (unsigned int y = 0; y < 11; y++) {
			unsigned int x = strip * dx;
			for (unsigned int i = 0; i < 2; i++) {
				int py = spCvtW((float)(int32_t)(y * 16) * blockHeight);
				s.vertices[y * 2 + i].xyz2 = (uint64)(x & 0xffff) | ((uint64)(py & 0xffff) << 16);
				s.vertices[y * 2 + i].rgba = white;
				x += dx;
			}
		}
	}
	restoreTag = spTag(0x1000000000008001ull, 0xe);
	zBuffer = getZBufferAddress();
	spSetAD(&zbufRestore, (uint64)((zBuffer >> 11) | 0x1000000), 0x4e);
}

// 0x3311c8 SpecularPacket::update
void SpecularPacket::update(struct PS2Viewport *viewport, struct MAv4 colour, float amount) {
	// locals in the PS2 build (incl. inlined callees):
	// float dist;
	// float distSquared;
	// float cameraYIncrement;
	// float cameraXIncrement;
	// float baseCameraX;
	// MAreal dummy;
	// unsigned int x;
	// struct SpecularStripVertex *vertices;
	// float cameraY;
	// unsigned int y;
	// float cameraYSquared;
	// float cameraX;
	// unsigned int dx;
	// float d;
	// MAreal result;
	// MAreal y;
	// MAreal z;
	// uint128_t t1;
	// uint128_t t2;
	// float result;
	// MAreal s;
	// struct MAv4 x;
	// uint64 tag;
	// uint64 low;
	float scale = sqrtf(amount * 255.0f);
	float halfFov = viewport->fieldOfView_m * 0.5f;
	// light direction 0 into camera space (VU0 mula/madd chain), scaled, then axes swapped
	const float *m = AP_F4(viewport->worldToCamera_m);
	const float *l = AP_F4(viewport->lightDirections_m[0]);
	float v[4];
	for (int lane = 0; lane < 4; lane++) {
		float acc = m[0 + lane] * l[0];
		acc = acc + m[4 + lane] * l[1];
		acc = acc + m[8 + lane] * l[2];
		v[lane] = acc + m[12 + lane] * l[3];
	}
	float light[3];
	light[0] = 0.0f + v[0] * scale;
	light[1] = 0.0f - v[2] * scale;
	light[2] = 0.0f + v[1] * scale;
	float sinHalf = maSin(halfFov);
	float tanHalf = sinHalf / maCos(halfFov);
	float dist = (spU2F(screenWidth_g) * 0.5f) / tanHalf;
	float distSquared = dist * dist;
	float cameraYIncrement = spU2F(screenHeight_g) * 0.1f;
	float cameraXIncrement = spU2F(screenWidth_g) * 0.05f;
	float baseCameraX = -(spU2F(screenWidth_g) * 0.5f);
	const float *c = AP_F4(colour);
	for (unsigned int strip = 0; strip < 20; strip++) {
		struct SpecularStripVertex *vertices = strips[strip].vertices;
		float cameraY = -(spU2F(screenHeight_g) * 0.5f);
		float nextBaseX = baseCameraX + cameraXIncrement;
		for (unsigned int y = 0; y < 11; y++) {
			float nextY = cameraY + cameraYIncrement;
			float yd = cameraY * cameraY + distSquared;
			float cameraX = baseCameraX;
			for (unsigned int i = 0; i < 2; i++) {
				float px = -cameraX;
				float lenSq = cameraX * cameraX + yd;
				cameraX = cameraX + cameraXIncrement;
				float inv = 1.0f / sqrtf(lenSq);
				// vopmula/vmadda/vopmsub x lane: (y*Lz + (-x)*Lx) - Ly*d
				float acc = cameraY * light[2];
				acc = acc + px * light[0];
				float dot = acc - light[1] * dist;
				float intensity = (dot > 0.0f ? dot : 0.0f) * inv; // PS2 FPU: max.s
				intensity = intensity * intensity;
				uint8 *rgba = (uint8 *)&vertices[y * 2 + i].rgba;
				rgba[0] = (uint8)spCvtW(c[0] * intensity);
				rgba[1] = (uint8)spCvtW(c[1] * intensity);
				rgba[2] = (uint8)spCvtW(c[2] * intensity);
			}
			cameraY = nextY;
		}
		baseCameraX = nextBaseX;
	}
	restoreTag = spTag(0x1000000000008001ull, 0xe);
	unsigned int zBuffer = getZBufferAddress();
	spSetAD(&zbufRestore, (uint64)((zBuffer >> 11) | 0x1000000), 0x4e);
}

// 0x331568 updateSpecular
void updateSpecular(struct PS2Viewport *viewport, unsigned int which, struct MAv4 colour, float amount) {
                    /* end of inlined section */
  if (which == 1) {
    ((SpecularPacket *)(&specular_g))->update(viewport, colour, amount);
  }
  return;
}

// 0x331598 initSpecular
void initSpecular(struct PS2Viewport *viewport, unsigned int which) {
  if (which == 1) {
    ((PreRoadPacket *)(&preRoadPacket_g))->init();
    ((SpecularPacket *)(&specular_g))->init(viewport);
  }
  return;
}

// 0x3315e0 addSpecularPacket
void addSpecularPacket(unsigned int which, struct DisplayList *displayList) {
  if (which == 1) {
    displayList->addGifPacket((GifPacket *)&preRoadPacket_g, (Substance *)0x0, 8, 0x1d);
    displayList->addGifPacket((GifPacket *)&specular_g, (Substance *)0x0, 10, 0x1ff);
  }
  return;
}

