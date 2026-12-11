// STATUS: PORTED
// bucket: platform   PS2 file: Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/strip.cpp
// Bodies: python3 -I tools/agent.py body Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/strip.cpp
#include "dpl.h"
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

static void stSetAD(union A_D *ad, uint64 data, uint64 addr) {
	ad->_anon0.data = data;
	ad->_anon0.addr = addr;
}
static uint128 stTag(uint64 lo, uint64 hi) { return ((uint128)hi << 64) | (uint128)lo; }
// cvt.w.s: truncate toward zero, saturate out of range
static int32_t stCvtW(float f) {
	if (f >= 2147483648.0f) return 0x7fffffff;
	if (f <= -2147483648.0f) return (int32_t)0x80000000u;
	if (f != f) return 0x7fffffff;
	return (int32_t)f;
}
// unsigned int -> float as the PS2 compiler emits it
static float stU2F(unsigned int v) {
	if ((int32_t)v >= 0) return (float)(int32_t)v;
	float f = (float)(int32_t)((v >> 1) | (v & 1));
	return f + f;
}
static uint64 stShl(int32_t v, int n) { return (uint64)((int64_t)v << n); }
// RGBAQ: RGB = colour * rgbScale * brightness, A = colour.w * rgbScale * alphaScale, Q = 1.0
static uint64 stRGBAQ(const struct MAv4 &colour, float rgbScale, float brightness, float alphaScale) {
	const float *c = AP_F4(colour);
	float r = c[0] * rgbScale, g = c[1] * rgbScale, b = c[2] * rgbScale, a = c[3] * rgbScale;
	int32_t ir = stCvtW(brightness * r), ig = stCvtW(brightness * g), ib = stCvtW(brightness * b);
	int32_t ia = stCvtW(alphaScale == 1.0f ? a : a * alphaScale);
	return (uint64)(int64_t)ir | stShl(ig, 8) | stShl(ib, 16) | stShl(ia, 24) | (0x3f800000ull << 32);
}
// FRAME + DTHE: alpha-blended bins (7..0x26) dither and keep FBMSK 0
static void stFrameAndDither(union A_D *frame, union A_D *dthe, unsigned int bin) {
	bool blend = bin < 0x27 && bin >= 7;
	unsigned int frameBuffer = getFrameBufferAddress();
	uint64 value = (uint64)(frameBuffer >> 11) | ((uint64)(screenWidth_g >> 6) << 16);
	if (blend) value |= 0xa000000;
	stSetAD(dthe, blend ? 1 : 0, 0x45);
	stSetAD(frame, value, 0x4c);
}

// 0x3397c8 StripPacket::init
void StripPacket::init(struct Substance *substance, struct PS2StripInstance *strips, struct PS2Viewport *viewport) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int viewportWidth;
	// unsigned int viewportHeight;
	// float brightness;
	// struct Texture *texture;
	// unsigned int nloop;
	// uint64 tag;
	// uint64 low;
	// uint16 k;
	// unsigned int numMipmaps;
	// int k;
	// int mxl;
	// unsigned int numRegisterSettings;
	// unsigned int i;
	// struct RegisterSetting *setting;
	// unsigned int which;
	// struct MAv4 colour;
	// MAreal dummy;
	float screenH = (float)(int32_t)screenHeight_g;
	float brightness = viewport->brightness_m;
	float screenW = (float)(int32_t)screenWidth_g;
	tag_m = stTag((uint64)(uint32_t)(strips->numVertices * 3 + 9) | 0x8000 | 0x1000000000000000ull, 0xe);
	unsigned int viewportWidth = (unsigned int)stCvtW(screenW * viewport->width_m);
	unsigned int viewportHeight = (unsigned int)stCvtW(screenH * viewport->height_m);
	stFrameAndDither(&frame_m, &dthe_m, substance->bin_m);
	uint64 scissor = viewport->getScissor();
	scissor_m._anon0.addr = 0x40;
	scissor_m._anon0.data = scissor;
	uint64 xyOffset = viewport->getXYOffset();
	xyoffset_m._anon0.data = xyOffset;
	xyoffset_m._anon0.addr = 0x18;
	stSetAD(&alpha_m, 0x44, 0x42);
	struct Texture *firstTexture = dpl_ptr32<struct Texture>(dpl_ptr32<struct TextureReference>(substance->_anon8.firstTextureReference_m)->_anon0.texture_m);
	tex0_m._anon0.addr = 6;
	tex0_m._anon0.data = firstTexture->uid_m;
	unsigned int type = substance->substanceType_m & 0xf;
	uint64 tex1 = 0x60;
	if (type == 0 || type == 2) {
		struct Texture *texture = dpl_ptr32<struct Texture>(dpl_ptr32<struct TextureReference>(substance->_anon8.firstTextureReference_m)->_anon0.texture_m);
		uint64 k = (uint16)(texture->k_m + (uint16)k_bias_g);
		uint64 mxl = texture->numPixmapsAndNumMipmaps_m >> 4;
		if ((substance->substanceType_m & 0x10) == 0) tex1 = (mxl << 2) | 0x20 | 0x100 | (k << 32);
		else tex1 = (mxl << 2) | (k << 32);
	}
	tex1_m._anon0.data = tex1;
	tex1_m._anon0.addr = 0x14;
	stSetAD(&test_m, 0x5360d, 0x47);
	struct Texture *texture = (substance->numTextures_m & 0x1f) ? dpl_ptr32<struct Texture>(dpl_ptr32<struct TextureReference>(substance->_anon8.firstTextureReference_m)->_anon0.texture_m) : nullptr;
	if (texture != nullptr) {
		unsigned int numRegisterSettings = texture->compressionTypeAndNumRegisterSettings_m >> 4;
		for (unsigned int i = 0; i < numRegisterSettings; i++) {
			struct RegisterSetting *setting = &dpl_ptr32<struct RegisterSetting>(texture->_anon20.firstRegisterSetting_m)[i];
			if (setting->registerNumber_m == 0x42) alpha_m._anon0.data = setting->registerValue_m;
			else if (setting->registerNumber_m == 0x47) test_m._anon0.data = setting->registerValue_m;
		}
	}
	if (strips->stripType == 0) stSetAD(&prim_m, 0x54, 0);
	else if (strips->stripType == 1) stSetAD(&prim_m, 0x53, 0);
	for (unsigned int i = 0; i < strips->numVertices; i++) {
		struct STStripRegs &out = strips_m[i];
		stSetAD(&out.rgba, stRGBAQ(strips->vertices[i].colour, 128.0f, brightness, 1.0f), 1);
		const struct PS2StripVertex &vertex = strips->vertices[i];
		uint32_t u, v;
		memcpy(&u, &vertex.u, 4);
		memcpy(&v, &vertex.v, 4);
		stSetAD(&out.vertex.st, (uint64)u | ((uint64)v << 32), 2);
		float x = stU2F(viewportWidth) * strips->vertices[i].positionX + 2048.0f;
		float y = stU2F(viewportHeight) * strips->vertices[i].positionY;
		uint64 z = (uint64)strips->vertices[i].positionZ << 32;
		int32_t ix = stCvtW((x - stU2F(viewportWidth >> 1)) * 16.0f);
		y = y + 2048.0f;
		int32_t iy = stCvtW((y - stU2F(viewportHeight >> 1)) * 16.0f);
		stSetAD(&out.vertex.xyz, (uint64)(ix & 0xffff) | ((uint64)(iy & 0xffff) << 16) | z, 5);
	}
}

// 0x339d48 UntexturedStripPacket::init
void UntexturedStripPacket::init(struct Substance *substance, struct PS2StripInstance *strips, struct PS2Viewport *viewport) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int viewportWidth;
	// unsigned int viewportHeight;
	// float brightness;
	// unsigned int nloop;
	// uint64 tag;
	// uint64 low;
	// unsigned int i;
	// struct MAv4 colour;
	// MAreal dummy;
	unsigned int viewportWidth = (unsigned int)stCvtW(stU2F(screenWidth_g) * viewport->width_m);
	float screenH = stU2F(screenHeight_g);
	tag_m = stTag((uint64)(uint32_t)(strips->numVertices * 2 + 7) | 0x8000 | 0x1000000000000000ull, 0xe);
	float brightness = viewport->brightness_m;
	unsigned int viewportHeight = (unsigned int)stCvtW(screenH * viewport->height_m);
	stFrameAndDither(&frame_m, &dthe_m, substance->bin_m);
	uint64 scissor = viewport->getScissor();
	scissor_m._anon0.addr = 0x40;
	scissor_m._anon0.data = scissor;
	uint64 xyOffset = viewport->getXYOffset();
	xyoffset_m._anon0.data = xyOffset;
	xyoffset_m._anon0.addr = 0x18;
	stSetAD(&alpha_m, 0x44, 0x42);
	stSetAD(&test_m, 0x5360d, 0x47);
	if (strips->stripType == 0) stSetAD(&prim_m, 0x44, 0);
	else if (strips->stripType == 1) stSetAD(&prim_m, 0x43, 0);
	for (unsigned int i = 0; i < strips->numVertices; i++) {
		struct StripRegs &out = strips_m[i];
		stSetAD(&out.rgba, stRGBAQ(strips->vertices[i].colour, 255.0f, brightness, 0.5f), 1);
		// positions are snapped to whole pixels before centring
		float x = (float)stCvtW(stU2F(viewportWidth) * strips->vertices[i].positionX);
		const struct PS2StripVertex &vertex = strips->vertices[i];
		uint64 z = (uint64)vertex.positionZ << 32;
		float y = (float)stCvtW(stU2F(viewportHeight) * vertex.positionY);
		x = x + 2048.0f;
		int32_t ix = stCvtW((x - stU2F(viewportWidth >> 1)) * 16.0f);
		y = y + 2048.0f;
		int32_t iy = stCvtW((y - stU2F(viewportHeight >> 1)) * 16.0f);
		stSetAD(&out.vertex.xyz, (uint64)(ix & 0xffff) | ((uint64)(iy & 0xffff) << 16) | z, 5);
	}
}

