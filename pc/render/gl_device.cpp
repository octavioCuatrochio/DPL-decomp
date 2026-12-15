// SDL3 + OpenGL 3.3 core device for the PC build (see gl_device.h).
#include "../rt/pc_arena.h"
#include "gl_device.h"
#include "pc_fpmode.h"
#include "../rt/sys_alloc.h"
#include "../rt/pc_snapshot.h"

#include <SDL3/SDL.h>
#include <epoxy/gl.h>

#include <cstdio>
#include <execinfo.h>
#include <cstdlib>
#include <cstring>
#include <unordered_map>
#include <vector>

extern "C" void pc_raise_intc(int cause);
extern "C" uint64_t pcsnap_portable_arena_hash();

namespace pcgl {
bool fixed_time();
namespace {

SDL_Window *g_window = nullptr;
SDL_GLContext g_ctx = nullptr;
int g_ps2W = 640, g_ps2H = 448;
int g_vpX = 0, g_vpY = 0, g_vpW = 1, g_vpH = 1;   // the PS2 picture inside the window
// the picture is drawn off screen: the frame (colour 0), the PS2 lighting buffer (colour 1: the lighting passes,
// added onto the frame by the Lighting packet) and depth / stencil; g_lightFbo draws into the lighting buffer alone
GLuint g_sceneFbo = 0, g_lightFbo = 0, g_sceneCol = 0, g_lightTex = 0, g_sceneDS = 0;
bool g_lightTarget = false;   // target_lighting(true): the 2D draws go to the lighting buffer
int g_dimx = 0;               // set_dimx
bool g_frame16 = false;       // the frame is the PS2's 16-bit 3D frame: from begin_frame until the lighting packet
bool frame16_enabled() {
	static const bool on = getenv("DPL_PC_NO_FRAME16") == nullptr && getenv("DPL_PC_NO_LIGHT16") == nullptr;   // debug: 8-bit GL blending
	return on;
}
GLuint g_progAlphaMark = 0, g_alphaCopy = 0, g_emptyVao = 0;
int g_alphaCopyW = 0, g_alphaCopyH = 0;
int g_sceneW = 0, g_sceneH = 0;
void bind_scene() {
	glBindFramebuffer(GL_FRAMEBUFFER, g_sceneFbo);
	const GLenum one = GL_COLOR_ATTACHMENT0;
	glDrawBuffers(1, &one);
	glReadBuffer(GL_COLOR_ATTACHMENT0);
}
uint64_t g_frame = 0;
uint64_t g_lastPresentNs = 0;
pcrt::vector<uint8_t> g_pendingPrev;   // a snapshot's last displayed picture, uploaded by begin_frame
int g_pendingPrevW = 0, g_pendingPrevH = 0;

GLuint g_prog2d = 0, g_vao = 0, g_vbo = 0, g_white = 0;
GLuint g_prog3d = 0;
GLuint g_progDisplay = 0, g_progVol = 0, g_progLight = 0, g_volVao = 0, g_volVbo = 0, g_quadVao = 0, g_quadVbo = 0;
GLuint g_progFx = 0, g_prevTex = 0, g_fxCap = 0;
int g_prevW = 0, g_prevH = 0, g_fxCapW = 0, g_fxCapH = 0;
bool g_prevValid = false;
GLuint g_progScr = 0, g_scrVao = 0, g_scrVbo = 0;
GLuint g_progFog = 0, g_depthTex = 0, g_fogClut = 0, g_progPost = 0, g_capTex = 0;
int g_capW = 0, g_capH = 0;
struct PostRT { GLuint tex = 0, fbo = 0; int w = 0, h = 0; };
PostRT g_rt[16];
int g_depthTexW = 0, g_depthTexH = 0;
struct U3d { GLint mxl, lodK, trilinear, clip, normal, st, ambient, lightDir, lightCol, dirAmbient, dMin1, program, reflect, emissive, alpha, tex, alphaRef, atst, morph, alphaPass, numBones, bones, posScale; } g_u3;
pcrt::unordered_map<uint32_t, int> g_texLevels;   // GL texture -> mip levels uploaded past level 0 (texture_mips)
struct MeshGL { GLuint vao, vbo; int count; };
pcrt::unordered_map<const void *, MeshGL> g_meshes;
GLint g_uScreen = -1, g_uTex = -1;
pcrt::unordered_map<const void *, GLuint> g_textures;

const char *kVs2d = R"(#version 330 core
layout(location = 0) in vec2 aPos;
layout(location = 1) in vec2 aUV;
layout(location = 2) in vec4 aCol;
uniform vec2 uScreen;
out vec2 vUV;
out vec4 vCol;
void main() {
	// + 0.5: the GS samples pixel i at coordinate i, GL at its centre (see projection() in gl_models.cpp)
	vec2 ndc = vec2((aPos.x + 0.5) / uScreen.x * 2.0 - 1.0, 1.0 - (aPos.y + 0.5) / uScreen.y * 2.0);
	gl_Position = vec4(ndc, 0.0, 1.0);
	vUV = aUV;
	vCol = aCol;
})";
// PS2 modulate: colour = texel * vertex * 2 (0x80 = 1.0), alpha likewise
const char *kFs2d = R"(#version 330 core
in vec2 vUV;
in vec4 vCol;
uniform sampler2D uTex;
uniform int uAlphaBit;   // 0: every pixel, 1: those whose As has bit 7 set only, 2: the others only
out vec4 oCol;
// The PS2 lighting buffer is PSMCT16S and every GS write to it is blended in 8-bit integers, dithered (DTHE 1, the
// 3D bins' DIMX 0x0213465713025746), clamped (COLCLAMP) and stored as 5 bits per channel: small additive lights
// (vertex colours 2..10) mostly vanish or step by 8. Done here per draw: the shader reads the buffer (texture barrier
// before the draw), works out what the GS stores and writes the difference, which the GL adds (float buffer: one
// draw's own overlapping triangles still accumulate).
uniform int uLightQ;          // 1: the lighting buffer output is stored this way (2D: the one output)
uniform int uFrameQ;          // 1: the frame output too (3D draws before the lighting packet: the 16-bit frame)
uniform int uLightBlend;      // pcgl::Blend
uniform sampler2D uLightDst;  // the buffers themselves
uniform sampler2D uFrameDst;
uniform vec4 uQVp;            // window viewport x, y, w, h
uniform vec2 uQPs2;           // PS2 screen size
uniform int uDimx;            // 0 full, 1 half, 2 none (getDIMX(bin))
const float kQDimx[16] = float[16](-2.0, -4.0, -1.0, -3.0, 2.0, 0.0, 3.0, 1.0, -1.0, -3.0, -2.0, -4.0, 3.0, 1.0, 2.0, 0.0);
const float kQDimxHalf[16] = float[16](0.0, 1.0, 0.0, 1.0, 2.0, 3.0, 2.0, 3.0, 0.0, 1.0, 0.0, 1.0, 2.0, 3.0, 2.0, 3.0);
// rotated: the 2D lighting-buffer draws (the road specular strips), whose stores the PS2 dumps show dithered with
// DIMX rotated by 180 degrees (DIMX[3 - y][3 - x]: correlation 0.99 at frame 2600, 0.74 at 2200); the 3D sun passes
// and the frame match DIMX[y][x]
vec4 gs_store16(sampler2D dst, vec3 c, float as, float aOut, bool rotated) {   // c: the source colour 0..1, as: the GS As (0x80 = 1.0)
	ivec2 p = ivec2(floor((gl_FragCoord.xy - uQVp.xy) / uQVp.zw * uQPs2));
	p.y = int(uQPs2.y) - 1 - p.y;
	int k = rotated ? (3 - (p.y & 3)) * 4 + (3 - (p.x & 3)) : (p.y & 3) * 4 + (p.x & 3);
	float d = uDimx == 0 ? kQDimx[k] : uDimx == 1 ? kQDimxHalf[k] : 0.0;
	vec3 cs = floor(c * 255.0 + 0.001);
	vec3 cd = floor(texelFetch(dst, ivec2(gl_FragCoord.xy), 0).rgb * 255.0 + 0.5);
	vec3 r;
	if (uLightBlend == 0) r = cs;                                       // Opaque
	else if (uLightBlend == 1) r = floor((cs - cd) * as / 128.0) + cd;  // (Cs - Cd) * As + Cd
	else if (uLightBlend == 2) r = floor(cs * as / 128.0) + cd;         // Cs * As + Cd
	else if (uLightBlend == 3) r = floor(-cs * as / 128.0) + cd;        // Cd - Cs * As
	else if (uLightBlend == 4) r = floor(cs * as / 128.0);              // Cs * As
	else r = cs + floor(cd * as / 128.0);                               // Cs + Cd * As
	vec3 q = floor(clamp(r + d, 0.0, 255.0) / 8.0) * 8.0;
	// the replacing blends write the stored value (blending off: the last triangle wins, as on the GS); the adding
	// ones the change, added by the GL (overlapping triangles of one draw then accumulate)
	bool replaces = uLightBlend == 0 || uLightBlend == 1 || uLightBlend == 4;
	return vec4((replaces ? q : q - cd) / 255.0, aOut);
}
void main() {
	vec4 t = texture(uTex, vUV);
	// GS modulate: (texel * vertex) >> 7 on 0..255 values; alpha 0x80 = 1.0 in the blend
	vec3 rgb = t.rgb * vCol.rgb * (255.0 / 128.0);
	float a = t.a * vCol.a * (255.0 / 128.0) * (255.0 / 128.0);
	float as = floor(floor(t.a * 255.0 + 0.5) * floor(vCol.a * 255.0 + 0.5) / 128.0);
	if (uAlphaBit == 1 && as < 128.0) discard;
	if (uAlphaBit == 2 && as >= 128.0) discard;
	oCol = vec4(clamp(rgb, 0.0, 1.0), clamp(a, 0.0, 1.0));
	if (uLightQ == 1) oCol = gs_store16(uLightDst, oCol.rgb, as, oCol.a, uFrameQ == 0);
})";

// 3D: the VU1 static-model programs (vuD4DL...): position = clip matrix * integer position; s/t from the two texture
// parameters; colour = ambient + clamped directional terms (0x80 = 1.0), then the GS modulate with the texture.
const char *kVs3d = R"(#version 330 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec2 aAB;
layout(location = 2) in vec3 aNrm;
layout(location = 3) in vec4 aVc;
layout(location = 4) in vec4 aMorph;
layout(location = 5) in vec3 aDNrm;
uniform mat4 uClip;
uniform vec2 uMorph;
uniform int uNumBones;
uniform mat4 uBones[32];
uniform vec3 uPosScale;
uniform mat3 uNormal;
uniform vec4 uST;
uniform vec3 uAmbient;
uniform vec3 uLightDir[3];
uniform vec3 uLightCol[3];
uniform vec3 uDirAmbient;
uniform float uDMin1;
uniform int uProgram;
uniform float uReflect;
uniform float uEmissive;
uniform float uAlpha;
out vec2 vUV;
noperspective out vec3 vCol;   // GS Gouraud: linear on the screen (only STQ is perspective)
noperspective out vec3 vSun;
noperspective out float vAlpha;
noperspective out float vQ;   // the GS's Q = 1 / w, linear on the screen
void main() {
	float mw = uMorph.x + uMorph.y * aMorph.w;   // vuCAR / vuD4CAR: damage1 + (damage2 - damage1) * m
	vec3 n;
	if (uNumBones > 0) {   // vuD4PED: two bones per vertex, lit in bone x's space
		int bx = int(aMorph.x), by = int(aMorph.y);
		vec4 p = vec4(aPos * uPosScale, 1.0);
		gl_Position = uClip * ((uBones[by] * p) * (aMorph.w / 248.0) + (uBones[bx] * p) * (aMorph.z / 248.0));
		n = mat3(uBones[bx]) * aNrm;
	} else {
		gl_Position = uClip * vec4(aPos + aMorph.xyz * mw, 1.0);
		// the lights are taken into object space (M^T L) and dotted with the raw normal
		n = uNormal * (aNrm + aDNrm * mw);
	}
	vUV = vec2(uST.x * aAB.x - uST.y * aAB.y + uST.z, uST.y * aAB.x + uST.x * aAB.y + uST.w);
	vQ = 1.0 / gl_Position.w;
	if (uProgram == 0) {   // vuD4DL
		float d0 = max(dot(n, uLightDir[0]), 0.0);
		float d1 = max(dot(n, uLightDir[1]), uDMin1);
		float d2 = max(dot(n, uLightDir[2]), 0.0);
		float w = dot(n, uDirAmbient);
		vec3 k = vec3(1.0) - aVc.rgb * uReflect;
		vec3 c = (uAmbient * 128.0 * (w + 1.0) + uLightCol[1] * d1 + uLightCol[2] * d2) * k + aVc.rgb * uEmissive;
		vCol = trunc(min(c, vec3(255.0)));          // ftoi0
		vSun = trunc(min(uLightCol[0] * d0 * k, vec3(255.0)));
		vAlpha = uAlpha;
	} else if (uProgram == 3) {   // debug (DPL_PC_SHOW_NORMALS): the world normal as colour
		vCol = (normalize(n) * 0.5 + 0.5) * 128.0;
		vSun = vec3(0.0);
		vAlpha = 1.0;
	} else if (uProgram == 2) {   // vuD4SCAR env-map pass: sphere map from the camera-space normal, STQ = (xy + 128, 256)
		vUV = (n.xy + vec2(128.0)) / 256.0;
		vCol = vec3(128.0);
		vSun = vec3(0.0);
		vAlpha = uAlpha;
	} else {               // vuDLC
		vec3 d = max(vec3(dot(n, uLightDir[0]), dot(n, uLightDir[1]), dot(n, uLightDir[2])) * 0.0078125, vec3(0.0));
		vec3 c = (uAmbient + uLightCol[1] * d.y + uLightCol[2] * d.z) * aVc.rgb;
		vCol = trunc(min(c, vec3(255.0)));
		vSun = trunc(min(uLightCol[0] * d.x * aVc.rgb, vec3(255.0)));
		vAlpha = trunc(min(uAlpha * aVc.a, 255.0)) / 128.0;   // alpha / 128 * vc.a
	}
})";
const char *kFs3d = R"(#version 330 core
in vec2 vUV;
noperspective in vec3 vCol;
noperspective in vec3 vSun;
noperspective in float vAlpha;
noperspective in float vQ;
uniform sampler2D uTex;
uniform int uMxl;
uniform float uLodK;
uniform int uTrilinear;
uniform float uAlphaRef;
uniform int uAlphaPass;   // 0: every pixel, 1: the pixels passing ATST only, 2: the others only
uniform int uAtst;
uniform int uProgram;
uniform int uToLight;     // 1: the textured colour goes to the lighting buffer (colour 1) only
uniform float uSunOn;    // 1: the lighting pass goes to the lighting buffer (colour 1); 0: it is lost (drawn after the buffer was applied)        // GS ATST: 2 LESS, 3 LEQUAL, 4 EQUAL, 5 GEQUAL, 6 GREATER, 7 NOTEQUAL
layout(location = 0) out vec4 oCol;
layout(location = 1) out vec4 oLight;
// The PS2 lighting buffer is PSMCT16S and every GS write to it is blended in 8-bit integers, dithered (DTHE 1, the
// 3D bins' DIMX 0x0213465713025746), clamped (COLCLAMP) and stored as 5 bits per channel: small additive lights
// (vertex colours 2..10) mostly vanish or step by 8. Done here per draw: the shader reads the buffer (texture barrier
// before the draw), works out what the GS stores and writes the difference, which the GL adds (float buffer: one
// draw's own overlapping triangles still accumulate).
uniform int uLightQ;          // 1: the lighting buffer output is stored this way (2D: the one output)
uniform int uFrameQ;          // 1: the frame output too (3D draws before the lighting packet: the 16-bit frame)
uniform int uLightBlend;      // pcgl::Blend
uniform sampler2D uLightDst;  // the buffers themselves
uniform sampler2D uFrameDst;
uniform vec4 uQVp;            // window viewport x, y, w, h
uniform vec2 uQPs2;           // PS2 screen size
uniform int uDimx;            // 0 full, 1 half, 2 none (getDIMX(bin))
const float kQDimx[16] = float[16](-2.0, -4.0, -1.0, -3.0, 2.0, 0.0, 3.0, 1.0, -1.0, -3.0, -2.0, -4.0, 3.0, 1.0, 2.0, 0.0);
const float kQDimxHalf[16] = float[16](0.0, 1.0, 0.0, 1.0, 2.0, 3.0, 2.0, 3.0, 0.0, 1.0, 0.0, 1.0, 2.0, 3.0, 2.0, 3.0);
// rotated: the 2D lighting-buffer draws (the road specular strips), whose stores the PS2 dumps show dithered with
// DIMX rotated by 180 degrees (DIMX[3 - y][3 - x]: correlation 0.99 at frame 2600, 0.74 at 2200); the 3D sun passes
// and the frame match DIMX[y][x]
vec4 gs_store16(sampler2D dst, vec3 c, float as, float aOut, bool rotated) {   // c: the source colour 0..1, as: the GS As (0x80 = 1.0)
	ivec2 p = ivec2(floor((gl_FragCoord.xy - uQVp.xy) / uQVp.zw * uQPs2));
	p.y = int(uQPs2.y) - 1 - p.y;
	int k = rotated ? (3 - (p.y & 3)) * 4 + (3 - (p.x & 3)) : (p.y & 3) * 4 + (p.x & 3);
	float d = uDimx == 0 ? kQDimx[k] : uDimx == 1 ? kQDimxHalf[k] : 0.0;
	vec3 cs = floor(c * 255.0 + 0.001);
	vec3 cd = floor(texelFetch(dst, ivec2(gl_FragCoord.xy), 0).rgb * 255.0 + 0.5);
	vec3 r;
	if (uLightBlend == 0) r = cs;                                       // Opaque
	else if (uLightBlend == 1) r = floor((cs - cd) * as / 128.0) + cd;  // (Cs - Cd) * As + Cd
	else if (uLightBlend == 2) r = floor(cs * as / 128.0) + cd;         // Cs * As + Cd
	else if (uLightBlend == 3) r = floor(-cs * as / 128.0) + cd;        // Cd - Cs * As
	else if (uLightBlend == 4) r = floor(cs * as / 128.0);              // Cs * As
	else r = cs + floor(cd * as / 128.0);                               // Cs + Cd * As
	vec3 q = floor(clamp(r + d, 0.0, 255.0) / 8.0) * 8.0;
	// the replacing blends write the stored value (blending off: the last triangle wins, as on the GS); the adding
	// ones the change, added by the GL (overlapping triangles of one draw then accumulate)
	bool replaces = uLightBlend == 0 || uLightBlend == 1 || uLightBlend == 4;
	return vec4((replaces ? q : q - cd) / 255.0, aOut);
}
void main() {
	vec4 t;
	if (uProgram == 3) t = vec4(1.0, 1.0, 1.0, 128.0 / 255.0);
	else if (uMxl > 0) {   // GS TEX1 LCM 0: LOD = log2(1 / Q) + K
		float lod = -log2(vQ) + uLodK;
		float l = uTrilinear == 1 ? clamp(lod, 0.0, float(uMxl)) : clamp(floor(lod + 0.5), 0.0, float(uMxl));
		t = textureLod(uTex, vUV, l);
	} else t = texture(uTex, vUV);
	float ta = t.a * (255.0 / 128.0);
	float as = floor(floor(t.a * 255.0 + 0.5) * floor(vAlpha * 128.0 + 0.5) / 128.0);   // GS modulate: (At * Av) >> 7
	bool pass = uAtst == 2 ? as < uAlphaRef : uAtst == 3 ? as <= uAlphaRef : uAtst == 4 ? as == uAlphaRef
			: uAtst == 5 ? as >= uAlphaRef : uAtst == 6 ? as > uAlphaRef : as != uAlphaRef;
	if (uAlphaPass == 1 && !pass) discard;
	if (uAlphaPass == 2 && pass) discard;
	if (uAlphaPass == 3 && as < 128.0) discard;   // the stencil mark: opaque pixels only
	if (uAlphaPass == 4 && as >= 128.0) discard;  // the others (frame alpha bit 7 clear)
	// GS modulate (texel * colour / 128, clamped) for the texture pass into the frame; the lighting pass (sun) into
	// the PS2's lighting buffer, added onto the frame by the Lighting packet (after the shadows blacked it out)
	vec3 base = clamp(t.rgb * vCol / 128.0, 0.0, 1.0);
	vec3 sun = clamp(t.rgb * vSun / 128.0, 0.0, 1.0) * uSunOn;
	float a = clamp(ta * vAlpha, 0.0, 1.0);
	oCol = vec4(base, a);
	oLight = uToLight == 1 ? vec4(base, a) : vec4(sun, a);
	if (uLightQ == 1) oLight = gs_store16(uLightDst, oLight.rgb, as, a, false);
	if (uFrameQ == 1) oCol = gs_store16(uFrameDst, oCol.rgb, as, a, false);
})";

const char *kVsFog = R"(#version 330 core
layout(location = 0) in vec2 aPos;
uniform vec2 uScreen;
void main() { gl_Position = vec4(aPos.x / uScreen.x * 2.0 - 1.0, 1.0 - aPos.y / uScreen.y * 2.0, 0.0, 1.0); })";
const char *kFsFog = R"(#version 330 core
uniform sampler2D uDepth;
uniform sampler2D uClut;   // 256 x 1, RGBA8
uniform vec4 uDepthRect;   // GL window pixels of the depth copy: x, y, w, h
uniform vec4 uZ;           // near, far, c22, c32
out vec4 oCol;
void main() {
	vec2 p = (gl_FragCoord.xy - uDepthRect.xy) / uDepthRect.zw;
	float d = texture(uDepth, p).r;
	if (d >= 1.0) discard;                        // nothing drawn: destination alpha left clear
	float ndc = d * 2.0 - 1.0;
	float n = uZ.x, f = uZ.y;
	float z = 2.0 * f * n / ((f + n) - ndc * (f - n));
	float Z = floor((uZ.z + uZ.w / z) * 16.0);      // ftoi4
	if (Z > 65536.0) discard;                     // setAlpha's Z test (GEQUAL 0x10000) left alpha clear
	float index = mod(floor(Z / 256.0), 256.0);
	vec4 c = texelFetch(uClut, ivec2(int(index), 0), 0);
	oCol = vec4(c.rgb, c.a * (255.0 / 128.0));      // As / 128
})";

// post sprites: aPos in destination pixels (GS units, + 0.5), aUV in source texels
const char *kVsPost = R"(#version 330 core
layout(location = 0) in vec2 aPos;
layout(location = 1) in vec2 aUV;
uniform vec2 uDst;        // destination size in pixels
uniform int uWindow;      // 1: the window (y down, letterboxed viewport), 0: a slot (row = y)
out vec2 vUV;
void main() {
	vec2 n = aPos / uDst * 2.0 - 1.0;
	gl_Position = vec4(n.x, uWindow == 1 ? -n.y : n.y, 0.0, 1.0);
	vUV = aUV;
})";
const char *kFsPost = R"(#version 330 core
in vec2 vUV;
uniform sampler2D uSrc;
uniform vec2 uSrcSize;     // texture size in texels
uniform vec2 uClampMax;    // region clamp: last texel + 1
uniform int uMode;         // 0 textured, 1 constant colour, 2 window capture (box filter)
uniform int uLinear;
uniform int uAdd;          // 1: (Cs * fix) >> 7
uniform float uFix;
uniform vec3 uColour;      // 0..255
uniform vec4 uCap;         // capture: window pixels per PS2 pixel (x, y), viewport height
out vec4 oCol;
vec3 fetch(vec2 t) {       // t in texels
	if (uLinear == 0) {
		ivec2 i = ivec2(clamp(floor(t), vec2(0.0), uClampMax - 1.0));
		return texelFetch(uSrc, i, 0).rgb;
	}
	vec2 p = t - 0.5;
	vec2 f = fract(p);
	vec2 i0 = floor(p);
	vec2 lo = vec2(0.0), hi = uClampMax - 1.0;
	vec3 a = texelFetch(uSrc, ivec2(clamp(i0, lo, hi)), 0).rgb;
	vec3 b = texelFetch(uSrc, ivec2(clamp(i0 + vec2(1, 0), lo, hi)), 0).rgb;
	vec3 c = texelFetch(uSrc, ivec2(clamp(i0 + vec2(0, 1), lo, hi)), 0).rgb;
	vec3 d = texelFetch(uSrc, ivec2(clamp(i0 + vec2(1, 1), lo, hi)), 0).rgb;
	return mix(mix(a, b, f.x), mix(c, d, f.x), f.y);
}
void main() {
	vec3 c;
	if (uMode == 1) c = uColour / 255.0;
	else if (uMode == 2) {   // the PS2 pixel's footprint in the window copy (rows bottom up), 4 x 4 bilinear taps
		vec2 px = floor(gl_FragCoord.xy);
		c = vec3(0.0);
		for (int j = 0; j < 4; j++)
			for (int i = 0; i < 4; i++) {
				vec2 w = vec2((px.x + (float(i) + 0.5) / 4.0) * uCap.x, uCap.z - (px.y + (float(j) + 0.5) / 4.0) * uCap.y);
				c += texture(uSrc, w / uSrcSize).rgb;
			}
		c /= 16.0;
	} else c = fetch(vUV);
	if (uAdd == 1) c = floor(floor(c * 255.0 + 0.5) * uFix / 128.0) / 255.0;
	oCol = vec4(c, 1.0);
})";

const char *kVsVol = R"(#version 330 core
layout(location = 0) in vec3 aPos;
uniform mat4 uClip;
void main() { gl_Position = uClip * vec4(aPos, 1.0); })";
const char *kFsVol = R"(#version 330 core
out vec4 oCol;
uniform float uOne;
void main() { oCol = vec4(uOne); })";
// The PS2 3D frame and lighting buffer are PSMCT16S: every 3D write (DTHE 1, the bin's DIMX: GeometryChain::addBin
// loads getDIMX(bin), for the scene's opaque bins getFullDIMX() = 0x0213465713025746; GSInitPacket's
// 0x6475203175643120 is overwritten before any 3D draw) stores (c + dither) >> 3, read back as v << 3; the Lighting packet adds the lighting buffer
// onto the frame (ALPHA 0x68, COLCLAMP) with DIMX 0x3232101032321010, still into the 16-bit frame (the 32-bit copy
// for the 2D phase comes after). Each 3D-phase write is stored that way per draw (gs_store16, set_dimx per bin), so
// both buffers already hold multiples of 8 here; with DPL_PC_NO_FRAME16 the frame is approximated once, here.
const char *kFsLight = R"(#version 330 core
uniform sampler2D uLight;
uniform sampler2D uFrame;   // copy of the window viewport (mode 0)
uniform int uMode;          // 0: frame + light (blending off), else the light alone (blended by the caller)
uniform vec4 uVp;           // window viewport x, y, w, h
uniform vec2 uPs2;          // PS2 screen size
uniform int uQuant;         // debug (DPL_PC_NO_LIGHTQ): 0 = no 16-bit quantisation
uniform int uFrame16;       // 1: the frame was stored per draw (gs_store16)
out vec4 oCol;
const float kDimx3d[16] = float[16](-2.0, -4.0, -1.0, -3.0, 2.0, 0.0, 3.0, 1.0, -1.0, -3.0, -2.0, -4.0, 3.0, 1.0, 2.0, 0.0);
const float kDimxLight[16] = float[16](0.0, 1.0, 0.0, 1.0, 2.0, 3.0, 2.0, 3.0, 0.0, 1.0, 0.0, 1.0, 2.0, 3.0, 2.0, 3.0);
vec3 q16(vec3 c8, float d) { return uQuant == 0 ? c8 : floor(clamp(c8 + d, 0.0, 255.0) / 8.0) * 8.0; }
void main() {
	ivec2 p = ivec2(floor((gl_FragCoord.xy - uVp.xy) / uVp.zw * uPs2));
	p.y = int(uPs2.y) - 1 - p.y;   // GL rows bottom up
	int k = (p.y & 3) * 4 + (p.x & 3);
	vec3 l = clamp(floor(texelFetch(uLight, ivec2(gl_FragCoord.xy), 0).rgb * 255.0 + 0.5), 0.0, 248.0);   // stored per draw (gs_light16)
	if (uMode != 0) { oCol = vec4(l / 255.0, 1.0); return; }
	vec3 f = floor(texelFetch(uFrame, ivec2(gl_FragCoord.xy - uVp.xy), 0).rgb * 255.0 + 0.5);
	if (uFrame16 == 0) f = q16(f, kDimx3d[k]);
	oCol = vec4(q16(min(f + l, vec3(255.0)), kDimxLight[k]) / 255.0, 1.0);
})";

// CopyScreenPacket (gs.cpp): the finished 32-bit frame is copied into the display buffer, PSMCT16S, DTHE 1 with
// DIMX 0x0213465713025746: what the TV shows is (c + dither) >> 3 << 3 per channel (never above 248).
const char *kFsDisplay = R"(#version 330 core
uniform sampler2D uSrc;   // copy of the window viewport
uniform vec4 uVp;
uniform vec2 uPs2;
out vec4 oCol;
const float kDimx[16] = float[16](-2.0, -4.0, -1.0, -3.0, 2.0, 0.0, 3.0, 1.0, -1.0, -3.0, -2.0, -4.0, 3.0, 1.0, 2.0, 0.0);
void main() {
	ivec2 p = ivec2(floor((gl_FragCoord.xy - uVp.xy) / uVp.zw * uPs2));
	p.y = int(uPs2.y) - 1 - p.y;
	float d = kDimx[(p.y & 3) * 4 + (p.x & 3)];
	vec3 c = floor(texelFetch(uSrc, ivec2(gl_FragCoord.xy - uVp.xy), 0).rgb * 255.0 + 0.5);
	oCol = vec4(floor(clamp(c + d, 0.0, 255.0) / 8.0) * 8.0 / 255.0, 1.0);
})";

const char *kVsFx = R"(#version 330 core
layout(location = 0) in vec2 aPos;
void main() { gl_Position = vec4(aPos, 0.0, 1.0); })";
const char *kFsFx = R"(#version 330 core
uniform sampler2D uCap;    // the picture so far (window viewport copy, rows bottom up)
uniform sampler2D uPrev;   // the previous presented picture (same layout)
uniform vec4 uVp;          // window viewport x, y, w, h
uniform vec2 uPs2;         // PS2 screen size
uniform vec2 uRows;        // y0, y1
uniform int uKind;
uniform float uAmount;
uniform vec2 uOff[3];
uniform float uZScale[10];
uniform float uZWeight[10];
uniform float uZAlpha[231];
uniform vec3 uZCol;
out vec4 oCol;
vec2 tc(vec2 p) { return vec2(p.x / uPs2.x, 1.0 - p.y / uPs2.y); }
vec3 cap(vec2 p) { return texture(uCap, tc(p)).rgb; }
// the trippy copy has a black one-pixel border (TrippyPacket border lines) and REGION_CLAMP to the screen
vec3 capBorder(vec2 p) {
	vec2 q = clamp(p, vec2(0.0), uPs2);
	vec3 c = cap(q);
	vec2 e = min(q, uPs2 - q);   // distance to the edge in PS2 pixels
	return c * clamp(min(e.x, e.y) - 0.5, 0.0, 1.0);
}
void main() {
	vec2 w = gl_FragCoord.xy - uVp.xy;
	vec2 p = vec2(w.x / uVp.z * uPs2.x, (uVp.w - w.y) / uVp.w * uPs2.y);
	vec3 cd = cap(p);
	vec3 c;
	if (uKind == 1) c = mix(cd, texture(uPrev, tc(p)).rgb, uAmount);
	else if (uKind == 2) {
		vec2 centre = vec2(uPs2.x * 0.5, (uRows.x + uRows.y) * 0.5);
		vec3 z = vec3(0.0);
		for (int i = 0; i < 10; i++) {
			vec2 s = centre + (p - centre) * uZScale[i];
			s = clamp(s, vec2(0.0, uRows.x), vec2(uPs2.x, uRows.y));
			z += cap(s) * uZWeight[i];
		}
		z = min(z * uZCol, vec3(1.0));
		// gouraud alpha of the 21 x 11 apply grid
		vec2 g = vec2(p.x / uPs2.x * 20.0, (p.y - uRows.x) / (uRows.y - uRows.x) * 10.0);
		g = clamp(g, vec2(0.0), vec2(20.0, 10.0));
		ivec2 i0 = ivec2(min(floor(g), vec2(19.0, 9.0)));
		vec2 f = g - vec2(i0);
		float a00 = uZAlpha[i0.y * 21 + i0.x], a10 = uZAlpha[i0.y * 21 + i0.x + 1];
		float a01 = uZAlpha[(i0.y + 1) * 21 + i0.x], a11 = uZAlpha[(i0.y + 1) * 21 + i0.x + 1];
		float a = mix(mix(a00, a10, f.x), mix(a01, a11, f.x), f.y);
		c = mix(cd, z, a);
	} else {
		float a = uAmount;
		c.r = mix(cd.r, capBorder(p + uOff[0]).r, a);
		c.g = cd.g * (1.0 - a) + capBorder(p + uOff[1]).g * a;
		c.b = cd.b * (1.0 - a) + capBorder(p + uOff[2]).b * a;
		c = min(c, vec3(1.0));
	}
	oCol = vec4(c, 1.0);
})";

const char *kVsScr = R"(#version 330 core
layout(location = 0) in vec3 aPos;   // PS2 pixels, camera depth
layout(location = 1) in vec2 aUV;
layout(location = 2) in vec4 aCol;
uniform vec2 uScreen;
uniform vec2 uNF;
out vec2 vUV;
out vec4 vCol;
void main() {
	float n = uNF.x, f = uNF.y;
	float z = (f + n) / (f - n) - 2.0 * f * n / ((f - n) * aPos.z);
	gl_Position = vec4((aPos.x + 0.5) / uScreen.x * 2.0 - 1.0, 1.0 - (aPos.y + 0.5) / uScreen.y * 2.0, z, 1.0);   // GS pixel corner
	vUV = aUV;
	vCol = aCol;
})";
const char *kFsScr = R"(#version 330 core
in vec2 vUV;
in vec4 vCol;
uniform sampler2D uTex;
uniform int uTextured;
uniform float uAlphaRef;
uniform int uAtst;
uniform int uAlphaPass;   // 0 all, 1 passing ATST, 2 failing
out vec4 oCol;
void main() {
	vec4 c = vCol * 255.0;                        // PS2 colour, 0x80 = 1.0
	vec4 t = uTextured == 1 ? texture(uTex, vUV) * 255.0 : vec4(128.0);
	if (uTextured == 0) t = vec4(128.0);
	vec3 rgb = min(floor(t.rgb * c.rgb / 128.0), vec3(255.0));   // GS modulate
	float as = uTextured == 1 ? floor(t.a * c.a / 128.0) : c.a;
	bool pass = uAtst == 2 ? as < uAlphaRef : uAtst == 3 ? as <= uAlphaRef : uAtst == 4 ? as == uAlphaRef
			: uAtst == 5 ? as >= uAlphaRef : uAtst == 6 ? as > uAlphaRef : as != uAlphaRef;
	if (uAlphaPass == 1 && !pass) discard;
	if (uAlphaPass == 2 && pass) discard;
	oCol = vec4(rgb / 255.0, clamp(as / 128.0, 0.0, 1.0));
})";

// the scene alpha's bit 7 (As >= 0x80, stored as As / 128 clamped) into stencil bit kSceneAlpha
const char *kVsFull = R"(#version 330 core
void main() { gl_Position = vec4(gl_VertexID == 1 ? 3.0 : -1.0, gl_VertexID == 2 ? 3.0 : -1.0, 0.0, 1.0); })";
const char *kFsAlphaMark = R"(#version 330 core
uniform sampler2D uAlpha;
out vec4 oCol;
void main() {
	if (texelFetch(uAlpha, ivec2(gl_FragCoord.xy), 0).a < 254.5 / 255.0) discard;
	oCol = vec4(0.0);
})";

GLuint compile(GLenum type, const char *src) {
	GLuint s = glCreateShader(type);
	glShaderSource(s, 1, &src, nullptr);
	glCompileShader(s);
	GLint ok = 0;
	glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
	if (!ok) {
		char log[2048];
		glGetShaderInfoLog(s, sizeof log, nullptr, log);
		fprintf(stderr, "dpl_pc: shader: %s\n", log);
		abort();
	}
	return s;
}
GLuint link(const char *vs, const char *fs) {
	GLuint p = glCreateProgram();
	glAttachShader(p, compile(GL_VERTEX_SHADER, vs));
	glAttachShader(p, compile(GL_FRAGMENT_SHADER, fs));
	glLinkProgram(p);
	GLint ok = 0;
	glGetProgramiv(p, GL_LINK_STATUS, &ok);
	if (!ok) {
		char log[2048];
		glGetProgramInfoLog(p, sizeof log, nullptr, log);
		fprintf(stderr, "dpl_pc: program: %s\n", log);
		abort();
	}
	return p;
}

uint64_t now_ns() { return SDL_GetTicksNS(); }

bool g_shotKey = false;   // F12: save the next presented picture

void pump_events() {
	SDL_Event e;
	while (SDL_PollEvent(&e)) {
		if (e.type == SDL_EVENT_KEY_DOWN && e.key.scancode == SDL_SCANCODE_F12 && !e.key.repeat) g_shotKey = true;
		if (e.type == SDL_EVENT_QUIT) {
			fprintf(stderr, "dpl_pc: window closed\n");
			exit(0);
		}
	}
}

}  // namespace

void init(int ps2Width, int ps2Height) {
	if (g_window) return;
	pcfp::HostFp hostFp;   // the GL driver's threads start in the host FP mode (pc_fpmode.h)
	set_ps2_screen(ps2Width, ps2Height);
	if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS)) {
		fprintf(stderr, "dpl_pc: SDL_Init: %s\n", SDL_GetError());
		exit(1);
	}
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
	SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
	SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
	SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, 8);
	// DPL_PC_NATIVE=1 (comparison runs): a 640 x 512 window holding the PS2's frame pixel for pixel (no 4:3 letterbox)
	static const bool native = getenv("DPL_PC_NATIVE") != nullptr;
	g_window = native ? SDL_CreateWindow("Driver: Parallel Lines", 640, 512, SDL_WINDOW_OPENGL)
	                  : SDL_CreateWindow("Driver: Parallel Lines", 1280, 960, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);
	if (!g_window) {
		fprintf(stderr, "dpl_pc: SDL_CreateWindow: %s\n", SDL_GetError());
		exit(1);
	}
	g_ctx = SDL_GL_CreateContext(g_window);
	if (!g_ctx) {
		fprintf(stderr, "dpl_pc: SDL_GL_CreateContext: %s\n", SDL_GetError());
		exit(1);
	}
	SDL_GL_MakeCurrent(g_window, g_ctx);
	SDL_GL_SetSwapInterval(fixed_time() ? 0 : 1);   // fixed-time test runs: no vsync wait
	fprintf(stderr, "dpl_pc: OpenGL %s (%s)\n", (const char *)glGetString(GL_VERSION), (const char *)glGetString(GL_RENDERER));

	g_progFog = link(kVsFog, kFsFog);
	g_progAlphaMark = link(kVsFull, kFsAlphaMark);
	glGenVertexArrays(1, &g_emptyVao);
	g_progScr = link(kVsScr, kFsScr);
	g_progFx = link(kVsFx, kFsFx);
	g_progVol = link(kVsVol, kFsVol);
	g_progLight = link(kVsFx, kFsLight);
	g_progDisplay = link(kVsFx, kFsDisplay);
	glGenVertexArrays(1, &g_volVao);
	glGenBuffers(1, &g_volVbo);
	glBindVertexArray(g_volVao);
	glBindBuffer(GL_ARRAY_BUFFER, g_volVbo);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 12, nullptr);
	{
		const float quad[12] = {-1, -1, 1, -1, -1, 1, -1, 1, 1, -1, 1, 1};
		glGenVertexArrays(1, &g_quadVao);
		glGenBuffers(1, &g_quadVbo);
		glBindVertexArray(g_quadVao);
		glBindBuffer(GL_ARRAY_BUFFER, g_quadVbo);
		glBufferData(GL_ARRAY_BUFFER, sizeof quad, quad, GL_STATIC_DRAW);
		glEnableVertexAttribArray(0);
		glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 8, nullptr);
	}
	glGenVertexArrays(1, &g_scrVao);
	glGenBuffers(1, &g_scrVbo);
	glBindVertexArray(g_scrVao);
	glBindBuffer(GL_ARRAY_BUFFER, g_scrVbo);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(ScreenVertex), (void *)offsetof(ScreenVertex, x));
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(ScreenVertex), (void *)offsetof(ScreenVertex, u));
	glEnableVertexAttribArray(2);
	glVertexAttribPointer(2, 4, GL_UNSIGNED_BYTE, GL_TRUE, sizeof(ScreenVertex), (void *)offsetof(ScreenVertex, r));
	g_progPost = link(kVsPost, kFsPost);
	g_prog2d = link(kVs2d, kFs2d);
	g_uScreen = glGetUniformLocation(g_prog2d, "uScreen");
	g_uTex = glGetUniformLocation(g_prog2d, "uTex");
	glGenVertexArrays(1, &g_vao);
	glGenBuffers(1, &g_vbo);
	glBindVertexArray(g_vao);
	glBindBuffer(GL_ARRAY_BUFFER, g_vbo);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex2D), (void *)offsetof(Vertex2D, x));
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex2D), (void *)offsetof(Vertex2D, u));
	glEnableVertexAttribArray(2);
	glVertexAttribPointer(2, 4, GL_UNSIGNED_BYTE, GL_TRUE, sizeof(Vertex2D), (void *)offsetof(Vertex2D, r));
	g_prog3d = link(kVs3d, kFs3d);
	g_u3 = {glGetUniformLocation(g_prog3d, "uMxl"), glGetUniformLocation(g_prog3d, "uLodK"), glGetUniformLocation(g_prog3d, "uTrilinear"),
			glGetUniformLocation(g_prog3d, "uClip"), glGetUniformLocation(g_prog3d, "uNormal"), glGetUniformLocation(g_prog3d, "uST"),
			glGetUniformLocation(g_prog3d, "uAmbient"), glGetUniformLocation(g_prog3d, "uLightDir"),
			glGetUniformLocation(g_prog3d, "uLightCol"), glGetUniformLocation(g_prog3d, "uDirAmbient"),
			glGetUniformLocation(g_prog3d, "uDMin1"), glGetUniformLocation(g_prog3d, "uProgram"), glGetUniformLocation(g_prog3d, "uReflect"),
			glGetUniformLocation(g_prog3d, "uEmissive"), glGetUniformLocation(g_prog3d, "uAlpha"),
			glGetUniformLocation(g_prog3d, "uTex"), glGetUniformLocation(g_prog3d, "uAlphaRef"), glGetUniformLocation(g_prog3d, "uAtst"),
			glGetUniformLocation(g_prog3d, "uMorph"), glGetUniformLocation(g_prog3d, "uAlphaPass"),
			glGetUniformLocation(g_prog3d, "uNumBones"), glGetUniformLocation(g_prog3d, "uBones"), glGetUniformLocation(g_prog3d, "uPosScale")};
	uint32_t white = 0x80808080u;   // texel 0.5 * 2 = 1.0 under the modulate rule
	glGenTextures(1, &g_white);
	glBindTexture(GL_TEXTURE_2D, g_white);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, &white);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	g_lastPresentNs = now_ns();
}

void set_ps2_screen(int ps2Width, int ps2Height) {
	if (ps2Width > 0) g_ps2W = ps2Width;
	if (ps2Height > 0) g_ps2H = ps2Height;
}

// GS blending: RGB = (A - B) * C + D; the frame's alpha takes As unblended (ALPHA only blends colour), which
// the scene's colour alpha keeps as As / 128 (DATE screen draws read it back)
void set_blend(Blend b) {
	if (b == Blend::Opaque) { glDisable(GL_BLEND); return; }
	glEnable(GL_BLEND);
	glBlendEquationSeparate(b == Blend::Subtractive ? GL_FUNC_REVERSE_SUBTRACT : GL_FUNC_ADD, GL_FUNC_ADD);
	if (b == Blend::DestScaledAdd) { glBlendFuncSeparate(GL_ONE, GL_SRC_ALPHA, GL_ONE, GL_ZERO); return; }
	const GLenum dst = b == Blend::Alpha ? GL_ONE_MINUS_SRC_ALPHA : b == Blend::AlphaReplace ? GL_ZERO : GL_ONE;
	glBlendFuncSeparate(GL_SRC_ALPHA, dst, GL_ONE, GL_ZERO);
}

void set_dimx(int mode) { g_dimx = mode; }

void begin_frame() {
	int w = 0, h = 0;
	SDL_GetWindowSizeInPixels(g_window, &w, &h);
	// keep the PS2 4:3 picture, letterboxed
	int vw = w, vh = w * 3 / 4;
	if (vh > h) { vh = h; vw = h * 4 / 3; }
	static const bool native = getenv("DPL_PC_NATIVE") != nullptr;
	if (native) { vw = w; vh = h; }
	if (!g_sceneFbo || g_sceneW != w || g_sceneH != h) {
		if (!g_sceneFbo) {
			glGenFramebuffers(1, &g_sceneFbo);
			glGenFramebuffers(1, &g_lightFbo);
			glGenTextures(1, &g_sceneCol);
			glGenTextures(1, &g_lightTex);
			glGenTextures(1, &g_sceneDS);
		}
		auto alloc = [&](GLuint tex, GLenum fmt, GLenum f, GLenum ty) {
			glBindTexture(GL_TEXTURE_2D, tex);
			glTexImage2D(GL_TEXTURE_2D, 0, fmt, w, h, 0, f, ty, nullptr);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		};
		if (frame16_enabled()) alloc(g_sceneCol, GL_RGBA16F, GL_RGBA, GL_HALF_FLOAT);   // gs_store16 adds signed changes
		else alloc(g_sceneCol, GL_RGBA8, GL_RGBA, GL_UNSIGNED_BYTE);
		alloc(g_lightTex, GL_RGBA16F, GL_RGBA, GL_HALF_FLOAT);   // holds multiples of 8/255 (see gs_light16)
		alloc(g_sceneDS, GL_DEPTH24_STENCIL8, GL_DEPTH_STENCIL, GL_UNSIGNED_INT_24_8);
		glBindFramebuffer(GL_FRAMEBUFFER, g_sceneFbo);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, g_sceneCol, 0);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1, GL_TEXTURE_2D, g_lightTex, 0);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_TEXTURE_2D, g_sceneDS, 0);
		if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) fprintf(stderr, "dpl_pc: scene framebuffer incomplete\n");
		glBindFramebuffer(GL_FRAMEBUFFER, g_lightFbo);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, g_lightTex, 0);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_TEXTURE_2D, g_sceneDS, 0);
		if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) fprintf(stderr, "dpl_pc: lighting framebuffer incomplete\n");
		g_sceneW = w;
		g_sceneH = h;
	}
	glViewport(0, 0, w, h);
	glDisable(GL_SCISSOR_TEST);
	glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
	glDepthMask(GL_TRUE);
	glStencilMask(0xff);
	glClearColor(0, 0, 0, 0);
	glBindFramebuffer(GL_FRAMEBUFFER, g_lightFbo);
	glClear(GL_COLOR_BUFFER_BIT);
	bind_scene();
	glClearColor(0, 0, 0, 0);   // ClearScreenPacket: RGBA 0 (the frame alpha starts clear)
	glClearStencil(0);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
	g_frame16 = frame16_enabled();
	g_vpX = (w - vw) / 2;
	g_vpY = (h - vh) / 2;
	g_vpW = vw;
	g_vpH = vh;
	glViewport(g_vpX, g_vpY, vw, vh);
	if (!g_pendingPrev.empty()) {   // a snapshot's last displayed picture (pc_snap_load_gl)
		if (g_pendingPrevW == g_vpW && g_pendingPrevH == g_vpH) {
			if (!g_prevTex) glGenTextures(1, &g_prevTex);
			glBindTexture(GL_TEXTURE_2D, g_prevTex);
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, g_vpW, g_vpH, 0, GL_RGBA, GL_UNSIGNED_BYTE, g_pendingPrev.data());
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
			g_prevW = g_vpW;
			g_prevH = g_vpH;
			g_prevValid = true;
		} else {
			fprintf(stderr, "dpl_pc: snapshot: the window size differs from the saving run's (%dx%d, now %dx%d): the last picture "
					"(motion blur source) is not restored\n", g_pendingPrevW, g_pendingPrevH, g_vpW, g_vpH);
		}
		g_pendingPrev.clear();
		g_pendingPrev.shrink_to_fit();
	}
}

void set_scissor(int x0, int y0, int x1, int y1) {
	float sx = (float)g_vpW / (float)g_ps2W, sy = (float)g_vpH / (float)g_ps2H;
	int gx0 = g_vpX + (int)(x0 * sx), gx1 = g_vpX + (int)((x1 + 1) * sx);
	int gy0 = g_vpY + g_vpH - (int)((y1 + 1) * sy), gy1 = g_vpY + g_vpH - (int)(y0 * sy);
	glEnable(GL_SCISSOR_TEST);
	glScissor(gx0, gy0, gx1 - gx0, gy1 - gy0);
}

namespace {
// DPL_PC_SHOT=N[,M...]: save the picture of frame N as shot_N.png in the working folder; DPL_PC_EXIT_AFTER=N: quit
void save_shot(unsigned long long n) {
	pcrt::vector<uint8_t> px((size_t)g_vpW * g_vpH * 4);
	glReadBuffer(GL_BACK);
	glReadPixels(g_vpX, g_vpY, g_vpW, g_vpH, GL_RGBA, GL_UNSIGNED_BYTE, px.data());
	SDL_Surface *s = SDL_CreateSurface(g_vpW, g_vpH, SDL_PIXELFORMAT_ABGR8888);
	for (int y = 0; y < g_vpH; y++)
		memcpy((uint8_t *)s->pixels + (size_t)y * s->pitch, px.data() + (size_t)(g_vpH - 1 - y) * g_vpW * 4, (size_t)g_vpW * 4);
	char name[512];
	const char *dir = getenv("DPL_PC_SHOT_DIR");   // default: the working folder
	snprintf(name, sizeof name, "%s%sshot_%llu.png", dir ? dir : "", dir ? "/" : "", n);
	SDL_SavePNG(s, name);
	SDL_DestroySurface(s);
	fprintf(stderr, "dpl_pc: saved %s\n", name);
}

void screenshot_if_asked() {
	if (g_shotKey) {   // F12
		g_shotKey = false;
		save_shot(g_frame);
	}
	static const char *shots = getenv("DPL_PC_SHOT");
	if (shots) {
		for (const char *p = shots; *p;) {
			char *end;
			unsigned long long n = strtoull(p, &end, 10);
			if (end == p) break;
			if (n == g_frame) save_shot(n);
			p = *end ? end + 1 : end;
		}
	}
	static const char *exitAfter = getenv("DPL_PC_EXIT_AFTER");
	if (exitAfter && g_frame >= strtoull(exitAfter, nullptr, 10)) exit(0);
}
}  // namespace

bool fixed_time() {
	static const bool fixed = getenv("DPL_PC_FIXED_TIME") != nullptr;
	return fixed;
}
}  // namespace

// vertical blank rate of the GS display mode the game set (gl_hooks.cpp: PAL 50 Hz, NTSC / 480p 59.94 Hz)
extern "C" double pc_vsync_hz();
namespace pcgl {
uint64_t g_fixedCycles = 0;   // fixed-time clock: COP0 cycles of the frames presented so far
uint64_t g_cop0LastFrame = ~0ull, g_cop0Reads = 0;   // COP0 reads within the current frame
unsigned int g_cop0LoopPrev = 0;   // the last Count value IFramework::Run_impl's loop read (snapshots)
bool g_cop0Resume = false, g_snapSaved = false;
}
using pcgl::g_fixedCycles;
extern "C" uint64_t pcsnap_save_frame();
extern "C" bool pcsnap_loop_caller(const void *ra);
extern "C" void pcsnap_save_now(unsigned int loopPrevious);
// game seconds of a DPL_PC_FIXED_TIME run (sceCdReadClock)
extern "C" double pc_fixed_game_seconds() { return (double)g_fixedCycles / 294912000.0; }

extern "C" bool pc_loading_screen_active();   // gl_hooks.cpp
extern "C" bool pc_tasks_pending();   // gl_hooks.cpp
// The R5900's COP0 Count (autoport_extra.h AP_COP0_COUNT: the game's clock), 294.912 MHz. Normally the host's
// monotonic clock; with DPL_PC_FIXED_TIME a deterministic clock: one vblank period per presented frame (+64
// cycles per read within a frame), so scenario runs replay the same game time whatever the host speed.
extern "C" unsigned int dpl_cop0_count() {
	using pcgl::g_frame;
	if (!pcgl::fixed_time()) {
		uint64_t ns = SDL_GetTicksNS();
		return (unsigned int)(ns * 294912ull / 1000000ull);
	}
	using pcgl::g_cop0LastFrame;
	using pcgl::g_cop0Reads;
	if (g_frame != g_cop0LastFrame) {
		static const bool trace = getenv("DPL_PC_TRACE_COP0") != nullptr;   // per-frame read count: diff two runs
		if (trace && g_cop0LastFrame != ~0ull) fprintf(stderr, "dpl_pc: cop0 frame %llu reads %llu\n", (unsigned long long)g_cop0LastFrame, (unsigned long long)g_cop0Reads);
		g_cop0LastFrame = g_frame;
		g_cop0Reads = 0;
	}
	if (pcgl::g_cop0Resume) {
		// first read after a snapshot load: IFramework::Run_impl's `previous = Count` before its loop, which gets the
		// value its loop read last in the saved run (see pc_snapshot.cpp); the per-frame read count is not advanced
		pcgl::g_cop0Resume = false;
		if (getenv("DPL_PC_SNAPSHOT_DEBUG")) fprintf(stderr, "dpl_pc: resume read: caller sp %p\n", (char *)__builtin_frame_address(0) + 16);
		return pcgl::g_cop0LoopPrev;
	}
	// DPL_PC_SNAPSHOT_SAVE: the snapshot is taken at the top of IFramework::Run_impl's loop (its Count read), where the
	// game's stack holds nothing but main -> Run -> Run_impl, the first time that happens after the asked frame
	static const uint64_t snapFrame = pcsnap_save_frame();
	if (snapFrame != ~0ull && pcsnap_loop_caller(__builtin_return_address(0))) {
		if (g_frame > snapFrame && !pcgl::g_snapSaved) {
			pcgl::g_snapSaved = true;
			if (getenv("DPL_PC_SNAPSHOT_DEBUG")) fprintf(stderr, "dpl_pc: save read: caller sp %p\n", (char *)__builtin_frame_address(0) + 16);
			pcsnap_save_now(pcgl::g_cop0LoopPrev);
		}
		pcgl::g_cop0LoopPrev = (unsigned int)(g_fixedCycles + 64 * g_cop0Reads);
	}
	// DPL_PC_TRACE_COP0_CALLERS=N: every read of the first N frames with its caller (addr2line -f on dpl_pc), to line
	// the reads up with the PS2's (the PCSX2 reference run redirects the same Count reads, see ps2iso/dongle_free)
	static const uint64_t traceCallers = getenv("DPL_PC_TRACE_COP0_CALLERS") ? strtoull(getenv("DPL_PC_TRACE_COP0_CALLERS"), nullptr, 10) : 0;
	static const uint64_t traceFrom = getenv("DPL_PC_TRACE_COP0_FROM") ? strtoull(getenv("DPL_PC_TRACE_COP0_FROM"), nullptr, 10) : 0;
	if (g_frame < traceCallers && g_frame >= traceFrom) {
		void *bt[4] = {};
		int n = backtrace(bt, 4);   // [1] AP_COP0_COUNT (a per-file copy), [2] the game function reading Count
		fprintf(stderr, "dpl_pc: cop0 read frame %llu #%llu from %p %p\n", (unsigned long long)g_frame, (unsigned long long)g_cop0Reads,
				n > 1 ? bt[1] : nullptr, n > 2 ? bt[2] : nullptr);
	}
	// DPL_PC_FREEZE_LOADING: while a TaskManager task (a disc load) is pending, Count holds still for up to 2^20 reads,
	// so how many loop iterations a load takes (disc timing on the PS2, next to none here) cannot reach the game's time
	// frames. Some tasks need game time to finish: after 2^20 held reads (far more than any PS2 disc wait) time flows
	// again. inject's trampolines and frame_start do the same on the PS2. Not for the loading screen: it fades by time.
	static const bool freezeLoading = getenv("DPL_PC_FREEZE_LOADING") != nullptr;
	static uint32_t heldReads = 0;
	if (freezeLoading) {
		if (!pc_tasks_pending()) heldReads = 0;
		else if (heldReads < (1u << 20)) { heldReads++; return (unsigned int)(g_fixedCycles + 64 * g_cop0Reads); }
	}
	return (unsigned int)(g_fixedCycles + 64 * g_cop0Reads++);
}

namespace pcgl {

namespace {
// a viewport-sized copy of the window into tex (rows bottom up)
void copy_viewport(GLuint &tex, int &w, int &h) {
	if (!tex || w != g_vpW || h != g_vpH) {
		if (!tex) glGenTextures(1, &tex);
		glBindTexture(GL_TEXTURE_2D, tex);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, g_vpW, g_vpH, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		w = g_vpW;
		h = g_vpH;
	}
	glBindTexture(GL_TEXTURE_2D, tex);
	glDisable(GL_SCISSOR_TEST);
	glBindFramebuffer(GL_READ_FRAMEBUFFER, g_sceneFbo);
	glReadBuffer(GL_COLOR_ATTACHMENT0);
	glCopyTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, g_vpX, g_vpY, g_vpW, g_vpH);
}
}  // namespace

void draw_screen_fx(const ScreenFx &fx) {
	glActiveTexture(GL_TEXTURE0);
	copy_viewport(g_fxCap, g_fxCapW, g_fxCapH);
	glActiveTexture(GL_TEXTURE1);
	glBindTexture(GL_TEXTURE_2D, g_prevValid ? g_prevTex : g_fxCap);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, g_fxCap);
	bind_scene();
	glViewport(g_vpX, g_vpY, g_vpW, g_vpH);
	glUseProgram(g_progFx);
	auto loc = [](const char *n) { return glGetUniformLocation(g_progFx, n); };
	glUniform1i(loc("uCap"), 0);
	glUniform1i(loc("uPrev"), 1);
	glUniform4f(loc("uVp"), (float)g_vpX, (float)g_vpY, (float)g_vpW, (float)g_vpH);
	glUniform2f(loc("uPs2"), (float)g_ps2W, (float)g_ps2H);
	glUniform2f(loc("uRows"), fx.y0, fx.y1);
	glUniform1i(loc("uKind"), fx.kind);
	glUniform1f(loc("uAmount"), fx.amount);
	glUniform2fv(loc("uOff"), 3, &fx.offset[0][0]);
	glUniform1fv(loc("uZScale"), 10, fx.zoomScale);
	glUniform1fv(loc("uZWeight"), 10, fx.zoomWeight);
	glUniform1fv(loc("uZAlpha"), 231, &fx.zoomAlpha[0][0]);
	glUniform3fv(loc("uZCol"), 1, fx.zoomColour);
	set_scissor(0, (int)fx.y0, g_ps2W - 1, (int)fx.y1 - 1);
	glDisable(GL_DEPTH_TEST);
	glDisable(GL_STENCIL_TEST);
	glDisable(GL_BLEND);
	glDepthMask(GL_FALSE);
	glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_FALSE);   // TEST AFAIL RGB_ONLY
	glBindVertexArray(g_quadVao);
	glDrawArrays(GL_TRIANGLES, 0, 6);
	glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
	glDepthMask(GL_TRUE);
}

extern "C" void pc_iop_frame(double seconds);
extern "C" unsigned int lastVSyncTime_g;   // gs.cpp: the last vsync interrupt's Count
bool g_frozenFrame = false;   // this frame did not advance g_frame (DPL_PC_FREEZE_LOADING)

void display_quantise() {   // CopyScreenPacket's 16-bit display buffer (kFsDisplay)
	static GLuint copy = 0;
	static int cw = 0, ch = 0;
	bind_scene();
	glActiveTexture(GL_TEXTURE0);
	if (!copy || cw != g_vpW || ch != g_vpH) {
		if (!copy) glGenTextures(1, &copy);
		glBindTexture(GL_TEXTURE_2D, copy);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, g_vpW, g_vpH, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		cw = g_vpW;
		ch = g_vpH;
	}
	glBindTexture(GL_TEXTURE_2D, copy);
	glCopyTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, g_vpX, g_vpY, g_vpW, g_vpH);
	glViewport(g_vpX, g_vpY, g_vpW, g_vpH);
	glUseProgram(g_progDisplay);
	glUniform1i(glGetUniformLocation(g_progDisplay, "uSrc"), 0);
	glUniform4f(glGetUniformLocation(g_progDisplay, "uVp"), (float)g_vpX, (float)g_vpY, (float)g_vpW, (float)g_vpH);
	glUniform2f(glGetUniformLocation(g_progDisplay, "uPs2"), (float)g_ps2W, (float)g_ps2H);
	glDisable(GL_SCISSOR_TEST);
	glDisable(GL_DEPTH_TEST);
	glDisable(GL_STENCIL_TEST);
	glDisable(GL_BLEND);
	glDepthMask(GL_FALSE);
	glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_FALSE);
	glBindVertexArray(g_quadVao);
	glDrawArrays(GL_TRIANGLES, 0, 6);
	glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
	glDepthMask(GL_TRUE);
}

void end_frame() {
	static const bool noQuant = getenv("DPL_PC_NO_DISPLAY16") != nullptr;   // debug: the 32-bit picture as is
	if (!noQuant) display_quantise();
	glBindFramebuffer(GL_READ_FRAMEBUFFER, g_sceneFbo);
	glReadBuffer(GL_COLOR_ATTACHMENT0);
	glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
	glDisable(GL_SCISSOR_TEST);
	glBlitFramebuffer(0, 0, g_sceneW, g_sceneH, 0, 0, g_sceneW, g_sceneH, GL_COLOR_BUFFER_BIT, GL_NEAREST);
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
	// the scene's alpha is the PS2 frame alpha (As), not coverage: the window gets an opaque picture
	glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_TRUE);
	glClearColor(0, 0, 0, 1);
	glClear(GL_COLOR_BUFFER_BIT);
	glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
	screenshot_if_asked();
	// the displayed picture, the motion blur's source next frame (MotionBlurPacket reads the display buffer)
	glActiveTexture(GL_TEXTURE0);
	copy_viewport(g_prevTex, g_prevW, g_prevH);
	g_prevValid = true;
	bind_scene();
	{ pcfp::HostFp hostFp; SDL_GL_SwapWindow(g_window); }
	pump_events();
	// pace to the PS2's vsync: 50 Hz in PAL mode, 59.94 Hz otherwise (the swap interval may be another rate, or off;
	// the game counts vblanks, e.g. movies advance 6/12 of a frame per vblank in PAL: 25 fps); not in fixed-time runs
	const double hz = pc_vsync_hz();
	const uint64_t period = (uint64_t)(1e9 / hz);
	uint64_t t = now_ns();
	if (!fixed_time() && t - g_lastPresentNs < period) SDL_DelayNS(period - (t - g_lastPresentNs));
}

// the end of a frame as the game sees it: the clock, the IOP, the vsync interrupt (gl_device.h)
__attribute__((noinline)) void frame_done(bool fast) {
	const double hz = pc_vsync_hz();
	// DPL_PC_FREEZE_LOADING (with DPL_PC_FIXED_TIME): a frame presented while the game loads (gl_hooks.cpp
	// pc_loading_screen_active) advances neither the frame count nor the fixed clock, so loads take no frames and no
	// game time, whatever their length; the PCSX2 reference run does the same (ps2iso/dongle_free/inject), which keeps
	// the two in step across loads. One decision for both, made before either moves.
	static const bool freezeLoading = getenv("DPL_PC_FREEZE_LOADING") != nullptr;
	g_frozenFrame = freezeLoading && pc_loading_screen_active();
	if (!g_frozenFrame) g_fixedCycles += (uint64_t)(294912000.0 / hz + 0.5);
	{   // harness: DPL_PC_ADD_CYCLES=frame:cycles adds game time once (aligning with a PCSX2 reference whose Count-based
		// clock ran ahead across loads; the game steps by Count deltas, IFramework::Run)
		static long addFrame = -1;
		static uint64_t addCycles = 0;
		static bool parsed = false;
		if (!parsed) {
			parsed = true;
			if (const char *e = getenv("DPL_PC_ADD_CYCLES")) {
				unsigned long long c = 0;
				if (sscanf(e, "%ld:%llu", &addFrame, &c) == 2) addCycles = c;
			}
		}
		if ((long)g_frame == addFrame && !g_frozenFrame) g_fixedCycles += addCycles;
	}
	{   // the IOP (sound module, SPU2) runs with the presented frames
		static uint64_t lastIop = 0;
		uint64_t t2 = now_ns();
		double dt = fixed_time() || !lastIop ? 1.0 / hz : (double)(t2 - lastIop) * 1e-9;
		lastIop = t2;
		pc_iop_frame(fast ? -dt : dt);   // (negative: mixed, not played)
	}
	g_lastPresentNs = now_ns();
	{   // debug: run-to-run diffing of the game's memory (DPL_PC_HASH_ARENA=1 every frame, DPL_PC_DUMP_ARENA=frame)
		static const bool hashArena = getenv("DPL_PC_HASH_ARENA") != nullptr;
		static const bool portable = hashArena && !strcmp(getenv("DPL_PC_HASH_ARENA"), "portable");   // pc_snapshot.cpp
		static const long dumpArena = getenv("DPL_PC_DUMP_ARENA") ? atol(getenv("DPL_PC_DUMP_ARENA")) : -1;
		static const uint64_t hashFrom = getenv("DPL_PC_HASH_FROM") ? strtoull(getenv("DPL_PC_HASH_FROM"), nullptr, 10) : 0;
		if (hashArena && g_frame >= hashFrom)
			fprintf(stderr, "dpl_pc: arena frame %llu hash %016llx\n", (unsigned long long)g_frame,
					(unsigned long long)(portable ? pcsnap_portable_arena_hash() : pcarena::hash_used()));
		if ((long)g_frame == dumpArena) {
			char path[64];
			snprintf(path, sizeof path, "arena_%llu.bin", (unsigned long long)g_frame);
			pcarena::dump(path);
		}
	}
	if (!g_frozenFrame) g_frame++;
	// a frozen frame is no game time: its vsync is not counted (gs.cpp vsyncHandler sees no time since the last one),
	// and the next one measures from the frame's clock, whatever the load's Count reads added (as inject.c does)
	if (g_frozenFrame) lastVSyncTime_g = (unsigned int)(g_fixedCycles + 64 * g_cop0Reads);
	pc_raise_intc(2);   // INTC_VBLANK_S: the renderer's vsync handler (frame counter, game time)
	if (g_frozenFrame) lastVSyncTime_g = (unsigned int)g_fixedCycles;
}

uint64_t g_fastUntil = getenv("DPL_PC_FAST_UNTIL") ? strtoull(getenv("DPL_PC_FAST_UNTIL"), nullptr, 10) : 0;
bool fast_frame() { return g_frame < g_fastUntil; }
void end_frame_fast() {
	static const char *exitAfter = getenv("DPL_PC_EXIT_AFTER");
	if (exitAfter && g_frame >= strtoull(exitAfter, nullptr, 10)) exit(0);
}

uint32_t texture(const void *key, int w, int h, const uint32_t *rgba, bool clampU, bool clampV, bool bilinear) {
	GLuint t = 0;
	auto it = g_textures.find(key);
	if (it != g_textures.end()) t = it->second;
	else {
		glGenTextures(1, &t);
		g_textures[key] = t;
	}
	glBindTexture(GL_TEXTURE_2D, t);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, rgba);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, 0);
	g_texLevels.erase(t);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, bilinear ? GL_LINEAR : GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, bilinear ? GL_LINEAR : GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, clampU ? GL_CLAMP_TO_EDGE : GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, clampV ? GL_CLAMP_TO_EDGE : GL_REPEAT);
	return t;
}
uint32_t texture_mips(const void *key, int w, int h, const uint32_t *rgba, int numMips, const uint32_t *const *mips, bool clampU, bool clampV) {
	uint32_t t = texture(key, w, h, rgba, clampU, clampV, true);
	for (int k = 1; k <= numMips; k++) {
		int lw = w >> k, lh = h >> k;
		glTexImage2D(GL_TEXTURE_2D, k, GL_RGBA8, lw > 0 ? lw : 1, lh > 0 ? lh : 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, mips[k - 1]);
	}
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, numMips);
	if (numMips > 0) glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);   // textureLod picks the level
	g_texLevels[t] = numMips;
	return t;
}
uint32_t find_texture(const void *key) {
	auto it = g_textures.find(key);
	return it == g_textures.end() ? 0 : it->second;
}
void forget_texture(const void *key) {
	auto it = g_textures.find(key);
	if (it == g_textures.end()) return;
	g_texLevels.erase(it->second);
	glDeleteTextures(1, &it->second);
	g_textures.erase(it);
}

// debug: DPL_PC_DEPTH_PROBE=frame:x:y (screenshot pixels): depth and colour there after each draw, printed on change
static const void *g_probeMesh = nullptr;   // debug: the 3D draw's mesh key, printed by probe_pixel
static void probe_pixel(const char *kind, int count, int blend, unsigned long long test, int extra) {
	static const char *probe = getenv("DPL_PC_DEPTH_PROBE");
	if (!probe) return;
	unsigned long long pf = 0;
	int px = 0, py = 0;
	if (sscanf(probe, "%llu:%d:%d", &pf, &px, &py) != 3 || pf != g_frame) return;
	float z = 0.0f;
	unsigned char c[4] = {0, 0, 0, 0};
	glReadPixels(g_vpX + px, g_vpY + g_vpH - 1 - py, 1, 1, GL_DEPTH_COMPONENT, GL_FLOAT, &z);
	glReadBuffer(GL_COLOR_ATTACHMENT0);
	glReadPixels(g_vpX + px, g_vpY + g_vpH - 1 - py, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, c);
	float l[4] = {0, 0, 0, 0};   // the lighting buffer
	GLint fb = 0;
	glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING, &fb);
	glReadBuffer((GLuint)fb == g_sceneFbo ? GL_COLOR_ATTACHMENT1 : GL_COLOR_ATTACHMENT0);
	glReadPixels(g_vpX + px, g_vpY + g_vpH - 1 - py, 1, 1, GL_RGBA, GL_FLOAT, l);
	glReadBuffer(GL_COLOR_ATTACHMENT0);
	static float lastZ = -1.0f, lastL = -1.0f;
	static unsigned lastC = 0xffffffffu;
	unsigned cc = (unsigned)c[0] | (unsigned)c[1] << 8 | (unsigned)c[2] << 16 | (unsigned)c[3] << 24;
	const float ls = l[0] + l[1] * 3.0f + l[2] * 7.0f;
	if (z != lastZ || cc != lastC || ls != lastL)
		fprintf(stderr, "dpl_pc: probe %s count %d blend %d test %#llx extra %d mesh %p -> depth %.7f rgba %u %u %u %u light %.1f %.1f %.1f\n", kind, count,
				blend, test, extra, g_probeMesh, z, c[0], c[1], c[2], c[3], l[0] * 255.0f, l[1] * 255.0f, l[2] * 255.0f);
	lastZ = z;
	lastC = cc;
	lastL = ls;
}

void light_q_begin(GLuint prog, Blend blend, int index, bool frame = false);
void light_q_end(GLuint prog);

void draw_triangles_2d(const Vertex2D *v, int count, uint32_t tex, Blend blend) {
	if (count <= 0) return;
	glUseProgram(g_prog2d);
	glUniform2f(g_uScreen, (float)g_ps2W, (float)g_ps2H);
	glUniform1i(g_uTex, 0);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, tex ? tex : g_white);
	glDisable(GL_DEPTH_TEST);
	glDisable(GL_CULL_FACE);
	set_blend(blend);
	const bool q2d = g_lightTarget || g_frame16;
	if (g_lightTarget) light_q_begin(g_prog2d, blend, 0);
	else if (g_frame16) {   // the 2D shader's one output: the frame as its destination
		light_q_begin(g_prog2d, blend, 0);
		glUniform1i(glGetUniformLocation(g_prog2d, "uLightDst"), 4);
		glUniform1i(glGetUniformLocation(g_prog2d, "uFrameQ"), 1);   // (2D: only marks the frame's dither)
	}
	glBindVertexArray(g_vao);
	glBindBuffer(GL_ARRAY_BUFFER, g_vbo);
	glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)(count * sizeof(Vertex2D)), v, GL_STREAM_DRAW);
	glUniform1i(glGetUniformLocation(g_prog2d, "uAlphaBit"), 0);
	glDrawArrays(GL_TRIANGLES, 0, count);
	if (q2d) light_q_end(g_prog2d);
	probe_pixel("2d", count, (int)blend, 0, (int)tex);
}

void write_frame_alpha_2d(const Vertex2D *v, int count, uint32_t tex) {
	if (count <= 0) return;
	glUseProgram(g_prog2d);
	glUniform2f(g_uScreen, (float)g_ps2W, (float)g_ps2H);
	glUniform1i(g_uTex, 0);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, tex ? tex : g_white);
	glDisable(GL_DEPTH_TEST);
	glDisable(GL_CULL_FACE);
	glDisable(GL_BLEND);
	glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_TRUE);   // the frame's alpha (As), kept in the scene alpha too
	glEnable(GL_STENCIL_TEST);
	glStencilMask(kFrameAlpha);
	glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
	glBindVertexArray(g_vao);
	glBindBuffer(GL_ARRAY_BUFFER, g_vbo);
	glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)(count * sizeof(Vertex2D)), v, GL_STREAM_DRAW);
	glStencilFunc(GL_ALWAYS, kFrameAlpha, kFrameAlpha);
	glUniform1i(glGetUniformLocation(g_prog2d, "uAlphaBit"), 1);
	glDrawArrays(GL_TRIANGLES, 0, count);
	glStencilFunc(GL_ALWAYS, 0, kFrameAlpha);
	glUniform1i(glGetUniformLocation(g_prog2d, "uAlphaBit"), 2);
	glDrawArrays(GL_TRIANGLES, 0, count);
	glUniform1i(glGetUniformLocation(g_prog2d, "uAlphaBit"), 0);
	glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
	glStencilMask(0xff);
	glDisable(GL_STENCIL_TEST);
}

void frame_alpha_equal(int ref) {
	if (ref < 0) { glDisable(GL_STENCIL_TEST); return; }
	glEnable(GL_STENCIL_TEST);
	glStencilFunc(GL_EQUAL, ref ? kFrameAlpha : 0, kFrameAlpha);
	glStencilOp(GL_KEEP, GL_KEEP, GL_KEEP);
}

uint32_t mesh(const void *key, const Vertex3D *v, int count) {
	auto it = g_meshes.find(key);
	MeshGL m{};
	if (it != g_meshes.end()) m = it->second;
	else {
		glGenVertexArrays(1, &m.vao);
		glGenBuffers(1, &m.vbo);
		glBindVertexArray(m.vao);
		glBindBuffer(GL_ARRAY_BUFFER, m.vbo);
		glEnableVertexAttribArray(0);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex3D), (void *)offsetof(Vertex3D, x));
		glEnableVertexAttribArray(1);
		glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex3D), (void *)offsetof(Vertex3D, a));
		glEnableVertexAttribArray(2);
		glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex3D), (void *)offsetof(Vertex3D, nx));
		glEnableVertexAttribArray(3);
		glVertexAttribPointer(3, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex3D), (void *)offsetof(Vertex3D, cr));
		glEnableVertexAttribArray(4);
		glVertexAttribPointer(4, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex3D), (void *)offsetof(Vertex3D, dx));
		glEnableVertexAttribArray(5);
		glVertexAttribPointer(5, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex3D), (void *)offsetof(Vertex3D, dnx));
	}
	glBindVertexArray(m.vao);
	glBindBuffer(GL_ARRAY_BUFFER, m.vbo);
	glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)((size_t)count * sizeof(Vertex3D)), v, GL_STATIC_DRAW);
	m.count = count;
	g_meshes[key] = m;
	return m.vao;
}
uint32_t find_mesh(const void *key, int *count) {
	auto it = g_meshes.find(key);
	if (it == g_meshes.end()) return 0;
	if (count) *count = it->second.count;
	return it->second.vao;
}
void forget_mesh(const void *key) {
	auto it = g_meshes.find(key);
	if (it == g_meshes.end()) return;
	glDeleteBuffers(1, &it->second.vbo);
	glDeleteVertexArrays(1, &it->second.vao);
	g_meshes.erase(it);
}

void point_sampling(uint32_t tex, bool on) {   // the 3D textures are made bilinear (texture()); wrap modes kept
	if (!tex) return;
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, tex);
	auto lv = g_texLevels.find(tex);
	const bool mips = lv != g_texLevels.end() && lv->second > 0;
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, on ? GL_NEAREST : mips ? GL_LINEAR_MIPMAP_LINEAR : GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, on ? GL_NEAREST : GL_LINEAR);
}

// a draw into a 16-bit PS2 buffer: gs_store16 in the shader; the GL replaces or adds its result (draw buffer `index`).
// frame: the output is the frame (uFrameQ, uFrameDst) rather than the lighting buffer
void light_q_begin(GLuint prog, Blend blend, int index, bool frame) {
	static const bool off = getenv("DPL_PC_NO_LIGHT16") != nullptr;   // debug: the 8-bit GL blend instead
	if (off) return;
	glUniform1i(glGetUniformLocation(prog, frame ? "uFrameQ" : "uLightQ"), 1);
	glUniform1i(glGetUniformLocation(prog, "uLightBlend"), (int)blend);
	glUniform1i(glGetUniformLocation(prog, "uDimx"), g_dimx);
	glUniform1i(glGetUniformLocation(prog, "uLightDst"), 3);
	glUniform1i(glGetUniformLocation(prog, "uFrameDst"), 4);
	glUniform4f(glGetUniformLocation(prog, "uQVp"), (float)g_vpX, (float)g_vpY, (float)g_vpW, (float)g_vpH);
	glUniform2f(glGetUniformLocation(prog, "uQPs2"), (float)g_ps2W, (float)g_ps2H);
	glActiveTexture(GL_TEXTURE3);
	glBindTexture(GL_TEXTURE_2D, g_lightTex);
	glActiveTexture(GL_TEXTURE4);
	glBindTexture(GL_TEXTURE_2D, g_sceneCol);
	glActiveTexture(GL_TEXTURE0);
	glTextureBarrier();
	if (blend == Blend::Opaque || blend == Blend::Alpha || blend == Blend::AlphaReplace) {
		glDisablei(GL_BLEND, index);
		return;
	}
	glEnablei(GL_BLEND, index);
	glBlendEquationi(index, GL_FUNC_ADD);
	glBlendFuncSeparatei(index, GL_ONE, GL_ONE, GL_ONE, GL_ZERO);
}
void light_q_end(GLuint prog) {
	glUniform1i(glGetUniformLocation(prog, "uLightQ"), 0);
	glUniform1i(glGetUniformLocation(prog, "uFrameQ"), 0);
	glActiveTexture(GL_TEXTURE3);
	glBindTexture(GL_TEXTURE_2D, 0);
	glActiveTexture(GL_TEXTURE4);
	glBindTexture(GL_TEXTURE_2D, 0);
	glActiveTexture(GL_TEXTURE0);
}

void draw_mesh_3d(uint32_t vao, int count, const Draw3D &d) {
	if (!vao || count <= 0) return;
	// the PS2 viewport rectangle inside the window's picture
	float sx = (float)g_vpW / (float)g_ps2W, sy = (float)g_vpH / (float)g_ps2H;
	int x0 = g_vpX + (int)(d.viewport[0] * sx), x1 = g_vpX + (int)((d.viewport[0] + d.viewport[2]) * sx);
	int y1 = g_vpY + g_vpH - (int)(d.viewport[1] * sy), y0 = g_vpY + g_vpH - (int)((d.viewport[1] + d.viewport[3]) * sy);
	glViewport(x0, y0, x1 - x0, y1 - y0);
	set_scissor(d.scissor[0], d.scissor[1], d.scissor[2], d.scissor[3]);
	glUseProgram(g_prog3d);
	glUniformMatrix4fv(g_u3.clip, 1, GL_FALSE, d.clip);
	glUniformMatrix3fv(g_u3.normal, 1, GL_FALSE, d.normalToWorld);
	glUniform4fv(g_u3.st, 1, d.st);
	glUniform3fv(g_u3.ambient, 1, d.ambient);
	glUniform3fv(g_u3.lightDir, 3, &d.lightDir[0][0]);
	glUniform3fv(g_u3.lightCol, 3, &d.lightCol[0][0]);
	glUniform3fv(g_u3.dirAmbient, 1, d.dirAmbient);
	glUniform1f(g_u3.dMin1, d.dMin1);
	glUniform1i(g_u3.program, d.program);
	glUniform1f(g_u3.reflect, d.reflect);
	glUniform1f(g_u3.emissive, d.emissive);
	glUniform1f(g_u3.alpha, d.alpha);
	glUniform1f(glGetUniformLocation(g_prog3d, "uSunOn"), d.sun ? 1.0f : 0.0f);
	glUniform1i(glGetUniformLocation(g_prog3d, "uToLight"), d.toLight ? 1 : 0);
	auto restore_buffers = [&] {
		if (!d.sun && !d.toLight) return;
		const GLenum one = GL_COLOR_ATTACHMENT0;
		glDrawBuffers(1, &one);
	};
	if (d.toLight) {
		const GLenum light[2] = {GL_NONE, GL_COLOR_ATTACHMENT1};
		glDrawBuffers(2, light);
	} else if (d.sun) {
		const GLenum both[2] = {GL_COLOR_ATTACHMENT0, GL_COLOR_ATTACHMENT1};
		glDrawBuffers(2, both);
	}
	// an alpha-blended surface replaces the mark only where it is opaque: a stencil-only pass after the colour
	const bool stencilPass = d.stencil == 0 && (d.blend == Blend::Alpha || d.blend == Blend::DestScaledAdd);
	if (d.stencil >= 0 && !stencilPass) {
		glEnable(GL_STENCIL_TEST);
		glStencilFunc(GL_ALWAYS, d.stencil ? kStencilMark : 0, kStencilMark);
		glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
	} else glDisable(GL_STENCIL_TEST);
	glUniform2fv(g_u3.morph, 1, d.morph);
	glUniform1i(g_u3.numBones, d.numBones);
	if (d.numBones > 0) {
		glUniformMatrix4fv(g_u3.bones, d.numBones, GL_FALSE, &d.bones[0][0]);
		glUniform3fv(g_u3.posScale, 1, d.posScale);
	}
	const unsigned ate = d.test & 1, atst = (d.test >> 1) & 7, aref = (d.test >> 4) & 0xff, afail = (d.test >> 12) & 3;
	const unsigned zte = (d.test >> 16) & 1, ztst = (d.test >> 17) & 3;
	if (zte && ztst == 0) { glViewport(g_vpX, g_vpY, g_vpW, g_vpH); restore_buffers(); return; }   // ZTST NEVER
	glUniform1f(g_u3.alphaRef, (float)aref);
	glUniform1i(g_u3.atst, (int)atst);
	glUniform1i(g_u3.tex, 0);
	{
		auto lv = g_texLevels.find(d.tex);
		const int have = lv == g_texLevels.end() ? 0 : lv->second;
		static const bool noMips = getenv("DPL_PC_NO_MIPS") != nullptr;   // debug: level 0 only
		glUniform1i(g_u3.mxl, d.pointSample || noMips ? 0 : (d.mxl < have ? d.mxl : have));
		glUniform1f(g_u3.lodK, d.lodK);
		glUniform1i(g_u3.trilinear, d.trilinear ? 1 : 0);
	}
	glActiveTexture(GL_TEXTURE0);
	static const bool whiteTex = getenv("DPL_PC_WHITE_TEX") != nullptr;   // debug: untextured (the vertex colours)
	glBindTexture(GL_TEXTURE_2D, d.tex && !whiteTex ? d.tex : g_white);
	glEnable(GL_DEPTH_TEST);
	glDepthFunc(!zte || ztst == 1 ? GL_ALWAYS : ztst == 2 ? GL_LEQUAL : GL_LESS);
	glDisable(GL_CULL_FACE);
	set_blend(d.blend);
	struct LightQ {
		bool on;
		~LightQ() { if (on) light_q_end(g_prog3d); }
	} lightQ{d.toLight || d.sun || (g_frame16 && !d.toLight)};
	if (d.toLight || d.sun) light_q_begin(g_prog3d, d.blend, 1);
	if (g_frame16 && !d.toLight) light_q_begin(g_prog3d, d.blend, 0, true);
	glBindVertexArray(vao);
	if (d.frameAlpha) {
		// only the frame's alpha changes (the colour is Cd): its bit 7 (As >= 0x80) is the stencil mark. The pixels
		// the TEST lets write RGBA (passing, or failing under AFAIL FB_ONLY) take it; Z is not written either way
		// (ZB_ONLY / RGB_ONLY failing pixels leave the alpha)
		const unsigned ate2 = d.test & 1, atst2 = (d.test >> 1) & 7, afail2 = (d.test >> 12) & 3;
		const bool writes = !(ate2 && atst2 == 0) || afail2 == 1;   // (partial tests: the passing pixels decide)
		if (writes) {
			glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);
			glColorMaski(0, GL_FALSE, GL_FALSE, GL_FALSE, GL_TRUE);   // the frame's alpha (As), kept in the scene alpha too
			glDepthMask(GL_FALSE);
			glEnable(GL_STENCIL_TEST);
			glStencilMask(kFrameAlpha);
			glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
			glStencilFunc(GL_ALWAYS, kFrameAlpha, kFrameAlpha);
			glUniform1i(g_u3.alphaPass, 3);
			glDrawArrays(GL_TRIANGLES, d.first, count);
			glStencilFunc(GL_ALWAYS, 0, kFrameAlpha);
			glUniform1i(g_u3.alphaPass, 4);
			glDrawArrays(GL_TRIANGLES, d.first, count);
		}
		glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
		glStencilMask(0xff);
		glDisable(GL_STENCIL_TEST);
		glDepthMask(GL_TRUE);
		glViewport(g_vpX, g_vpY, g_vpW, g_vpH);
		restore_buffers();
		return;
	}
	if (d.date && d.stencil < 0) {   // destination alpha test on the frame's alpha bit 7 (stencil kFrameAlpha)
		glEnable(GL_STENCIL_TEST);
		glStencilFunc(GL_EQUAL, d.date == 2 ? kFrameAlpha : 0, kFrameAlpha);
		glStencilOp(GL_KEEP, GL_KEEP, GL_KEEP);
	}
	// pixels passing the alpha test write colour and Z; failing ones what AFAIL allows (0 KEEP: nothing,
	// 1 FB_ONLY: RGBA, 2 ZB_ONLY: Z, 3 RGB_ONLY: RGB)
	const bool allPass = !ate || atst == 1, allFail = ate && atst == 0;
	auto draw = [&](int pass, bool failing) {
		bool rgb = true, a = true, z = d.depthWrite;
		if (failing) {
			if (afail == 0) return;
			rgb = afail != 2;
			a = afail == 1;
			z = afail == 2;
		}
		glColorMask(rgb, rgb, rgb, a);
		glDepthMask(z ? GL_TRUE : GL_FALSE);
		// the stencil stands for the 16-bit lighting buffer's alpha bit, where RGB_ONLY acts as FB_ONLY: failing
		// pixels write it under AFAIL FB_ONLY / RGB_ONLY
		glStencilMask(!failing || afail == 1 || afail == 3 ? kStencilMark : 0x00);
		glUniform1i(g_u3.alphaPass, pass);
		glDrawArrays(GL_TRIANGLES, d.first, count);
	};
	if (allPass) draw(0, false);
	else if (allFail) draw(0, true);
	else {
		draw(1, false);
		draw(2, true);
	}
	// the road's lighting pass writes As into the 16-bit lighting buffer's alpha bit too: the specular packet (DATE,
	// DATM 0) only reaches the pixels whose As < 0x80, so the mark (set above wherever drawn) is cleared where As >= 0x80
	const bool clearOpaque = d.stencil == 1 && (afail != 0 || !allFail);
	if ((stencilPass && (afail != 0 || !allFail)) || clearOpaque) {
		glEnable(GL_STENCIL_TEST);
		glStencilFunc(GL_ALWAYS, 0, kStencilMark);
		glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
		glStencilMask(kStencilMark);
		glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);
		glDepthMask(GL_FALSE);
		glUniform1i(g_u3.alphaPass, 3);
		glDrawArrays(GL_TRIANGLES, d.first, count);
	}
	glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
	glStencilMask(0xff);
	glDisable(GL_STENCIL_TEST);
	glDepthMask(GL_TRUE);
	glViewport(g_vpX, g_vpY, g_vpW, g_vpH);
	restore_buffers();
	g_probeMesh = d.dbgMesh;
	probe_pixel("3d", count, (int)d.blend, d.test, d.program * 100 + d.numBones + (d.toLight ? 1000 : 0) + (d.sun ? 2000 : 0));
	g_probeMesh = nullptr;
}

// DATE reads the frame's alpha: stencil bit kSceneAlpha = bit 7 of the alpha the scene holds now
void mark_scene_alpha() {
	if (g_alphaCopyW != g_sceneW || g_alphaCopyH != g_sceneH) {
		if (!g_alphaCopy) glGenTextures(1, &g_alphaCopy);
		glBindTexture(GL_TEXTURE_2D, g_alphaCopy);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, g_sceneW, g_sceneH, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		g_alphaCopyW = g_sceneW;
		g_alphaCopyH = g_sceneH;
	}
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, g_alphaCopy);
	glReadBuffer(GL_COLOR_ATTACHMENT0);
	glCopyTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 0, 0, g_sceneW, g_sceneH);
	glViewport(0, 0, g_sceneW, g_sceneH);
	glDisable(GL_SCISSOR_TEST);
	glDisable(GL_DEPTH_TEST);
	glDisable(GL_BLEND);
	glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);
	glEnable(GL_STENCIL_TEST);
	glStencilMask(kSceneAlpha);
	glClearStencil(0);
	glClear(GL_STENCIL_BUFFER_BIT);   // only bit kSceneAlpha (the write mask)
	glStencilFunc(GL_ALWAYS, kSceneAlpha, kSceneAlpha);
	glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
	glUseProgram(g_progAlphaMark);
	glUniform1i(glGetUniformLocation(g_progAlphaMark, "uAlpha"), 0);
	glBindVertexArray(g_emptyVao);
	glDrawArrays(GL_TRIANGLES, 0, 3);
	glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
	glStencilMask(0xff);
	glDisable(GL_STENCIL_TEST);
	glViewport(g_vpX, g_vpY, g_vpW, g_vpH);
}

void draw_screen_depth(const ScreenVertex *v, int count, const ScreenDraw &d) {
	if (count <= 0) return;
	const unsigned ate = d.test & 1, atst = (d.test >> 1) & 7, aref = (d.test >> 4) & 0xff, afail = (d.test >> 12) & 3;
	const unsigned zte = (d.test >> 16) & 1, ztst = (d.test >> 17) & 3;
	if (zte && ztst == 0) return;
	const bool date = (d.test >> 14) & 1;
	if (date) mark_scene_alpha();
	glUseProgram(g_progScr);
	glUniform2f(glGetUniformLocation(g_progScr, "uScreen"), (float)g_ps2W, (float)g_ps2H);
	glUniform2f(glGetUniformLocation(g_progScr, "uNF"), kDepthNear, kDepthFar);
	glUniform1i(glGetUniformLocation(g_progScr, "uTex"), 0);
	glUniform1i(glGetUniformLocation(g_progScr, "uTextured"), d.tex ? 1 : 0);
	glUniform1f(glGetUniformLocation(g_progScr, "uAlphaRef"), (float)aref);
	glUniform1i(glGetUniformLocation(g_progScr, "uAtst"), (int)atst);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, d.tex ? d.tex : g_white);
	set_scissor(d.scissor[0], d.scissor[1], d.scissor[2], d.scissor[3]);
	glEnable(GL_DEPTH_TEST);
	glDepthFunc(!zte || ztst == 1 ? GL_ALWAYS : ztst == 2 ? GL_LEQUAL : GL_LESS);
	glDisable(GL_CULL_FACE);
	if (date) {   // TEST DATE: only where the frame's alpha bit 7 (stencil kSceneAlpha) is DATM
		glEnable(GL_STENCIL_TEST);
		glStencilFunc(GL_EQUAL, (d.test >> 15) & 1 ? kSceneAlpha : 0, kSceneAlpha);
		glStencilOp(GL_KEEP, GL_KEEP, GL_KEEP);
		glStencilMask(0x00);
	} else glDisable(GL_STENCIL_TEST);
	set_blend(d.blend);
	glBindVertexArray(g_scrVao);
	glBindBuffer(GL_ARRAY_BUFFER, g_scrVbo);
	glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)(count * sizeof(ScreenVertex)), v, GL_STREAM_DRAW);
	const GLenum mode = d.lines ? GL_LINES : GL_TRIANGLES;
	auto draw = [&](int pass, bool failing) {
		bool rgb = true, a = true, z = d.depthWrite;
		if (failing) {
			if (afail == 0) return;
			rgb = afail != 2;
			a = afail == 1;
			z = afail == 2;
		}
		glColorMask(rgb, rgb, rgb, a);
		glDepthMask(z ? GL_TRUE : GL_FALSE);
		glUniform1i(glGetUniformLocation(g_progScr, "uAlphaPass"), pass);
		glDrawArrays(mode, 0, count);
	};
	const bool allPass = !ate || atst == 1, allFail = ate && atst == 0;
	if (allPass) draw(0, false);
	else if (allFail) draw(0, true);
	else {
		draw(1, false);
		draw(2, true);
	}
	glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
	glDepthMask(GL_TRUE);
	glStencilMask(0xff);
	glDisable(GL_STENCIL_TEST);
	glBlendEquation(GL_FUNC_ADD);
	probe_pixel("screen", count, (int)d.blend, d.test, 0);
}

void apply_lighting(int mode) {
	const bool frame16 = g_frame16;
	g_frame16 = false;   // the 2D phase draws into the 32-bit copy
	if (mode == 1) return;
	static const bool noLight = getenv("DPL_PC_NO_LIGHTBUF") != nullptr;   // debug: the lighting buffer not applied
	if (noLight) return;
	static const bool showLight = getenv("DPL_PC_SHOW_LIGHTBUF") != nullptr;   // debug: the frame replaced by the lighting buffer
	if (showLight) mode = 2;
	bind_scene();
	glViewport(g_vpX, g_vpY, g_vpW, g_vpH);
	glUseProgram(g_progLight);
	glUniform1i(glGetUniformLocation(g_progLight, "uLight"), 0);
	glUniform4f(glGetUniformLocation(g_progLight, "uVp"), (float)g_vpX, (float)g_vpY, (float)g_vpW, (float)g_vpH);
	glUniform2f(glGetUniformLocation(g_progLight, "uPs2"), (float)g_ps2W, (float)g_ps2H);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, g_lightTex);
	set_scissor(0, 0, g_ps2W - 1, g_ps2H - 1);
	glDisable(GL_DEPTH_TEST);
	glDisable(GL_STENCIL_TEST);
	glDepthMask(GL_FALSE);
	glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_FALSE);
	static GLuint frameCopy = 0;
	static int copyW = 0, copyH = 0;
	if (mode == 0) {   // the frame read back: the sum is quantised as the 16-bit frame stores it (kFsLight)
		glActiveTexture(GL_TEXTURE1);
		if (!frameCopy || copyW != g_vpW || copyH != g_vpH) {
			if (!frameCopy) glGenTextures(1, &frameCopy);
			glBindTexture(GL_TEXTURE_2D, frameCopy);
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, g_vpW, g_vpH, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
			copyW = g_vpW;
			copyH = g_vpH;
		}
		glBindTexture(GL_TEXTURE_2D, frameCopy);
		glCopyTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, g_vpX, g_vpY, g_vpW, g_vpH);
		glActiveTexture(GL_TEXTURE0);
		glUniform1i(glGetUniformLocation(g_progLight, "uFrame"), 1);
	}
	glUniform1i(glGetUniformLocation(g_progLight, "uMode"), mode == 0 ? 0 : 1);
	static const bool noLightQ = getenv("DPL_PC_NO_LIGHTQ") != nullptr;
	glUniform1i(glGetUniformLocation(g_progLight, "uQuant"), noLightQ ? 0 : 1);
	glUniform1i(glGetUniformLocation(g_progLight, "uFrame16"), frame16 ? 1 : 0);
	glDisable(GL_BLEND);
	glBindVertexArray(g_quadVao);
	glDrawArrays(GL_TRIANGLES, 0, 6);
	glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
	glDepthMask(GL_TRUE);
}

void target_lighting(bool on) {
	g_lightTarget = on;
	if (on) glBindFramebuffer(GL_FRAMEBUFFER, g_lightFbo);
	else bind_scene();
}

void shadow_begin() {
	bind_scene();
	glDisable(GL_SCISSOR_TEST);
	glStencilMask(kShadowCount);
	glClearStencil(0);
	glClear(GL_STENCIL_BUFFER_BIT);
	glStencilMask(0xff);
}

void draw_shadow_volume(const float *xyz, int vertices, const float clip[16], const int viewport[4], const int scissor[4]) {
	if (vertices <= 0) return;
	bind_scene();
	float sx = (float)g_vpW / (float)g_ps2W, sy = (float)g_vpH / (float)g_ps2H;
	int x0 = g_vpX + (int)(viewport[0] * sx), x1 = g_vpX + (int)((viewport[0] + viewport[2]) * sx);
	int y1 = g_vpY + g_vpH - (int)(viewport[1] * sy), y0 = g_vpY + g_vpH - (int)((viewport[1] + viewport[3]) * sy);
	glViewport(x0, y0, x1 - x0, y1 - y0);
	set_scissor(scissor[0], scissor[1], scissor[2], scissor[3]);
	glUseProgram(g_progVol);
	glUniformMatrix4fv(glGetUniformLocation(g_progVol, "uClip"), 1, GL_FALSE, clip);
	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_GEQUAL);   // the faces behind the scene (or on it)
	glDepthMask(GL_FALSE);
	glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);
	glDisable(GL_BLEND);
	glDisable(GL_CULL_FACE);
	glEnable(GL_STENCIL_TEST);
	glStencilMask(kShadowCount);
	glStencilFunc(GL_ALWAYS, 0, 0);
	glStencilOpSeparate(GL_FRONT, GL_KEEP, GL_KEEP, GL_INCR_WRAP);
	glStencilOpSeparate(GL_BACK, GL_KEEP, GL_KEEP, GL_DECR_WRAP);
	glBindVertexArray(g_volVao);
	glBindBuffer(GL_ARRAY_BUFFER, g_volVbo);
	glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)vertices * 12, xyz, GL_STREAM_DRAW);
	glDrawArrays(GL_TRIANGLES, 0, vertices);
	glStencilOp(GL_KEEP, GL_KEEP, GL_KEEP);
	glStencilMask(0xff);
	glDisable(GL_STENCIL_TEST);
	glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
	glDepthMask(GL_TRUE);
	glViewport(g_vpX, g_vpY, g_vpW, g_vpH);
}

void shadow_apply() {
	glBindFramebuffer(GL_FRAMEBUFFER, g_lightFbo);
	glViewport(g_vpX, g_vpY, g_vpW, g_vpH);
	glUseProgram(g_progVol);
	const float id[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
	glUniformMatrix4fv(glGetUniformLocation(g_progVol, "uClip"), 1, GL_FALSE, id);
	glUniform1f(glGetUniformLocation(g_progVol, "uOne"), 0.0f);
	set_scissor(0, 0, g_ps2W - 1, g_ps2H - 1);
	glDisable(GL_DEPTH_TEST);
	glDepthMask(GL_FALSE);
	glDisable(GL_BLEND);
	glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_FALSE);
	glEnable(GL_STENCIL_TEST);
	glStencilMask(0);
	glStencilFunc(GL_NOTEQUAL, 0, kShadowCount);
	const float tri[18] = {-1, -1, 0, 1, -1, 0, -1, 1, 0, -1, 1, 0, 1, -1, 0, 1, 1, 0};
	glBindVertexArray(g_volVao);
	glBindBuffer(GL_ARRAY_BUFFER, g_volVbo);
	glBufferData(GL_ARRAY_BUFFER, sizeof tri, tri, GL_STREAM_DRAW);
	glDrawArrays(GL_TRIANGLES, 0, 6);
	glStencilMask(0xff);
	glDisable(GL_STENCIL_TEST);
	glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
	glDepthMask(GL_TRUE);
	bind_scene();
}

void debug_show_shadow_count() {
	bind_scene();
	glViewport(g_vpX, g_vpY, g_vpW, g_vpH);
	glUseProgram(g_progVol);
	const float id[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
	glUniformMatrix4fv(glGetUniformLocation(g_progVol, "uClip"), 1, GL_FALSE, id);
	glUniform1f(glGetUniformLocation(g_progVol, "uOne"), 1.0f);
	set_scissor(0, 0, g_ps2W - 1, g_ps2H - 1);
	glDisable(GL_DEPTH_TEST);
	glEnable(GL_BLEND);
	glBlendEquation(GL_FUNC_ADD);
	glBlendColor(0.6f, 0, 0, 0);
	glBlendFunc(GL_CONSTANT_COLOR, GL_ONE);   // the shader's 0 + this red
	glEnable(GL_STENCIL_TEST);
	glStencilMask(0);
	glStencilFunc(GL_NOTEQUAL, 0, kShadowCount);
	const float tri[18] = {-1, -1, 0, 1, -1, 0, -1, 1, 0, -1, 1, 0, 1, -1, 0, 1, 1, 0};
	glBindVertexArray(g_volVao);
	glBindBuffer(GL_ARRAY_BUFFER, g_volVbo);
	glBufferData(GL_ARRAY_BUFFER, sizeof tri, tri, GL_STREAM_DRAW);
	glDrawArrays(GL_TRIANGLES, 0, 6);
	glStencilMask(0xff);
	glDisable(GL_STENCIL_TEST);
	glDisable(GL_BLEND);
}

void stencil_equal(int ref) {
	if (ref < 0) { glDisable(GL_STENCIL_TEST); return; }
	glEnable(GL_STENCIL_TEST);
	glStencilFunc(GL_EQUAL, ref ? kStencilMark : 0, kStencilMark);
	glStencilOp(GL_KEEP, GL_KEEP, GL_KEEP);
}

uint64_t frame_number() { return g_frame; }

// ---- snapshots (pc/rt/pc_snapshot.cpp) --------------------------------------------------------------------------
// The frame counter, the fixed clock and the COP0 read state are restored raw (pc_snapshot.cpp kPcKeep). Here: the
// last displayed picture, which the next frame's screen effects read back (motion blur: g_prevTex), uploaded once
// the device exists again (begin_frame).
}  // namespace pcgl

namespace pcsnap {
uint64_t frame_now() { return pcgl::g_frame; }
void resume_cop0(unsigned int loopPrevious) {
	pcgl::g_cop0LoopPrev = loopPrevious;
	pcgl::g_cop0Resume = true;
}
}  // namespace pcsnap

void pc_snap_save_gl(pcsnap::Writer &w) {
	using namespace pcgl;
	bool have = g_prevValid && g_prevTex && g_prevW > 0 && g_prevH > 0;
	w.put(have);
	if (!have) return;
	pcrt::vector<uint8_t> px((size_t)g_prevW * g_prevH * 4);
	glBindTexture(GL_TEXTURE_2D, g_prevTex);
	glGetTexImage(GL_TEXTURE_2D, 0, GL_RGBA, GL_UNSIGNED_BYTE, px.data());
	w.put(g_prevW);
	w.put(g_prevH);
	w.vec(px);
}
bool pc_snap_load_gl(pcsnap::Reader &r) {
	using namespace pcgl;
	g_pendingPrev.clear();
	if (!r.get<bool>()) return !r.bad;
	r.get(g_pendingPrevW);
	r.get(g_pendingPrevH);
	r.vec(g_pendingPrev);
	return !r.bad;
}

namespace pcgl {

void post_target(int slot, int w, int h) {
	PostRT &r = g_rt[slot];
	if (r.tex && r.w == w && r.h == h) return;
	if (!r.tex) {
		glGenTextures(1, &r.tex);
		glGenFramebuffers(1, &r.fbo);
	}
	glBindTexture(GL_TEXTURE_2D, r.tex);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glBindFramebuffer(GL_FRAMEBUFFER, r.fbo);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, r.tex, 0);
	glClearColor(0, 0, 0, 0);
	glDisable(GL_SCISSOR_TEST);
	glViewport(0, 0, w, h);
	glClear(GL_COLOR_BUFFER_BIT);
	bind_scene();
	glViewport(g_vpX, g_vpY, g_vpW, g_vpH);
	r.w = w;
	r.h = h;
}

namespace {
void post_bind_dst(int dst, int &w, int &h) {
	if (dst == kPostWindow) {
		bind_scene();
		glViewport(g_vpX, g_vpY, g_vpW, g_vpH);
		w = g_ps2W;
		h = g_ps2H;
	} else {
		glBindFramebuffer(GL_FRAMEBUFFER, g_rt[dst].fbo);
		glViewport(0, 0, g_rt[dst].w, g_rt[dst].h);
		w = g_rt[dst].w;
		h = g_rt[dst].h;
	}
}
void post_quads(const PostSprite *s, int n, float shift) {
	pcrt::vector<Vertex2D> v;
	v.reserve((size_t)n * 6);
	for (int i = 0; i < n; i++) {
		const PostSprite &p = s[i];
		float x0 = p.x0 + shift, y0 = p.y0 + shift, x1 = p.x1 + shift, y1 = p.y1 + shift;
		Vertex2D q[4] = {{x0, y0, p.u0, p.v0}, {x1, y0, p.u1, p.v0}, {x0, y1, p.u0, p.v1}, {x1, y1, p.u1, p.v1}};
		const int order[6] = {0, 1, 2, 2, 1, 3};
		for (int k : order) v.push_back(q[k]);
	}
	glBindVertexArray(g_vao);
	glBindBuffer(GL_ARRAY_BUFFER, g_vbo);
	glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)(v.size() * sizeof(Vertex2D)), v.data(), GL_STREAM_DRAW);
	glDrawArrays(GL_TRIANGLES, 0, (GLsizei)v.size());
}
}  // namespace

void post_capture(int slot) {
	post_target(slot, g_ps2W, g_ps2H);
	if (!g_capTex || g_capW != g_vpW || g_capH != g_vpH) {
		if (!g_capTex) glGenTextures(1, &g_capTex);
		glBindTexture(GL_TEXTURE_2D, g_capTex);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, g_vpW, g_vpH, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		g_capW = g_vpW;
		g_capH = g_vpH;
	}
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, g_capTex);
	bind_scene();
	glCopyTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, g_vpX, g_vpY, g_vpW, g_vpH);
	int w, h;
	post_bind_dst(slot, w, h);
	glUseProgram(g_progPost);
	glUniform2f(glGetUniformLocation(g_progPost, "uDst"), (float)w, (float)h);
	glUniform1i(glGetUniformLocation(g_progPost, "uWindow"), 0);
	glUniform1i(glGetUniformLocation(g_progPost, "uSrc"), 0);
	glUniform2f(glGetUniformLocation(g_progPost, "uSrcSize"), (float)g_vpW, (float)g_vpH);
	glUniform1i(glGetUniformLocation(g_progPost, "uMode"), 2);
	glUniform1i(glGetUniformLocation(g_progPost, "uAdd"), 0);
	glUniform4f(glGetUniformLocation(g_progPost, "uCap"), (float)g_vpW / (float)g_ps2W, (float)g_vpH / (float)g_ps2H, (float)g_vpH, 0);
	glDisable(GL_SCISSOR_TEST);
	glDisable(GL_DEPTH_TEST);
	glDisable(GL_BLEND);
	glDepthMask(GL_FALSE);
	PostSprite all{0, 0, (float)w, (float)h, 0, 0, 0, 0};
	post_quads(&all, 1, 0.0f);
	bind_scene();
	glViewport(g_vpX, g_vpY, g_vpW, g_vpH);
	glDepthMask(GL_TRUE);
}

void post_sprites(int dst, int src, const PostState &st, const PostSprite *s, int n) {
	if (n <= 0) return;
	int w, h;
	post_bind_dst(dst, w, h);
	glUseProgram(g_progPost);
	glUniform2f(glGetUniformLocation(g_progPost, "uDst"), (float)w, (float)h);
	glUniform1i(glGetUniformLocation(g_progPost, "uWindow"), dst == kPostWindow ? 1 : 0);
	glUniform1i(glGetUniformLocation(g_progPost, "uSrc"), 0);
	glActiveTexture(GL_TEXTURE0);
	if (src >= 0) {
		glBindTexture(GL_TEXTURE_2D, g_rt[src].tex);
		glUniform2f(glGetUniformLocation(g_progPost, "uSrcSize"), (float)g_rt[src].w, (float)g_rt[src].h);
		int cw = st.clampW > 0 && st.clampW < g_rt[src].w ? st.clampW : g_rt[src].w;
		int ch = st.clampH > 0 && st.clampH < g_rt[src].h ? st.clampH : g_rt[src].h;
		glUniform2f(glGetUniformLocation(g_progPost, "uClampMax"), (float)cw, (float)ch);
	}
	glUniform1i(glGetUniformLocation(g_progPost, "uMode"), src >= 0 ? 0 : 1);
	glUniform1i(glGetUniformLocation(g_progPost, "uLinear"), st.linear ? 1 : 0);
	glUniform1i(glGetUniformLocation(g_progPost, "uAdd"), st.blend == 1 ? 1 : 0);
	glUniform1f(glGetUniformLocation(g_progPost, "uFix"), (float)st.fix);
	glUniform3f(glGetUniformLocation(g_progPost, "uColour"), st.colour[0], st.colour[1], st.colour[2]);
	if (dst == kPostWindow) set_scissor(st.scissor[0], st.scissor[1], st.scissor[2], st.scissor[3]);
	else {
		glEnable(GL_SCISSOR_TEST);
		glScissor(st.scissor[0], st.scissor[1], st.scissor[2] - st.scissor[0] + 1, st.scissor[3] - st.scissor[1] + 1);
	}
	glDisable(GL_DEPTH_TEST);
	glDepthMask(GL_FALSE);
	glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_FALSE);
	if (st.blend == 0) glDisable(GL_BLEND);
	else {
		glEnable(GL_BLEND);
		glBlendEquation(st.blend == 1 ? GL_FUNC_ADD : GL_FUNC_REVERSE_SUBTRACT);
		glBlendFunc(GL_ONE, GL_ONE);
	}
	// XYOFFSET moves the primitive; the half-pixel shift makes GL's centre sampling the GS's corner sampling
	pcrt::vector<PostSprite> moved(s, s + n);
	for (auto &p : moved) { p.x0 -= st.offX; p.x1 -= st.offX; p.y0 -= st.offY; p.y1 -= st.offY; }
	post_quads(moved.data(), n, 0.5f);
	glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
	glDepthMask(GL_TRUE);
	glBlendEquation(GL_FUNC_ADD);
	bind_scene();
	glViewport(g_vpX, g_vpY, g_vpW, g_vpH);
}

void draw_fog(const FogPass &f) {
	// the depth of the picture so far, copied out of the window's depth buffer
	if (!g_depthTex || g_depthTexW != g_vpW || g_depthTexH != g_vpH) {
		if (!g_depthTex) glGenTextures(1, &g_depthTex);
		glBindTexture(GL_TEXTURE_2D, g_depthTex);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH24_STENCIL8, g_vpW, g_vpH, 0, GL_DEPTH_STENCIL, GL_UNSIGNED_INT_24_8, nullptr);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_COMPARE_MODE, GL_NONE);
		g_depthTexW = g_vpW;
		g_depthTexH = g_vpH;
	}
	glDisable(GL_SCISSOR_TEST);
	glActiveTexture(GL_TEXTURE1);
	glBindTexture(GL_TEXTURE_2D, g_depthTex);
	bind_scene();
	glCopyTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, g_vpX, g_vpY, g_vpW, g_vpH);
	if (!g_fogClut) {
		glGenTextures(1, &g_fogClut);
		glBindTexture(GL_TEXTURE_2D, g_fogClut);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	}
	glActiveTexture(GL_TEXTURE2);
	glBindTexture(GL_TEXTURE_2D, g_fogClut);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 256, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, f.clut);
	glUseProgram(g_progFog);
	glUniform2f(glGetUniformLocation(g_progFog, "uScreen"), (float)g_ps2W, (float)g_ps2H);
	glUniform1i(glGetUniformLocation(g_progFog, "uDepth"), 1);
	glUniform1i(glGetUniformLocation(g_progFog, "uClut"), 2);
	glUniform4f(glGetUniformLocation(g_progFog, "uDepthRect"), (float)g_vpX, (float)g_vpY, (float)g_vpW, (float)g_vpH);
	glUniform4f(glGetUniformLocation(g_progFog, "uZ"), kDepthNear, kDepthFar, f.c22, f.c32);
	set_scissor(f.rect[0], f.rect[1], f.rect[2] - 1, f.rect[3] - 1);
	glDisable(GL_DEPTH_TEST);
	glDepthMask(GL_FALSE);
	glEnable(GL_BLEND);
	glBlendEquation(GL_FUNC_ADD);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_FALSE);   // FBMSK 0xff000000
	float x0 = (float)f.rect[0], y0 = (float)f.rect[1], x1 = (float)f.rect[2], y1 = (float)f.rect[3];
	Vertex2D q[6] = {{x0, y0}, {x1, y0}, {x0, y1}, {x0, y1}, {x1, y0}, {x1, y1}};
	glBindVertexArray(g_vao);
	glBindBuffer(GL_ARRAY_BUFFER, g_vbo);
	glBufferData(GL_ARRAY_BUFFER, sizeof q, q, GL_STREAM_DRAW);
	glDrawArrays(GL_TRIANGLES, 0, 6);
	glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
	glDepthMask(GL_TRUE);
	glActiveTexture(GL_TEXTURE0);
}

}  // namespace pcgl
