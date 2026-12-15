// The native draw commands recorded while the game builds a DisplayList (gl_hooks.cpp: 2D sprites, frame hand-off;
// gl_models.cpp: models). Drawn, sorted by substance bin as the PS2 chains are, when the list is handed over.
#pragma once
#include "gl_device.h"
#include "../rt/sys_alloc.h"

#include <cstdint>
#include <vector>

struct DisplayList;
struct Texture;
struct Substance;
struct PS2Viewport;

namespace pcframe {

struct Batch {
	uint32_t bin, seq;
	bool is3d;
	uint8_t special;         // 1: a fog pass (first = index into fogs), 2: a glow packet (first = index into glows),
	                         // 3: screen primitives with depth (first / count: range of scr, screenDraw),
	                         // 4: a read-back post pass (first = index into fxs), 5: the Lighting packet (first = mode,
	                         // pcgl::apply_lighting), 6: PreShadow (shadow count = 0), 7: ShadowApplyPacketDay,
	                         // 8: a shadow volume (first = index into vols)
	bool toLight;            // 2D: drawn into the lighting buffer
	bool headInsert;         // added by DisplayList::addGifPacket: linked right after the bin head, so it runs before
	                         // what the bin already holds and before the packets added to the bin earlier
	pcgl::ScreenDraw screenDraw;
	int8_t stencilEqual = -1;   // 2D: drawn only where the stencil is this (-1: everywhere)
	int8_t frameAlphaEqual = -1;   // 2D: DATE: drawn only where the frame alpha bit is this (-1: everywhere)
	bool writesFrameAlpha;   // 2D: the pixels drawn set the frame alpha bit from As (GS: RGBA writes store As)
	uint32_t first, count;   // 2D: range of verts; 3D: index into draws
	Texture *texture;        // nullptr: untextured
	Substance *munge;        // a blended substance (type 2): its first texture through the munged CLUT (texture ignored)
	float mungeColour[4], mungeDamage;
	pcgl::Blend blend;
	int scissor[4];          // PS2 pixels: x0, y0, x1, y1 (inclusive)
};

struct Draw3DRec {
	const void *meshKey;     // the decoded mesh (gl_models.cpp cache)
	pcgl::Draw3D d;          // tex / blend / scissor filled at draw time from the batch
	uint32_t first = 0;      // the triangle-list vertices drawn: [first, first + count), count -1 = all
	int count = -1;
};

struct FrameCommands {
	pcrt::vector<pcgl::Vertex2D> verts;
	pcrt::vector<Draw3DRec> draws;
	pcrt::vector<Batch> batches;
	pcrt::vector<pcgl::FogPass> fogs;
	struct Glow {   // FullScreenGlowPacket (glow.cpp) as built for this frame, with its buffer sizes
		pcrt::vector<uint8_t> packet;
		unsigned width[6], height[6], numBlurPasses;
	};
	pcrt::vector<Glow> glows;
	pcrt::vector<pcgl::ScreenVertex> scr;
	pcrt::vector<pcgl::ScreenFx> fxs;
	struct Volume {          // triangles of world positions (volVerts[first .. first + count) * 3 floats)
		uint32_t first, count;
		float clip[16];
		int viewport[4], scissor[4];
	};
	pcrt::vector<float> volVerts;
	pcrt::vector<Volume> vols;
	void clear() {
		verts.clear(); draws.clear(); batches.clear(); fogs.clear(); glows.clear(); scr.clear(); fxs.clear();
		volVerts.clear(); vols.clear();
	}
};

FrameCommands &frame(const DisplayList *dl);
uint32_t next_seq();
bool verbose();

// substances / textures (gl_hooks.cpp)
uint32_t gl_texture(Texture *t);
uint32_t gl_munged_texture(Substance *s, const float colour[4], float damage);
Texture *first_texture(Substance *s);
uint64_t texture_reg(Texture *t, unsigned reg, uint64_t value, bool extras = true);   // extras: the texture's extra registers too
uint32_t lighting_bin();   // the bin of the lighting packet (the lighting buffer added onto the frame)
uint64_t substance_alpha(Substance *s, Texture *t, uint64_t alpha);
pcgl::Blend blend_of(uint64_t alpha);
void viewport_rect(PS2Viewport *vp, float &left, float &top, float &width, float &height);

// models (gl_models.cpp): GL upload of a decoded mesh at draw time; 0 when it is empty
uint32_t mesh_vao(const void *key, int *count);
// ShadowModel::addModel's volume, as its microprogram builds it (gl_models.cpp)
void record_shadow(ShadowModel *model, DisplayList *dl, void *parent, unsigned viewport, unsigned which, float extrusion);

}  // namespace pcframe
