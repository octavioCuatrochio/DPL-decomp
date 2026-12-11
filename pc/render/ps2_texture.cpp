// Tsc texture decoding (see ps2_texture.h). Each plain format is replayed the way Texture::add32Bit / addPAL8 /
// addPAL4 (tsc.cpp tscAddSimple) upload it, into a private GS memory, then read as the TEX0 format reads it:
//   compression 0  32-bit: level 0 = PSMCT32 w x h
//   compression 1  PAL8:   flags & 1: PSMT8 w x h; else swizzled into PSMCT32 (w/2 x h/2), read as PSMT8
//   compression 2  PAL4:   flags & 1: PSMT4 w x h; else swizzled into PSMCT16 (w/2 x h/2), read as PSMT4
// buffer widths: upload max(1, transferWidth >> 6); texture max(1 or 2 (palettised), width >> 6).
// CLUT = pixmap 0: a 16 x 16 (256 colours) or 8 x 2 (16 colours) PSMCT32 CSM1 table.
#include "dpl.h"
#include "ps2_data.h"

#include "gs_memory.h"
#include "ps2_texture.h"

namespace pctex {
namespace {
gsmem::Memory &mem() {
	static gsmem::Memory *m = new gsmem::Memory();
	return *m;
}
const uint8_t *pixmap(Texture *t, unsigned i) { return dpl_ptr32<const uint8_t>(t->_anon28.pixmap_m[i]); }
uint32_t bw_of(uint32_t width, uint32_t minimum) {
	uint32_t b = width >> 6;
	return b > minimum ? b : minimum;
}
// CSM1: entry i of a 256-colour CLUT sits at position (i & 0xe7) | ((i & 8) << 1) | ((i & 0x10) >> 1)
inline unsigned csm1(unsigned i) { return (i & 0xe7) | ((i & 8) << 1) | ((i & 0x10) >> 1); }
}  // namespace

const char *format_name(Texture *t) {
	static const char *names[] = {"32", "PAL8", "PAL4", "VQ2", "VQ4", "HY2", "VQ4f", "7"};
	return names[t->compressionTypeAndNumRegisterSettings_m & 7];
}

bool decode(Texture *t, Image &out) {
	unsigned type = t->compressionTypeAndNumRegisterSettings_m & 0xf;
	uint32_t w = t->widthInPixels_m, h = t->heightInPixels_m;
	if (w == 0 || h == 0 || w > 2048 || h > 2048) return false;
	out.w = (int)w;
	out.h = (int)h;
	out.rgba.assign((size_t)w * h, 0);
	gsmem::Memory &m = mem();
	switch (type) {
	case 0: {
		const uint8_t *p = pixmap(t, 0);
		if (!p) return false;
		memcpy(out.rgba.data(), p, (size_t)w * h * 4);   // PSMCT32 written and read with the same layout
		return true;
	}
	case 1:
	case 2: {
		bool pal8 = type == 1;
		const uint8_t *clut = pixmap(t, 0), *idx = pixmap(t, 1);
		if (!clut || !idx) return false;
		uint32_t palette[256];
		if (pal8)
			for (unsigned i = 0; i < 256; i++) memcpy(&palette[i], clut + csm1(i) * 4, 4);
		else
			for (unsigned i = 0; i < 16; i++) memcpy(&palette[i], clut + i * 4, 4);
		uint32_t tbw = bw_of(w, 2);
		if (t->flags_m & 1) {   // stored at its own pixel size
			m.upload(pal8 ? gsmem::PSMT8 : gsmem::PSMT4, 0, tbw, w, h, idx, pal8 ? w * h : w * h / 2);
		} else {
			uint32_t tw = w >> 1, th = h >> 1;
			m.upload(pal8 ? gsmem::PSMCT32 : gsmem::PSMCT16, 0, bw_of(tw, 1), tw, th, idx, pal8 ? w * h : w * h / 2);
		}
		for (uint32_t y = 0; y < h; y++)
			for (uint32_t x = 0; x < w; x++)
				out.rgba[y * w + x] = palette[pal8 ? m.read8(0, tbw, x, y) : m.read4(0, tbw, x, y)];
		return true;
	}
	default:
		return false;
	}
}

}  // namespace pctex
