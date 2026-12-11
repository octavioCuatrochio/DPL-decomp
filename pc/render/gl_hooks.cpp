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

#include "gl_device.h"
#include "gs_memory.h"
#include "ps2_texture.h"
#include "ps2_data.h"
#include "fuz_inline.h"
#include "../rt/pc_arena.h"

#include <typeinfo>

#include <algorithm>

#include <unordered_map>
#include <vector>

#define WRAP(ret, sym, ...)                         \
	extern "C" ret __real_##sym(__VA_ARGS__);   \
	extern "C" ret __wrap_##sym(__VA_ARGS__)

namespace {

struct FrameCommands {
	// filled by the hooks while the list is built, drawn when it is handed over
	std::vector<pcgl::Vertex2D> verts;
	struct Batch {
		uint32_t bin, seq, first, count;
		Texture *texture;        // nullptr: untextured
		pcgl::Blend blend;
		int scissor[4];          // PS2 pixels: x0, y0, x1, y1 (inclusive)
	};
	std::vector<Batch> batches;
	void clear() { verts.clear(); batches.clear(); }
};
std::unordered_map<const DisplayList *, FrameCommands> g_lists;

bool verbose() {
	static int v = -1;
	if (v < 0) v = getenv("DPL_PC_VERBOSE") ? 1 : 0;
	return v;
}

void ensure_device() {
	static bool done = false;
	if (done) return;
	done = true;
	pcgl::init((int)screenWidth_g, (int)screenHeight_g);
	if (!gsmem::self_test()) fprintf(stderr, "dpl_pc: GS swizzle tables are wrong\n");
}

// ---- textures ---------------------------------------------------------------------------------------------
struct TexEntry { uint64_t signature; uint32_t gl; bool ok; };
std::unordered_map<Texture *, TexEntry> g_texCache;

uint64_t tex_signature(Texture *t) {   // the Texture header + its first pixmap word: a reused address re-decodes
	uint64_t sig = t->uid_m ^ ((uint64_t)t->widthInPixels_m << 48) ^ ((uint64_t)t->heightInPixels_m << 32);
	const uint32_t *p = dpl_ptr32<const uint32_t>(t->_anon28.pixmap_m[0]);
	if (p) sig ^= (uint64_t)p[0] * 0x9e3779b97f4a7c15ull ^ (uint64_t)(uintptr_t)p;
	return sig;
}

uint32_t gl_texture(Texture *t) {
	if (!t) return 0;
	uint64_t sig = tex_signature(t);
	auto it = g_texCache.find(t);
	if (it != g_texCache.end() && it->second.signature == sig) return it->second.ok ? it->second.gl : 0;
	pctex::Image img;
	bool ok = pctex::decode(t, img);
	uint32_t gl = 0;
	if (ok) {
		if (((t->uid_m >> 34) & 1) == 0)   // TEX0.TCC = 0: RGB only, alpha from the vertex
			for (auto &px : img.rgba) px = (px & 0x00ffffffu) | 0x80000000u;
		gl = pcgl::texture(t, img.w, img.h, img.rgba.data(), false, false, true);
	} else if (verbose()) {
		fprintf(stderr, "dpl_pc: texture %p %ux%u %s not decoded\n", (void *)t, t->widthInPixels_m, t->heightInPixels_m, pctex::format_name(t));
	}
	g_texCache[t] = {sig, gl, ok};
	return gl;
}

// GS ALPHA register -> blend mode: (A - B) * C + D, A/B/D: 0 Cs, 1 Cd, 2 zero; C: 0 As, 1 Ad, 2 FIX
pcgl::Blend blend_of(uint64_t alpha) {
	unsigned a = alpha & 3, b = (alpha >> 2) & 3, d = (alpha >> 6) & 3;
	if (a == 0 && b == 1 && d == 1) return pcgl::Blend::Alpha;
	if (a == 0 && b == 2 && d == 1) return pcgl::Blend::Additive;
	if (a == 2 && b == 0 && d == 1) return pcgl::Blend::Subtractive;
	if (a == 0 && b == 2 && d == 2) return pcgl::Blend::Opaque;
	return pcgl::Blend::Alpha;
}

Texture *first_texture(Substance *s) {
	if (!s || (s->numTextures_m & 0x1f) == 0) return nullptr;
	TextureReference *ref = dpl_ptr32<TextureReference>(s->_anon8.firstTextureReference_m);
	return ref ? dpl_ptr32<Texture>(ref->_anon0.texture_m) : nullptr;
}

uint64_t substance_alpha(Substance *s, Texture *t, uint64_t alpha) {   // the texture's register settings override
	if (!t) return alpha;
	unsigned n = t->compressionTypeAndNumRegisterSettings_m >> 4;
	RegisterSetting *rs = dpl_ptr32<RegisterSetting>(t->_anon20.firstRegisterSetting_m);
	for (unsigned i = 0; rs && i < n; i++)
		if (rs[i].registerNumber_m == 0x42) alpha = rs[i].registerValue_m;
	(void)s;
	return alpha;
}

void viewport_rect(PS2Viewport *vp, float &left, float &top, float &width, float &height) {
	left = (float)(int)(vp->xPosition_m * (float)screenWidth_g);
	top = (float)(int)(vp->yPosition_m * (float)screenHeight_g);
	width = (float)(int)(vp->width_m * (float)screenWidth_g);
	height = (float)(int)(vp->height_m * (float)screenHeight_g);
}

uint32_t g_seq = 0;

void record_sprites(Substance *substance, SSpriteInstance *inst, PS2Viewport *vp, bool textured) {
	if (!vp || !inst || inst->numSprites == 0) return;
	FrameCommands &fc = g_lists[vp->displayList_m];
	Texture *tex = textured ? first_texture(substance) : nullptr;
	FrameCommands::Batch b{};
	b.bin = substance ? substance->bin_m : 0;
	b.seq = g_seq++;
	b.first = (uint32_t)fc.verts.size();
	b.texture = tex;
	b.blend = blend_of(substance_alpha(substance, tex, 0x44));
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

}  // namespace

// ---- 2D: sprites ------------------------------------------------------------------------------------------
WRAP(void, _ZN12SpritePacket4initEP9SubstanceP15SSpriteInstanceP11PS2Viewportb, SpritePacket *self, Substance *substance,
		SSpriteInstance *sprites, PS2Viewport *viewport, bool useLightingBuffer) {
	if (!useLightingBuffer) record_sprites(substance, sprites, viewport, true);
	__real__ZN12SpritePacket4initEP9SubstanceP15SSpriteInstanceP11PS2Viewportb(self, substance, sprites, viewport, useLightingBuffer);
}
WRAP(void, _ZN22UntexturedSpritePacket4initEP9SubstanceP15SSpriteInstanceP11PS2Viewport, UntexturedSpritePacket *self,
		Substance *substance, SSpriteInstance *sprites, PS2Viewport *viewport) {
	record_sprites(substance, sprites, viewport, false);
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

// ---- frame hand-off ---------------------------------------------------------------------------------------
WRAP(void, _ZN11DisplayList12startDrawingEv, DisplayList *self) {
	__real__ZN11DisplayList12startDrawingEv(self);
	ensure_device();
	pcgl::set_ps2_screen((int)screenWidth_g, (int)screenHeight_g);
	pcgl::begin_frame();
	log_states();
	FrameCommands &fc = g_lists[self];
	std::stable_sort(fc.batches.begin(), fc.batches.end(),
			[](const FrameCommands::Batch &a, const FrameCommands::Batch &b) { return a.bin < b.bin; });
	for (const auto &b : fc.batches) {
		pcgl::set_scissor(b.scissor[0], b.scissor[1], b.scissor[2], b.scissor[3]);
		pcgl::draw_triangles_2d(fc.verts.data() + b.first, (int)b.count, gl_texture(b.texture), b.blend);
	}
	if (verbose() && pcgl::frame_number() % 60 == 0)
		fprintf(stderr, "dpl_pc: frame %llu: %zu 2D batches\n", (unsigned long long)pcgl::frame_number(), fc.batches.size());
	fc.clear();
	pcgl::end_frame();
	// the frame is on screen: what the VIF1 end-of-chain interrupt + vsyncs did on the PS2
	self->running_m = false;
	self->completed_m = false;
}
