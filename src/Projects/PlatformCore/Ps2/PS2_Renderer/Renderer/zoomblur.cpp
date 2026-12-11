// STATUS: PORTED
// bucket: platform   PS2 file: Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/zoomblur.cpp
// Bodies: python3 -I tools/agent.py body Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/zoomblur.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// cvt.w.s: float -> int32, saturating, truncating toward zero (PS2 FPU)
static int32_t zbCvtW(float f) {
	if (f >= 2147483648.0f) return 0x7fffffff;
	if (f <= -2147483648.0f) return (int32_t)0x80000000;
	return (int32_t)f;
}

// a 32-bit register value sign-extended to 64 bits (operand of dsll / or on the PS2)
static uint64 zbSext(uint32_t v) { return (uint64)(int64_t)(int32_t)v; }

static void zbSetAD(union A_D &ad, uint64 data, uint64 addr) {
	ad._anon0.data = data;
	ad._anon0.addr = addr;
}

static uint128 zbTag(uint64 lo, uint64 hi) { return ((uint128)hi << 64) | (uint128)lo; }

// unsigned int -> float as the PS2 code does it: values with bit 31 set are halved
// ((v >> 1) | (v & 1)), converted signed, then doubled
static float zbU2F(uint32_t v) {
	if ((int32_t)v < 0) {
		float f = (float)(int32_t)((v >> 1) | (v & 1));
		return f + f;
	}
	return (float)(int32_t)v;
}

// same, the variant that drops the low bit (srl only)
static float zbU2FHalf(uint32_t v) {
	if ((int32_t)v < 0) {
		float f = (float)(int32_t)(v >> 1);
		return f + f;
	}
	return (float)(int32_t)v;
}

// 0x331ec0 ZoomBlurPacket::init
void ZoomBlurPacket::init(struct Rect screenRect) {
	uint32_t half = screenWidth_g >> 1;
	uint32_t right = screenWidth_g - 1;
	uint32_t bottom = screenHeight_g - 1;
	zbSetAD(scissor1, (zbSext(right) << 16) | (zbSext(bottom) << 48), 0x40);
	tag_m = zbTag(0x100000000000800cULL, 0xe);
	zbSetAD(colclamp, 1, 0x46);
	zbSetAD(xyoffset, 0, 0x18);
	zbSetAD(dthe, 0, 0x45);
	zbSetAD(tex1, 0x61, 0x14);

	uint32_t texAddr = getTextureBufferAddress(0);
	int32_t texWidth = (int32_t)(half + 0x3f) / 64; // buffer width in 64-pixel units
	int32_t blocks = texWidth > 1 ? texWidth : 1;   // pmaxw (signed)
	uint32_t zAddr = texAddr + (((uint32_t)blocks * 8u) << 11);
	zbSetAD(copy.frame, zbSext((uint32_t)((int32_t)texAddr / 2048)) | (zbSext((uint32_t)texWidth) << 16), 0x4c);
	zbSetAD(copy.zbuf, zbSext((uint32_t)((int32_t)zAddr / 2048)) | 0x1000000, 0x4e);
	zbSetAD(copy.test, 0x30000, 0x47);

	uint32_t frameAddr = getFrameBufferAddress();
	uint32_t width16 = screenWidth_g << 4;
	uint32_t half16 = half << 4;
	zbSetAD(copy.tex0, (uint64)(frameAddr >> 6) | ((uint64)(screenWidth_g >> 6) << 14) | 0xea8000000ULL, 6);
	zbSetAD(copy.clamp, (zbSext(screenWidth_g - 1) << 14) | 10 | (zbSext(screenHeight_g - 1) << 34), 8);
	zbSetAD(copy.texflush, 0, 0x3f);
	zbSetAD(copy.prim, 0x116, 0);
	copy.spriteTag = zbTag(0x4400000000008014ULL, 0x5353);
	for (uint32_t i = 0; i < 20; i++) {
		uint32_t n = i + 1;
		struct PackedUncolouredTexturedSpriteRegs &s = copy.sprite[i];
		uint64 v0 = (uint64)(((screenRect.y0 << 4) + 8) & 0xffff) << 16;
		uint64 v1 = (uint64)(((screenRect.y1 << 4) + 8) & 0xffff) << 16;
		s.vertex[0].uv = (uint64)((i * width16 / 20 + 8) & 0xffff) | v0; // divu
		s.vertex[0].xyz = (uint64)((i * half16 / 20) & 0xffff);
		s.vertex[1].uv = (uint64)((n * width16 / 20 + 8) & 0xffff) | v1;
		s.vertex[1].xyz = (uint64)((n * half16 / 20) & 0xffff) | 0x10000000;
	}

	afterCopyTag = zbTag(0x1000000000008006ULL, 0xe);
	zbSetAD(test, 0x31001, 0x47);
	zbSetAD(zbuf, zbSext((uint32_t)((int32_t)zAddr / 2048)) | 0x1000000 | 0x100000000ULL, 0x4e);

	// total weight of the 10 passes: sum of zoomFade_g^k
	float fade = zoomFade_g;
	float weight = 1.0f;
	float total = 0.0f;
	for (unsigned int k = 0; k < 10; k++) {
		total = total + weight;
		weight = weight * fade;
	}
	zbSetAD(zoom.frame, zbSext((uint32_t)((int32_t)zAddr / 2048)) | (zbSext((uint32_t)texWidth) << 16), 0x4c);
	zbSetAD(zoom.tex0, zbSext((uint32_t)((int32_t)texAddr / 64)) | (zbSext((uint32_t)texWidth) << 14) | 0xaa8000000ULL, 6);
	zbSetAD(zoom.clamp, (zbSext(half - 1) << 14) | 0x3fc0000000aULL, 8);
	zbSetAD(zoom.rgba, 0x3f80000080808080ULL, 1);
	float passAmount = 1.0f / total;
	float passFade = zoomFade_g;
	int32_t half8 = (int32_t)(half << 3);
	for (uint32_t p = 0; p < 10; p++) {
		auto &pass = zoom.zoomPass[p];
		float scale = (float)(int32_t)(p + 1);
		int32_t alpha = zbCvtW(passAmount * 128.0f);
		pass.tag = zbTag(0x1000000000008003ULL, 0xe);
		zbSetAD(pass.texflush, 0, 0x3f);
		zbSetAD(pass.alpha, ((uint64)(uint32_t)alpha << 32) | 0x68, 0x42);
		zbSetAD(pass.prim, 0x156, 0);
		pass.spriteTag = zbTag(0x440000000000800aULL, 0x5353);
		for (uint32_t j = 0; j < 10; j++) {
			float blockWidth = (float)((int32_t)half16 / 10);
			int32_t x1 = zbCvtW((float)(int32_t)j * blockWidth);
			int32_t x2 = zbCvtW((float)x1 + blockWidth);
			int32_t dx1 = zbCvtW(zoomSpeed_g * scale * (float)(half8 - x1));
			int32_t dx2 = zbCvtW(zoomSpeed_g * scale * (float)(half8 - x2));
			int32_t dy1 = zbCvtW(zoomSpeed_g * scale * (float)0x800);
			int32_t dy2 = zbCvtW(zoomSpeed_g * scale * (float)-0x800);
			struct PackedUncolouredTexturedSpriteRegs &s = pass.sprite[j];
			s.vertex[0].uv = (uint64)((uint32_t)(x1 + dx1 + 8) & 0xffff) | ((uint64)((uint32_t)(dy1 + 8) & 0xffff) << 16);
			s.vertex[0].xyz = (uint64)((uint32_t)x1 & 0xffff);
			s.vertex[1].uv = (uint64)((uint32_t)(x2 + dx2 + 8) & 0xffff) | ((uint64)((uint32_t)(0x1000 + dy2 + 8) & 0xffff) << 16);
			s.vertex[1].xyz = (uint64)((uint32_t)x2 & 0xffff) | 0x10000000;
		}
		passAmount = passAmount * passFade;
	}

	apply.tag = zbTag(0x1000000000008005ULL, 0xe);
	uint32_t frameAddr2 = getFrameBufferAddress();
	uint32_t width16b = screenWidth_g << 4;
	zbSetAD(apply.frame, (uint64)(frameAddr2 >> 11) | ((uint64)(screenWidth_g >> 6) << 16), 0x4c);
	zbSetAD(apply.alpha, 0x44, 0x42);
	zbSetAD(apply.tex0, zbSext((uint32_t)((int32_t)zAddr / 64)) | (zbSext((uint32_t)texWidth) << 14) | 0x2a8000000ULL, 6);
	zbSetAD(apply.clamp, (zbSext(half - 1) << 14) | 0x3fc0000000aULL, 8);
	zbSetAD(apply.texflush, 0, 0x3f);
	for (uint32_t s = 0; s < 20; s++) {
		struct ZoomStrip &strip = apply.strips[s];
		strip.primTag = zbTag(0x1000000000008001ULL, 0xe);
		zbSetAD(strip.prim, 0x15c, 0);
		strip.tag = zbTag(0x640040000000800bULL, 0x531531);
		for (uint32_t r = 0; r < 11; r++) {
			for (uint32_t k = 0; k < 2; k++) {
				uint32_t col = s + k;
				float blockWidth = (float)((int32_t)half16 / 20);
				float blockHeight = (float)(0x1000 / 10);
				int32_t u = zbCvtW((float)(int32_t)col * blockWidth);
				int32_t v = zbCvtW((float)(int32_t)r * blockHeight);
				float dblockWidth = zbU2F(width16b / 20);
				uint32_t y0 = screenRect.y0;
				float dblockHeight = zbU2F(((screenRect.y1 - y0) << 4) / 10);
				int32_t x = zbCvtW((float)(int32_t)col * dblockWidth);
				float top = zbU2FHalf(y0 << 4);
				int32_t y = zbCvtW(top + (float)(int32_t)r * dblockHeight);
				struct ZoomStripVertex &vertex = strip.vertices[r * 2 + k];
				vertex.rgba = 0x3f80000000808080ULL;
				vertex.uv = (uint64)((uint32_t)(u + 8) & 0xffff) | ((uint64)((uint32_t)(v + 8) & 0xffff) << 16);
				vertex.xyz = (uint64)((uint32_t)x & 0xffff) | ((uint64)((uint32_t)y & 0xffff) << 16);
			}
		}
	}

	zbSetAD(clampRestore, 0, 8);
	afterApplyTag = zbTag(0x1000000000008004ULL, 0xe);
	uint32_t frameAddr3 = getFrameBufferAddress();
	zbSetAD(frameRestore, (uint64)(frameAddr3 >> 11) | ((uint64)(screenWidth_g >> 6) << 16), 0x4c);
	uint32_t zbufAddr = getZBufferAddress();
	zbSetAD(zbufRestore, (uint64)(zbufAddr >> 11) | 0x1000000, 0x4e);
	uint32_t offsetX = (0x800 - (screenWidth_g >> 1)) << 4;
	uint32_t offsetY = (0x800 - (screenHeight_g >> 1)) << 4;
	zbSetAD(xyoffsetRestore, zbSext(offsetX) | ((uint64)offsetY << 32), 0x18);
}

// 0x332ce0 ZoomBlurPacket::update
void ZoomBlurPacket::update(struct Rect screenRect, float amount) {
	// locals in the PS2 build (incl. inlined callees):
	// int bufferWidth;
	// int bufferHeight;
	// float blockWidth;
	// float blockHeight;
	// float noZoomRadius;
	// float noZoomShape;
	// struct MAv4 colour;
	// float scaledWidth;
	// float scaledHeight;
	// float xxbase;
	// MAreal x;
	// unsigned int x;
	// float yy;
	// unsigned int y;
	// float xx;
	// unsigned int dx;
	// float radius;
	uint32_t halfWidth = screenWidth_g >> 1;
	uint32_t halfHeight = (screenRect.y1 - screenRect.y0) >> 1;
	uint32_t right = screenWidth_g - 1;
	uint32_t bottom = screenHeight_g - 1;
	// SCISSOR_1: (0, right, 0, bottom)
	zbSetAD(scissor1, (zbSext(right) << 16) | (zbSext(bottom) << 48), 0x40);
	// CLAMP_1: region clamp, MAXU = right, MAXV = bottom
	zbSetAD(copy.clamp, (zbSext(right) << 14) | 10 | (zbSext(bottom) << 34), 8);
	struct RendererMoodSettings &mood = renderer_g->moodSettings_m;
	float colour[4];
	memcpy(colour, AP_F4(mood.zoomColour.m_Vector), sizeof colour);
	float shape = sqrtf(mood.noZoomShape);
	float radius = mood.noZoomRadius;
	float falloff = 1.0f - radius;
	float alphaScale = amount * 128.0f;
	int32_t g = zbCvtW(colour[1] * 128.0f);
	int32_t b = zbCvtW(colour[2] * 128.0f);
	int32_t r = zbCvtW(colour[0] * 128.0f);
	uint64 rgb = zbSext((uint32_t)r) | (zbSext((uint32_t)g) << 8) | (zbSext((uint32_t)b) << 16);
	uint64 q = (uint64)0x3f800000 << 32; // Q = 1.0f
	int32_t xSteps = (int32_t)(halfWidth << 4) / 20; // div (signed)
	int32_t ySteps = (int32_t)(halfHeight << 4) / 10;
	float stepX = (float)xSteps / (float)(int32_t)(halfWidth << 3);
	float stepY = (shape * (float)ySteps) / (float)(int32_t)(halfHeight << 3);
	float x0 = -1.0f;
	for (unsigned int strip = 0; strip < 20; strip++) {
		float nextX0 = x0 + stepX;
		float y = -shape;
		for (unsigned int row = 0; row < 11; row++) {
			float ySquared = y * y;
			float nextY = y + stepY;
			float x = x0;
			struct ZoomStripVertex *vertex = &apply.strips[strip].vertices[row * 2];
			for (unsigned int k = 0; k < 2; k++) {
				float d = x * x;
				x = x + stepX;
				d = d + ySquared;
				float alpha = (sqrtf(d) - radius) / falloff;
				alpha = fmaxf(0.0f, alpha); // max.s / min.s
				alpha = fminf(alpha, 1.0f);
				int32_t a = zbCvtW(alpha * alphaScale);
				vertex->rgba = rgb | (zbSext((uint32_t)a) << 24) | q;
				vertex++;
			}
			y = nextY;
		}
		x0 = nextX0;
	}
	uint32_t offsetX = (0x800 - (screenWidth_g >> 1)) << 4;
	uint32_t offsetY = (0x800 - (screenHeight_g >> 1)) << 4;
	zbSetAD(xyoffsetRestore, zbSext(offsetX) | ((uint64)offsetY << 32), 0x18);
}

// 0x332fa0 updateZoomBlur
void updateZoomBlur(unsigned int which, struct Rect &screenRect, struct MAm4 &worldToCamera, struct MAv4 cameraVelocity) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 cameraToWorld;
	// struct MAv4 viewDirection;
	// float amount;
	// MAreal result;
	if (which != 1) return;
	struct MAm4 cameraToWorld; // computed and unused, as on the PS2
	cameraToWorld.invertRotateTranslate(worldToCamera);
	float view[4];
	memcpy(view, AP_F4(worldToCamera.m_Matrix.col[2]), sizeof view);
	view[0] = -view[0];
	const float *velocity = AP_F4(cameraVelocity.m_Vector);
	float speed = view[0] * velocity[0] + view[1] * velocity[1];
	speed = speed + view[2] * velocity[2];
	speed = speed + view[3] * velocity[3];
	struct RendererMoodSettings &mood = renderer_g->moodSettings_m;
	float amount = mood.zoomSpeedAmount * (speed - mood.zoomSpeedThreshold);
	if (!(mood.zoomAmountOverride == 0.0f)) amount = mood.zoomAmountOverride;
	amount = fmaxf(0.0f, amount); // max.s / min.s
	amount = fminf(1.0f, amount);
	zoomBlurVisible_g = 0.0f < amount;
	if (zoomBlurVisible_g) zoomBlurPacket_g.update(screenRect, amount);
}

// 0x3330b0 initZoomBlur
void initZoomBlur(unsigned int which, struct Rect &screenRect) {
	if (which != 1) return;
	zoomBlurPacket_g.init(screenRect);
}

// 0x333100 getZoomBlurPacket
struct GifPacket *getZoomBlurPacket(unsigned int which) {
  return (GifPacket *)&zoomBlurPacket_g;
}

// 0x333110 getZoomBlurPacketSize
unsigned int getZoomBlurPacketSize() {
  return 0x412;
}

// 0x333118 zoomBlurVisible
bool zoomBlurVisible(unsigned int which) {
  if (which == 1) {
    return zoomBlurVisible_g;
  }
  return false;
}

