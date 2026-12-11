// STATUS: PORTED untested: 0x3378f0(OccludedSpritePacket::init: PS2 crashes on every trial at 0x33794c, the tester cannot build a valid in-place 32-bit Substance::firstTextureReference_m -> Texture chain; reviewed twice against asm)
// bucket: platform   PS2 file: Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/occludedsprite.cpp
// Bodies: python3 -I tools/agent.py body Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/occludedsprite.cpp
#include "dpl.h"
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"

static void osSetAD(union A_D &ad, uint64 data, uint64 addr) {
	ad._anon0.data = data;
	ad._anon0.addr = addr;
}
static uint128 osTag(uint64 lo, uint64 hi) { return ((uint128)hi << 64) | (uint128)lo; }
// cvt.w.s: truncate toward zero, saturate out of range
static int32_t osCvtW(float f) {
	if (f >= 2147483648.0f) return 0x7fffffff;
	if (f <= -2147483648.0f) return (int32_t)0x80000000u;
	if (f != f) return 0x7fffffff;
	return (int32_t)f;
}
// unsigned int -> float as the PS2 compiler emits it ((v >> 1) | (v & 1), doubled)
static float osU2F(uint32_t v) {
	if ((int32_t)v >= 0) return (float)(int32_t)v;
	float f = (float)(int32_t)((v >> 1) | (v & 1));
	return f + f;
}
// the variant used for (x << 4) values: srl only, doubled
static float osU2FHalf(uint32_t v) {
	if ((int32_t)v >= 0) return (float)(int32_t)v;
	float f = (float)(int32_t)(v >> 1);
	return f + f;
}
// a 32-bit register value sign-extended to 64 bits (operand of dsll / or)
static uint64 osSext(int32_t v) { return (uint64)(int64_t)v; }
// div (signed) as the R5900 does it: no trap on x/0
static int32_t osDiv(int32_t a, int32_t b) {
	if (b == 0) return a < 0 ? 1 : -1;
	if (b == -1 && a == (int32_t)0x80000000u) return a;
	return a / b;
}
static int32_t osMax(int32_t a, int32_t b) { return a > b ? a : b; } // pmaxw
static int32_t osMin(int32_t a, int32_t b) { return a < b ? a : b; } // pminw

// 0x3378f0 OccludedSpritePacket::init
void OccludedSpritePacket::init(struct Substance *substance, struct SSpriteInstance *sprites, struct PS2Viewport *viewport) {
	tag_m = osTag(0x10000000000080d8ULL, 0xe);
	struct TextureReference *ref = dpl_ptr32<struct TextureReference>(substance->_anon8.firstTextureReference_m);
	uint64 tex0 = dpl_ptr32<struct Texture>(ref->_anon0.texture_m)->uid_m;
	unsigned int vram = substance->getVramAddress();
	struct SubstancePrivateData *priv = dpl_ptr32<struct SubstancePrivateData>(substance->privateData_m);
	uint32_t occludedBufferAddress = vram + (uint32_t)priv->vramSizeInQWords * 4 - 0x10000;

	uint32_t viewportWidth = (uint32_t)osCvtW(osU2F(screenWidth_g) * viewport->width_m);
	uint32_t viewportHeight = (uint32_t)osCvtW(osU2F(screenHeight_g) * viewport->height_m);
	int32_t viewportLeft = osCvtW(osU2FHalf(screenWidth_g << 4) * viewport->xPosition_m);
	int32_t viewportTop = osCvtW(osU2FHalf(screenHeight_g << 4) * viewport->yPosition_m);
	float textureWidth = osU2F(1u << ((uint32_t)(tex0 >> 26) & 0xf));
	float textureHeight = osU2F(1u << ((uint32_t)(tex0 >> 30) & 0xf));

	struct Sprite *sprite = sprites->sprites;
	float scaleX = osU2F(viewportWidth) * 16.0f;
	float scaleY = osU2F(viewportHeight) * 16.0f;
	int32_t spriteLeft = osCvtW(sprite->positionX * scaleX) + viewportLeft;
	int32_t spriteRight = osCvtW((sprite->positionX + sprite->sizeX) * scaleX) + viewportLeft;
	int32_t spriteTop = osCvtW(sprite->positionY * scaleY) + viewportTop;
	int32_t spriteBottom = osCvtW((sprite->positionY + sprite->sizeY) * scaleY) + viewportTop;
	int32_t sampleLeft = (osMax(0, spriteLeft - 0x80) >> 3) << 3;
	int32_t sampleTop = (osMax(0, spriteTop - 0x80) >> 3) << 3;
	int32_t textureLeft = osCvtW(textureWidth * (sprite->topLeftU * 16.0f)) + 8;
	int32_t textureRight = osCvtW(textureWidth * (sprite->bottomRightU * 16.0f)) - 8;
	int32_t textureTop = osCvtW(textureHeight * (sprite->topLeftV * 16.0f)) + 8;
	int32_t textureBottom = osCvtW(textureHeight * (sprite->bottomRightV * 16.0f)) - 8;
	int32_t spriteWidth = osMin(0x1000, osMax(spriteRight - spriteLeft, -0x1000));
	int32_t spriteHeight = osMin(0x1000, osMax(spriteBottom - spriteTop, -0x1000));
	int32_t sampleRight = spriteLeft + 0x80;
	int32_t sampleBottom = spriteTop + 0x80;
	if (spriteWidth < 0) {
		spriteWidth = -spriteWidth;
		int32_t t = spriteLeft; spriteLeft = spriteRight; spriteRight = t;
		t = textureLeft; textureLeft = textureRight; textureRight = t;
	}
	if (spriteHeight < 0) {
		spriteHeight = -spriteHeight;
		int32_t t = spriteTop; spriteTop = spriteBottom; spriteBottom = t;
		t = textureTop; textureTop = textureBottom; textureBottom = t;
	}
	if (spriteLeft < 0) {
		int32_t d = (int32_t)((uint32_t)spriteLeft * (uint32_t)(textureRight - textureLeft));
		spriteLeft = 0;
		textureLeft = textureLeft - osDiv(d, spriteWidth);
		spriteWidth = spriteRight;
	}
	if (spriteTop < 0) {
		int32_t d = (int32_t)((uint32_t)spriteTop * (uint32_t)(textureBottom - textureTop));
		spriteTop = 0;
		textureTop = textureTop - osDiv(d, spriteHeight);
		spriteHeight = spriteBottom;
	}
	osSetAD(clamp, 0, 8);
	int32_t offsetY = (int32_t)((0x800 - (viewportHeight >> 1)) << 4);
	int32_t offsetX = (int32_t)((0x800 - (viewportWidth >> 1)) << 4);
	int32_t spriteOffsetRight = spriteRight + offsetX - viewportLeft;
	int32_t spriteOffsetBottom = spriteBottom + offsetY - viewportTop;
	int32_t spriteOffsetTop = spriteTop + offsetY - viewportTop;
	int32_t spriteOffsetLeft = spriteLeft + offsetX - viewportLeft;
	// bins 7..0x25 use the 24-bit frame format
	bool psm24 = !(substance->bin_m < 7 || substance->bin_m >= 0x26);

	// clear the alpha of the sample area, then set it where the sprite is visible
	uint64 frame = (uint64)(getFrameBufferAddress() >> 11) | ((uint64)(screenWidth_g >> 6) << 16);
	if (psm24) frame |= 0xa000000;
	osSetAD(clearAlpha_m.frame, frame, 0x4c);
	osSetAD(clearAlpha_m.scissor, (osSext((int32_t)screenWidth_g - 1) << 16) | (osSext((int32_t)screenHeight_g - 1) << 48), 0x40);
	osSetAD(clearAlpha_m.xyoffset, 0, 0x18);
	osSetAD(clearAlpha_m.dthe, 0, 0x45);
	osSetAD(clearAlpha_m.fba, 0, 0x4a);
	osSetAD(clearAlpha_m.test, 0x31001, 0x47);
	osSetAD(clearAlpha_m.alpha, 0x60, 0x42);
	osSetAD(clearAlpha_m.prim, 0x46, 0);
	osSetAD(clearAlpha_m.sprite.rgba, 0x3f80000000000000ULL, 1);
	uint64 sampleTopLeft = (uint64)((uint32_t)sampleLeft & 0xffff) | ((uint64)((uint32_t)sampleTop & 0xffff) << 16);
	uint64 sampleBottomRight = (uint64)((uint32_t)sampleRight & 0xffff) | ((uint64)((uint32_t)sampleBottom & 0xffff) << 16);
	osSetAD(clearAlpha_m.sprite.vertex[0].xyz, sampleTopLeft, 5);
	osSetAD(clearAlpha_m.sprite.vertex[1].xyz, sampleBottomRight, 5);
	osSetAD(setAlpha_m.test, 0x51001, 0x47);
	osSetAD(setAlpha_m.sprite.rgba, 0x3f80000080000000ULL, 1);
	osSetAD(setAlpha_m.sprite.vertex[0].xyz, sampleTopLeft, 5);
	osSetAD(setAlpha_m.sprite.vertex[1].xyz, sampleBottomRight, 5);
	osSetAD(setAlpha_m.texflush, 0, 0x3f);

	// shrink the sample area 0x100 -> 0x40 -> 0x20 -> 0x10 -> 8 pixels
	osSetAD(shrink_m.frame, (uint64)(occludedBufferAddress >> 11) | 0x40000, 0x4c);
	uint64 frameTex0 = (uint64)(getFrameBufferAddress() >> 6) | ((uint64)(screenWidth_g >> 6) << 14) | 0xe68000000ULL;
	if (psm24) frameTex0 |= 0xa00000;
	osSetAD(shrink_m.tex0_1, frameTex0, 6);
	uint32_t occludedTbp = occludedBufferAddress >> 6;
	osSetAD(shrink_m.tex1, 0x61, 0x14);
	osSetAD(shrink_m.test, 0x31001, 0x47);
	osSetAD(shrink_m.prim, 0x116, 0);
	const uint64 rgbaAlpha = 0x3f80000080000000ULL;
	osSetAD(shrink_m.sprite1.rgba, rgbaAlpha, 1);
	osSetAD(shrink_m.sprite1.vertex[0].uv, (uint64)((uint32_t)(sampleLeft + 0x10) & 0xffff) | ((uint64)((uint32_t)(sampleTop + 0x10) & 0xffff) << 16), 3);
	osSetAD(shrink_m.sprite1.vertex[0].xyz, 0, 5);
	osSetAD(shrink_m.sprite1.vertex[1].uv, (uint64)((uint32_t)(sampleRight + 0x10) & 0xffff) | ((uint64)((uint32_t)(sampleBottom + 0x10) & 0xffff) << 16), 3);
	osSetAD(shrink_m.sprite1.vertex[1].xyz, 0x400040, 5);
	osSetAD(shrink_m.tex0_2, (uint64)occludedTbp | 0xea8010000ULL, 6);
	osSetAD(shrink_m.texflush1, 0, 0x3f);
	osSetAD(shrink_m.sprite2.rgba, rgbaAlpha, 1);
	osSetAD(shrink_m.sprite2.vertex[0].uv, 0x100010, 3);
	osSetAD(shrink_m.sprite2.vertex[0].xyz, 0, 5);
	osSetAD(shrink_m.sprite2.vertex[1].uv, 0x500050, 3);
	osSetAD(shrink_m.sprite2.vertex[1].xyz, 0x200020, 5);
	osSetAD(shrink_m.texflush2, 0, 0x3f);
	osSetAD(shrink_m.sprite3.rgba, rgbaAlpha, 1);
	osSetAD(shrink_m.sprite3.vertex[0].uv, 0x100010, 3);
	osSetAD(shrink_m.sprite3.vertex[0].xyz, 0, 5);
	osSetAD(shrink_m.sprite3.vertex[1].uv, 0x300030, 3);
	osSetAD(shrink_m.sprite3.vertex[1].xyz, 0x100010, 5);
	osSetAD(shrink_m.texflush3, 0, 0x3f);

	// enlarge the 8-pixel result into 8 strips of 0x20 pixels
	for (uint32_t i = 0; i < 8; i++) {
		struct TexturedSpriteRegs &s = enlarge_m.sprite[i];
		osSetAD(s.vertex[0].xyz, (i * 0x200) & 0xffff, 5);
		osSetAD(s.vertex[1].xyz, (((i + 1) * 0x200) & 0xffff) | 0x10000000, 5);
		osSetAD(s.rgba, rgbaAlpha, 1);
		osSetAD(s.vertex[0].uv, 0x80008, 3);
		osSetAD(s.vertex[1].uv, 0x80008, 3);
	}

	// copy the frame under the sprite
	frameTex0 = (uint64)(getFrameBufferAddress() >> 6) | ((uint64)(screenWidth_g >> 6) << 14) | 0xe68000000ULL;
	if (psm24) frameTex0 |= 0xa00000;
	osSetAD(copyFrame.tex0, frameTex0, 6);
	osSetAD(copyFrame.test, 0x33001, 0x47);
	osSetAD(copyFrame.alpha, 0x20, 0x42);
	const uint64 rgbaGrey = 0x3f80000080808080ULL;
	uint64 vTop = (uint64)((uint32_t)(spriteTop + 8) & 0xffff) << 16;
	uint64 vBottom = (uint64)((uint32_t)(spriteBottom + 8) & 0xffff) << 16;
	uint64 yHeight = (uint64)((uint32_t)spriteHeight & 0xffff) << 16;
	for (uint32_t i = 0; i < 8; i++) {
		struct TexturedSpriteRegs &s = copyFrame.sprite[i];
		uint32_t x1 = (i * (uint32_t)spriteWidth) >> 3; // srl
		uint32_t x2 = ((i + 1) * (uint32_t)spriteWidth) >> 3;
		osSetAD(s.vertex[0].uv, (uint64)((x1 + (uint32_t)spriteLeft + 8) & 0xffff) | vTop, 3);
		osSetAD(s.vertex[0].xyz, x1 & 0xffff, 5);
		osSetAD(s.vertex[1].uv, (uint64)((x2 + (uint32_t)spriteLeft + 8) & 0xffff) | vBottom, 3);
		osSetAD(s.vertex[1].xyz, (uint64)(x2 & 0xffff) | yHeight, 5);
		osSetAD(s.rgba, rgbaGrey, 1);
	}

	// blend the sprite texture over it
	float colour[4];
	const float *c = AP_F4(sprite->colour.m_Vector);
	for (int k = 0; k < 4; k++) colour[k] = c[k] * 128.0f; // vmulx
	osSetAD(blendTexture.test, 0x31001, 0x47);
	osSetAD(blendTexture.alpha, 0x54, 0x42);
	osSetAD(blendTexture.prim, 0x156, 0);
	osSetAD(blendTexture.tex0, tex0, 6);
	int32_t red = osCvtW(colour[0]);
	uint32_t textureDelta = (uint32_t)(textureRight - textureLeft);
	uint64 uTop = (uint64)((uint32_t)textureTop & 0xffff) << 16;
	uint64 uBottom = (uint64)((uint32_t)textureBottom & 0xffff) << 16;
	for (uint32_t i = 0; i < 8; i++) {
		struct TexturedSpriteRegs &s = blendTexture.sprite[i];
		int32_t green = osCvtW(colour[1]);
		int32_t blue = osCvtW(colour[2]);
		int32_t alpha = osCvtW(colour[3]);
		uint64 rgba = osSext(red) | (osSext(green) << 8) | (osSext(blue) << 16) | (osSext(alpha) << 24) | 0x3f80000000000000ULL;
		uint32_t u1 = (uint32_t)textureLeft + ((i * textureDelta) >> 3);
		uint32_t u2 = (uint32_t)textureLeft + (((i + 1) * textureDelta) >> 3);
		uint32_t x1 = (i * (uint32_t)spriteWidth) >> 3;
		uint32_t x2 = ((i + 1) * (uint32_t)spriteWidth) >> 3;
		osSetAD(s.rgba, rgba, 1);
		osSetAD(s.vertex[0].uv, (uint64)(u1 & 0xffff) | uTop, 3);
		osSetAD(s.vertex[0].xyz, x1 & 0xffff, 5);
		osSetAD(s.vertex[1].uv, (uint64)(u2 & 0xffff) | uBottom, 3);
		osSetAD(s.vertex[1].xyz, (uint64)(x2 & 0xffff) | yHeight, 5);
	}

	// draw the result, scaled by the occlusion alpha
	frame = (uint64)(getFrameBufferAddress() >> 11) | ((uint64)(screenWidth_g >> 6) << 16);
	if (psm24) frame |= 0xa000000;
	osSetAD(drawSprite.frame, frame, 0x4c);
	osSetAD(drawSprite.tex0, (uint64)occludedTbp | 0x624010000ULL, 6);
	osSetAD(drawSprite.dthe, 1, 0x45);
	drawSprite.dimx._anon0.data = getDIMX(substance->bin_m);
	osSetAD(drawSprite.alpha, 0x44, 0x42);
	uint32_t screenOffsetX = (0x800 - (screenWidth_g >> 1)) << 4;
	uint32_t screenOffsetY = (0x800 - (screenHeight_g >> 1)) << 4;
	osSetAD(drawSprite.xyoffset, osSext((int32_t)screenOffsetX) | ((uint64)screenOffsetY << 32), 0x18);
	drawSprite.scissor._anon0.addr = 0x40;
	drawSprite.dimx._anon0.addr = 0x44;
	drawSprite.scissor._anon0.data = viewport->getScissor();
	osSetAD(drawSprite.prim, 0x156, 0);
	int32_t drawWidth = osMax(0, spriteWidth - 0x10);
	uint64 drawV = (uint64)((uint32_t)osMax(0, spriteHeight - 8) & 0xffff) << 16;
	uint64 yTop = (uint64)((uint32_t)spriteOffsetTop & 0xffff) << 16;
	uint64 yBottom = (uint64)((uint32_t)spriteOffsetBottom & 0xffff) << 16;
	const uint64 zMax = 0x00ffffff00000000ULL;
	uint32_t offsetDelta = (uint32_t)(spriteOffsetRight - spriteOffsetLeft);
	for (uint32_t i = 0; i < 8; i++) {
		struct TexturedSpriteRegs &s = drawSprite.sprite[i];
		uint32_t u1 = (i * (uint32_t)drawWidth) >> 3;
		uint32_t u2 = ((i + 1) * (uint32_t)drawWidth) >> 3;
		uint32_t x1 = (uint32_t)spriteOffsetLeft + ((i * offsetDelta) >> 3);
		uint32_t x2 = (uint32_t)spriteOffsetLeft + (((i + 1) * offsetDelta) >> 3);
		osSetAD(s.vertex[0].xyz, (uint64)(x1 & 0xffff) | yTop | zMax, 5);
		osSetAD(s.vertex[0].uv, (uint64)((u1 + 8) & 0xffff) | 0x80000, 3);
		osSetAD(s.vertex[1].uv, (uint64)((u2 + 8) & 0xffff) | drawV, 3);
		osSetAD(s.vertex[1].xyz, (uint64)(x2 & 0xffff) | yBottom | zMax, 5);
		osSetAD(s.rgba, rgbaGrey, 1);
	}
}
