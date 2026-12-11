// STATUS: PORTED (retest 2026-12-11: RESULT OK) untested: 0x335a38 0x335e68 0x335f68 0x336270 0x3369d0 (PS2 crashes on random input; reviewed vs asm)
// bucket: platform   PS2 file: Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/materials.cpp
// Bodies: python3 -I tools/agent.py body Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/materials.cpp
#include "dpl.h"
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include "ps2_scratchpad.h"
#include <cmath>

// cvt.w.s: truncate toward zero, saturate out of range
static int32_t mtCvtW(float f) {
	if (f >= 2147483648.0f) return 0x7fffffff;
	if (f <= -2147483648.0f) return (int32_t)0x80000000u;
	if (f != f) return 0x7fffffff;
	return (int32_t)f;
}

// 0x335a38 swizzlePAL8
void swizzlePAL8(unsigned int which, uint8 *palette, uint8 *image) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned char originalPalette[1024];
	// unsigned char originalImage[8192];
	// unsigned int i;
	// unsigned int y;
	// unsigned int x;
	// unsigned int addr;
	// unsigned int column;
	// unsigned int block;
	// unsigned int y4;
	// unsigned int y3;
	// unsigned int y2;
	// unsigned int y1;
	// unsigned int y0;
	// unsigned int x5;
	// unsigned int x4;
	// unsigned int x3;
	// unsigned int x2;
	// unsigned int x1;
	// unsigned int x0;
	// unsigned int a;
	// unsigned int y5;
	// unsigned int x6;
	unsigned char originalPalette[1024];
	unsigned char originalImage[8192];
	memcpy(originalPalette, palette, sizeof(originalPalette));
	// CSM1 CLUT order: swap bits 3 and 4 of the index
	for (unsigned int i = 0; i < 0x100; i++) {
		unsigned int src = ((i & 0xe7) | ((i & 0x8) << 1) | ((i & 0x10) >> 1)) * 4;
		palette[i * 4 + 0] = originalPalette[src + 0];
		palette[i * 4 + 1] = originalPalette[src + 1];
		palette[i * 4 + 2] = originalPalette[src + 2];
		palette[i * 4 + 3] = originalPalette[src + 3];
	}
	// read the image as PSMCT32 (half width, half height) in GS memory order
	unsigned int halfHeight = envMapSourceHeight[which] >> 1;
	unsigned int halfWidth = envMapSourceWidth[which] >> 1;
	for (unsigned int y = 0; y < halfHeight; y++) {
		if (halfWidth == 0) continue;
		unsigned int yBit1 = (y & 1) << 1;
		unsigned int yBlock = (((y >> 1) & 1) + ((y >> 1) & 2)) << 6;
		unsigned int yPage = ((y >> 2) & 2) + ((y >> 1) & 8);
		for (unsigned int x = 0; x < (envMapSourceWidth[which] >> 1); x++) {
			unsigned int rowWidth = envMapSourceWidth[which] >> 1;
			const uint8 *src = image + (rowWidth * y + x) * 4;
			unsigned int column = ((x & 1) + ((x << 1) & 4) + ((x << 1) & 8) + yBit1) << 2;
			unsigned int page = (((x >> 3) & 1) + ((x >> 2) & 4) + ((x >> 1) & 0x10) + yPage) << 8;
			unsigned int d = column + yBlock + page;
			originalImage[d + 0] = src[0];
			originalImage[d + 1] = src[1];
			originalImage[d + 2] = src[2];
			originalImage[d + 3] = src[3];
		}
	}
	// write it back as PSMT8 addresses
	for (unsigned int y = 0; y < envMapSourceHeight[which]; y++) {
		unsigned int yBlock = ((y >> 2) & 1) + ((y >> 2) & 2);
		unsigned int yBit0 = (y & 1) << 1;
		unsigned int yBit1 = (y >> 1) & 1;
		unsigned int yPage = ((y >> 3) & 2) + ((y >> 2) & 8);
		for (unsigned int x = 0; x < envMapSourceWidth[which]; x++) {
			unsigned int page = ((x >> 4) & 1) + ((x >> 3) & 4) + ((x >> 2) & 0x10) + yPage;
			unsigned int swap = ((x >> 2) & 1) ^ yBit1;
			if (yBlock == 1 || yBlock == 3) swap ^= 1;
			unsigned int d = ((x & 1) + (((x >> 1) & 1) << 2) + (swap << 3) + yBit0) << 2;
			d += yBit1 + (((x >> 3) & 1) << 1) + (yBlock << 6) + (page << 8);
			image[envMapSourceWidth[which] * y + x] = originalImage[d];
		}
	}
}

// 0x335e68 swizzleMaterial
void swizzleMaterial(unsigned int which) {
	// locals in the PS2 build (incl. inlined callees):
	// struct Material *material;
	// unsigned int id;
	// struct Substance *substance;
	// struct Texture *texture;
	struct PI_MATERIAL_HANDLE handle;
	handle.handle_m = which | 0x8000000;
	struct Material *material = findMaterial(handle, nullptr);
	if (material == nullptr) return;
	struct Substance *substance;
	if (material->materialType_m == 1) substance = material->getAnimatedSubstance();
	else substance = dpl_ptr32<struct Substance>(dpl_ptr32<struct SubstanceReference>(material->_anon12.firstSubstanceReference_m)->_anon0.substance_m);
	if (substance == nullptr) return;
	struct Texture *texture;
	if ((substance->numTextures_m & 0x1f) == 0) texture = nullptr;
	else texture = dpl_ptr32<struct Texture>(dpl_ptr32<struct TextureReference>(substance->_anon8.firstTextureReference_m)->_anon0.texture_m);
	if (texture == nullptr) return;
	envMapSourceWidth[which] = texture->getWidth();
	envMapSourceHeight[which] = texture->getHeight();
	uint8 *image = dpl_ptr32<uint8>(texture->_anon28.pixmap_m[1]);   // PAL8: pixmap 0 is the palette, pixmap 1 the image
	uint8 *palette = dpl_ptr32<uint8>(texture->_anon28.pixmap_m[0]);
	swizzlePAL8(which, palette, image);
	envMapPalettes[which] = palette;
	envMapImages[which] = image;
}

// 0x335f68 initDummyMaterials
void initDummyMaterials() {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int i;
	// uint64 low;
	for (unsigned int bin = 0; bin < 0x5b; bin++) {
		dummyTextureReferences_g[bin].initDummyTextureReference(&dummyTextures_g[bin]);
		dummySubstances_g[bin].initDummySubstance(bin, &dummySubstancesPrivate_g[bin], &dummyTextureReferences_g[bin]);
		dummySubstanceReferences_g[bin].initDummySubstanceReference(&dummySubstances_g[bin]);
		dummyMaterials_g[bin].initDummyMaterial(&dummySubstanceReferences_g[bin]);
	}
	movieFrameTextureReference_g.initDummyTextureReference(&movieFrameTexture_g);
	movieFrameSubstance_g.initMovieFrameSubstance(0x22, &movieFrameSubstancePrivate_g, &movieFrameTextureReference_g);
	movieFrameSubstanceReference_g.initDummySubstanceReference(&movieFrameSubstance_g);
	movieFrameMaterial_g.initDummyMaterial(&movieFrameSubstanceReference_g);
	shadowTextureReference_g.initDummyTextureReference(&shadowTexture_g);
	shadowSubstance_g.initShadowSubstance(0x23, &shadowSubstancePrivate_g, &shadowTextureReference_g);
	shadowSubstanceReference_g.initDummySubstanceReference(&shadowSubstance_g);
	shadowMaterial_g.initDummyMaterial(&shadowSubstanceReference_g);
	envMapRegisters[0].alpha._anon0.data = 0x88;
	envMapRegisters[0].alpha._anon0.addr = 0x42;
	envMapRegisters[1].alpha._anon0.data = 0x48;
	envMapRegisters[1].alpha._anon0.addr = 0x42;
	for (unsigned int i = 0; i < 2; i++) {
		envMapTexture_g[i].initDummyTexture32bit(envMapImage_g[i], &envMapTexturePrivate_g[i], 0x20, 0x20);
		envMapTexture_g[i + 2].initDummyTexture32bit(envMapImage_g[i], &envMapTexturePrivate_g[i + 2], 0x20, 0x20);
		envMapTexture_g[i].setRegisters((struct RegisterSetting *)&envMapRegisters[0], 1);
		envMapTexture_g[i + 2].setRegisters((struct RegisterSetting *)&envMapRegisters[1], 1);
	}
	fogClutTexture_g.initDummyTexture32bit(fogClutPixmap_g, &fogClutTexturePrivate_g, 0x10, 0x10);
	// reserveEnvMaps(), inlined
	for (unsigned int i = 0; i < 2; i++) {
		envMapVramAddr[i] = reserveVram(0x16, 0x400);
		reserveVram(0x17, 0x400);
		reserveVram(0x1e, 0x400);
	}
	envMapPalettes[0] = nullptr;
	envMapPalettes[1] = nullptr;
	envMapImages[0] = nullptr;
	envMapImages[1] = nullptr;
}

// 0x336270 drawEnvMap
void drawEnvMap(struct MAm4 &worldToCamera, struct MAv4 sunDirection) {
	// locals in the PS2 build (incl. inlined callees):
	// uint8 *envMap_scratchpad;
	// uint8 *envMapClut;
	// uint8 *envMapClut_scratchpad;
	// int whichSource;
	// float oneOnFour;
	// float threeOnFour;
	// float tiny;
	// struct MAm4 cameraToWorld;
	// struct MAv4 cameraPosition;
	// float scanY;
	// uint8 *envMapImage_uncached;
	// float sourceWidth;
	// float sourceHeight;
	// unsigned int sourceWidthI;
	// unsigned int sourceHeightI;
	// float halfSourceWidth;
	// float halfSourceHeight;
	// float shift;
	// float twoOnEnvMapHeight;
	// uint8 *pixel1;
	// uint8 *pixel0;
	// unsigned int y;
	// unsigned int x;
	// MAreal result;
	// uint128_t t1;
	// uint128_t t2;
	// unsigned int row;
	// float minX;
	// unsigned int left;
	// unsigned int right;
	// float scanX;
	// uint8 *pixel;
	// uint8 *pixel2;
	// float oneOnSix;
	// float twoOnPi;
	// unsigned int column;
	// float x;
	// float y;
	// float r2;
	// struct MAv4 reflectedWorld;
	// float sunBrightness;
	// float brightness2;
	// float brightness4;
	// float brightness5;
	// float thetaWorld;
	// float phiWorld;
	// int xx;
	// int yy;
	// uint8 *source;
	// float result;
	// MAreal dummy;
	// float abs_y;
	// MAreal x;
	// float r;
	// struct MAv4 x;
	// int8 *ptr;
	if (envMapImages[0] == nullptr) {
		swizzleMaterial(0);
		swizzleMaterial(1);
		if (envMapImages[0] == nullptr) return;
		for (unsigned int i = 0; i < 32 * 32; i++) {
			envMapImage_g[0][i * 4 + 3] = 0x80;
			envMapImage_g[1][i * 4 + 3] = 0x80;
		}
	}
	// renderer.h inlines: night map when useNightEnvMap_m or indoors
	unsigned int whichSource = 0;
	if (renderer_g->useNightEnvMap_m || renderer_g->moodSettings_m.indoors) whichSource = 1;
	uint8 *envMapClut = envMapPalettes[whichSource];
	// image to scratchpad + 0x400, palette to scratchpad + 0
	copyToScratchpad(PS2_SPR(0x400), envMapImages[whichSource],
		envMapSourceWidth[whichSource] * envMapSourceHeight[whichSource]);
	copyToScratchpad(PS2_SPR(0), envMapClut, 0x400);
	const unsigned char *envMap_scratchpad = (const unsigned char *)PS2_SPR(0);

	// sun direction in camera space: worldToCamera * sunDirection (VU0 mula/madda chain)
	const float *sd = AP_F4(sunDirection.m_Vector);
	float sunCam[4];
	for (int l = 0; l < 4; l++) {
		float acc = AP_F4(worldToCamera.m_Matrix.col[0])[l] * sd[0];
		acc = acc + AP_F4(worldToCamera.m_Matrix.col[1])[l] * sd[1];
		acc = acc + AP_F4(worldToCamera.m_Matrix.col[2])[l] * sd[2];
		sunCam[l] = acc + AP_F4(worldToCamera.m_Matrix.col[3])[l] * sd[3];
	}
	const float tiny = 1e-08f;   // 0x322bcc77
	struct MAm4 cameraToWorld;
	cameraToWorld.invertRotateTranslate(worldToCamera);
	struct MAv4 cameraPosition;
	cameraPosition.m_Vector = cameraToWorld.m_Matrix.col[3];
	AP_F4(cameraPosition.m_Vector)[1] = 0.0f;
	float *cp = AP_F4(cameraPosition.m_Vector);
	float *pp = AP_F4(prevCameraPosition_g.m_Vector);
	float dx = cp[0] - pp[0], dy = cp[1] - pp[1], dz = cp[2] - pp[2];
	float dist2 = dx * dx + dy * dy;
	dist2 = dist2 + dz * dz;
	prevCameraPosition_g.m_Vector = cameraPosition.m_Vector;
	envmapShift_g = envmapShift_g + sqrtf(dist2) * envMapMovementScale_g;
	envmapShift_g = fmodf(envmapShift_g, 1.0f);

	const float *specular = AP_F4(renderer_g->moodSettings_m.carSpecularColour.m_Vector);
	unsigned int sourceWidthI = envMapSourceWidth[whichSource];
	float sourceWidth = (float)sourceWidthI;        // unsigned -> float
	unsigned int sourceHeightI = envMapSourceHeight[whichSource];
	float sourceHeight = (float)sourceHeightI;
	int widthInt = mtCvtW(sourceWidth);
	int heightInt = mtCvtW(sourceHeight);
	float halfSourceHeight = sourceHeight * 0.5f;
	float shift = envmapShift_g;
	float halfSourceWidth = sourceWidth * 0.5f;
	// sun vector as used by the outer product: (s.x, -s.z, s.y)
	float sunX = 0.0f + sunCam[0];
	float sunY = 0.0f - sunCam[2];
	float sunZ = 0.0f + sunCam[1];

	float scanY = 1.0f;
	for (unsigned int row = 0; row < 32; row++) {
		float scanY2 = scanY * scanY;
		float minX = -sqrtf(1.0f - scanY2);
		int rightI = mtCvtW((1.0f - minX) * 16.0f + 1.0f);
		int64_t right = rightI < 0x1f ? rightI : 0x1f;             // pminw (signed)
		int leftI = mtCvtW((minX + 1.0f) * 16.0f - 1.0f);
		unsigned int left = (unsigned int)(leftI > 0 ? leftI : 0); // pmaxw (signed)
		float leftF = (float)left;
		float scanX = 1.0f - (leftF + leftF) * 0.03125f;
		float nextScanY = scanY - 0.0625f;
		unsigned int idx = (row * 0x20 + left) * 4;
		unsigned char *pixel = &envMapImage_g[0][idx];   // PS2 writes via the uncached alias 0x304b7380
		unsigned char *pixel2 = &envMapImage_g[1][idx];  // 0x304b8380
		for (unsigned int column = left; column < (unsigned int)right; column++) {
			// PS2 FPU: sqrt.s of a negative operand gives sqrt(|x|)
			float z = sqrtf(fabsf(1.0f - (scanX * scanX + scanY2)));
			float twoZ = z + z;
			float rx = (scanX + scanX) * z;
			float ry = (scanY + scanY) * z;
			float rz2 = twoZ * z;
			// reflected = (0,0,1,0) - (rx, ry, rz2, 0)
			float r[4] = { 0.0f - rx, 0.0f - ry, 1.0f - rz2, 0.0f - 0.0f };
			// vopmula / vmadda.x / vopmsub: x lane
			float acc = r[1] * sunZ;
			acc = acc + r[0] * sunX;
			float sunDot = acc - sunY * r[2];
			float reflectedWorld[4];
			for (int l = 0; l < 4; l++) {
				float a = AP_F4(cameraToWorld.m_Matrix.col[0])[l] * r[0];
				a = a + AP_F4(cameraToWorld.m_Matrix.col[1])[l] * r[1];
				a = a + AP_F4(cameraToWorld.m_Matrix.col[2])[l] * r[2];
				reflectedWorld[l] = a + AP_F4(cameraToWorld.m_Matrix.col[3])[l] * r[3];
			}
			float sunBrightness = sunDot > 0.0f ? sunDot : 0.0f;   // max.s with 0
			float brightness2 = sunBrightness * sunBrightness;
			float rwx = reflectedWorld[0];
			float rwz = reflectedWorld[2];
			float brightness4 = brightness2 * brightness2;
			float absX = fabsf(rwx);
			float brightness5 = brightness4 * sunBrightness;
			absX = absX + tiny;
			float b = brightness5 * brightness5;
			b = b * 255.0f;
			int32_t red = mtCvtW(specular[0] * b);     // vftoi0
			int32_t green = mtCvtW(specular[1] * b);
			int32_t blue = mtCvtW(specular[2] * b);
			float thetaWorld;
			if (0.0f <= rwz) thetaWorld = 0.25f - 0.25f * ((rwz - absX) / (rwz + absX));
			else thetaWorld = 0.75f - 0.25f * ((rwz + absX) / (absX - rwz));
			if (rwx < 0.0f) thetaWorld = -thetaWorld;
			float rwy = reflectedWorld[1];
			float a2 = rwy * rwy;
			float tx = (halfSourceWidth - 0.5f) * thetaWorld;
			float hh = halfSourceHeight - 0.5f;
			a2 = a2 * rwy;
			tx = tx + halfSourceWidth;
			float shifted = sourceWidth * shift;
			a2 = a2 * 0.16666667f;     // 0x3e2aaaab
			float wm1 = sourceWidth - 1.0f;
			float cx = wm1 < tx ? wm1 : tx;        // min.s
			cx = cx > 0.0f ? cx : 0.0f;            // max.s
			float phiWorld = rwy + a2;
			shifted = shifted + cx;
			phiWorld = phiWorld * 0.63661975f;     // 0x3f22f983
			int xx = mtCvtW(shifted) & (widthInt - 1);
			float ty = hh * phiWorld;
			ty = ty + halfSourceHeight;
			ty = sourceHeight - ty;
			unsigned int hm1 = (unsigned int)(heightInt - 1);
			float hm1F = (float)hm1;               // unsigned -> float
			float cy = hm1F < ty ? hm1F : ty;
			cy = cy > 0.0f ? cy : 0.0f;
			int yy = mtCvtW(cy);
			scanX = scanX - 0.0625f;
			uint32_t off = 0x400u + (uint32_t)(yy * widthInt) + (uint32_t)xx;
			unsigned int texel = envMap_scratchpad[off];
			const unsigned char *clut = envMap_scratchpad + texel * 4;
			pixel[1] = (unsigned char)green;
			pixel[0] = (unsigned char)red;
			pixel[2] = (unsigned char)blue;
			pixel2[0] = clut[0];
			pixel += 4;
			pixel2[1] = clut[1];
			pixel2[2] = clut[2];
			pixel2 += 4;
		}
		scanY = nextScanY;
	}
}

// 0x336960 __static_initialization_and_destruction_0
// same signature as 0x103c38 (__static_initialization_and_destruction_0): GCC emits several copies of ctors/dtors; port it once there.

// 0x336970 power
float power(float x, float e) {
	// locals in the PS2 build (incl. inlined callees):
	// float result;
	// int ei;
	// MAreal x;
  float fVar1;
  uint ei;
  
                    /* end of inlined section */
  fVar1 = 1.0f;
  for (ei = (uint)mtCvtW(e * 4.0f); ei != 0; ei = (uint)((int)ei >> 1)) {
    if ((ei & 1) != 0) {
      fVar1 = fVar1 * x;
    }
    x = x * x;
  }
                    /* end of inlined section */
  return SQRT(SQRT(fVar1));
}

// 0x3369d0 reserveEnvMaps
void reserveEnvMaps() {
	for (unsigned int i = 0; i < 2; i++) {
		envMapVramAddr[i] = reserveVram(0x16, 0x400);
		reserveVram(0x17, 0x400);
		reserveVram(0x1e, 0x400);
	}
}

// 0x336a48 getDummyMaterial
struct Material *getDummyMaterial(unsigned int bin) {
  if (bin < 0x5b) {
    return dummyMaterials_g + bin;
  }
  return dummyMaterials_g;
}

// 0x336a70 getMovieFrameMaterial
struct Material *getMovieFrameMaterial() {
  return &movieFrameMaterial_g;
}

// 0x336a80 getShadowMaterial
struct Material *getShadowMaterial() {
  return &shadowMaterial_g;
}

// 0x336a90 getEnvMapTexture
struct Texture *getEnvMapTexture(unsigned int which) {
  return envMapTexture_g + which;
}

// 0x336aa8 getEnvMapTEX0
uint64 getEnvMapTEX0(unsigned int which) {
	// locals in the PS2 build (incl. inlined callees):
	// int result;
	unsigned int address = envMapVramAddr[which];
	// TBW 1, PSMT8, 64x64, CLUT not loaded
	return (uint64)(address >> 6) | ((uint64)1 << 14) | 0x14000000ull | 0x140000000ull | 0x400000000ull;
}

// 0x336af8 getEnvMapPRIM
uint64 getEnvMapPRIM() {
  return 0x5c;
}

// 0x336b00 getEnvMapAddr
unsigned int getEnvMapAddr(unsigned int which) {
	// locals in the PS2 build (incl. inlined callees):
	// int result;
	int index = (int)which < 1 ? (int)which : 1; // pminw (signed)
	return envMapVramAddr[index];
}

// 0x336b20 getFogClutTexture
struct Texture *getFogClutTexture() {
  return &fogClutTexture_g;
}

// 0x336b30 getFogClutAddr
unsigned int getFogClutAddr() {
  return 0xfff00;
}

// 0x336b40 getFogClutPixmap
uint8 *getFogClutPixmap() {
  return fogClutPixmap_g;
}

// 0x336b50 showEnvMap
void showEnvMap(struct PS2Viewport *viewport) {
  return;
}

// 0x336b58 _GLOBAL_$I$z__Projects_PlatformCore_Ps2_PS2_Renderer_Renderer_materials.cppHmaaaa
void _GLOBAL__I_z__Projects_PlatformCore_Ps2_PS2_Renderer_Renderer_materials_cppHmaaaa() {
	// empty in original (its __static_initialization_and_destruction_0, 0x336960, does nothing)
}

