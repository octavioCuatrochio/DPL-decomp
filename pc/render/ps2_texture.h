// Decoding the game's Tsc textures (PS2_Renderer Texture) into RGBA8 for OpenGL.
#pragma once
#include <cstdint>
#include <vector>

struct Texture;

namespace pctex {
struct Image {
	int w = 0, h = 0;
	std::vector<uint32_t> rgba;   // level 0, raw PS2 alpha (0x80 = opaque)
};
bool decode(Texture *t, Image &out);   // false: a compressed format not decoded yet
const char *format_name(Texture *t);
}  // namespace pctex
