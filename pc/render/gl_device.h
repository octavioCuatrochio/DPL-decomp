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

enum class Blend : uint8_t { Opaque, Alpha, Additive, Subtractive };

void init(int ps2Width, int ps2Height);   // idempotent
void set_ps2_screen(int ps2Width, int ps2Height);
void begin_frame();
void end_frame();                          // present, pump events, pace to the PS2 vsync

// textures: RGBA8 pixels, key = whatever identifies the source data (the game's Texture *)
uint32_t texture(const void *key, int w, int h, const uint32_t *rgba, bool clampU, bool clampV, bool bilinear);
uint32_t find_texture(const void *key);
void forget_texture(const void *key);

void set_scissor(int x0, int y0, int x1, int y1);   // PS2 pixels, inclusive
void draw_triangles_2d(const Vertex2D *v, int count, uint32_t tex, Blend blend);

uint64_t frame_number();

}  // namespace pcgl
