// Bridge between the ported PS2 renderer and the native OpenGL device (pc/render/gl_device.*).
//
// The ported renderer core (PlatformCore/Ps2/PS2_Renderer) keeps doing what is game logic for the renderer: scene
// management, culling, LOD, materials, the per-frame double-buffered DisplayList. What it produced for the PS2
// hardware (DMA chains of VIF/GIF packets) is not interpreted. Instead, the leaf builders it calls in other files
// are wrapped (ld --wrap, see CMakeLists.txt): each wrapper records a native draw command for the DisplayList being
// built, then runs the PS2 builder (its DMA entry still links the PS2 chain, which keeps the core's bookkeeping
// intact). DisplayList::startDrawing (the frame hand-off) draws the recorded commands with OpenGL, presents, and
// completes the list the way the VIF1 end-of-frame interrupt did.
#include "dpl.h"
#include "../rt/sys_alloc.h"

#include "gl_device.h"
#include "gl_frame.h"
#include "gs_memory.h"
#include "ps2_texture.h"
#include "ipu.h"
#include "ps2_data.h"
#include "fuz_inline.h"
#include "../rt/pc_arena.h"
#include "../rt/pc_snapshot.h"

#include <execinfo.h>
#include <typeinfo>
#include <type_traits>

#include <algorithm>

#include <unordered_map>
#include <vector>

#define WRAP(ret, sym, ...)                         \
	extern "C" ret __real_##sym(__VA_ARGS__);   \
	extern "C" ret __wrap_##sym(__VA_ARGS__)

namespace pcframe {

pcrt::unordered_map<const DisplayList *, FrameCommands> g_lists;
FrameCommands &frame(const DisplayList *dl) { return g_lists[dl]; }

uint32_t g_seq = 0;
uint32_t next_seq() { return g_seq++; }

bool verbose() {
	static int v = -1;
	if (v < 0) v = getenv("DPL_PC_VERBOSE") ? 1 : 0;
	return v;
}

}  // namespace pcframe

using namespace pcframe;

namespace {

void ensure_device() {
	static bool done = false;
	if (done) return;
	done = true;
	pcgl::init((int)screenWidth_g, (int)screenHeight_g);
	if (!gsmem::self_test()) fprintf(stderr, "dpl_pc: GS swizzle tables are wrong\n");
}

}  // namespace

namespace pcframe {

// ---- textures ---------------------------------------------------------------------------------------------
struct TexEntry { uint64_t signature; uint32_t gl; bool ok; };
pcrt::unordered_map<Texture *, TexEntry> g_texCache;

// ---- movies: the IPU's work (MovieFrame: IDEC into 16 x 16 RGBA blocks, uploaded to the movie texture's VRAM)
// done natively; the movie material's texture (substance type 4) then reads the last decoded frame
struct MovieState {
	pcrt::vector<uint32_t> rgba;
	int w = 0, h = 0;
	uint64_t serial = 0, uploaded = ~0ull;
	uint32_t gl = 0;
};
MovieState g_movie;

void movie_frame(const void *data, uint32_t size, int w, int h) {
	if (!data || w <= 0 || h <= 0 || w > 1024 || h > 1024) return;
	g_movie.rgba.assign((size_t)w * h, 0x80000000u);
	if (!ipu::decode_frame((const uint8_t *)data, size, w, h, g_movie.rgba.data()) && verbose()) {
		static int warned = 0;
		if (warned++ < 8) fprintf(stderr, "dpl_pc: movie frame %dx%d (%u bytes) did not decode cleanly\n", w, h, size);
	}
	g_movie.w = w;
	g_movie.h = h;
	g_movie.serial++;
	if (verbose() && g_movie.serial % 10 == 0)
		fprintf(stderr, "dpl_pc: movie frame %llu at display frame %llu\n", (unsigned long long)g_movie.serial,
				(unsigned long long)pcgl::frame_number());
	static const char *dump = getenv("DPL_PC_DUMP_MOVIE");
	if (dump) {   // raw frames: <dir>/movie_<n>_<w>x<h>.bin and the decoded .rgba
		char name[512];
		snprintf(name, sizeof name, "%s/movie_%04llu_%dx%d.bin", dump, (unsigned long long)g_movie.serial, w, h);
		if (FILE *f = fopen(name, "wb")) { fwrite(data, 1, size, f); fclose(f); }
		snprintf(name, sizeof name, "%s/movie_%04llu_%dx%d.rgba", dump, (unsigned long long)g_movie.serial, w, h);
		if (FILE *f = fopen(name, "wb")) { fwrite(g_movie.rgba.data(), 4, g_movie.rgba.size(), f); fclose(f); }
	}
}

uint32_t movie_texture(Texture *t) {
	if (g_movie.uploaded != g_movie.serial && g_movie.w) {
		// the frame sits at (0, 0) of the movie texture (BITBLTBUF DBW = width / 64, 16 x 16 blocks); the GS texture
		// size is TEX0's TW/TH (Substance::addSubstance case 4: 1024 x 1024), which the sprite STs are relative to
		const uint64_t tex0 = t->uid_m;
		int tw = 1 << (int)((tex0 >> 26) & 0xf), th = 1 << (int)((tex0 >> 30) & 0xf);
		tw = std::min(std::max(tw, g_movie.w), 1024);
		th = std::min(std::max(th, g_movie.h), 1024);
		pcrt::vector<uint32_t> img((size_t)tw * th, 0x80000000u);
		for (int y = 0; y < g_movie.h; y++) memcpy(&img[(size_t)y * tw], &g_movie.rgba[(size_t)y * g_movie.w], (size_t)g_movie.w * 4);
		pcgl::forget_texture(&g_movie);
		g_movie.gl = pcgl::texture(&g_movie, tw, th, img.data(), true, true, true);
		g_movie.uploaded = g_movie.serial;
		if (verbose() && g_movie.serial == 1)
			fprintf(stderr, "dpl_pc: movie %dx%d in GS texture %dx%d\n", g_movie.w, g_movie.h, tw, th);
	}
	return g_movie.gl;
}

// a texture's data signature, hashed once per presented frame: the frame's GL draws all happen in one pass
// (startDrawing), and the game only changes texture data (streaming, CLUT animation) between frames
pcrt::unordered_map<const Texture *, std::pair<unsigned long long, uint64_t>> g_texSigFrame;
uint64_t frame_signature(Texture *t) {
	const unsigned long long f = pcgl::frame_number();
	auto &e = g_texSigFrame[t];
	if (e.first != f + 1) e = {f + 1, pctex::signature(t)};
	return e.second;
}

uint32_t gl_texture(Texture *t) {
	if (!t) return 0;
	if (t == &movieFrameTexture_g) return movie_texture(t);   // the movie material (initDummyMaterials)
	uint64_t sig = frame_signature(t);
	auto it = g_texCache.find(t);
	if (it != g_texCache.end() && it->second.signature == sig) return it->second.ok ? it->second.gl : 0;
	pctex::Image img;
	bool ok = pctex::decode(t, img);
	if (ok) pctex::decode_mips(t, img);
	uint32_t gl = 0;
	if (ok && getenv("DPL_PC_DUMP_TEX")) {   // raw RGBA dumps: <dir>/<format>_<w>x<h>_<texture>.rgba
		char name[512];
		snprintf(name, sizeof name, "%s/%s_%dx%d_%p.rgba", getenv("DPL_PC_DUMP_TEX"), pctex::format_name(t), img.w, img.h, (void *)t);
		if (FILE *f = fopen(name, "wb")) { fwrite(img.rgba.data(), 4, img.rgba.size(), f); fclose(f); }
	}
	if (ok) {
		if (((t->uid_m >> 34) & 1) == 0)   // TEX0.TCC = 0: RGB only, alpha from the vertex
			for (auto *lv : {&img.rgba, &img.mip[0], &img.mip[1], &img.mip[2]})
				for (auto &px : *lv) px = (px & 0x00ffffffu) | 0x80000000u;
		// CLAMP_1 from the texture's register settings (GSInitPacket's default 0: REPEAT both). WMS bits 0-1, WMT 2-3:
		// 0 REPEAT, 1 CLAMP; the region modes (2, 3) are drawn as REPEAT.
		const uint64_t clamp = texture_reg(t, 0x08, 0);
		const unsigned wms = clamp & 3, wmt = (clamp >> 2) & 3;
		if ((wms >= 2 || wmt >= 2) && verbose()) {
			static bool warned;
			if (!warned) fprintf(stderr, "dpl_pc: texture %p CLAMP %#llx region mode drawn as REPEAT\n", (void *)t, (unsigned long long)clamp);
			warned = true;
		}
		const uint32_t *mips[3] = {img.mip[0].data(), img.mip[1].data(), img.mip[2].data()};
		gl = pcgl::texture_mips(t, img.w, img.h, img.rgba.data(), img.numMips, mips, wms == 1, wmt == 1);
	} else if (verbose()) {
		fprintf(stderr, "dpl_pc: texture %p %ux%u %s not decoded\n", (void *)t, t->widthInPixels_m, t->heightInPixels_m, pctex::format_name(t));
	}
	g_texCache[t] = {sig, gl, ok};
	return gl;
}

// ---- munged CLUTs (blended substances: car paint colour and damage) ----------------------------------------
// MungedCluts::addMunger packs the weights (PackedFloat: data = cvt.w((x + 2) * 64), x = data / 64 - 2);
// Substance::fillMungerPacket orders the 8 sources and vuMunge (VU1 0x1600, the global routine set) draws each
// source CLUT as a 16 x 16 sprite onto the final CLUT: TEX0 TFX HIGHLIGHT2 with the vertex colour = weight
// (|x| * 64, at most 0x80) and Av = 0, so Cf = Ct * w >> 7, Af = At; ALPHA FIX 0xff: the first source
// Cd = Cs * 255 >> 7, then Cd += Cs * 255 >> 7 (0x68, x >= 0) or Cd -= (0x62, x < 0; arithmetic >> 7), clamped to
// 0..255 (COLCLAMP); the unused sources (0x6a) keep the colour and write their alpha. Final alpha: the last source's.
namespace {
int cvtw(float f) { return (int)f; }   // cvt.w.s truncates
float unpacked(uint8_t d) { return (float)(int)d * 0.015625f - 2.0f; }
Texture *texture_at(Substance *s, unsigned i) {
	TextureReference *ref = dpl_ptr32<TextureReference>(s->_anon8.firstTextureReference_m);
	return ref ? dpl_ptr32<Texture>(ref[i]._anon0.texture_m) : nullptr;
}
struct MungeEntry { uint64_t signature; uint32_t gl; bool ok; };
pcrt::unordered_map<uint64_t, MungeEntry> g_mungeCache;
}  // namespace

uint32_t gl_munged_texture(Substance *s, const float colour[4], float damage) {
	unsigned n = s->numTextures_m & 0x1f;
	if (n != 2 && n != 4 && n != 8) return gl_texture(first_texture(s));   // the other counts leave stale weights
	uint8_t data[9] = {};
	const float *c = colour;
	data[0] = (uint8_t)cvtw((damage + 2.0f) * 64.0f);
	if (n == 4) {
		data[0] = 0xc0;
		data[1] = (uint8_t)cvtw((c[0] + 2.0f) * 64.0f);
		data[2] = (uint8_t)cvtw((c[1] + 2.0f) * 64.0f);
		data[3] = (uint8_t)cvtw((c[2] + 2.0f) * 64.0f);
		data[4] = (uint8_t)cvtw((1.0f - ((c[0] + c[1]) + c[2]) + 2.0f) * 64.0f);
	} else if (n == 2) {
		data[2] = data[0];
		data[1] = (uint8_t)cvtw(((1.0f - damage) + 2.0f) * 64.0f);
	} else {
		float undamaged = 1.0f - damage;
		data[1] = (uint8_t)cvtw((undamaged * c[0] + 2.0f) * 64.0f);
		data[2] = (uint8_t)cvtw((undamaged * c[1] + 2.0f) * 64.0f);
		data[3] = (uint8_t)cvtw((undamaged * c[2] + 2.0f) * 64.0f);
		data[4] = (uint8_t)cvtw((undamaged * (1.0f - ((c[0] + c[1]) + c[2])) + 2.0f) * 64.0f);
		data[5] = (uint8_t)cvtw((damage * c[0] + 2.0f) * 64.0f);
		data[6] = (uint8_t)cvtw((damage * c[1] + 2.0f) * 64.0f);
		data[7] = (uint8_t)cvtw((damage * c[2] + 2.0f) * 64.0f);
		data[8] = (uint8_t)cvtw((damage * (1.0f - ((c[0] + c[1]) + c[2])) + 2.0f) * 64.0f);
	}
	Texture *first = first_texture(s);
	if (!first) return 0;
	size_t bytes = 0;
	int clutIndex = pctex::clut_pixmap(first, &bytes);
	if (clutIndex < 0) return gl_texture(first);
	uint64_t key = (uint64_t)(uintptr_t)s * 1099511628211ull;
	for (unsigned i = 0; i <= n; i++) key = (key ^ data[i]) * 1099511628211ull;
	uint64_t sig = 0;
	for (unsigned i = 0; i < n; i++) sig = (sig ^ (texture_at(s, i) ? frame_signature(texture_at(s, i)) : 0)) * 1099511628211ull;
	auto it = g_mungeCache.find(key);
	if (it != g_mungeCache.end() && it->second.signature == sig) return it->second.ok ? it->second.gl : 0;
	MungeEntry &e = g_mungeCache[key];
	e = MungeEntry{sig, 0, false};
	// the sources in vuMunge's order
	const bool swapped = unpacked(data[0]) < 0.5f;
	const unsigned half = n >> 1;
	const uint8_t *src[8];
	int weight[8], sign[8];
	for (unsigned i = 0; i < 8; i++) {
		unsigned which = i < n ? (swapped ? (half + i) % n : i) : (swapped ? (half + half) % n : 0);   // unused: source[half] / [0]
		Texture *tex = texture_at(s, which);
		size_t b2 = 0;
		src[i] = tex && pctex::clut_pixmap(tex, &b2) == clutIndex && b2 == bytes ? pctex::pixmap_data(tex, (unsigned)clutIndex) : nullptr;
		if (!src[i]) return e.gl = gl_texture(first);
		float x = unpacked(data[which + 1]);
		int w = cvtw(fabsf(x) * 64.0f);
		weight[i] = i < n ? (w < 0x81 ? w : 0x80) : 0;
		sign[i] = i == 0 ? 0 : i >= n ? 2 : (0.0f <= x ? 1 : -1);
	}
	pcrt::vector<uint8_t> clut(bytes);
	for (size_t k = 0; k < bytes; k += 4) {
		int cd[3] = {0, 0, 0};
		uint8_t alpha = 0;
		for (unsigned i = 0; i < 8; i++) {
			const uint8_t *px = src[i] + k;
			for (int ch = 0; ch < 3; ch++) {
				int cf = (px[ch] * weight[i]) >> 7;            // HIGHLIGHT2, Av = 0
				int term = (cf * 0xff) >> 7;
				int v = sign[i] == 0 ? term : sign[i] == 1 ? cd[ch] + term : sign[i] == -1 ? cd[ch] + ((-cf * 0xff) >> 7) : cd[ch];
				cd[ch] = v < 0 ? 0 : v > 255 ? 255 : v;
			}
			alpha = px[3];   // Af = At, written by every source
		}
		clut[k] = (uint8_t)cd[0];
		clut[k + 1] = (uint8_t)cd[1];
		clut[k + 2] = (uint8_t)cd[2];
		clut[k + 3] = alpha;
	}
	pctex::Image img;
	e.ok = pctex::decode_with_clut(first, clut.data(), img);
	if (e.ok) {
		if (((first->uid_m >> 34) & 1) == 0)
			for (auto &px : img.rgba) px = (px & 0x00ffffffu) | 0x80000000u;
		e.gl = pcgl::texture(&e, img.w, img.h, img.rgba.data(), false, false, true);
	}
	return e.gl;
}

// GS ALPHA register -> blend mode: (A - B) * C + D, A/B/D: 0 Cs, 1 Cd, 2 zero; C: 0 As, 1 Ad, 2 FIX
pcgl::Blend blend_of(uint64_t alpha) {
	unsigned a = alpha & 3, b = (alpha >> 2) & 3, c = (alpha >> 4) & 3, d = (alpha >> 6) & 3;
	// (Cs - Cd) * FIX + Cd with FIX 0x80 (= 1.0) is Cs: the road texture passes (0x80_00000064) ignore the texel alpha
	if (a == 0 && b == 1 && c == 2 && d == 1 && ((alpha >> 32) & 0xff) == 0x80) return pcgl::Blend::Opaque;
	if (a == 0 && b == 1 && d == 1 && c != 2) return pcgl::Blend::Alpha;
	if (a == 0 && b == 2 && d == 1) return pcgl::Blend::Additive;
	if (a == 2 && b == 0 && d == 1) return pcgl::Blend::Subtractive;
	if (a == 0 && b == 2 && d == 2) return ((alpha >> 4) & 3) == 2 ? pcgl::Blend::Opaque : pcgl::Blend::AlphaReplace;   // C FIX (0x80) / As
	if (a == 1 && b == 2 && ((alpha >> 4) & 3) == 0 && d == 0) return pcgl::Blend::DestScaledAdd;   // Cd * As + Cs
	if (a == b && d == 0) return pcgl::Blend::Opaque;   // (A - A) * C + Cs (0x2a: enableAlpha_g off, binary alpha)
	static uint64_t warned[8];
	for (uint64_t &w : warned) {
		if (w == alpha + 1) break;
		if (w == 0) { w = alpha + 1; fprintf(stderr, "dpl_pc: ALPHA %#llx not decoded: drawn as (Cs - Cd) * As + Cd\n", (unsigned long long)alpha); break; }
	}
	return pcgl::Blend::Alpha;
}

Texture *first_texture(Substance *s) {
	if (!s || (s->numTextures_m & 0x1f) == 0) return nullptr;
	TextureReference *ref = dpl_ptr32<TextureReference>(s->_anon8.firstTextureReference_m);
	return ref ? dpl_ptr32<Texture>(ref->_anon0.texture_m) : nullptr;
}

// the texture's register settings override, then its extra (bin-dependent) registers (Texture::copyRegisters:
// extraRegistersData_g[index], tsc.cpp initExtraRegisters: sky, specular, car, tree, map mask, map...)
uint64_t texture_reg(Texture *t, unsigned reg, uint64_t value, bool extras) {
	if (!t) return value;
	unsigned n = t->compressionTypeAndNumRegisterSettings_m >> 4;
	RegisterSetting *rs = dpl_ptr32<RegisterSetting>(t->_anon20.firstRegisterSetting_m);
	for (unsigned i = 0; rs && i < n; i++)
		if (rs[i].registerNumber_m == reg) value = rs[i].registerValue_m;
	const unsigned extra = (t->numCompressedMipmapsAndExtraRegisterIndex_m & 0xfc) >> 2;
	if (extras && extra < 14) {
		if (verbose()) {
			static bool seen[14];
			if (!seen[extra]) {
				seen[extra] = true;
				fprintf(stderr, "dpl_pc: texture %p uses extra registers %u (%u)\n", (void *)t, extra, extraRegistersCount_g[extra]);
			}
		}
		const A_D *x = extraRegistersData_g[extra];
		for (unsigned i = 0; x && i < extraRegistersCount_g[extra]; i++)
			if (x[i]._anon0.addr == reg) value = x[i]._anon0.data;
	}
	return value;
}
uint32_t lighting_bin() { return renderer_g && renderer_g->moodSettings_m.enableHeadLights ? 0x23 : 0x26; }
uint64_t substance_alpha(Substance *s, Texture *t, uint64_t alpha) {
	(void)s;
	return texture_reg(t, 0x42, alpha);
}

void viewport_rect(PS2Viewport *vp, float &left, float &top, float &width, float &height) {
	left = (float)(int)(vp->xPosition_m * (float)screenWidth_g);
	top = (float)(int)(vp->yPosition_m * (float)screenHeight_g);
	width = (float)(int)(vp->width_m * (float)screenWidth_g);
	height = (float)(int)(vp->height_m * (float)screenHeight_g);
}

}  // namespace pcframe

namespace {

void record_sprites(Substance *substance, SSpriteInstance *inst, PS2Viewport *vp, bool textured) {
	if (!vp || !inst || inst->numSprites == 0) return;
	FrameCommands &fc = frame(vp->displayList_m);
	Texture *tex = textured ? first_texture(substance) : nullptr;
	// the movie substance has no texture count, SpritePacket::init reads its texture reference anyway
	if (textured && substance == &movieFrameSubstance_g) tex = &movieFrameTexture_g;
	Batch b{};
	b.bin = substance ? substance->bin_m : 0;
	{
		static const int traceBin = getenv("DPL_PC_TRACE_BIN") ? atoi(getenv("DPL_PC_TRACE_BIN")) : -1;   // debug
		static int traced = 0;
		if ((int)b.bin == traceBin && traced < 3) {
			traced++;
			void *pcs[16];
			int n = backtrace(pcs, 16);
			fprintf(stderr, "dpl_pc: sprites in bin %d (%u sprites) from:", traceBin, (unsigned)inst->numSprites);
			for (int i = 0; i < n; i++) fprintf(stderr, " %p", pcs[i]);
			fprintf(stderr, "\n");
		}
	}
	b.seq = next_seq();
	b.first = (uint32_t)fc.verts.size();
	b.texture = tex;
	// SpritePacket::init: ALPHA 0x44 / TEST 0x5360d (bin 0x22: 0x33601), the texture's own register settings
	// override (not its extra registers: the packet's registers come after the texture's); bins 0x37..0x45 add
	// DATE + DATM (TEST | 0xc000): drawn only where the frame's alpha bit is set (the minimap's circle)
	b.blend = blend_of(texture_reg(tex, 0x42, 0x44, false));
	const uint64_t test = texture_reg(tex, 0x47, b.bin == 0x22 ? 0x33601 : 0x5360d, false) |
			((unsigned)(b.bin - 0x37) < 0xf ? 0xc000 : 0);
	if ((test >> 14) & 1) b.frameAlphaEqual = (int8_t)((test >> 15) & 1);
	b.writesFrameAlpha = true;
	float left, top, width, height;
	viewport_rect(vp, left, top, width, height);
	b.scissor[0] = (int)left;
	b.scissor[1] = (int)top;
	b.scissor[2] = (int)(left + width) - 1;
	b.scissor[3] = (int)(top + height) - 1;
	for (unsigned i = 0; i < inst->numSprites; i++) {
		const Sprite &sp = inst->sprites[i];
		const float *c = (const float *)&sp.colour;
		auto u8 = [](float f) { int v = (int)f; return (uint8_t)(v < 0 ? 0 : v > 255 ? 255 : v); };
		uint8_t r = u8(c[0] * 128.0f), g = u8(c[1] * 128.0f), bl = u8(c[2] * 128.0f), a = u8(c[3] * 128.0f);
		float x0 = left + sp.positionX * width, y0 = top + sp.positionY * height;
		float x1 = left + (sp.positionX + sp.sizeX) * width, y1 = top + (sp.positionY + sp.sizeY) * height;
		float u0 = sp.topLeftU, v0 = sp.topLeftV, u1 = sp.bottomRightU, v1 = sp.bottomRightV;
		pcgl::Vertex2D q[4] = {{x0, y0, u0, v0, r, g, bl, a}, {x1, y0, u1, v0, r, g, bl, a},
				{x0, y1, u0, v1, r, g, bl, a}, {x1, y1, u1, v1, r, g, bl, a}};
		const int order[6] = {0, 1, 2, 2, 1, 3};
		for (int k : order) fc.verts.push_back(q[k]);
	}
	b.count = (uint32_t)fc.verts.size() - b.first;
	fc.batches.push_back(b);
}

// StripPacket / UntexturedStripPacket (strip.cpp): screen-space triangle strips (stripType 0, PRIM 0x54 / 0x44) or
// lists (1, 0x53 / 0x43), positions relative to the viewport, flat shaded (no IIP: a triangle takes its last
// vertex's colour). RGBAQ: textured c * 128 * brightness (A c.a * 128), untextured c * 255 * brightness
// (A c.a * 255 * 0.5), each cvt.w.s'd and kept to the register's 8 bits. Untextured draws go through the same
// modulating shader with a white texel, so their PS2 values are halved (0x80 = 1.0) as for untextured sprites.
int32_t strip_cvt(float f) {
	if (f >= 2147483648.0f) return 0x7fffffff;
	if (f <= -2147483648.0f || f != f) return (int32_t)0x80000000u;
	return (int32_t)f;
}
void record_strips(Substance *substance, PS2StripInstance *strips, PS2Viewport *vp, bool textured) {
	if (!vp || !strips || strips->numVertices < 3 || !strips->vertices) return;
	FrameCommands &fc = frame(vp->displayList_m);
	Texture *tex = textured ? first_texture(substance) : nullptr;
	Batch b{};
	b.bin = substance ? substance->bin_m : 0;
	b.seq = next_seq();
	b.first = (uint32_t)fc.verts.size();
	b.texture = tex;
	// StripPacket::init: ALPHA 0x44 / TEST 0x5360d, the texture's own register settings override (not its extras)
	b.blend = blend_of(textured ? texture_reg(tex, 0x42, 0x44, false) : 0x44);
	if (const uint64_t test = textured ? texture_reg(tex, 0x47, 0x5360d, false) : 0x5360d; (test >> 14) & 1)
		b.frameAlphaEqual = (int8_t)((test >> 15) & 1);
	b.writesFrameAlpha = true;
	float left, top, width, height;
	viewport_rect(vp, left, top, width, height);
	b.scissor[0] = (int)left;
	b.scissor[1] = (int)top;
	b.scissor[2] = (int)(left + width) - 1;
	b.scissor[3] = (int)(top + height) - 1;
	unsigned vw = (unsigned)strip_cvt((float)screenWidth_g * vp->width_m);
	unsigned vh = (unsigned)strip_cvt((float)screenHeight_g * vp->height_m);
	float brightness = vp->brightness_m;
	auto vertex = [&](const PS2StripVertex &sv) {
		const float *c = (const float *)&sv.colour;
		float scale = textured ? 128.0f : 255.0f;
		uint8_t r = (uint8_t)strip_cvt(brightness * (c[0] * scale)), g = (uint8_t)strip_cvt(brightness * (c[1] * scale)),
			bl = (uint8_t)strip_cvt(brightness * (c[2] * scale));
		uint8_t a = (uint8_t)strip_cvt(textured ? c[3] * scale : c[3] * scale * 0.5f);
		if (!textured) { r >>= 1; g >>= 1; bl >>= 1; a >>= 1; }
		float x, y;
		if (textured) {
			x = (float)vw * sv.positionX;
			y = (float)vh * sv.positionY;
		} else {   // snapped to whole pixels
			x = (float)strip_cvt((float)vw * sv.positionX);
			y = (float)strip_cvt((float)vh * sv.positionY);
		}
		return pcgl::Vertex2D{left + x, top + y, sv.u, sv.v, r, g, bl, a};
	};
	const PS2StripVertex *v = strips->vertices;
	unsigned n = strips->numVertices;
	auto tri = [&](unsigned i0, unsigned i1, unsigned i2) {
		pcgl::Vertex2D a = vertex(v[i0]), bb = vertex(v[i1]), c = vertex(v[i2]);
		a.r = bb.r = c.r; a.g = bb.g = c.g; a.b = bb.b = c.b; a.a = bb.a = c.a;   // flat: the last vertex's colour
		fc.verts.push_back(a);
		fc.verts.push_back(bb);
		fc.verts.push_back(c);
	};
	if (strips->stripType == 0) for (unsigned i = 2; i < n; i++) tri(i - 2, i - 1, i);
	else if (strips->stripType == 1) for (unsigned i = 0; i + 2 < n; i += 3) tri(i, i + 1, i + 2);
	b.count = (uint32_t)fc.verts.size() - b.first;
	if (b.count) fc.batches.push_back(b);
}

}  // namespace

// ---- full-screen GIF packets ------------------------------------------------------------------------------
// FogPacket (fog.cpp, bin 0x28; FiddleZ runs first in the bin and copies Z bits 8-15 into the frame's alpha byte).
// setAlpha marks the pixels of the rectangle whose Z <= 0x10000 (Z = ftoi4(screen z)); the fog sprites (DATE) blend
// those with CLUT[(Z >> 8) & 0xff] = CLUT[floor(z / 16)], As / 128. The CLUT is stored CSM1-swizzled.
namespace {
void record_fog(DisplayList *dl, FogPacket *fp) {
	PS2Viewport *vp = renderer_g ? renderer_g->viewports_m[1] : nullptr;
	if (!vp) return;
	FrameCommands &fc = frame(dl);
	pcgl::FogPass f{};
	auto xy = [](const A_D &ad, int &x, int &y) {
		x = (int)(ad._anon0.data & 0xffff) >> 4;
		y = (int)((ad._anon0.data >> 16) & 0xffff) >> 4;
	};
	xy(fp->setAlpha.sprite[0].vertex[0].xyz, f.rect[0], f.rect[1]);
	xy(fp->setAlpha.sprite[19].vertex[1].xyz, f.rect[2], f.rect[3]);
	f.c22 = ((const float *)&vp->cameraToScreen_m.m_Matrix.col[2])[2];
	f.c32 = ((const float *)&vp->cameraToScreen_m.m_Matrix.col[3])[2];
	const uint8_t *clut = getFogClutPixmap();
	for (unsigned i = 0; i < 256; i++) {
		unsigned s = (i & 0xe7) | ((i & 0x8) << 1) | ((i & 0x10) >> 1);
		memcpy(&f.clut[i], clut + s * 4, 4);
	}
	if (verbose() && pcgl::frame_number() % 300 == 0) {
		fprintf(stderr, "dpl_pc: fog rect %d,%d-%d,%d z = %g + %g / d, near %u far %u, clut a:", f.rect[0], f.rect[1], f.rect[2],
				f.rect[3], f.c22, f.c32, vp->getFogNearDistance(), vp->getFogFarDistance());
		for (int i = 0; i < 256; i += 8) fprintf(stderr, " %u", f.clut[i] >> 24);
		fprintf(stderr, " colour %#x\n", f.clut[0] & 0xffffff);
	}
	Batch b{};
	b.bin = 0x28;
	b.seq = next_seq();
	b.special = 1;
	b.first = (uint32_t)fc.fogs.size();
	fc.fogs.push_back(f);
	fc.batches.push_back(b);
}

void record_glow(DisplayList *dl, GifPacket *packet, unsigned bin) {
	FrameCommands &fc = frame(dl);
	FrameCommands::Glow g;
	g.packet.resize(sizeof(FullScreenGlowPacket));
	memcpy(g.packet.data(), packet, sizeof(FullScreenGlowPacket));
	for (int i = 0; i < 6; i++) { g.width[i] = bufferWidth[i]; g.height[i] = bufferHeight[i]; }
	g.numBlurPasses = numGlowBlurPasses < 5 ? numGlowBlurPasses : 5;
	Batch b{};
	b.bin = bin;
	b.seq = next_seq();
	b.special = 2;
	b.first = (uint32_t)fc.glows.size();
	fc.glows.push_back(g);
	fc.batches.push_back(b);
}

// SpecularPacket (specular.cpp, bin 10): gouraud strips (PRIM 0x4c) added into the lighting buffer (ALPHA 0x48,
// As 0x80: Cd + Cs), RGB only, where the buffer's alpha bit is clear (TEST DATE, DATM 0): the road drawn in bin 9.
// Drawn into the lighting buffer, on the stencil mark.
void record_specular(DisplayList *dl, SpecularPacket *sp, unsigned bin) {
	static const bool noSpec = getenv("DPL_PC_NO_SPECULAR") != nullptr;   // debug: the road specular skipped
	if (noSpec) return;
	FrameCommands &fc = frame(dl);
	Batch b{};
	b.bin = bin;
	b.toLight = true;
	b.seq = next_seq();
	b.first = (uint32_t)fc.verts.size();
	b.blend = pcgl::Blend::Additive;
	b.stencilEqual = 1;
	uint64_t sc = sp->scissor_m._anon0.data;
	b.scissor[0] = (int)(sc & 0x7ff);
	b.scissor[2] = (int)((sc >> 16) & 0x7ff);
	b.scissor[1] = (int)((sc >> 32) & 0x7ff);
	b.scissor[3] = (int)((sc >> 48) & 0x7ff);
	for (int s = 0; s < 20; s++) {
		const SpecularStripVertex *v = sp->strips[s].vertices;
		auto vert = [](const SpecularStripVertex &sv) {
			pcgl::Vertex2D o{};
			o.x = (float)(sv.xyz2 & 0xffff) / 16.0f;
			o.y = (float)((sv.xyz2 >> 16) & 0xffff) / 16.0f;
			o.r = (uint8_t)sv.rgba;
			o.g = (uint8_t)(sv.rgba >> 8);
			o.b = (uint8_t)(sv.rgba >> 16);
			o.a = (uint8_t)(sv.rgba >> 24);
			return o;
		};
		for (int i = 2; i < 22; i++) {
			fc.verts.push_back(vert(v[i - 2]));
			fc.verts.push_back(vert(v[i - 1]));
			fc.verts.push_back(vert(v[i]));
		}
	}
	b.count = (uint32_t)fc.verts.size() - b.first;
	fc.batches.push_back(b);
	if (verbose() && pcgl::frame_number() % 300 == 0) {
		fprintf(stderr, "dpl_pc: specular colour %g %g %g amount %g, column 10 rgb:", ((const float *)&renderer_g->moodSettings_m.shinyRoadColour)[0],
				((const float *)&renderer_g->moodSettings_m.shinyRoadColour)[1], ((const float *)&renderer_g->moodSettings_m.shinyRoadColour)[2],
				renderer_g->moodSettings_m.shinyRoadIntensity);
		for (int y = 0; y < 22; y += 2) fprintf(stderr, " %06llx", (unsigned long long)(sp->strips[10].vertices[y].rgba & 0xffffff));
		fprintf(stderr, "\n");
	}
}

// GS sprite registers -> PostSprite (xyz: 12.4 pixels, uv: 10.4 texels)
pcgl::PostSprite post_sprite(uint64_t uv0, uint64_t xyz0, uint64_t uv1, uint64_t xyz1) {
	auto x = [](uint64_t r) { return (float)(r & 0xffff) / 16.0f; };
	auto y = [](uint64_t r) { return (float)((r >> 16) & 0xffff) / 16.0f; };
	auto u = [](uint64_t r) { return (float)(r & 0x3fff) / 16.0f; };
	auto v = [](uint64_t r) { return (float)((r >> 16) & 0x3fff) / 16.0f; };
	return {x(xyz0), y(xyz0), x(xyz1), y(xyz1), u(uv0), v(uv0), u(uv1), v(uv1)};
}
void clamp_of(uint64_t clamp, pcgl::PostState &st) {   // REGION_CLAMP MAXU / MAXV
	st.clampW = (int)((clamp >> 14) & 0x3ff) + 1;
	st.clampH = (int)((clamp >> 34) & 0x3ff) + 1;
}

// The glow packet, GS op by GS op (glow.cpp FullScreenGlowPacket::init): slot 0 = the frame so far, slot 1 + i =
// glow buffer i. TEST 0x33001 everywhere (RGB only), COLCLAMP, TEX1 bilinear, DECAL.
void draw_glow(const FrameCommands::Glow &g) {
	static const bool noGlow = getenv("DPL_PC_NO_GLOW") != nullptr;   // debug: the glow packet skipped
	if (noGlow) return;
	const auto *p = (const FullScreenGlowPacket *)g.packet.data();
	int sw = (int)screenWidth_g, sh = (int)screenHeight_g;
	for (int i = 0; i < 6; i++) pcgl::post_target(1 + i, (int)g.width[i] * 2, (int)g.height[i] * 2);
	pcgl::post_capture(0);
	pcgl::PostState st{};
	st.linear = true;
	auto full = [&](pcgl::PostState &s, int w, int h) { s.scissor[0] = 0; s.scissor[1] = 0; s.scissor[2] = w - 1; s.scissor[3] = h - 1; };
	pcgl::PostSprite sp[20];
	// shrink: the screen at half size into buffer 1
	st.blend = 0;
	clamp_of(p->shrink.clamp._anon0.data, st);
	full(st, sw, sh);
	for (int i = 0; i < 10; i++) {
		const auto &r = p->shrink.sprite[i].vertex;
		sp[i] = post_sprite(r[0].uv, r[0].xyz, r[1].uv, r[1].xyz);
	}
	pcgl::post_sprites(2, 0, st, sp, 10);
	for (int pass = 0; pass < 3; pass++) {
		const Pass &ps = p->pass[pass];
		int src = pass * 2, dst = pass * 2 + 1, prev = pass == 0 ? 1 : src - 1;
		// copy (half size) from the previous level
		st = {};
		st.linear = true;
		clamp_of(ps.copy.clamp._anon0.data, st);
		full(st, sw, sh);
		for (int i = 0; i < 10; i++) {
			const auto &r = ps.copy.sprite[i].vertex;
			sp[i] = post_sprite(r[0].uv, r[0].xyz, r[1].uv, r[1].xyz);
		}
		pcgl::post_sprites(1 + src, 1 + prev, st, sp, 10);
		// threshold: Cd - colour, clamped
		st.blend = 2;
		uint64_t rgba = ps.applyThreshold.rgba._anon0.data;
		st.colour[0] = (uint8_t)rgba;
		st.colour[1] = (uint8_t)(rgba >> 8);
		st.colour[2] = (uint8_t)(rgba >> 16);
		for (int i = 0; i < 10; i++) {
			const auto &r = ps.applyThreshold.sprite[i].vertex;
			sp[i] = post_sprite(0, r[0].xyz, 0, r[1].xyz);
		}
		pcgl::post_sprites(1 + src, -1, st, sp, 10);
		// clear the blur target
		st.blend = 0;
		st.colour[0] = st.colour[1] = st.colour[2] = 0;
		for (int i = 0; i < 10; i++) {
			const auto &r = ps.clear.sprite[i].vertex;
			sp[i] = post_sprite(0, r[0].xyz, 0, r[1].xyz);
		}
		pcgl::post_sprites(1 + dst, -1, st, sp, 10);
		// the ring blur: numBlurPasses offset copies, each Cs * FIX >> 7 added (XYOFFSET 64, 64)
		st.offX = (float)(ps.preBlurXyoffset._anon0.data & 0xffff) / 16.0f;
		st.offY = (float)((ps.preBlurXyoffset._anon0.data >> 32) & 0xffff) / 16.0f;
		for (unsigned k = 0; k < g.numBlurPasses; k++) {
			const Blur &bl = ps.blur[k];
			st.blend = 1;
			st.fix = (unsigned)((bl.alpha._anon0.data >> 32) & 0xff);
			clamp_of(bl.clamp._anon0.data, st);
			for (int i = 0; i < 10; i++) {
				const auto &r = bl.sprite[i].vertex;
				sp[i] = post_sprite(r[0].uv, r[0].xyz, r[1].uv, r[1].xyz);
			}
			pcgl::post_sprites(1 + dst, 1 + src, st, sp, 10);
		}
		st.offX = st.offY = 0;
	}
	// add each level onto the one above, the last onto the screen
	for (int pass = 0; pass < 3; pass++) {
		const Apply &ap = p->apply[pass];
		int from = (2 - pass) * 2 + 1, target = pass == 2 ? pcgl::kPostWindow : 1 + (1 - pass) * 2 + 1;
		st = {};
		st.linear = true;
		st.blend = 1;
		st.fix = (unsigned)((ap.alpha._anon0.data >> 32) & 0xff);
		clamp_of(ap.clamp._anon0.data, st);
		full(st, sw, sh);
		for (int i = 0; i < 20; i++) {
			const auto &r = ap.sprite[i].vertex;
			sp[i] = post_sprite(r[0].uv, r[0].xyz, r[1].uv, r[1].xyz);
		}
		pcgl::post_sprites(target, 1 + from, st, sp, 20);
	}
}
}  // namespace

// a packet replayed by a device pass of its own (Batch::special)
void push_special(DisplayList *dl, uint8_t special, unsigned bin, uint32_t first) {
	FrameCommands &fc = frame(dl);
	Batch b{};
	b.bin = bin;
	b.seq = next_seq();
	b.special = special;
	b.first = first;
	fc.batches.push_back(b);
}

// the read-back post passes, their parameters taken from the packets the renderer built (renderer.cpp)
void push_fx(DisplayList *dl, const pcgl::ScreenFx &fx, unsigned bin) {
	FrameCommands &fc = frame(dl);
	Batch b{};
	b.bin = bin;
	b.seq = next_seq();
	b.special = 4;
	b.first = (uint32_t)fc.fxs.size();
	fc.fxs.push_back(fx);
	fc.batches.push_back(b);
}
float xyz_y(uint64_t xyz) { return (float)((xyz >> 16) & 0xffff) / 16.0f; }
float bits_float(uint64_t v) {
	uint32_t u = (uint32_t)v;
	float f;
	memcpy(&f, &u, 4);
	return f;
}

// MotionBlurPacket: the display buffer (last presented picture) blended in with ALPHA (Cs - Cd) * FIX + Cd. Its
// HIGHLIGHT bias (0 / 8 on alternate frames) only offsets the GS's truncation, which GL blending doesn't have.
void record_motion_blur(DisplayList *dl, MotionBlurPacket *p, unsigned bin) {
	pcgl::ScreenFx fx{};
	fx.kind = 1;
	fx.y0 = xyz_y(p->sprite[0].vertex[0].xyz._anon0.data);
	fx.y1 = xyz_y(p->sprite[0].vertex[1].xyz._anon0.data);
	fx.amount = (float)((p->alpha._anon0.data >> 32) & 0xff) / 128.0f;
	push_fx(dl, fx, bin);
}

// ZoomBlurPacket: 10 zoomed copies summed (FIX weights, source scaled about the rect centre: the pass's v range
// 0x800 +- (0x800 - s * 0x800)), modulated by the apply strips' colour and lerped in with their gouraud alpha
void record_zoom_blur(DisplayList *dl, ZoomBlurPacket *p, unsigned bin) {
	pcgl::ScreenFx fx{};
	fx.kind = 2;
	fx.y0 = xyz_y(p->apply.strips[0].vertices[0].xyz);
	fx.y1 = xyz_y(p->apply.strips[0].vertices[20].xyz);
	for (int i = 0; i < 10; i++) {
		auto &pass = p->zoom.zoomPass[i];
		const float v0 = (float)(int16_t)((pass.sprite[0].vertex[0].uv >> 16) & 0xffff) - 8.0f;   // s * 0x800
		fx.zoomScale[i] = 1.0f - v0 / 2048.0f;
		fx.zoomWeight[i] = (float)((pass.alpha._anon0.data >> 32) & 0xff) / 128.0f;
	}
	for (int r = 0; r < 11; r++)
		for (int c = 0; c < 21; c++) {
			const ZoomStripVertex &v = p->apply.strips[c < 20 ? c : 19].vertices[r * 2 + (c < 20 ? 0 : 1)];
			fx.zoomAlpha[r][c] = (float)((v.rgba >> 24) & 0xff) / 128.0f;
		}
	const uint64_t rgba = p->apply.strips[0].vertices[0].rgba;
	for (int k = 0; k < 3; k++) fx.zoomColour[k] = (float)((rgba >> (8 * k)) & 0xff) / 128.0f;
	if (verbose() && pcgl::frame_number() % 300 == 0)
		fprintf(stderr, "dpl_pc: zoom blur rows %g..%g scale %g..%g weight %g..%g alpha corner %g centre %g colour %g %g %g\n",
				fx.y0, fx.y1, fx.zoomScale[0], fx.zoomScale[9], fx.zoomWeight[0], fx.zoomWeight[9], fx.zoomAlpha[0][0],
				fx.zoomAlpha[5][10], fx.zoomColour[0], fx.zoomColour[1], fx.zoomColour[2]);
	push_fx(dl, fx, bin);
}

// TrippyPacket: each colour channel lerped (pass 0, ALPHA 0x44) or faded and added (passes 1, 2, ALPHA 0x48) with a
// copy of the picture shifted by the pass's ST offset
void record_trippy(DisplayList *dl, TrippyPacket *p, unsigned bin) {
	pcgl::ScreenFx fx{};
	fx.kind = 3;
	fx.y0 = xyz_y(p->apply.pass[0].sprite[0].vertex[0].xyz);
	fx.y1 = xyz_y(p->apply.pass[0].sprite[0].vertex[1].xyz);
	fx.amount = (float)((p->apply.pass[0].rgba._anon0.data >> 24) & 0xff) / 128.0f;
	for (int i = 0; i < 3; i++) {
		const uint64_t uv = p->apply.pass[i].sprite[0].vertex[0].uv;
		fx.offset[i][0] = bits_float(uv) * 1024.0f - 0.5f;
		fx.offset[i][1] = bits_float(uv >> 32) * 1024.0f - 0.5f - fx.y0;
	}
	push_fx(dl, fx, bin);
}

WRAP(DmaEntry *, _ZN11DisplayList12addGifPacketEP9GifPacketP9Substancejj, DisplayList *self, GifPacket *packet,
		Substance *substance, unsigned int bin, unsigned int sizeInQW) {
	static bool addrsLogged = false;
	if (verbose() && !addrsLogged) {
		addrsLogged = true;
		fprintf(stderr, "dpl_pc: GS buffers frame %#x z %#x lighting %#x display %#x\n", getFrameBufferAddress(),
				getZBufferAddress(), getLightingBufferAddress(), getDisplayBufferAddress());
	}
	FrameCommands &fcAdd = frame(self);
	const size_t before = fcAdd.batches.size();
	struct Mark {   // the batches this packet recorded are head inserts
		FrameCommands &fc;
		size_t from;
		~Mark() { for (size_t i = from; i < fc.batches.size(); i++) fc.batches[i].headInsert = true; }
	} mark{fcAdd, before};
	if (packet == getMotionBlurPacket(1)) record_motion_blur(self, (MotionBlurPacket *)packet, bin);
	else if (packet == getZoomBlurPacket(1)) record_zoom_blur(self, (ZoomBlurPacket *)packet, bin);
	else if (packet == getTrippyPacket()) record_trippy(self, (TrippyPacket *)packet, bin);
	else if (packet == getFogPacket(1)) {
		record_fog(self, (FogPacket *)packet);
		// debug: DPL_PC_FORCE_FX=motion,zoom,trippy (amounts 0..1) sets the renderer's own inputs for this frame's
		// post packets, which PS2Renderer builds right after the fog packet
		if (const char *e = getenv("DPL_PC_FORCE_FX")) {
			float m = 0, z = 0, tr = 0;
			sscanf(e, "%f,%f,%f", &m, &z, &tr);
			if (renderer_g && renderer_g->viewports_m[1]) {
				if (m > 0) renderer_g->viewports_m[1]->motionBlur_m = m;
				if (z > 0) {
					renderer_g->moodSettings_m.zoomAmountOverride = z;
					renderer_g->moodSettings_m.noZoomRadius = 0.2f;   // the moods here set 1: no zoom anywhere
				}
				if (tr > 0) renderer_g->moodSettings_m.tripotron = tr;
			}
		}
	}
	else if (packet == getFullScreenGlowPacket(1)) record_glow(self, packet, bin);
	else if (packet == (GifPacket *)&specular_g) record_specular(self, &specular_g, bin);
	else if (packet == getLightingPacket()) push_special(self, 5, bin, whichBuffer_g == 1 ? 1u : whichBuffer_g == 2 ? 2u : 0u);
	else if (packet == getPreShadowPacket()) push_special(self, 6, bin, 0);
	else if (packet == (GifPacket *)&shadowApplyPacketDay_g) push_special(self, 7, bin, 0);
	return __real__ZN11DisplayList12addGifPacketEP9GifPacketP9Substancejj(self, packet, substance, bin, sizeInQW);
}

// ---- particles ----------------------------------------------------------------------------------------------
// ParticleModel (particlemodel.cpp) batches of 16, evaluated as the VU1 microprograms vuPARTICLE / vuLINE_PARTICLE
// do (chain 5): t = time - startLife, position = p + v t + (a / 2) t^2 (v * 2^-15, a * 2^-21), projected with the
// viewport's worldToScreen. Quads: drawn while 0 <= t <= life, colour = lerp(start, end, t / life) clamped (RGB 255,
// A 128) with A * instance alpha, half size = lerp(size xy, size zw) * cameraScale / 2048 / w clamped to [0, 128],
// a sprite with ST 0..1. Lines: drawn while t <= life, from p(t) (start colour) to p(t + length) (end colour), A *
// instance alpha. Both culled by the guard band (0.00065169 X - 1.168 w, 3.8147e-6 Z - w within +-w).
namespace {
float ps2_div(float a, float b) {   // VU DIV: x / 0 = +-max
	if (b == 0.0f) return (std::signbit(a) != std::signbit(b) ? -1.0f : 1.0f) * 3.4028235e38f;
	return a / b;
}
int32_t vu_ftoi(float f) {
	if (f >= 2147483648.0f) return 0x7fffffff;
	if (f <= -2147483648.0f || f != f) return (int32_t)0x80000000u;
	return (int32_t)f;
}
float ftoi4f(float f) { return (float)vu_ftoi(f * 16.0f) / 16.0f; }

void record_particles(ParticleModel *pm, DisplayList *dl, SParticleGroupInstance *inst, unsigned viewportIndex) {
	PS2Viewport *vp = nullptr;
	for (int i = 0; i < 8 && renderer_g; i++)
		if (renderer_g->viewports_m[i] && renderer_g->viewports_m[i]->index_m == viewportIndex) vp = renderer_g->viewports_m[i];
	if (!vp || !pm->material_m) return;
	// the substance, as ParticleModel::addModel picks it
	Material *material = dpl_ptr32<Material>(pm->material_m);
	Substance *substance;
	if (material->materialType_m == 1) substance = material->getAnimatedSubstance();
	else {
		unsigned n = material->numSubstances_m, which = (unsigned)inst->whichSubstance;
		substance = dpl_ptr32<Substance>(dpl_ptr32<SubstanceReference>(material->_anon12.firstSubstanceReference_m)[n ? which % n : which]._anon0.substance_m);
	}
	if ((inst->hMaterial.handle_m >> 16) != 0xffff) {
		if (Material *o = findMaterial(inst->hMaterial, nullptr)) {
			if (o->materialType_m == 1) substance = o->getAnimatedSubstance();
			else substance = dpl_ptr32<Substance>(dpl_ptr32<SubstanceReference>(o->_anon12.firstSubstanceReference_m)->_anon0.substance_m);
		}
	}
	if (!substance) return;
	const bool lines = pm->particleType_m == EParticleType_Line;
	if (!lines && pm->particleType_m != EParticleType_Quad) return;
	FrameCommands &fc = frame(dl);
	Batch b{};
	b.bin = substance->bin_m;
	b.seq = next_seq();
	b.special = 3;
	b.first = (uint32_t)fc.scr.size();
	Texture *tex = first_texture(substance);
	b.texture = lines ? nullptr : tex;
	b.blend = blend_of(substance_alpha(substance, tex, 0x44));
	pcgl::ScreenDraw &sd = b.screenDraw;
	sd.blend = b.blend;
	sd.test = texture_reg(tex, 0x47, enableAlpha_g ? 0x5360d : 0x5360c);
	sd.depthWrite = b.blend == pcgl::Blend::Opaque || b.blend == pcgl::Blend::Alpha || b.blend == pcgl::Blend::DestScaledAdd;
	sd.lines = lines;
	float left, top, width, height;
	viewport_rect(vp, left, top, width, height);
	sd.scissor[0] = (int)left;
	sd.scissor[1] = (int)top;
	sd.scissor[2] = (int)(left + width) - 1;
	sd.scissor[3] = (int)(top + height) - 1;
	// XYOFFSET of the viewport's geometry packet (geometrychain.cpp)
	const int l = vu_ftoi(vp->xPosition_m * (float)screenWidth_g), tp = vu_ftoi(vp->yPosition_m * (float)screenHeight_g);
	const int w = vu_ftoi(vp->width_m * (float)screenWidth_g), h = vu_ftoi(vp->height_m * (float)screenHeight_g);
	const float offX = (float)(0x800 - l - w / 2), offY = (float)(0x800 - tp - h / 2);
	const MAm4 &m = vp->getWorldToScreen();
	const float *c0 = ((const float *)&m.m_Matrix.col[0]), *c1 = ((const float *)&m.m_Matrix.col[1]), *c2 = ((const float *)&m.m_Matrix.col[2]), *c3 = ((const float *)&m.m_Matrix.col[3]);
	auto project = [&](const float p[3], float o[4]) {
		for (int k = 0; k < 4; k++) o[k] = c3[k] + c0[k] * p[0] + c1[k] * p[1] + c2[k] * p[2];
	};
	auto clipped = [](const float s[4]) {
		const float W = s[3], aw = fabsf(W);
		const float x = 0.00065169f * s[0] - 1.168f * W, y = 0.00065169f * s[1] - 1.168f * W, z = 3.81469e-6f * s[2] - W;
		return fabsf(x) > aw || fabsf(y) > aw || fabsf(z) > aw;
	};
	const float scaleX = fabsf(((const float *)&vp->cameraToScreen_m.m_Matrix.col[0])[0]) * 0.00048828125f;
	const float scaleY = fabsf(((const float *)&vp->cameraToScreen_m.m_Matrix.col[1])[1]) * 0.00048828125f;
	const float now = inst->currentTime, alpha = inst->alpha;
	for (unsigned bi = 0; bi < pm->numBatches_m; bi++) {
		const uint8_t *bt = dpl_ptr32<uint8_t>(pm->batch_m[bi]);
		if (!bt) continue;
		for (unsigned k = 0; k < 16; k++) {
			float p[4];
			memcpy(p, bt + 8 + k * 16, 16);
			int16_t vel[4], acc[3];
			memcpy(vel, bt + 0x10c + k * 8, 8);
			memcpy(acc, bt + 0x190 + k * 6, 6);
			const uint8_t *sc = bt + 0x1f4 + k * 4, *ec = bt + 0x238 + k * 4;
			const float t = now - p[3], life = (float)vel[3];
			if (life - t < 0.0f) continue;                 // dead
			auto at = [&](float tt, float o[3]) {
				for (int a = 0; a < 3; a++) {
					float v = (float)vel[a] * 3.0517578e-05f, ah = (float)acc[a] * 4.7683716e-07f;
					o[a] = (p[a] + v * tt) + ah * (tt * tt);
				}
			};
			if (lines) {
				float len;
				memcpy(&len, bt + 0x27c + k * 4, 4);
				float h0[3], h1[3], s0[4], s1[4];
				at(t, h0);
				at(t + len, h1);
				project(h0, s0);
				project(h1, s1);
				if (clipped(s0) || clipped(s1)) continue;
				auto vert = [&](const float s[4], const uint8_t *col) {
					const float q = ps2_div(1.0f, s[3]);
					pcgl::ScreenVertex o{};
					o.x = ftoi4f(s[0] * q) - offX;
					o.y = ftoi4f(s[1] * q) - offY;
					o.w = s[3];
					o.r = col[0]; o.g = col[1]; o.b = col[2];
					o.a = (uint8_t)vu_ftoi((float)col[3] * alpha);
					return o;
				};
				fc.scr.push_back(vert(s0, sc));
				fc.scr.push_back(vert(s1, ec));
				continue;
			}
			if (t < 0.0f) continue;                          // not born yet
			uint16_t size[4];
			memcpy(size, bt + 0x27c + k * 8, 8);
			const float age = ps2_div(t, life);
			float pos[3], s[4];
			at(t, pos);
			project(pos, s);
			if (clipped(s)) continue;
			float col[4];
			for (int a = 0; a < 4; a++) col[a] = ((float)sc[a] - (float)sc[a] * age) + (float)ec[a] * age;
			for (int a = 0; a < 4; a++) col[a] = fmaxf(col[a], 0.0f);
			col[3] = fminf(col[3], 128.0f) * alpha;
			for (int a = 0; a < 3; a++) col[a] = fminf(col[a], 255.0f);
			const float sx0 = (float)size[0] * scaleX, sy0 = (float)size[1] * scaleY, sx1 = (float)size[2] * scaleX, sy1 = (float)size[3] * scaleY;
			const float q = ps2_div(1.0f, s[3]);
			float hx = (((sx0 - sx0 * age) + sx1 * age)) * q, hy = (((sy0 - sy0 * age) + sy1 * age)) * q;
			hx = fminf(fmaxf(hx, 0.0f), 128.0f);
			hy = fminf(fmaxf(hy, 0.0f), 128.0f);
			const float cx = s[0] * q, cy = s[1] * q;
			const float x0 = ftoi4f(cx - hx) - offX, y0 = ftoi4f(cy - hy) - offY, x1 = ftoi4f(cx + hx) - offX, y1 = ftoi4f(cy + hy) - offY;
			{
				static const long dumpFrame = getenv("DPL_PC_DUMP_DRAWS") ? atol(getenv("DPL_PC_DUMP_DRAWS")) : -1;
				if ((long)pcgl::frame_number() == dumpFrame)
					fprintf(stderr, "dpl_pc: particle pm %p tex %p %s bin %u size %u %u -> %u %u half %.2f x %.2f px age %.2f col %.0f %.0f %.0f %.0f at %.0f,%.0f\n",
							(void *)pm, (void *)tex, tex ? pctex::format_name(tex) : "-", b.bin, size[0], size[1], size[2], size[3], hx, hy, age,
							col[0], col[1], col[2], col[3], cx - offX, cy - offY);
			}
			uint8_t r = (uint8_t)vu_ftoi(col[0]), g = (uint8_t)vu_ftoi(col[1]), bl = (uint8_t)vu_ftoi(col[2]), a = (uint8_t)vu_ftoi(col[3]);
			pcgl::ScreenVertex v4[4] = {{x0, y0, s[3], 0, 0, r, g, bl, a}, {x1, y0, s[3], 1, 0, r, g, bl, a},
					{x0, y1, s[3], 0, 1, r, g, bl, a}, {x1, y1, s[3], 1, 1, r, g, bl, a}};
			const int order[6] = {0, 1, 2, 2, 1, 3};
			for (int o : order) fc.scr.push_back(v4[o]);
		}
	}
	b.count = (uint32_t)fc.scr.size() - b.first;
	if (b.count) fc.batches.push_back(b);
	if (verbose() && pcgl::frame_number() % 300 == 0)
		fprintf(stderr, "dpl_pc: particles %s x%u: %u vertices, bin %u blend %d tex %p test %#llx\n", lines ? "lines" : "quads",
				pm->numParticles_m, b.count, b.bin, (int)b.blend, (void *)tex, (unsigned long long)sd.test);
}
}  // namespace

WRAP(void, _ZN13ParticleModel8addModelEP11DisplayListP22SParticleGroupInstancej, ParticleModel *self, DisplayList *displayList,
		SParticleGroupInstance *instance, unsigned int viewport) {
	static const bool noParticles = getenv("DPL_PC_NO_PARTICLES") != nullptr;   // debug: what the particles draw
	if (!noParticles && !pcgl::fast_frame()) record_particles(self, displayList, instance, viewport);
	__real__ZN13ParticleModel8addModelEP11DisplayListP22SParticleGroupInstancej(self, displayList, instance, viewport);
}

// the GS display mode's vblank rate (PS2Renderer::changeDisplayMode: DM_PAL 50 Hz; NTSC / 480p 59.94 Hz)
// the loading screen (CLoadingScreen, singleton 0x9f) is up: DPL_PC_FREEZE_LOADING (gl_device.cpp end_frame)
namespace pcgl { extern uint64_t g_fixedCycles; }   // gl_device.cpp: the fixed-time clock
extern "C" uint32_t pc_rand_state();   // platform/sdk.cpp: the PS2 newlib rand state
// DPL_PC_FREEZE_LOADING (gl_device.cpp end_frame): the frame does not count while the game loads (the loading screen is
// up, or the task manager has a task: CBankLoader & co. wait on the disc). Load times differ from the PS2's; the
// PCSX2 reference run freezes on the same condition (ps2iso/dongle_free/inject/inject.c frame_start).
// harness: DPL_PC_FROZEN_PASSES=frame:passes[,...] (with DPL_PC_FREEZE_LOADING): the PS2 reference spends that many
// presented passes at that frame (a disc load: how many depends on PCSX2's disc timing, measured with its TRACE ring,
// scratchpad ps2/tf_trace.sh); the frame counts as loading (frozen, Count held as for a pending task) until the PC has
// presented as many, however early its own load ends. Game time still flows per pass (the renderer's 1000 Hz cap), as
// on the PS2, so the two leave the frame with the same time frames.
namespace {
struct FrozenPasses { uint64_t frame; long passes; };
std::vector<FrozenPasses> g_frozenPasses;
uint64_t g_passFrame = ~0ull;
long g_passesAtFrame = 0;   // frame_done calls so far at g_passFrame
bool frozen_passes_parse() {
	static bool done = false;
	if (!done) {
		done = true;
		if (const char *e = getenv("DPL_PC_FROZEN_PASSES"))
			for (const char *p = e; *p;) {
				unsigned long long f = 0; long n = 0; int used = 0;
				if (sscanf(p, "%llu:%ld%n", &f, &n, &used) != 2) break;
				g_frozenPasses.push_back({f, n});
				p += used;
				if (*p == ',') p++;
			}
	}
	return !g_frozenPasses.empty();
}
// still inside a scheduled frame's PS2 pass count (passes = this frame's presented passes so far, the current one included)
bool frozen_passes_hold(uint64_t frame, long passes) {
	for (const FrozenPasses &fp : g_frozenPasses)
		if (fp.frame == frame) return passes < fp.passes;
	return false;
}
}  // namespace
extern "C" bool pc_loading_screen_active() {
	// called once per presented pass (gl_device.cpp frame_done): counts the passes at the current frame
	if (frozen_passes_parse()) {
		const uint64_t f = pcgl::frame_number();
		if (f != g_passFrame) { g_passFrame = f; g_passesAtFrame = 0; }
		g_passesAtFrame++;
		if (frozen_passes_hold(f, g_passesAtFrame)) return true;
	}
	const CLoadingScreen *ls = (const CLoadingScreen *)_7hamster_g_aSingletons[0x9f];
	if (ls && ls->m_bActive) return true;
	const CTaskManager *tm = (const CTaskManager *)_7hamster_g_aSingletons[ESingletonType_TaskManager];
	return tm && tm->m_tasks._M_c.m_allocator.m_size != 0;
}
// a TaskManager task is pending (a disc load: CBankLoader, CTextStrings...): DPL_PC_FREEZE_LOADING holds Count still
extern "C" bool pc_tasks_pending() {
	// DPL_PC_FROZEN_PASSES: inside a scheduled frame's pass count Count holds as during a load (the pass in progress is
	// g_passesAtFrame + 1, pc_loading_screen_active counts it at its end; the PS2 still holds Count in the last one)
	if (frozen_passes_parse() && pcgl::frame_number() == g_passFrame && frozen_passes_hold(g_passFrame, g_passesAtFrame)) return true;
	const CTaskManager *tm = (const CTaskManager *)_7hamster_g_aSingletons[ESingletonType_TaskManager];
	return tm && tm->m_tasks._M_c.m_allocator.m_size != 0;
}
extern "C" double pc_vsync_hz() { return renderer_g && renderer_g->displayMode_m == DM_PAL ? 50.0 : 60000.0 / 1001.0; }

// movie frames (CPS2Renderer::DecodeMovieFrame -> addMovieFrame): decoded here, as the IPU would before the draw
WRAP(void, _ZN11PS2Renderer13addMovieFrameEP17SPS2MovieInstance, PS2Renderer *self, SPS2MovieInstance *instance) {
	if (instance && !pcgl::fast_frame()) pcframe::movie_frame(instance->frameData, instance->frameDataSize, instance->width, instance->height);
	__real__ZN11PS2Renderer13addMovieFrameEP17SPS2MovieInstance(self, instance);
}

// debug: DPL_PC_FORCE_DAY keeps the day lighting path (no headlights: shadows, lighting at bin 0x26)
WRAP(void, _ZN11PS2Renderer7setMoodE17EPS2_RendererMoodPv, PS2Renderer *self, EPS2_RendererMood mood, void *data) {
	__real__ZN11PS2Renderer7setMoodE17EPS2_RendererMoodPv(self, mood, data);
	static const bool forceDay = getenv("DPL_PC_FORCE_DAY") != nullptr;
	if (forceDay) self->moodSettings_m.enableHeadLights = false;
}

// ---- shadow volumes ---------------------------------------------------------------------------------------------
WRAP(void, _ZN11ShadowModel8addModelEP11DisplayListPvtjjfff, ShadowModel *self, DisplayList *displayList, void *parent,
		uint16 modelHandle, unsigned int viewport, unsigned int which, float pushAmount, float offsetAmount, float extrusionLength) {
	static uint64_t counts[3], lastLog = 0;
	const unsigned type = self->shadowModels_m[which].shadowGeometryType_m;
	if (type < 3) counts[type]++;
	if (verbose() && pcgl::frame_number() >= lastLog + 300) {
		lastLog = pcgl::frame_number();
		fprintf(stderr, "dpl_pc: shadow models so far: type 0 x%llu, 1 x%llu, 2 x%llu\n", (unsigned long long)counts[0],
				(unsigned long long)counts[1], (unsigned long long)counts[2]);
	}
	__real__ZN11ShadowModel8addModelEP11DisplayListPvtjjfff(self, displayList, parent, modelHandle, viewport, which, pushAmount,
			offsetAmount, extrusionLength);
	if (!pcgl::fast_frame()) record_shadow(self, displayList, parent, viewport, which, extrusionLength);
}

// ---- 2D: strips -------------------------------------------------------------------------------------------
WRAP(void, _ZN11StripPacket4initEP9SubstanceP16PS2StripInstanceP11PS2Viewport, StripPacket *self, Substance *substance,
		PS2StripInstance *strips, PS2Viewport *viewport) {
	if (!pcgl::fast_frame()) record_strips(substance, strips, viewport, true);
	__real__ZN11StripPacket4initEP9SubstanceP16PS2StripInstanceP11PS2Viewport(self, substance, strips, viewport);
}
WRAP(void, _ZN21UntexturedStripPacket4initEP9SubstanceP16PS2StripInstanceP11PS2Viewport, UntexturedStripPacket *self,
		Substance *substance, PS2StripInstance *strips, PS2Viewport *viewport) {
	if (!pcgl::fast_frame()) record_strips(substance, strips, viewport, false);
	__real__ZN21UntexturedStripPacket4initEP9SubstanceP16PS2StripInstanceP11PS2Viewport(self, substance, strips, viewport);
}

// ---- 2D: sprites ------------------------------------------------------------------------------------------
WRAP(void, _ZN12SpritePacket4initEP9SubstanceP15SSpriteInstanceP11PS2Viewportb, SpritePacket *self, Substance *substance,
		SSpriteInstance *sprites, PS2Viewport *viewport, bool useLightingBuffer) {
	if (!useLightingBuffer && !pcgl::fast_frame()) record_sprites(substance, sprites, viewport, true);
	__real__ZN12SpritePacket4initEP9SubstanceP15SSpriteInstanceP11PS2Viewportb(self, substance, sprites, viewport, useLightingBuffer);
}
WRAP(void, _ZN22UntexturedSpritePacket4initEP9SubstanceP15SSpriteInstanceP11PS2Viewport, UntexturedSpritePacket *self,
		Substance *substance, SSpriteInstance *sprites, PS2Viewport *viewport) {
	if (!pcgl::fast_frame()) record_sprites(substance, sprites, viewport, false);
	__real__ZN22UntexturedSpritePacket4initEP9SubstanceP15SSpriteInstanceP11PS2Viewport(self, substance, sprites, viewport);
}

// ---- diagnostics: the game's state chain, logged when it changes (DPL_PC_VERBOSE) ---------------------------
namespace {
long state_of(int singleton) {   // the current state of a state handler singleton, -1 when it has none
	auto *h = (CStateHandlerImpl_CStateImpl_IStateHandler___ *)_7hamster_g_aSingletons[singleton];
	if (!h || !h->m_impl.m_iCurrentState.debug.data) return -1;
	return (long)h->m_impl.m_iCurrentState.debug.data->value;
}
void log_states() {
	if (!verbose()) return;
	// only the two handlers that exist for the whole run (the game / spooling handlers come and go)
	static long last[4] = {-2, -2, -1, -1};
	long now[4] = {state_of(EStateType_Main), state_of(ESingletonType_ControllerStateTree), -1, -1};
	// the task the task manager waits on (loading blocks the state machines until it is done)
	static const void *lastTask = nullptr;
	if (auto *tm = (CTaskManager *)_7hamster_g_aSingletons[ESingletonType_TaskManager]) {
		auto &list = tm->m_tasks._M_c;
		using Node = fuz_inline::node_t<decltype(list)>;
		const void *obj = nullptr;
		const char *type = "-";
		if (list.m_allocator.m_size != 0) {
			STask &task = fuz_inline::value<Node>(list.m_end.next);
			if (task.pParam) { obj = task.pParam; type = typeid(*task.pParam).name(); }
			else if (task.pTask) { obj = task.pTask; type = typeid(*task.pTask).name(); }
		}
		if (obj != lastTask) {
			lastTask = obj;
			fprintf(stderr, "dpl_pc: frame %llu: %u tasks, front %s %p\n", (unsigned long long)pcgl::frame_number(),
					(unsigned)list.m_allocator.m_size, type, obj);
		}
	}
	if (memcmp(now, last, sizeof now) == 0) return;
	memcpy(last, now, sizeof now);
	fprintf(stderr, "dpl_pc: frame %llu: states main %ld controller %ld (game memory %.1f MB)\n", (unsigned long long)pcgl::frame_number(),
			now[0], now[1], pcarena::used_bytes() / 1048576.0);
}
}  // namespace

extern "C" void pc_models_frame_stats();

// ---- frame hand-off ---------------------------------------------------------------------------------------
static void draw_frame(FrameCommands &fc, DisplayList *self);

namespace pcgl { bool fixed_time(); }
// CRendererHandler never initialises m_previous_render_time: its first Step measures the frame rate from whatever the
// heap held there. In the PCSX2 reference that is 5086360 (an early-boot Count left at 0x4dab0c), so its render time
// frame starts at 364 Hz, which sets the phase of every time frame (input polling, simulation steps) for the rest of
// the run. Any value is the PS2's behaviour (real hardware leaves a different clock reading each boot); with
// DPL_PC_FIXED_TIME the PC takes the reference's, so the two runs stay in lockstep (DPL_PC_RENDER_TIME_LEFTOVER=n
// overrides it). Without a fixed clock the zeroed arena's 0 stays.
WRAP(void, _ZN16CRendererHandlerC1Ev, CRendererHandler *self) {
	__real__ZN16CRendererHandlerC1Ev(self);
	if (pcgl::fixed_time()) {
		const char *v = getenv("DPL_PC_RENDER_TIME_LEFTOVER");
		self->m_previous_render_time.time_ = v ? (uint32)strtoul(v, nullptr, 0) : 5086360u;
	}
}

namespace pcgl { extern uint64_t g_cop0Reads; bool fixed_time(); }
WRAP(void, _ZN11DisplayList12startDrawingEv, DisplayList *self) {
	{   // harness: DPL_PC_SET_TIME=frame:seconds does CLifeEnvironment::SetLifeTime's writes once at that frame, as the
		// PCSX2 reference script does through PINE (scratchpad ps2/state_day.sh): a daytime scene in the night mission
		static long setFrame = -2;
		static long setSeconds = 0;
		if (setFrame == -2) {
			setFrame = -1;
			if (const char *e = getenv("DPL_PC_SET_TIME")) sscanf(e, "%ld:%ld", &setFrame, &setSeconds);
		}
		if (setFrame >= 0 && (long)pcgl::frame_number() == setFrame) {
			setFrame = -1;
			if (auto *env = (CLifeEnvironment *)_7hamster_g_aSingletons[0xaf]) {
				env->m_lifeTime.ticks = 0;
				env->m_lifeTime.seconds = (float)setSeconds;
				env->m_lifeTime.minute = (int)((setSeconds / 60) % 60);
				env->m_lifeTime.hour = (int)((setSeconds / 3600) % 3600);
				env->m_lifeTime.day = (uint32)(setSeconds / 86400);
				fprintf(stderr, "dpl_pc: life time set to %ld s at frame %ld\n", setSeconds, (long)pcgl::frame_number());
			}
		}
	}
	{
		// debug: DPL_PC_TRACE_TF=N: the CLoop time frames at the first N calls, as inject.c's TRACE ring
		static const long traceTf = getenv("DPL_PC_TRACE_TF") ? atol(getenv("DPL_PC_TRACE_TF")) : 0;
		static long calls = 0;
		static const unsigned long long traceTfFrom = getenv("DPL_PC_TRACE_TF_FROM") ? strtoull(getenv("DPL_PC_TRACE_TF_FROM"), nullptr, 10) : 0;
		if (calls < traceTf && pcgl::frame_number() >= traceTfFrom) {
			calls++;
			const IFramework *fw = (const IFramework *)_7hamster_g_aSingletons[EObjectType_Framework];
			const CLoop *loop = fw ? (const CLoop *)fw->m_piLoop.m_pPointer : nullptr;
			int32_t rem[2] = {(int32_t)0xdeadbeef, (int32_t)0xdeadbeef};
			const link_ITimeFrame_ri__chain__impl__DefaultGroupId_ *l = loop ? loop->m_timeframes.m_next : nullptr;
			for (int k = 0; k < 2 && l && l != &loop->m_timeframes; k++, l = l->m_next)
				rem[k] = static_cast<const ITimeFrame *>(l)->m_step_remain.difference_;
			const CRendererHandler *rh = (const CRendererHandler *)_7hamster_g_aSingletons[EObjectType_RendererHandler];
			fprintf(stderr, "dpl_pc: tf %ld: frame %llu reads %llu tf %d %d prevrender %d min %g max %g fixed %llu\n", calls - 1,
					(unsigned long long)pcgl::frame_number(), (unsigned long long)pcgl::g_cop0Reads, rem[0], rem[1],
					rh ? (int)rh->m_previous_render_time.time_ : 0, rh ? rh->m_min_framerate : 0.0f, rh ? rh->m_max_framerate : 0.0f,
					(unsigned long long)pcgl::g_fixedCycles);
		}
	}
	__real__ZN11DisplayList12startDrawingEv(self);
	const bool fast = pcgl::fast_frame();   // DPL_PC_FAST_UNTIL: not drawn
	if (!fast) {
		ensure_device();
		pcgl::set_ps2_screen((int)screenWidth_g, (int)screenHeight_g);
		pcgl::begin_frame();
	}
	log_states();
	{
		// debug: DPL_PC_TELEPORT=frame:x:y:z[;frame:x:y:z...] does what the pause map's teleport button does
		// (PauseMapHandler: RequestTeleport(position, 0, take vehicle), then SetNextState(EStateType_Teleport))
		static const char *tp = getenv("DPL_PC_TELEPORT");
		for (const char *p = tp; p && *p;) {
			unsigned long long f;
			float x, y, z;
			int used = 0;
			if (sscanf(p, "%llu:%f:%f:%f%n", &f, &x, &y, &z, &used) != 4) break;
			if (f == pcgl::frame_number() && _7hamster_g_aSingletons[0x96] && _7hamster_g_aSingletons[0x91]) {
				MAv4 at;
				const float v[4] = {x, y, z, 1.0f};
				memcpy(&at.m_Vector, v, sizeof v);
				((ITeleport *)_7hamster_g_aSingletons[0x96])->RequestTeleport(at, 0.0f, true);
				((IStateHandler *)_7hamster_g_aSingletons[0x91])->SetNextState(EStateType_Teleport);
				fprintf(stderr, "dpl_pc: frame %llu: teleport to %g %g %g\n", f, x, y, z);
			}
			p += used;
			if (*p == ';') p++;
		}
	}
	{
		static int lastMood = -1;
		int mood = renderer_g ? (renderer_g->moodSettings_m.enableHeadLights ? 1 : 0) | (renderer_g->moodSettings_m.indoors ? 2 : 0) : -1;
		if (mood != lastMood || (verbose() && pcgl::frame_number() % 300 == 0)) {
			lastMood = mood;
			const auto &ms = renderer_g->moodSettings_m;
			PS2Viewport *v1 = renderer_g->viewports_m[1];
			fprintf(stderr, "dpl_pc: frame %llu: mood headlights %d indoors %d glow %d/%d %.3f shinyRoad %.3f trip %.3f "
					"fog %.3f..%.3f motionBlur %.3f shadowEnvMaps %d\n", (unsigned long long)pcgl::frame_number(), mood & 1, (mood >> 1) & 1,
					(int)ms.enableLightGlow, (int)ms.nightLightGlow, ms.lightGlowIntensity, ms.shinyRoadIntensity, ms.tripotron,
					v1 ? v1->fogNearValue_m : -1.0f, v1 ? v1->fogFarValue_m : -1.0f, v1 ? v1->motionBlur_m : -1.0f,
					(int)renderer_g->shadowEnvMaps_m);
			for (int i = 0; i < 8; i++)
				if (renderer_g->viewports_m[i])
					fprintf(stderr, "dpl_pc:   viewport[%d] %p index %u size %.3f x %.3f\n", i, (void *)renderer_g->viewports_m[i],
							renderer_g->viewports_m[i]->index_m, renderer_g->viewports_m[i]->width_m, renderer_g->viewports_m[i]->height_m);
		}
	}
	{   // debug: DPL_PC_PRINT_CAM=frame: viewport 1's world-to-camera matrix (compare with the PS2's memory)
		static const long camFrame = getenv("DPL_PC_PRINT_CAM") ? atol(getenv("DPL_PC_PRINT_CAM")) : -1;
		PS2Viewport *v1 = renderer_g ? renderer_g->viewports_m[1] : nullptr;
		if (camFrame >= 0 && (long)pcgl::frame_number() >= camFrame - 3 && (long)pcgl::frame_number() <= camFrame + 3 && v1)
			for (int c = 0; c < 4; c++) {
				if (c == 0) fprintf(stderr, "dpl_pc: cam frame %llu vsyncs %u\n", (unsigned long long)pcgl::frame_number(), renderer_g->vsyncCounter_m);
				const float *f = (const float *)&v1->worldToCamera_m.m_Matrix.col[c];
				fprintf(stderr, "dpl_pc: cam frame %llu col %d %.6f %.6f %.6f %.6f\n", (unsigned long long)pcgl::frame_number(), c, f[0], f[1], f[2], f[3]);
			}
	}
	if (getenv("DPL_PC_TRACE_CAMERA") && pcgl::frame_number() % 50 == 0 && renderer_g->viewports_m[1]) {
		// camera position = -(R^T t) of the column-major world-to-camera matrix
		const float *m = (const float *)&renderer_g->viewports_m[1]->worldToCamera_m;
		float p[3];
		for (int i = 0; i < 3; i++) p[i] = -(m[4 * i] * m[12] + m[4 * i + 1] * m[13] + m[4 * i + 2] * m[14]);
		fprintf(stderr, "dpl_pc: frame %llu camera pos %.2f %.2f %.2f fwd %.2f %.2f %.2f\n", (unsigned long long)pcgl::frame_number(),
				p[0], p[1], p[2], m[2], m[6], m[10]);
	}
	static const bool tracePeds = getenv("DPL_PC_TRACE_PEDS") != nullptr;   // run-to-run diffing: characters + their RNG
	if (tracePeds && _7hamster_g_aSingletons[0x71]) {
		CCharacterManager *cm = (CCharacterManager *)_7hamster_g_aSingletons[0x71];
		unsigned h = 2166136261u;
		for (int k = 0; k < 17; k++) h = (h ^ (unsigned)cm->m_piRandomNumberGenerator.m_state[k]) * 16777619u;
		fprintf(stderr, "dpl_pc: peds frame %llu rng %d %08x", (unsigned long long)pcgl::frame_number(), cm->m_piRandomNumberGenerator.m_index, h);
		for (int r = 0; r < 6; r++) {
			auto &c = cm->m_characterContainers[r];
			for (size_t i = 0; i < c.m_size; i++) {
				ICharacter *ch = c.m_array[i].m_pPointer;
				if (!ch) continue;
				MAv4 p = static_cast<IGetPosition *>(static_cast<IMovingObject *>(ch))->GetPosition((EGetPositionFeature)0);
				const float *f = (const float *)&p;
				fprintf(stderr, " %d:%a,%a,%a", r, f[0], f[1], f[2]);
			}
		}
		fprintf(stderr, "\n");
	}
	// DPL_PC_TRACE_WHEELS=F: at frame F, every car's wheels in contact and suspension compressions (the PCSX2 reference
	// run reads the same fields over PINE: ps2iso/dongle_free/tools/wheels.py)
	static const char *traceWheels = getenv("DPL_PC_TRACE_WHEELS");   // comma-separated frames
	static unsigned long long lastWheels = ~0ull;
	bool wheelsNow = false;
	if (traceWheels && pcgl::frame_number() != lastWheels) {
		for (const char *q = traceWheels; *q; q = strchr(q, ',') ? strchr(q, ',') + 1 : "")
			if (strtoull(q, nullptr, 10) == pcgl::frame_number()) wheelsNow = true;
	}
	if (wheelsNow) {   // the clock (fixed cycles, the frame's Count reads so far) and the newlib rand state
		const CState_MUBootup *fe = (const CState_MUBootup *)_7hamster_g_aSingletons[EStateType_MUBootUp];
		fprintf(stderr, "dpl_pc: clock frame %llu fixed %08x rand %08x states %ld %ld feentry %08x paddelay %d vsyncs %u\n", (unsigned long long)pcgl::frame_number(),
				(unsigned)pcgl::g_fixedCycles, pc_rand_state(), state_of(EStateType_Main), state_of(ESingletonType_ControllerStateTree),
				fe ? (unsigned)fe->m_timeOnEntry.time_ : 0u, (int)MemCardProtection__padDelay, renderer_g ? renderer_g->vsyncCounter_m : 0u);
		if (const IFramework *fw = (const IFramework *)_7hamster_g_aSingletons[EObjectType_Framework]) {   // CLoop time frames
			const CLoop *loop = (const CLoop *)fw->m_piLoop.m_pPointer;
			fprintf(stderr, "dpl_pc: loop frame %llu", (unsigned long long)pcgl::frame_number());
			int n = 0;
			for (const link_ITimeFrame_ri__chain__impl__DefaultGroupId_ *l = loop ? loop->m_timeframes.m_next : nullptr;
					l && l != &loop->m_timeframes && n < 8; l = l->m_next, n++) {
				const ITimeFrame *tf = static_cast<const ITimeFrame *>(l);
				fprintf(stderr, " %d/%d%s", tf->m_step_remain.difference_, tf->m_step_time.difference_, tf->m_paused ? "p" : "");
			}
			fprintf(stderr, "\n");
		}
		if (const CState_Movie *sm = (const CState_Movie *)_7hamster_g_aSingletons[EStateType_Movie]) {
			const CMoviePlayer *mp = (const CMoviePlayer *)sm->m_piMoviePlayer.m_pPointer;
			const CMovie *mv = mp ? (const CMovie *)mp->m_piMovie.m_pPointer : nullptr;
			if (mp) fprintf(stderr, "dpl_pc: movie frame %llu state %d alpha %.3f vframe %d halt %d spool %d audio %u\n", (unsigned long long)pcgl::frame_number(),
					mp->m_eState, mp->m_fAlpha, mv ? (int)mv->m_currentVideoFrame : -1, mv ? (int)mv->m_haltReason : -1, mv ? (int)mv->m_bSpooling : -1,
					mv ? (unsigned)mv->m_audioFileWrapper.m_bytesRemaining : 0u);
		}
	}
	if (wheelsNow && _7hamster_g_aSingletons[0xc4]) {
		lastWheels = pcgl::frame_number();
		if (auto *srm = (SpoolableResourceManager *)_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager]) {
			unsigned h = 2166136261u;
			for (int k = 0; k < 17; k++) h = (h ^ (unsigned)srm->m_rRandom.m_state[k]) * 16777619u;
			fprintf(stderr, "dpl_pc: spoolrng frame %llu %d %08x\n", (unsigned long long)pcgl::frame_number(), srm->m_rRandom.m_index, h);
			fprintf(stderr, "dpl_pc: preferred frame %llu n %d", (unsigned long long)pcgl::frame_number(), srm->m_num_priorities[1]);
			for (int k = 0; k < 20; k++) fprintf(stderr, " %u/%u", srm->m_preferred[1][k], srm->m_preferred_priorities[1][k]);
			fprintf(stderr, "\n");
		}
		if (auto *aim = (AIManagerClass *)_7hamster_g_aSingletons[ESingletonType_AIManager]) {   // AI vehicles: type, real?, model, tint
			unsigned ah = 2166136261u;
			for (int k = 0; k < 17; k++) ah = (ah ^ (unsigned)aim->m_hamsterRandom.m_state[k]) * 16777619u;
			fprintf(stderr, "dpl_pc: airng frame %llu %d %08x\n", (unsigned long long)pcgl::frame_number(), aim->m_hamsterRandom.m_index, ah);
			for (int k = 0; k < 9; k++) {
				auto &lst = aim->m_AIVehicleList[k];
				int n = 0;
				for (fixed_list_node_pointers *p = lst.m_end.next; p && p != &lst.m_end && n < 40; p = p->next, n++) {
					AIVehicleClass &v = static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(p)->value;
					const IVehicleSpecification *is = v.m_VirtualVehicle.m_piVehicleSpecification.m_pPointer;
					int uid = is ? (int)static_cast<CVehicleSpecification *>(const_cast<IVehicleSpecification *>(is))->GetVehicleType() : -1;
					const float *pos = (const float *)&v.m_VirtualVehicle.m_v4Position;
					fprintf(stderr, "dpl_pc: aiveh frame %llu list %d #%d real %d uid %d tint %08x pos %.2f %.2f\n", (unsigned long long)pcgl::frame_number(), k, n,
							v.m_driver3VehicleAutoPtr.m_pPointer != nullptr, uid, (unsigned)v.m_VirtualVehicle.m_i32Tint, pos[0], pos[2]);
				}
			}
		}
		if (auto *sm = (CVehicleSpecificationManager_Proper *)_7hamster_g_aSingletons[0xc1]) {   // resident vehicle models
			fprintf(stderr, "dpl_pc: specs frame %llu", (unsigned long long)pcgl::frame_number());
			auto &lst = sm->m_mVehicleSpecifications.m_list;
			for (fixed_list_node_pointers *n = lst.m_end.next; n && n != &lst.m_end; n = n->next) {
				auto *node = (fixed_list_node_pair_const_tVehicleModelUID_CVehicleSpecificationManager_Proper__sSpecificationInfo__ *)n;
				fprintf(stderr, " %d:%d%d%d", (int)node->value.first, node->value.second.outgoing, node->value.second.spooled, node->value.second.available);
			}
			fprintf(stderr, "\n");
		}
		CVehicleManager *vm = (CVehicleManager *)((CIVehicleManager *)_7hamster_g_aSingletons[0xc4])->m_pI;
		for (size_t i = 0; vm && i < vm->m_vVehicles.m_size; i++) {
			IHandlingInternal *hi = vm->m_vVehicles.m_array[i].piHandling.m_pPointer;
			if (!hi || typeid(*hi) != typeid(CCarHandling)) continue;
			const CAR_DATA_D3P &cd = static_cast<CCarHandling *>(hi)->m_handlingData;
			fprintf(stderr, "dpl_pc: wheels frame %llu car %zu contact %u n %d sus", (unsigned long long)pcgl::frame_number(), i, cd.wheelsincontact, cd.numwheels);
			for (int w = 0; w < cd.numwheels && w < 8; w++) fprintf(stderr, " %.3f", cd.pwheel[w] ? cd.pwheel[w]->susCompression : -1.0f);
			IVehicle *iv = vm->m_vVehicles.m_array[i].piVehicle.m_pPointer;
			if (iv && typeid(*iv) == typeid(CVehicle)) {
				const CVehicle *cv = static_cast<CVehicle *>(iv);
				const float *t = (const float *)&cv->m_Tint;
				const CVehicleSpecification *spec = (const CVehicleSpecification *)cv->m_piSpecification.m_pPointer;
				fprintf(stderr, " model %d %d %.3f tint %.3f %.3f %.3f uid %d tidx %d lod %d hint %d", cv->m_NumDS, cv->m_NumMP, cv->m_BR, t[0], t[1], t[2],
						spec ? (int)const_cast<CVehicleSpecification *>(spec)->GetVehicleType() : -1, cv->m_TintIdx, (int)cv->m_LodDrawn, (int)cv->m_eLodHint);
			}
			fprintf(stderr, "\n");
		}
	}
	static const int traceCars = getenv("DPL_PC_TRACE_CARS") ? atoi(getenv("DPL_PC_TRACE_CARS")) : 0;
	if (traceCars > 0 && pcgl::frame_number() % traceCars == 0 && _7hamster_g_aSingletons[0xc4]) {
		// debug: every vehicle's position, up vector and speed
		CVehicleManager *vm = (CVehicleManager *)((CIVehicleManager *)_7hamster_g_aSingletons[0xc4])->m_pI;
		for (size_t i = 0; vm && i < vm->m_vVehicles.m_size; i++) {
			IVehicle *v = vm->m_vVehicles.m_array[i].piVehicle.m_pPointer;
			if (!v) continue;
			IMovingObject *mo = static_cast<IMovingObject *>(v);
			MAm4 m = mo->GetMatrix();
			const float *f = (const float *)&m;
			static const bool exact = getenv("DPL_PC_TRACE_EXACT") != nullptr;   // hex floats: diff two runs bit by bit
			if (exact)
				fprintf(stderr, "dpl_pc: frame %llu car %zu pos %a %a %a fwd %a %a %a speed %a\n", (unsigned long long)pcgl::frame_number(),
						i, f[12], f[13], f[14], f[8], f[9], f[10], mo->GetSpeed());
			else
				fprintf(stderr, "dpl_pc: frame %llu car %zu %p pos %.2f %.2f %.2f up %.2f %.2f %.2f fwd %.2f %.2f %.2f speed %.2f\n",
						(unsigned long long)pcgl::frame_number(), i, (void *)v, f[12], f[13], f[14], f[4], f[5], f[6], f[8], f[9],
						f[10], mo->GetSpeed());
			static const int traceCar = getenv("DPL_PC_TRACE_CAR") ? atoi(getenv("DPL_PC_TRACE_CAR")) : -1;
			IHandlingInternal *hi = vm->m_vVehicles.m_array[i].piHandling.m_pPointer;
			if ((int)i != traceCar || !hi || typeid(*hi) != typeid(CCarHandling)) continue;
			CCarHandling *ch = static_cast<CCarHandling *>(hi);
			const CAR_DATA_D3P &cd = ch->m_handlingData;
			fprintf(stderr, "dpl_pc:   ctl wheelAngle %.3f accel %.3f handbrake %d inContact %u nw %d\n", cd.wheelAngle, cd.acceleration,
					cd.handbrake, cd.wheelsincontact, cd.numwheels);
			CEngineAndGearBox &gb = const_cast<CEngineAndGearBox &>(cd.m_gearBox);
			fprintf(stderr, "dpl_pc:   gear %d clutch %.3f rpm %.1f thr %.3f engTweak %.3f tracTweak %.3f wsR %.3f spin %.3f cheat %d pri %d imp %.2f %.2f %.2f\n",
					gb.m_gear, gb.GetClutch(), gb.m_rpm, cd.m_thrustInput, cd.EngineTweak, cd.TractionTweak, cd.wheelSpeedR, cd.fwheelspin,
					(int)cd.bcheat, (int)cd.mypri, ((const float *)&cd.impulse)[0], ((const float *)&cd.impulse)[1], ((const float *)&cd.impulse)[2]);
			for (int w = 0; w < cd.numwheels && w < 8; w++) {
				const HAwheel *hw = cd.pwheel[w];
				if (!hw) continue;
				const float *c = (const float *)&hw->m_contactFrame;
				fprintf(stderr, "dpl_pc:   wheel %d sus %.3f LF %.1f surf %d contact %.2f %.2f %.2f n %.2f %.2f %.2f\n", w,
						hw->susCompression, hw->LF, hw->surfaceType, c[12], c[13], c[14], c[4], c[5], c[6]);
			}
		}
	}
	FrameCommands &fc = frame(self);
	if (fast) {
		fc.clear();
		pcgl::end_frame_fast();
	} else {
		draw_frame(fc, self);
		pcgl::end_frame();
	}
	pcgl::frame_done(fast);   // (one call site for both: gl_device.h)
	// the frame is on screen: what the VIF1 end-of-chain interrupt + vsyncs did on the PS2
	self->running_m = false;
	self->completed_m = false;
}

// the drawing half of startDrawing: the recorded frame to GL
__attribute__((noinline)) static void draw_frame(FrameCommands &fc, DisplayList *self) {
	// bin order; in a bin the head inserts first, latest first, then the appended ones in order
	{
		pcrt::SysHeapScope sysHeap;   // (stable_sort's buffer: not in the game arena)
		std::stable_sort(fc.batches.begin(), fc.batches.end(), [](const Batch &a, const Batch &b) {
			if (a.bin != b.bin) return a.bin < b.bin;
			if (a.headInsert != b.headInsert) return a.headInsert;
			return a.headInsert ? a.seq > b.seq : false;
		});
	}
	size_t n3d = 0;
	static const char *onlyBins = getenv("DPL_PC_ONLY_BINS");   // debug: draw only these bins (comma separated)
	static const long dump2d = getenv("DPL_PC_DUMP_2D") ? atol(getenv("DPL_PC_DUMP_2D")) : -1;
	if ((long)pcgl::frame_number() == dump2d) {   // debug: every non-3D batch of this frame
		for (const auto &b : fc.batches) {
			if (b.is3d) continue;
			fprintf(stderr, "dpl_pc: 2d bin %u special %u count %u tex %p %s blend %d toLight %d", b.bin, b.special, b.count,
					(void *)b.texture, b.texture ? pctex::format_name(b.texture) : "-", (int)b.blend, b.toLight);
			if (!b.special && b.count) {
				const pcgl::Vertex2D *v = fc.verts.data() + b.first;
				for (uint32_t k = 0; k < b.count && k < (b.count <= 24 ? 24u : 6u); k++)
					fprintf(stderr, " (%.0f,%.0f uv %.3f,%.3f c %u,%u,%u,%u)", v[k].x, v[k].y, v[k].u, v[k].v, v[k].r, v[k].g,
							v[k].b, v[k].a);
			}
			fprintf(stderr, "\n");
		}
	}
	for (const auto &b : fc.batches) {
		if (onlyBins) {
			bool keep = false;
			for (const char *p = onlyBins; *p;) {
				char *end;
				unsigned long n = strtoul(p, &end, 0);
				if (end == p) break;
				if (n == b.bin) keep = true;
				p = *end ? end + 1 : end;
			}
			if (!keep) continue;
		}
		{   // getDIMX(bin) (tsc.cpp): the dither of the 16-bit 3D frame / lighting buffer stores
			const unsigned prop = b.bin < 91 ? binProperties_g[b.bin] : 0;
			pcgl::set_dimx(prop & 0x10 ? 2 : prop & 1 ? 1 : 0);
		}
		if (b.special == 1) {
			pcgl::draw_fog(fc.fogs[b.first]);
			continue;
		}
		if (b.special == 2) {
			draw_glow(fc.glows[b.first]);
			continue;
		}
		if (b.special == 4) {
			pcgl::draw_screen_fx(fc.fxs[b.first]);
			continue;
		}
		if (b.special == 5) {
			pcgl::apply_lighting((int)b.first);
			continue;
		}
		if (b.special == 6) {
			pcgl::shadow_begin();
			continue;
		}
		if (b.special == 7) {
			pcgl::shadow_apply();
			if (getenv("DPL_PC_SHOW_SHADOW")) pcgl::debug_show_shadow_count();
			continue;
		}
		if (b.special == 8) {
			const FrameCommands::Volume &v = fc.vols[b.first];
			pcgl::draw_shadow_volume(fc.volVerts.data() + (size_t)v.first * 3, (int)v.count, v.clip, v.viewport, v.scissor);
			continue;
		}
		if (b.special == 3) {
			pcgl::ScreenDraw sd = b.screenDraw;
			sd.tex = gl_texture(b.texture);
			pcgl::draw_screen_depth(fc.scr.data() + b.first, (int)b.count, sd);
			continue;
		}
		if (b.is3d) {
			Draw3DRec &r = fc.draws[b.first];
			int count = 0;
			uint32_t vao = mesh_vao(r.meshKey, &count);
			if (!vao) continue;
			r.d.first = 0;
			if (r.count >= 0) {   // one VU batch of the mesh
				if (r.first + (uint32_t)r.count > (uint32_t)count) continue;
				r.d.first = (int)r.first;
				count = r.count;
			}
			r.d.tex = b.munge ? gl_munged_texture(b.munge, b.mungeColour, b.mungeDamage) : gl_texture(b.texture);
			r.d.blend = b.blend;
			memcpy(r.d.scissor, b.scissor, sizeof r.d.scissor);
			if (r.d.pointSample) pcgl::point_sampling(r.d.tex, true);
			pcgl::draw_mesh_3d(vao, count, r.d);
			if (r.d.pointSample) pcgl::point_sampling(r.d.tex, false);
			n3d++;
			continue;
		}
		pcgl::set_scissor(b.scissor[0], b.scissor[1], b.scissor[2], b.scissor[3]);
		if (b.stencilEqual >= 0) pcgl::stencil_equal(b.stencilEqual);
		else if (b.frameAlphaEqual >= 0) pcgl::frame_alpha_equal(b.frameAlphaEqual);
		if (b.toLight) pcgl::target_lighting(true);
		pcgl::draw_triangles_2d(fc.verts.data() + b.first, (int)b.count, gl_texture(b.texture), b.blend);
		if (b.toLight) pcgl::target_lighting(false);
		if (b.stencilEqual >= 0) pcgl::stencil_equal(-1);
		else if (b.frameAlphaEqual >= 0) pcgl::frame_alpha_equal(-1);
		// the GS stores As in the frame's alpha where it writes RGBA: its bit 7 is what DATE reads (a DATE-tested
		// draw only writes where it passed)
		if (b.writesFrameAlpha && !b.toLight && b.frameAlphaEqual < 0 && b.stencilEqual < 0)
			pcgl::write_frame_alpha_2d(fc.verts.data() + b.first, (int)b.count, gl_texture(b.texture));
	}
	if (getenv("DPL_PC_SHOW_FRAME_ALPHA")) {   // debug: the frame alpha bit 7 (what DATE tests) in magenta
		pcgl::Vertex2D q[6] = {{0, 0, 0, 0, 255, 0, 255, 128}, {(float)screenWidth_g, 0, 0, 0, 255, 0, 255, 128},
				{0, (float)screenHeight_g, 0, 0, 255, 0, 255, 128}, {0, (float)screenHeight_g, 0, 0, 255, 0, 255, 128},
				{(float)screenWidth_g, 0, 0, 0, 255, 0, 255, 128}, {(float)screenWidth_g, (float)screenHeight_g, 0, 0, 255, 0, 255, 128}};
		pcgl::set_scissor(0, 0, (int)screenWidth_g - 1, (int)screenHeight_g - 1);
		pcgl::frame_alpha_equal(1);
		pcgl::draw_triangles_2d(q, 6, 0, pcgl::Blend::Opaque);
		pcgl::frame_alpha_equal(-1);
	}
	if (getenv("DPL_PC_SHOW_STENCIL")) {   // debug: the specular road mark in white
		pcgl::Vertex2D q[6] = {{0, 0, 0, 0, 255, 255, 255, 128}, {(float)screenWidth_g, 0, 0, 0, 255, 255, 255, 128},
				{0, (float)screenHeight_g, 0, 0, 255, 255, 255, 128}, {0, (float)screenHeight_g, 0, 0, 255, 255, 255, 128},
				{(float)screenWidth_g, 0, 0, 0, 255, 255, 255, 128}, {(float)screenWidth_g, (float)screenHeight_g, 0, 0, 255, 255, 255, 128}};
		pcgl::set_scissor(0, 0, (int)screenWidth_g - 1, (int)screenHeight_g - 1);
		pcgl::stencil_equal(1);
		pcgl::draw_triangles_2d(q, 6, 0, pcgl::Blend::Opaque);
		pcgl::stencil_equal(-1);
	}
	if (verbose() && pcgl::frame_number() % 60 == 0)
		fprintf(stderr, "dpl_pc: frame %llu: %zu batches (%zu models drawn, %zu shadow volumes, %zu volume triangles)\n",
				(unsigned long long)pcgl::frame_number(), fc.batches.size(), n3d, fc.vols.size(), fc.volVerts.size() / 9);
	fc.clear();
	pc_models_frame_stats();
}

// ---- snapshots (pc/rt/pc_snapshot.cpp) ------------------------------------------------------------------------------
// The draw commands recorded for display lists not drawn yet (keys: game addresses, fixed), and the movie frame.
// The texture / mesh caches are rebuilt from game memory on use. (pcframe::g_seq is restored raw: kPcKeep.)
namespace {
static_assert(std::is_trivially_copyable<pcframe::Batch>::value && std::is_trivially_copyable<pcframe::Draw3DRec>::value &&
		std::is_trivially_copyable<pcgl::FogPass>::value && std::is_trivially_copyable<pcgl::ScreenFx>::value &&
		std::is_trivially_copyable<pcgl::ScreenVertex>::value && std::is_trivially_copyable<pcgl::Vertex2D>::value &&
		std::is_trivially_copyable<FrameCommands::Volume>::value, "snapshot");
}
void pc_snap_save_frame(pcsnap::Writer &w) {
	w.put<uint64_t>(g_lists.size());
	for (auto &e : g_lists) {
		const FrameCommands &fc = e.second;
		w.put<uint64_t>((uint64_t)(uintptr_t)e.first);
		w.vec(fc.verts); w.vec(fc.draws); w.vec(fc.batches); w.vec(fc.fogs); w.vec(fc.scr); w.vec(fc.fxs); w.vec(fc.volVerts); w.vec(fc.vols);
		w.put<uint64_t>(fc.glows.size());
		for (auto &g : fc.glows) { w.vec(g.packet); w.put(g.width); w.put(g.height); w.put(g.numBlurPasses); }
		if (!fc.draws.empty())
			fprintf(stderr, "dpl_pc: snapshot: display list %p has %zu models recorded, not drawn yet: the first frame after a load "
					"draws them only if their meshes are decoded again\n", (const void *)e.first, fc.draws.size());
	}
	w.vec(g_movie.rgba);
	w.put(g_movie.w); w.put(g_movie.h); w.put(g_movie.serial);
}
bool pc_snap_load_frame(pcsnap::Reader &r) {
	g_lists.clear();
	for (uint64_t n = r.get<uint64_t>(); n-- && !r.bad;) {
		FrameCommands &fc = g_lists[(const DisplayList *)(uintptr_t)r.get<uint64_t>()];
		r.vec(fc.verts); r.vec(fc.draws); r.vec(fc.batches); r.vec(fc.fogs); r.vec(fc.scr); r.vec(fc.fxs); r.vec(fc.volVerts); r.vec(fc.vols);
		fc.glows.resize(r.get<uint64_t>());
		for (auto &g : fc.glows) { r.vec(g.packet); r.get(g.width); r.get(g.height); r.get(g.numBlurPasses); }
	}
	r.vec(g_movie.rgba);
	r.get(g_movie.w); r.get(g_movie.h); r.get(g_movie.serial);
	g_movie.uploaded = ~0ull;
	g_movie.gl = 0;
	return !r.bad;
}
