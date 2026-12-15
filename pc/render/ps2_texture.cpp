// Tsc texture decoding (see ps2_texture.h). Each plain format is replayed the way Texture::add32Bit / addPAL8 /
// addPAL4 (tsc.cpp tscAddSimple) upload it, into a private GS memory, then read as the TEX0 format reads it:
//   compression 0  32-bit: level 0 = PSMCT32 w x h
//   compression 1  PAL8:   flags & 1: PSMT8 w x h; else swizzled into PSMCT32 (w/2 x h/2), read as PSMT8
//   compression 2  PAL4:   flags & 1: PSMT4 w x h; else swizzled into PSMCT16 (w/2 x h/2), read as PSMT4
// buffer widths: upload max(1, transferWidth >> 6); texture max(1 or 2 (palettised), width >> 6).
// CLUT = pixmap 0: a 16 x 16 (256 colours) or 8 x 2 (16 colours) PSMCT32 CSM1 table.
#include <vector>
#include <cstdio>
#include "dpl.h"
#include "ps2_data.h"

#include "gs_memory.h"
#include "ps2_texture.h"

namespace pctex {
namespace {
gsmem::Memory &mem() {
	static gsmem::Memory *m = new (__real_malloc(sizeof(gsmem::Memory))) gsmem::Memory();   // system heap (sys_alloc.h)
	return *m;
}
const uint8_t *g_clutOverride = nullptr;   // decode_with_clut
int g_clutOverrideIndex = -1;
const uint8_t *pixmap(Texture *t, unsigned i) {
	if (g_clutOverride && (int)i == g_clutOverrideIndex) return g_clutOverride;
	return dpl_ptr32<const uint8_t>(t->_anon28.pixmap_m[i]);
}
uint32_t bw_of(uint32_t width, uint32_t minimum) {
	uint32_t b = width >> 6;
	return b > minimum ? b : minimum;
}
// CSM1: entry i of a 256-colour CLUT sits at position (i & 0xe7) | ((i & 8) << 1) | ((i & 0x10) >> 1)
inline unsigned csm1(unsigned i) { return (i & 0xe7) | ((i & 8) << 1) | ((i & 0x10) >> 1); }
}  // namespace

// the pixmaps decode() reads, with their sizes in bytes
namespace {
int inputs(Texture *t, const uint8_t *ptr[5], size_t size[5]) {
	uint32_t w = t->widthInPixels_m, h = t->heightInPixels_m;
	size_t px = (size_t)w * h;
	switch (t->compressionTypeAndNumRegisterSettings_m & 0xf) {
	case 0: ptr[0] = pixmap(t, 0); size[0] = px * 4; return 1;
	case 1: ptr[0] = pixmap(t, 0); size[0] = 1024; ptr[1] = pixmap(t, 1); size[1] = px; return 2;
	case 2: ptr[0] = pixmap(t, 0); size[0] = 64; ptr[1] = pixmap(t, 1); size[1] = px / 2; return 2;
	case 3: ptr[0] = pixmap(t, 0); size[0] = 1024; ptr[1] = pixmap(t, 1); size[1] = 1024; ptr[2] = pixmap(t, 2); size[2] = px / 4; return 3;
	case 4: ptr[0] = pixmap(t, 0); size[0] = 1024; ptr[1] = pixmap(t, 1); size[1] = 1024; ptr[2] = pixmap(t, 2); size[2] = px / 2; return 3;
	case 7: ptr[0] = pixmap(t, 0); size[0] = 1024; ptr[1] = pixmap(t, 1); size[1] = 16; ptr[2] = pixmap(t, 2); size[2] = px / 2; return 3;
	case 5:
	case 6:
		ptr[0] = pixmap(t, 0); size[0] = 1024; ptr[1] = pixmap(t, 1); size[1] = px / 16; ptr[2] = pixmap(t, 2); size[2] = 1024;
		ptr[3] = pixmap(t, 3); size[3] = 1024; ptr[4] = pixmap(t, 4); size[4] = px / 4;
		return 5;
	default: return 0;
	}
}
}  // namespace

uint64_t signature(Texture *t) {
	uint64_t h = 1469598103934665603ull ^ t->uid_m ^ ((uint64_t)t->widthInPixels_m << 48) ^ ((uint64_t)t->heightInPixels_m << 32)
		^ ((uint64_t)t->compressionTypeAndNumRegisterSettings_m << 24) ^ ((uint64_t)t->flags_m << 16);
	const uint8_t *ptr[5] = {nullptr, nullptr, nullptr, nullptr, nullptr};
	size_t size[5] = {0, 0, 0, 0, 0};
	int n = inputs(t, ptr, size);
	for (int i = 0; i < n; i++) {
		h = (h ^ (uint64_t)(uintptr_t)ptr[i]) * 1099511628211ull;
		if (!ptr[i] || size[i] > (16u << 20)) continue;
		size_t words = size[i] / 8;
		for (size_t k = 0; k < words; k++) {
			uint64_t v;
			memcpy(&v, ptr[i] + k * 8, 8);
			h = (h ^ v) * 0x100000001b3ull;
		}
		for (size_t k = words * 8; k < size[i]; k++) h = (h ^ ptr[i][k]) * 1099511628211ull;
	}
	return h;
}

int clut_pixmap(Texture *t, size_t *bytes) {
	switch (t->compressionTypeAndNumRegisterSettings_m & 0xf) {
	case 1: *bytes = 1024; return 0;
	case 2: *bytes = 64; return 0;
	case 3: *bytes = 1024; return 1;
	case 7: *bytes = 1024; return 0;
	default: *bytes = 0; return -1;
	}
}

const uint8_t *pixmap_data(Texture *t, unsigned i) { return dpl_ptr32<const uint8_t>(t->_anon28.pixmap_m[i]); }

bool decode_with_clut(Texture *t, const uint8_t *clut, Image &out) {
	size_t bytes;
	int index = clut_pixmap(t, &bytes);
	if (index < 0) return false;
	g_clutOverride = clut;
	g_clutOverrideIndex = index;
	bool ok = decode(t, out);
	g_clutOverride = nullptr;
	g_clutOverrideIndex = -1;
	return ok;
}

namespace {
// a PAL8 / PAL4 level as decode() reads level 0: indices at their own size (flags & 1) or swizzled into 32 / 16-bit
bool decode_pal_level(Texture *t, const uint8_t *idx, uint32_t w, uint32_t h, pcrt::vector<uint32_t> &out) {
	bool pal8 = (t->compressionTypeAndNumRegisterSettings_m & 0xf) == 1;
	const uint8_t *clut = pixmap(t, 0);
	if (!clut || !idx || w < 2 || h < 2) return false;
	uint32_t palette[256];
	if (pal8)
		for (unsigned i = 0; i < 256; i++) memcpy(&palette[i], clut + csm1(i) * 4, 4);
	else
		for (unsigned i = 0; i < 16; i++) memcpy(&palette[i], clut + i * 4, 4);
	gsmem::Memory &m = mem();
	uint32_t tbw = bw_of(w, 2);
	if (t->flags_m & 1)
		m.upload(pal8 ? gsmem::PSMT8 : gsmem::PSMT4, 0, tbw, w, h, idx, pal8 ? w * h : w * h / 2);
	else
		m.upload(pal8 ? gsmem::PSMCT32 : gsmem::PSMCT16, 0, bw_of(w >> 1, 1), w >> 1, h >> 1, idx, pal8 ? w * h : w * h / 2);
	out.assign((size_t)w * h, 0);
	for (uint32_t y = 0; y < h; y++)
		for (uint32_t x = 0; x < w; x++) out[y * w + x] = palette[pal8 ? m.read8(0, tbw, x, y) : m.read4(0, tbw, x, y)];
	return true;
}
// VQ2 (Texture::addVQ2; VU routine _$VU_DECOMPRESS_VQ2, VU 0xcb8): per compressed level (pixmap 2 + level) one
// sprite, nearest, ST 0..1 over XY 0..(W/2, H/2):
// 1. the indices (uploaded PSMCT32 W/4 x H/4) read PSMT8 W/2 x H/2 (TBW max(2, W >> 7)) through the codebook
//    CLUT (pixmap 0: 256 codewords = 2 x 2 index blocks), drawn 1:1 into PSMCT32 W/2 x H/2 (FBW max(1, W >> 7));
// 2. the material reads that buffer PSMT8 W x H (TBW max(2, W >> 6)) through the colour CLUT (pixmap 1).
bool decode_vq2_level(Texture *t, const uint8_t *idx, uint32_t w, uint32_t h, pcrt::vector<uint32_t> &out) {
	const uint8_t *codebook = pixmap(t, 0), *clut = pixmap(t, 1);
	if (!codebook || !clut || !idx || w < 4 || h < 4) return false;
	uint32_t palCode[256], pal[256];
	for (unsigned i = 0; i < 256; i++) {
		memcpy(&palCode[i], codebook + csm1(i) * 4, 4);
		memcpy(&pal[i], clut + csm1(i) * 4, 4);
	}
	gsmem::Memory &m = mem();
	const uint32_t midBp = 0x2000;
	m.upload(gsmem::PSMCT32, 0, bw_of(w >> 2, 1), w >> 2, h >> 2, idx, w * h / 4);
	uint32_t tbw1 = bw_of(w >> 1, 2), fbw = bw_of(w >> 1, 1), tbw2 = bw_of(w, 2);
	for (uint32_t y = 0; y < h / 2; y++)
		for (uint32_t x = 0; x < w / 2; x++) m.write32(midBp, fbw, x, y, palCode[m.read8(0, tbw1, x, y)]);
	out.assign((size_t)w * h, 0);
	for (uint32_t y = 0; y < h; y++)
		for (uint32_t x = 0; x < w; x++) out[y * w + x] = pal[m.read8(midBp, tbw2, x, y)];
	return true;
}
// a VQ2 level past the compressed ones: its final PSMT8 indices (uploaded PSMCT32 W/2 x H/2), read through pixmap 1
bool decode_vq2_final(Texture *t, const uint8_t *idx, uint32_t w, uint32_t h, pcrt::vector<uint32_t> &out) {
	const uint8_t *clut = pixmap(t, 1);
	if (!clut || !idx || w < 2 || h < 2) return false;
	uint32_t pal[256];
	for (unsigned i = 0; i < 256; i++) memcpy(&pal[i], clut + csm1(i) * 4, 4);
	gsmem::Memory &m = mem();
	m.upload(gsmem::PSMCT32, 0, bw_of(w >> 1, 1), w >> 1, h >> 1, idx, w * h);
	uint32_t tbw = bw_of(w, 2);
	out.assign((size_t)w * h, 0);
	for (uint32_t y = 0; y < h; y++)
		for (uint32_t x = 0; x < w; x++) out[y * w + x] = pal[m.read8(0, tbw, x, y)];
	return true;
}
// the GS's bilinear halving (DECOMPRESS_MIPMAP_LOOP: a half-size sprite sampling between 4 texels)
void halve(const pcrt::vector<uint32_t> &src, uint32_t w, uint32_t h, pcrt::vector<uint32_t> &out) {
	uint32_t hw = w > 1 ? w >> 1 : 1, hh = h > 1 ? h >> 1 : 1;
	out.assign((size_t)hw * hh, 0);
	for (uint32_t y = 0; y < hh; y++)
		for (uint32_t x = 0; x < hw; x++) {
			uint32_t x0 = x * 2 < w ? x * 2 : w - 1, x1 = x * 2 + 1 < w ? x * 2 + 1 : w - 1;
			uint32_t y0 = y * 2 < h ? y * 2 : h - 1, y1 = y * 2 + 1 < h ? y * 2 + 1 : h - 1;
			uint32_t a = src[y0 * w + x0], b = src[y0 * w + x1], c = src[y1 * w + x0], d = src[y1 * w + x1], r = 0;
			for (int s = 0; s < 32; s += 8)
				r |= ((((a >> s) & 0xff) + ((b >> s) & 0xff) + ((c >> s) & 0xff) + ((d >> s) & 0xff)) >> 2) << s;
			out[y * hw + x] = r;
		}
}
}  // namespace

void decode_mips(Texture *t, Image &img) {
	unsigned n = t->numPixmapsAndNumMipmaps_m >> 4;
	if (n > 3) n = 3;
	img.numMips = 0;
	unsigned type = t->compressionTypeAndNumRegisterSettings_m & 0xf;
	for (unsigned k = 1; k <= n; k++) {
		uint32_t w = (uint32_t)img.w >> k, h = (uint32_t)img.h >> k;
		if (w == 0 || h == 0) break;
		pcrt::vector<uint32_t> &out = img.mip[k - 1];
		bool ok = false;
		if (type == 0 && pixmap(t, k)) {
			out.assign((size_t)w * h, 0);
			memcpy(out.data(), pixmap(t, k), (size_t)w * h * 4);
			ok = true;
		} else if (type == 1 || type == 2) {
			ok = decode_pal_level(t, pixmap(t, k + 1), w, h, out);
		} else if (type == 3) {   // addVQ2: levels 0..numCompressed decompressed, the rest stored as final indices
			const unsigned numCompressed = t->numCompressedMipmapsAndExtraRegisterIndex_m & 3;
			ok = k <= numCompressed ? decode_vq2_level(t, pixmap(t, k + 2), w, h, out) : decode_vq2_final(t, pixmap(t, k + 2), w, h, out);
		}
		if (!ok) {
			const pcrt::vector<uint32_t> &src = k == 1 ? img.rgba : img.mip[k - 2];
			halve(src, (uint32_t)img.w >> (k - 1), (uint32_t)img.h >> (k - 1), out);
		}
		img.numMips = (int)k;
	}
}

const char *format_name(Texture *t) {
	static const char *names[] = {"32", "PAL8", "PAL4", "VQ2", "VQ4", "HY2", "HY2F", "VQ4f"};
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
	case 4: {   // VQ4 (Texture::addVQ4): two GS passes built by the global VU1 routine set (ELF 0x3daca0, MSCAL
		// 0x139, compression 4 -> 0x1b5; sprites from 0x28a, nearest sampling, 64-pixel strips with S wrapped):
		// 1. pixmap 2 (indices, uploaded PSMCT32 W/2 x H/4) read PSMT8 W x H/2 through CLUT A (pixmap 0), drawn 1:1
		//    into a PSMCT32 W x H/2 buffer. CLUT A codewords hold two byte pairs (b0 = b1, b2 = b3).
		// 2. that buffer read PSMT8 2W x H through CLUT B (pixmap 1) by a W x H sprite whose S runs 0 -> 4 + 2/W
		//    (vf12.x = 4 + 4/W at 0x169, minus 2/W at 0x1cf): pixel x takes texel floor(x * (8 + 4/W)) mod 2W,
		//    i.e. the texels with u % 8 in 0..3 (the other half are the codeword duplicates).
		const uint8_t *clutA = pixmap(t, 0), *clutB = pixmap(t, 1), *idx = pixmap(t, 2);
		if (!clutA || !clutB || !idx || w < 4 || h < 4) return false;
		uint32_t palA[256], palB[256];
		for (unsigned i = 0; i < 256; i++) {
			memcpy(&palA[i], clutA + csm1(i) * 4, 4);
			memcpy(&palB[i], clutB + csm1(i) * 4, 4);
		}
		const uint32_t midBp = 0x2000;   // pass-1 buffer, anywhere clear of the indices in the scratch memory
		m.upload(gsmem::PSMCT32, 0, bw_of(w >> 1, 1), w >> 1, h >> 2, idx, w * h / 2);
		uint32_t tbw1 = bw_of(w, 2), fbw = bw_of(w, 1), tbw2 = bw_of(w * 2, 2);
		for (uint32_t y = 0; y < h / 2; y++)
			for (uint32_t x = 0; x < w; x++) m.write32(midBp, fbw, x, y, palA[m.read8(0, tbw1, x, y)]);
		for (uint32_t x = 0; x < w; x++) {
			// exact integer form of floor(x * (8 + 4/W)) mod 2W
			uint32_t u = (8 * x + (4 * x) / w) % (2 * w);
			for (uint32_t y = 0; y < h; y++) out.rgba[y * w + x] = palB[m.read8(midBp, tbw2, u, y)];
		}
		return true;
	}
	case 3:   // VQ2: level 0 (decode_vq2_level)
		return decode_vq2_level(t, pixmap(t, 2), w, h, out.rgba);
	case 7: {   // VQ4f (Texture::addVQ4f, compression 7; VU routine _$VU_DECOMPRESS_VQ4F, VU 0x1178), nearest sampling:
		// 1. the indices (uploaded PSMCT32 W/4 x H/2) read PSMCT16 W/4 x H (TBW max(1, W >> 8)), DECAL, stretched
		//    over a W/2 x H sprite (each texel twice) into a PSMCT16 buffer (FBW max(1, W >> 7));
		// 2. the 4 x 1 PSMCT32 pattern (pixmap 1), DECAL, over a W/4 x H sprite with S 0 -> W/16 (column x takes entry
		//    x mod 4) into the same memory seen as PSMCT32 (FBW max(1, W >> 8)) with FBMSK 0xfefefefe: only bit 0 of
		//    each byte is written;
		// 3. the material reads it PSMT8 W x H (TBW max(2, W >> 6)) through the 256-colour CLUT (pixmap 0, uploaded
		//    16 x 16 by Texture::addNormalTexture).
		const uint8_t *clut = pixmap(t, 0), *pattern = pixmap(t, 1), *idx = pixmap(t, 2);
		if (!clut || !pattern || !idx || w < 16 || h < 2) return false;
		uint32_t pal[256], pat[4];
		for (unsigned i = 0; i < 256; i++) memcpy(&pal[i], clut + csm1(i) * 4, 4);
		memcpy(pat, pattern, sizeof pat);
		const uint32_t midBp = 0x2000;
		m.upload(gsmem::PSMCT32, 0, bw_of(w >> 2, 1), w >> 2, h >> 1, idx, w * h / 2);
		uint32_t tbw1 = bw_of(w >> 2, 1);
		uint32_t fbw1 = bw_of(w >> 1, 1), fbw2 = bw_of(w >> 2, 1), tbw3 = bw_of(w, 2);
		for (uint32_t y = 0; y < h; y++)
			for (uint32_t x = 0; x < w / 2; x++) m.write16(midBp, fbw1, x, y, m.read16(0, tbw1, x >> 1, y));
		for (uint32_t y = 0; y < h; y++)
			for (uint32_t x = 0; x < w / 4; x++) {
				uint32_t old = m.read32(midBp, fbw2, x, y);
				m.write32(midBp, fbw2, x, y, (old & 0xfefefefeu) | (pat[x & 3] & 0x01010101u));
			}
		for (uint32_t y = 0; y < h; y++)
			for (uint32_t x = 0; x < w; x++) out.rgba[y * w + x] = pal[m.read8(midBp, tbw3, x, y)];
		return true;
	}
	case 5:
	case 6: {   // HY2 / HY2F (Texture::addHY2; VU routines _$VU_DECOMPRESS_HY2 0xef0 / HY2F 0xee8). Context 2 sprites,
		// nearest (TEX1_2 = 0), DECAL with TCC, TEST_2 never-pass FB_ONLY, COLCLAMP 0 (colours wrap):
		// 1. tex0d: pixmap 1 (uploaded PSMCT32 W/8 x H/8) read PSMT8 W/4 x H/4 (TBW max(2, W >> 8)) through CLUT A
		//    (pixmap 0), stretched over W x H into the final PSMCT32 buffer: pixel (x, y) takes texel (x/4, y/4);
		// 2. tex0b: pixmap 4 (uploaded PSMCT32 W/4 x H/4) read PSMT8 W/2 x H/2 (TBW max(2, W >> 7)) through CLUT B
		//    (pixmap 2), 1:1 into a PSMCT32 W/2 x H/2 buffer (FBW max(1, W >> 7));
		// 3. tex0c: that buffer read PSMT8 W x H (TBW max(2, W >> 6)) through CLUT C (pixmap 3) by the alpha sprite
		//    tag (ABE) over W x H, blended by ALPHA_2 = 0x62 / FIX 0x80 as every decompress / munge (DECOMPRESS_TIDY)
		//    leaves it: RGB = (Cd - Cs) mod 256, A = As. HY2F: S 0 -> 1 (u = x); HY2: S 0 -> 4 + 4/W (vf12.x at
		//    0xb40), the 64-pixel strips' S start wrapped to its fraction: u = (4x + floor(4x / W)) mod W.
		// The mipmap levels (DECOMPRESS_MIPMAP_LOOP: bilinear halvings of level 0) are left to the PC sampler.
		bool f = type == 6;
		const uint8_t *clutA = pixmap(t, 0), *idx0 = pixmap(t, 1), *clutB = pixmap(t, 2), *clutC = pixmap(t, 3),
			*idx1 = pixmap(t, 4);
		if (!clutA || !idx0 || !clutB || !clutC || !idx1 || w < 8 || h < 8) return false;
		uint32_t palA[256], palB[256], palC[256];
		for (unsigned i = 0; i < 256; i++) {
			memcpy(&palA[i], clutA + csm1(i) * 4, 4);
			memcpy(&palB[i], clutB + csm1(i) * 4, 4);
			memcpy(&palC[i], clutC + csm1(i) * 4, 4);
		}
		const uint32_t bp0 = 0, bp1 = 0x1000, midBp = 0x2000;
		m.upload(gsmem::PSMCT32, bp0, bw_of(w >> 3, 1), w >> 3, h >> 3, idx0, w * h / 16);
		m.upload(gsmem::PSMCT32, bp1, bw_of(w >> 2, 1), w >> 2, h >> 2, idx1, w * h / 4);
		uint32_t tbwA = bw_of(w >> 2, 2), tbwB = bw_of(w >> 1, 2), fbwMid = bw_of(w >> 1, 1), tbwC = bw_of(w, 2);
		for (uint32_t y = 0; y < h; y++)
			for (uint32_t x = 0; x < w; x++) out.rgba[y * w + x] = palA[m.read8(bp0, tbwA, x >> 2, y >> 2)];
		for (uint32_t y = 0; y < h / 2; y++)
			for (uint32_t x = 0; x < w / 2; x++) m.write32(midBp, fbwMid, x, y, palB[m.read8(bp1, tbwB, x, y)]);
		for (uint32_t x = 0; x < w; x++) {
			uint32_t u = f ? x : (4 * x + (4 * x) / w) % w;
			for (uint32_t y = 0; y < h; y++) {
				uint32_t s = palC[m.read8(midBp, tbwC, u, y)], d = out.rgba[y * w + x], r = 0;
				for (int c = 0; c < 24; c += 8) r |= ((((d >> c) & 0xff) - ((s >> c) & 0xff)) & 0xff) << c;
				out.rgba[y * w + x] = r | (s & 0xff000000u);
			}
		}
		return true;
	}
	default:
		return false;
	}
}

}  // namespace pctex
