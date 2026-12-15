// The PC renderer's device layer: SDL3 window, OpenGL 3.3 core context, frame pacing, GL draw helpers.
// Plain C++ with no game types (dpl.h clashes with the system headers SDL/GL pull in); gl_hooks.cpp bridges.
#pragma once
#include <cstdint>

namespace pcgl {

struct Vertex2D {        // screen-space vertex: pixels in the PS2 frame (0..screenW, 0..screenH), z unused
	float x, y;
	float u, v;          // normalised texture coordinates
	uint8_t r, g, b, a;  // PS2 colour: 0x80 = 1.0, alpha 0x80 = opaque
};

enum class Blend : uint8_t { Opaque, Alpha, Additive, Subtractive, AlphaReplace, DestScaledAdd };
// AlphaReplace: Cs * As; DestScaledAdd: Cs + Cd * As (ALPHA 0x09, the car extra register: texture over the env map)

void init(int ps2Width, int ps2Height);   // idempotent
void set_ps2_screen(int ps2Width, int ps2Height);
void begin_frame();
void set_dimx(int mode);   // the GS DIMX for the next draws: 0 full (0x0213465713025746), 1 half (0x3232101032321010), 2 none
void end_frame();                          // present, pump events, pace to the PS2 vsync
// DPL_PC_FAST_UNTIL=N: frames before N are not drawn (no window, no GL, no audio device output); what the game sees is
// unchanged. fast_frame() says whether the current frame is one; end_frame_fast() stands for end_frame in one.
bool fast_frame();
void end_frame_fast();
// then, either way: the end of the frame as the game sees it (clock, IOP, vsync interrupt). The caller calls it from
// one place, so the game's vsync handler runs at the same stack depth in drawn and fast frames (the game keeps
// pointers to stack locals: the arena's bytes must not depend on how the frame was shown).
void frame_done(bool fast);

// textures: RGBA8 pixels, key = whatever identifies the source data (the game's Texture *)
uint32_t texture(const void *key, int w, int h, const uint32_t *rgba, bool clampU, bool clampV, bool bilinear);
// the same with mip levels 1..numMips (level k: (w >> k) x (h >> k))
uint32_t texture_mips(const void *key, int w, int h, const uint32_t *rgba, int numMips, const uint32_t *const *mips, bool clampU, bool clampV);
uint32_t find_texture(const void *key);
void forget_texture(const void *key);

// ---- 3D ----
struct Vertex3D {        // a model vertex as the VU microprogram reads it (integer values, as floats)
	float x, y, z;       // position before the position scale
	float a, b;          // texture parameters (the st transform maps them to s, t)
	float nx, ny, nz;    // normal, length ~128 (packed 5:5:5 - 128)
	float cr, cg, cb, ca;  // vuD4DL: prelight colour (qw2.xyz); vuDLC: vertex colour rgba (qw2); 0..255
	float dx, dy, dz, m;   // vuCAR damage morph: position delta and per-vertex factor (0 for the other programs)
	float dnx, dny, dnz;   // vuCAR damage morph: normal delta
};
uint32_t mesh(const void *key, const Vertex3D *v, int count);   // triangle list, uploaded once per key
uint32_t find_mesh(const void *key, int *count);
void forget_mesh(const void *key);

struct Draw3D {
	float clip[16];          // column-major: integer position -> GL clip space (scale, object, world-to-screen, fixup)
	float normalToWorld[9];  // column-major 3x3: the unscaled object axes (the VU lights in object space: M^T L)
	float st[4];             // s = st[0]*a - st[1]*b + st[2]; t = st[1]*a + st[0]*b + st[3]
	// vuD4DL lighting, in its own units (normals ~128 long, colours 0..255 with 128 = 1.0):
	//   d_i = n . lightDir[i] (d0, d2 >= 0; d1 >= dMin1), w = n . dirAmbient, k = 1 - prelight * reflect
	//   colour = min((ambient * 128 * (1 + w) + col1 d1 + col2 d2) k + prelight * emissive, 255)   (texture pass)
	//   sun    = min(col0 d0 k, 255)                                                               (lighting pass)
	float ambient[3];
	float lightDir[3][3];    // world space
	float lightCol[3][3];
	float dirAmbient[3];     // world space, already scaled (0.35 / 128), or 0
	float dMin1;             // 0, or 128 (full sun)
	int program;             // 0 vuD4DL (formulas above), 2 vuD4SCAR env-map pass: normalToWorld = object -> camera,
	                         //   s, t = (camera normal xy + 128) / 256, colour 128, alpha = alpha; 1 vuDLC: d_i = n . L_i / 128 (all >= 0),
	                         //   colour = min((ambient + col1 d1 + col2 d2) * vc, 255), sun = min(col0 d0 vc, 255),
	                         //   alpha = min(alpha * vc.a, 255) (vc = vertex colour)
	float reflect;           // reflectiveWeight / 248
	float emissive;
	float alpha;             // vertex alpha, 1.0 = 0x80
	int numBones;            // vuD4PED skinning (0: off): position = sum_b (w_b / 248) bones[b] (posScale * p), homogeneous
	float bones[32][16];     //   (the perspective divide normalises the weights); normal = bones[bone x] (3 x 3) * n;
	float posScale[3];       //   vertex dx, dy = bone indices, dz, m = their weights; clip has no object matrix
	float morph[2];          // vuCAR / vuD4CAR: weight = morph[0] + morph[1] * m; position += delta * weight, normal += ndelta * weight
	int viewport[4];         // PS2 pixels: x, y, w, h
	int scissor[4];          // PS2 pixels: x0, y0, x1, y1 (inclusive)
	uint32_t tex;
	Blend blend;
	uint64_t test;           // GS TEST register: ATE / ATST / AREF on As = (texel alpha * vertex alpha) >> 7, AFAIL for the
	                         //   failing pixels (drawn in a second pass), ZTE / ZTST (GEQUAL / GREATER: nearer wins)
	bool depthWrite;         // Z written by passing pixels
	bool sun;                // the lighting pass reaches the frame (drawn before the lighting buffer is applied)
	bool toLight;            // the whole draw goes to the lighting buffer (colour 1) instead of the frame (env-map passes)
	int stencil;             // written where the pixel passes (-1: untouched): 1 = the road's lighting-buffer mark
	bool frameAlpha;         // ALPHA (A == B, D = Cd: the colour stays) writing only the frame's alpha: its bit 7 (As >= 0x80)
	                         //   goes to the stencil bit kFrameAlpha
	int first;               // first vertex of the mesh drawn (count vertices from it)
	int date;                // TEST DATE: 0 off, 1 drawn where the frame alpha bit (kFrameAlpha) is clear (DATM 0), 2 set
	bool pointSample;        // TEX1 MMAG / MMIN 0 (nearest): the substance's type bit 0x10 without enableTrilinear_g
	int mxl;                 // TEX1 MXL: mip levels 1..mxl (capped by what the texture was given), LCM 0: per pixel
	float lodK;              //   LOD = log2(1 / Q) + K (Q = 1 / w), K = TEX1 K (signed, 1/16); MMIN 4: the nearest level
	bool trilinear;          //   (rounded), MMIN 5 (enableTrilinear_g): between the two
	const void *dbgMesh = nullptr;   // debug (DPL_PC_DEPTH_PROBE): the mesh key the draw came from
};
void draw_mesh_3d(uint32_t mesh, int count, const Draw3D &d);
void point_sampling(uint32_t tex, bool on);   // tex sampled nearest (on) or bilinear again (off)

void set_scissor(int x0, int y0, int x1, int y1);   // PS2 pixels, inclusive
void draw_triangles_2d(const Vertex2D *v, int count, uint32_t tex, Blend blend);
void stencil_equal(int ref);   // -1: off; else the road mark (stencil bit kStencilMark) set (1) or clear (0)
constexpr int kStencilMark = 0x80;   // stencil bit 7: the lighting buffer's alpha bit (the road mark)
constexpr int kFrameAlpha = 0x40;    // stencil bit 6: the frame's alpha bit 7 (As of the last RGBA write), for DATE
constexpr int kSceneAlpha = 0x20;    // stencil bit 5: bit 7 of the scene colour alpha (As written), rebuilt before a DATE screen draw
constexpr int kShadowCount = 0x3f;   // stencil bits 0-5: the shadow volume count (modulo 64)
void write_frame_alpha_2d(const Vertex2D *v, int count, uint32_t tex);   // the frame alpha bit from As (no colour)
void frame_alpha_equal(int ref);     // -1: off; else following draws only where the frame alpha bit is ref (DATE)

// the PS2 lighting buffer (colour 1 of the picture): Lighting packet: mode 0 adds it onto the frame (ALPHA 0x68,
// COLCLAMP), 1 leaves the frame (whichBuffer_g 1: 0x6a), 2 shows it alone (2: 0xa8)
void apply_lighting(int mode);
void target_lighting(bool on);   // 2D draws into the lighting buffer instead of the frame

// shadow volumes (shadowmodel.cpp): the PS2 counts the volume faces behind the scene (Z inverted by PreShadow,
// ZTST GEQUAL) +1 / -1 by screen winding into a scratch buffer, and ShadowApplyPacketDay blacks out the lighting
// buffer where the count is not 0. Here the count is the stencil's low 7 bits.
void shadow_begin();                                                      // PreShadow: count = 0
void draw_shadow_volume(const float *xyz, int vertices, const float clip[16], const int viewport[4], const int scissor[4]);
void shadow_apply();                                                      // lighting = 0 where count != 0
void debug_show_shadow_count();                                           // debug: red where count != 0

// screen-space primitives with depth (the particle microprograms' sprites / lines): x, y in PS2 pixels, w = camera
// depth (the PS2 worldToScreen w), depth-tested against the 3D scene with the GS TEST register like Draw3D
struct ScreenVertex {
	float x, y, w;
	float u, v;               // normalised
	uint8_t r, g, b, a;       // 0x80 = 1.0
};
struct ScreenDraw {
	uint32_t tex;             // 0: untextured
	Blend blend;
	uint64_t test;
	bool depthWrite;
	bool lines;               // GL_LINES, else GL_TRIANGLES
	int scissor[4];
};
// the full-screen PS2 post passes that read the picture back (motionblur.cpp, zoomblur.cpp, trippy.cpp), done at
// window resolution: rows y0..y1 (PS2 pixels) of the picture are replaced
struct ScreenFx {
	int kind;                 // 1 motion blur, 2 zoom blur, 3 trippy
	float y0, y1;
	float amount;             // motion blur: FIX / 128 toward the previous frame; trippy: vertex A / 128
	float offset[3][2];       // trippy: per channel source offset (PS2 pixels)
	float zoomScale[10];      // zoom: source = centre + (p - centre) * zoomScale[i] ...
	float zoomWeight[10];     // ... summed with these weights (FIX / 128)
	float zoomAlpha[11][21];  // zoom: the apply grid's vertex alpha (A / 128), rows y0..y1, columns 0..width
	float zoomColour[3];      // zoom: vertex colour / 128 (modulate)
};
void draw_screen_fx(const ScreenFx &fx);

void draw_screen_depth(const ScreenVertex *v, int count, const ScreenDraw &d);   // following draws only where the stencil is ref (-1: off)

uint64_t frame_number();

// GL depth range of the 3D projection (gl_models.cpp projection): camera z = 2fn / ((f + n) - ndc (f - n))
constexpr float kDepthNear = 0.25f, kDepthFar = 20000.0f;
// FogPacket (fog.cpp): over the PS2 rectangle rect (x0, y0, x1, y1), every pixel geometry was drawn on gets
// Cd + (Cs - Cd) * As / 128 (RGB only) with Cs / As = clut[index], index = clamp(floor((c22 + c32 / z) / 16))
// = the top byte of the PS2 Z (the viewport cameraToScreen z row; getFogNearDistance's units).
struct FogPass {
	int rect[4];
	float c22, c32;
	uint32_t clut[256];   // RGBA, linear order
};
void draw_fog(const FogPass &f);

// Full-screen GS packets replayed sprite by sprite (glow, blur...): render targets ("slots") in PS2 pixels with the
// PS2 orientation, sprites in GS units (pixels, texels). GS sampling is reproduced: attributes at the integer pixel
// position (the quad is shifted half a pixel), bilinear about texel centres, REGION_CLAMP on the source.
constexpr int kPostWindow = -1;   // the window's picture (PS2 screen coordinates) as a destination
struct PostSprite { float x0, y0, x1, y1, u0, v0, u1, v1; };
struct PostState {
	int blend;                // 0: Cs, 1: Cd + (Cs * fix) >> 7, 2: Cd - Cs
	unsigned fix;
	uint8_t colour[3];        // untextured sprites (src < 0)
	bool linear;              // TEX1 bilinear
	float offX, offY;         // XYOFFSET, pixels
	int clampW, clampH;       // source REGION_CLAMP: texels [0, clamp - 1]
	int scissor[4];           // destination pixels x0, y0, x1, y1 inclusive
};
void post_target(int slot, int w, int h);           // (re)allocate a slot
void post_capture(int slot);                        // the picture so far, PS2 resolution, into slot
void post_sprites(int dst, int src, const PostState &st, const PostSprite *s, int n);

}  // namespace pcgl
