// Decoding the game's Tsc textures (PS2_Renderer Texture) into RGBA8 for OpenGL.
#pragma once
#include <cstdint>
#include "../rt/sys_alloc.h"
#include <vector>

struct Texture;

namespace pctex {
struct Image {
	int w = 0, h = 0;
	pcrt::vector<uint32_t> rgba;   // level 0, raw PS2 alpha (0x80 = opaque)
	int numMips = 0;               // levels 1..numMips (TEX1 MXL = numPixmapsAndNumMipmaps_m >> 4, at most 3)
	pcrt::vector<uint32_t> mip[3]; // level k: (w >> k) x (h >> k)
};
bool decode(Texture *t, Image &out);   // false: a compressed format not decoded yet
// the mip levels after decode(): stored pixmaps (32, PAL8, PAL4), else 2 x 2 halvings of the level above
void decode_mips(Texture *t, Image &img);
// The pixmap holding the CLUT the material reads (PAL8 / PAL4 / VQ4f: 0, VQ2: 1; -1: no CLUT) and its size in bytes:
// a blended substance (Substance::addSubstance type 2) replaces it with the munged CLUT (MungedCluts).
int clut_pixmap(Texture *t, size_t *bytes);
const uint8_t *pixmap_data(Texture *t, unsigned i);
bool decode_with_clut(Texture *t, const uint8_t *clut, Image &out);
const char *format_name(Texture *t);
uint64_t signature(Texture *t);   // the header fields and every byte decode() reads: changed data re-decodes
}  // namespace pctex
