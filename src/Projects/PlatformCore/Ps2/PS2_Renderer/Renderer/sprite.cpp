// STATUS: PORTED untested: 0x339360(UntexturedSpritePacket::init: sprites_m[] runs past the 1-entry packet in the test world; reviewed twice, same sprite code PASSes in SpritePacket::init)
// bucket: platform   PS2 file: Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/sprite.cpp
// Bodies: python3 -I tools/agent.py body Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/sprite.cpp
#include "dpl.h"
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

static void sprSetAD(union A_D *ad, uint64 data, uint64 addr) {
	ad->_anon0.data = data;
	ad->_anon0.addr = addr;
}
static uint128 sprTag(uint64 lo, uint64 hi) { return ((uint128)hi << 64) | (uint128)lo; }
// cvt.w.s / vftoi0: truncate toward zero, saturate out of range
static int32_t sprCvtW(float f) {
	if (f >= 2147483648.0f) return 0x7fffffff;
	if (f <= -2147483648.0f) return (int32_t)0x80000000u;
	if (f != f) return 0x7fffffff;
	return (int32_t)f;
}
// unsigned int -> float as the PS2 compiler emits it
static float sprU2F(unsigned int v) {
	if ((int32_t)v >= 0) return (float)(int32_t)v;
	float f = (float)(int32_t)((v >> 1) | (v & 1));
	return f + f;
}
// an int register shifted with dsll (sign-extended 64-bit)
static uint64 sprFloatBits(float f) { uint32_t v; memcpy(&v, &f, 4); return v; }
static uint64 sprShl(int32_t v, int n) { return (uint64)((int64_t)v << n); }
// screen coordinate (12.4 fixed point, centred on 2048) of a 0..1 viewport position
static uint64 sprCoord(float pos, unsigned int size) {
	int32_t v = sprCvtW(pos * (sprU2F(size) * 16.0f));
	return (uint64)((uint32_t)(v - (int32_t)(size * 8 - 0x8000)) & 0xffff);
}
// PackedSpriteRegs colour: RGB = colour * rgbScale, A = colour.w * 128, Q = 1.0
static uint64 sprPackedRGBAQ(const struct Sprite &sprite, float rgbScale) {
	const float *c = AP_F4(sprite.colour);
	float r = c[0] * rgbScale, g = c[1] * rgbScale, b = c[2] * rgbScale;
	int32_t ir = sprCvtW(1.0f * r), ig = sprCvtW(1.0f * g), ib = sprCvtW(1.0f * b);
	int32_t ia = sprCvtW(c[3] * 128.0f);
	return ((uint64)(int64_t)ir | sprShl(ig, 8) | sprShl(ib, 16) | sprShl(ia, 24)) | (0x3f800000ull << 32);
}

// 0x338aa0 SpritePacket::init
void SpritePacket::init(struct Substance *substance, struct SSpriteInstance *sprites, struct PS2Viewport *viewport, bool useLightingBuffer) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int viewportWidth;
	// unsigned int viewportHeight;
	// float brightness;
	// uint32 mask;
	// float topY;
	// struct Texture *texture;
	// float textureScroll;
	// uint64 tag;
	// uint64 low;
	// int fbmask;
	// uint16 k;
	// unsigned int numMipmaps;
	// int k;
	// int mxl;
	// unsigned int numRegisterSettings;
	// unsigned int i;
	// struct RegisterSetting *setting;
	// unsigned int which;
	// float width;
	// float height;
	// struct MAv4 colour;
	// float halfX;
	// MAreal dummy;
	// MAreal x;
	// float x;
	// float y;
	float screenH = (float)(int32_t)screenHeight_g;
	float screenW = (float)(int32_t)screenWidth_g;
	tag_m = sprTag(0x100000000000800dull, 0xe);
	unsigned int viewportWidth = (unsigned int)sprCvtW(screenW * viewport->width_m);
	unsigned int viewportHeight = (unsigned int)sprCvtW(screenH * viewport->height_m);
	bool fbMaskTop = (unsigned int)(substance->bin_m - 0x37) < 0xf;
	uint64 mask = fbMaskTop ? 0x8000000000000000ull : 0;
	if (useLightingBuffer) {
		unsigned int lighting = getLightingBufferAddress();
		sprSetAD(&frame_m, (uint64)(lighting >> 11) | ((uint64)(screenWidth_g >> 6) << 16) | 0xa000000 | mask, 0x4c);
	} else if (substance->bin_m < 0x27) {
		unsigned int frameBuffer = getFrameBufferAddress();
		sprSetAD(&frame_m, (uint64)(frameBuffer >> 11) | ((uint64)(screenWidth_g >> 6) << 16) | 0xa000000 | mask, 0x4c);
	} else {
		unsigned int frameBuffer = getFrameBufferAddress();
		sprSetAD(&frame_m, (uint64)(frameBuffer >> 11) | ((uint64)(screenWidth_g >> 6) << 16) | mask, 0x4c);
	}
	uint64 scissor = viewport->getScissor();
	scissor_m._anon0.addr = 0x40;
	scissor_m._anon0.data = scissor;
	uint64 xyOffset = viewport->getXYOffset();
	xyoffset_m._anon0.data = xyOffset;
	xyoffset_m._anon0.addr = 0x18;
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
	uint64 dimx = getDIMX(substance->bin_m);
	sprSetAD(&clamp_m, 5, 8);
	sprSetAD(&fba_m, 0, 0x4a);
	dimx_m._anon0.addr = 0x44;
	dimx_m._anon0.data = dimx;
	uint64 miptbp = substance->getMIPTBP1();
	sprSetAD(&alpha_m, 0x44, 0x42);
	miptbp_m._anon0.data = miptbp;
	miptbp_m._anon0.addr = 0x34;
	sprSetAD(&dthe_m, (binProperties_g[substance->bin_m] & 1) ? 0 : 1, 0x45);
	float minT = -100.0f;
	if (substance->bin_m == 0x22) {
		sprSetAD(&test_m, 0x33601, 0x47);
		minT = 1.0f / 256.0f;
		renderer_g->movieFrameAdded_m = true;
	} else {
		sprSetAD(&test_m, 0x5360d, 0x47);
	}
	sprSetAD(&prim_m, 0x56, 0);
	struct Texture *texture = (substance->numTextures_m & 0x1f) ? dpl_ptr32<struct Texture>(dpl_ptr32<struct TextureReference>(substance->_anon8.firstTextureReference_m)->_anon0.texture_m) : nullptr;
	if (texture != nullptr) {
		unsigned int numRegisterSettings = texture->compressionTypeAndNumRegisterSettings_m >> 4;
		for (unsigned int i = 0; i < numRegisterSettings; i++) {
			struct RegisterSetting *setting = &dpl_ptr32<struct RegisterSetting>(texture->_anon20.firstRegisterSetting_m)[i];
			if (setting->registerNumber_m == 0x42) alpha_m._anon0.data = setting->registerValue_m;
			else if (setting->registerNumber_m == 0x47) test_m._anon0.data = setting->registerValue_m;
		}
	}
	if ((unsigned int)(substance->bin_m - 0x37) < 0xf) test_m._anon0.data |= 0xc000;
	geomTag_m = sprTag((uint64)sprites->numSprites | 0x8000 | 0x5400000000000000ull, 0x52521);
	float textureScroll = 0.0f;
	if ((substance->flags_m & 3) == 3) {
		float time;
		int mode = (int)renderer_g->displayMode_m;
		if (mode == 0 || mode == 2) time = sprU2F(renderer_g->vsyncCounter_m) * (1.0f / 60.0f);
		else time = sprU2F(renderer_g->vsyncCounter_m) * 0.02f;
		float speed = substanceScrollSpeed_g * 60.0f;
		float rate = (float)(int32_t)(substance->flags_m & 0xf0) * (1.0f / 240.0f);
		float x = time * speed;
		x = x * rate;
		textureScroll = 1.0f - fmodf(x, 1.0f);
	}
	for (unsigned int i = 0; i < sprites->numSprites; i++) {
		const struct Sprite &sprite = sprites->sprites[i];
		float sizeX = sprite.sizeX, sizeY = sprite.sizeY;
		struct PackedSTSpriteRegs &out = sprites_m[i];
		out.rgba = sprPackedRGBAQ(sprite, 128.0f);
		const struct Sprite &s0 = sprites->sprites[i];
		float u0 = s0.topLeftU + textureScroll;
		float v0 = s0.topLeftV > minT ? s0.topLeftV : minT; // PS2 FPU: max.s
		out.vertex[0].st = sprFloatBits(u0) | (sprFloatBits(v0) << 32);
		const struct Sprite &s1 = sprites->sprites[i];
		out.vertex[0].xyz = sprCoord(s1.positionX, viewportWidth)
			| (sprCoord(s1.positionY, viewportHeight) << 16) | 0xffffff00000000ull;
		const struct Sprite &s2 = sprites->sprites[i];
		float u1 = (s2.bottomRightU + 0.0f) + textureScroll;
		float v1 = s2.bottomRightV + 0.0f;
		v1 = v1 > minT ? v1 : minT;
		out.vertex[1].st = sprFloatBits(u1) | (sprFloatBits(v1) << 32);
		const struct Sprite &s3 = sprites->sprites[i];
		out.vertex[1].xyz = sprCoord(s3.positionX + sizeX, viewportWidth)
			| (sprCoord(s3.positionY + sizeY, viewportHeight) << 16) | 0xffffff00000000ull;
	}
}

// 0x339360 UntexturedSpritePacket::init
void UntexturedSpritePacket::init(struct Substance *substance, struct SSpriteInstance *sprites, struct PS2Viewport *viewport) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int viewportWidth;
	// unsigned int viewportHeight;
	// float brightness;
	// uint64 tag;
	// uint64 low;
	// unsigned int i;
	// float width;
	// float height;
	// struct MAv4 colour;
	// MAreal dummy;
	// float x;
	// float y;
	float screenH = (float)(int32_t)screenHeight_g;
	float screenW = (float)(int32_t)screenWidth_g;
	tag_m = sprTag(0x1000000000000008ull, 0xe);
	unsigned int viewportWidth = (unsigned int)sprCvtW(screenW * viewport->width_m);
	unsigned int viewportHeight = (unsigned int)sprCvtW(screenH * viewport->height_m);
	bool blend = substance->bin_m < 0x27;
	unsigned int frameBuffer = getFrameBufferAddress();
	uint64 frame = (uint64)(frameBuffer >> 11) | ((uint64)(screenWidth_g >> 6) << 16);
	if (blend) frame |= 0xa000000;
	sprSetAD(&dthe_m, blend ? 1 : 0, 0x45);
	sprSetAD(&frame_m, frame, 0x4c);
	uint64 scissor = viewport->getScissor();
	scissor_m._anon0.addr = 0x40;
	scissor_m._anon0.data = scissor;
	uint64 xyOffset = viewport->getXYOffset();
	xyoffset_m._anon0.addr = 0x18;
	xyoffset_m._anon0.data = xyOffset;
	sprSetAD(&alpha_m, 0x44, 0x42);
	sprSetAD(&fba_m, 0, 0x4a);
	sprSetAD(&test_m, 0x5360d, 0x47);
	sprSetAD(&prim_m, 0x46, 0);
	geomTag_m = sprTag((uint64)sprites->numSprites | 0x8000 | 0x3400000000000000ull, 0x551);
	for (unsigned int i = 0; i < sprites->numSprites; i++) {
		const struct Sprite &sprite = sprites->sprites[i];
		float sizeX = sprite.sizeX, sizeY = sprite.sizeY;
		sprites_m[i].rgba = sprPackedRGBAQ(sprite, 255.0f);
		const struct Sprite &s0 = sprites->sprites[i];
		sprites_m[i].vertex[0].xyz = sprCoord(s0.positionX, viewportWidth)
			| (sprCoord(s0.positionY, viewportHeight) << 16) | 0xffffff00000000ull;
		const struct Sprite &s1 = sprites->sprites[i];
		sprites_m[i].vertex[1].xyz = sprCoord(s1.positionX + sizeX, viewportWidth)
			| (sprCoord(s1.positionY + sizeY, viewportHeight) << 16) | 0xffffff00000000ull;
	}
}

