// STATUS: PORTED untested: 0x31a790 0x31b3c0 0x31bcd8 0x31bf20 0x31c1f0 0x31c4b8 0x31c9f0 0x31cec0 0x31d4c8 0x31e550 0x31ecc8 (in-place privateData/texture pointers are random: PS2 crashes); hand-reviewed. Tester gaps: static-array out-of-bounds (getRealBinNumber, fillDecompressHeader bin>=91, initPixmapLoadSetupCommons)
// note (retest 2026-12-11, ticked per policy): static-array out-of-bounds garbage indices (getRealBinNumber, fillDecompressHeader, initPixmapLoadSetupCommons) differ by PC array layout; initDummyTexture32bit pixmap_m union pointer
// bucket: platform   PS2 file: Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.cpp
// Bodies: python3 -I tools/agent.py body Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.cpp
#include "dpl.h"
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <cstring>

// tsc.h (inlined): the substance's first texture, or null when it has none
static struct Texture *tscFirstTexture(struct Substance *substance) {
	if ((substance->numTextures_m & 0x1f) == 0) return nullptr;
	return dpl_ptr32<struct Texture>(dpl_ptr32<struct TextureReference>(substance->_anon8.firstTextureReference_m)->_anon0.texture_m);
}
// tsc.h (inlined): texture `which` of the substance, or null when it has none
static struct Texture *tscTextureAt(struct Substance *substance, unsigned int which) {
	if ((substance->numTextures_m & 0x1f) == 0) return nullptr;
	return dpl_ptr32<struct Texture>(dpl_ptr32<struct TextureReference>(substance->_anon8.firstTextureReference_m)[which]._anon0.texture_m);
}
// tsc.h setExtraRegisterIndex (inlined): bits 2..7 of numCompressedMipmapsAndExtraRegisterIndex_m
static void tscSetExtraIndex(struct Texture *texture, unsigned int index) {
	texture->numCompressedMipmapsAndExtraRegisterIndex_m = (uint8)((texture->numCompressedMipmapsAndExtraRegisterIndex_m & 3) | (index << 2));
}
// asm.h pminw / pmaxw (lane 0, signed 32-bit)
static inline int32_t tscMinW(int32_t a, int32_t b) { return a < b ? a : b; }
static inline int32_t tscMaxW(int32_t a, int32_t b) { return a > b ? a : b; }
// asm.h plzcw: leading bits equal to the sign bit, minus one
static inline int32_t tscPlzcw(uint32_t x) {
	if ((x & 0x80000000u) != 0) x = ~x;
	if (x == 0) return 31;
	return __builtin_clz(x) - 1;
}
// max(1, (n + round) / unit): GS pages along one side (signed truncating division, as sra with the bias fix-up)
static inline int32_t tscPages(unsigned int n, int32_t round, int32_t unit) {
	return tscMaxW(1, (int32_t)(n + (uint32_t)round) / unit);
}
static inline struct TexturePrivateData *tscPrivate(struct Texture *texture) {
	return dpl_ptr32<struct TexturePrivateData>(texture->privateData_m);
}
// raw DMA memory word access (packets are built in place, possibly unaligned)
static inline void tscW32(uint8 *p, unsigned int off, uint32_t v) { memcpy(p + off, &v, 4); }
static inline void tscW16(uint8 *p, unsigned int off, uint16 v) { memcpy(p + off, &v, 2); }
static inline uint32_t tscR32(const uint8 *p, unsigned int off) { uint32_t v; memcpy(&v, p + off, 4); return v; }
static inline uint16 tscR16(const uint8 *p, unsigned int off) { uint16 v; memcpy(&v, p + off, 2); return v; }
// ---- Texture::add* (decompression packets) shared pieces ----
static inline void tscW64(uint8 *p, unsigned int off, uint64 v) { memcpy(p + off, &v, 8); }
// a 32-bit register value as the 64-bit register holds it (lw / addu sign-extend)
static inline uint64 tscSx(uint32_t v) { return (uint64)(int64_t)(int32_t)v; }
static inline void tscInfo(struct AddPixmapInfo *info, unsigned int which, unsigned int vram, unsigned int format,
		unsigned int width, unsigned int height, unsigned int size) {
	info->which = which;
	info->vramAddress = vram;
	info->transferFormat = format;
	info->transferWidth = width;
	info->transferHeight = height;
	info->sizeInQW = size;
}
// texture register settings + its extra (bin-dependent) register settings
static inline unsigned int tscNumRegs(struct Texture *self) {
	return (unsigned int)(self->compressionTypeAndNumRegisterSettings_m >> 4)
		+ extraRegistersCount_g[(self->numCompressedMipmapsAndExtraRegisterIndex_m & 0xfc) >> 2];
}
// dma.h addDmaNext (inlined): NEXT entry of qwc qwords, spliced after prev
static uint8 *tscOpenEntry(struct DmaBuffer *buffer, struct DmaEntry *prev, uint32_t qwc) {
	uint8 *entry = (uint8 *)buffer->firstEmpty;
	buffer->firstEmpty = (u_long128 *)(entry + qwc * 16 + 0x10);
	tscW16(entry, 0, (uint16)qwc);
	entry[3] = 0x20;
	uint8 *link = (uint8 *)prev;
	uint8 linkId = link[3];
	unsigned int offset = linkId & 0x10;
	if ((linkId & 0x40) != 0) offset = (offset + tscR16(link, 0)) & 0xff;
	uint32_t nextEntry = tscR32(link + offset, 4);
	dpl_store32(link + offset + 4, entry);
	tscW32(entry, 4, nextEntry);
	return entry;
}
// vif.h UNPACK of the decompression header (size bytes after the tag) to VU address 0xb3; returns the qword count
static uint32_t tscUnpackHeader(uint8 *entry, uint32_t size) {
	uint32_t count = size >> 4;
	tscW32(entry, 8, 0);
	tscW32(entry, 0xc, 0x6c0040b3u | ((count != 0x100 ? count : 0u) << 16));
	return count;
}
// MSCAL 0x139 + FLUSH after the header
static void tscFooter(uint8 *footer) {
	tscW32(footer, 8, 0x10000000);
	tscW32(footer, 0, 0x14000139);
	tscW32(footer, 0xc, 0);
	tscW32(footer, 4, 0);
}
static inline uint32_t tscLoadAddr(struct Texture *self, unsigned int i) { return tscPrivate(self)->loadAddr[i]; }
static inline uint32_t tscFinalAddr(struct Texture *self, unsigned int i) { return tscPrivate(self)->finalAddr[i]; }
static inline uint32_t tscLoadSize(struct Texture *self, unsigned int i) { return tscPrivate(self)->loadSize[i]; }
// TEX0 / MIPTBP pairs of the uncompressed mip levels (addVQ4 / addHY2): level k uses finalAddr[k-1] for TEX0
static void tscMipLevels(struct Texture *self, uint8 *out, uint32_t vram6, uint32_t vram11) {
	unsigned int numMipmaps = self->numPixmapsAndNumMipmaps_m >> 4;
	unsigned int w = self->widthInPixels_m;
	for (unsigned int k = 1; k <= numMipmaps; k++, out += 0x10) {
		uint32_t prev = k - 1;
		uint8 twAndTh = self->_anon10.twAndTh_m;
		uint64 tex0 = tscSx((tscFinalAddr(self, prev) << 5) + vram6) | ((uint64)(uint32_t)tscMaxW(1, (int32_t)(w >> 6)) << 14)
			| (tscSx((twAndTh & 0xf) - prev) << 26) | (tscSx((uint32_t)(twAndTh >> 4) - prev) << 30)
			| (1ull << 34) | (1ull << 35) | (1ull << 61);
		uint64 tbw = (uint64)(uint32_t)tscMaxW(1, (int32_t)(w >> 7)) << 16;
		w >>= 1;
		tscW64(out, 0, tex0);
		tscW64(out, 8, tscSx(vram11 + tscFinalAddr(self, k)) | tbw);
	}
}
// add32Bit / addPAL8 / addPAL4: every level uploaded as is (palettised: which + 1, CLUT first)
static struct DmaEntry *tscAddSimple(struct Texture *self, struct DmaBuffer *buffer, struct DmaEntry *geometryEntry,
		unsigned int chain, unsigned int vramAddress, struct Substance *substance, unsigned int shiny, unsigned int tfx,
		unsigned int tcc, unsigned int kind) {
	struct AddPixmapInfo pixmapInfo[5];
	unsigned int numMipmaps = self->numPixmapsAndNumMipmaps_m >> 4;
	uint8 bin = substance->bin_m;
	unsigned int numRegs = tscNumRegs(self);
	unsigned int width = self->widthInPixels_m;
	unsigned int height = self->heightInPixels_m;
	for (unsigned int i = 0; i < numMipmaps + 1; i++) {
		if (kind == 32) {
			tscInfo(&pixmapInfo[i], i, tscLoadAddr(self, i) * 0x800 + vramAddress, 3, width, height, tscLoadSize(self, i));
			width >>= 1;
			height >>= 1;
		} else if ((self->flags_m & 1) != 0) {   // stored at its own pixel size
			tscInfo(&pixmapInfo[i], i + 1, tscLoadAddr(self, i) * 0x800 + vramAddress, kind == 8 ? 1 : 0, width, height, tscLoadSize(self, i));
			width >>= 1;
			height >>= 1;
		} else {                                // swizzled into 32-bit
			width >>= 1;
			height >>= 1;
			tscInfo(&pixmapInfo[i], i + 1, tscLoadAddr(self, i) * 0x800 + vramAddress, kind == 8 ? 3 : 2, width, height, tscLoadSize(self, i));
		}
	}
	uint8 *entry = tscOpenEntry(buffer, geometryEntry, numRegs + 8);
	self->addPixmaps(buffer, chain, numMipmaps + 1, pixmapInfo, geometryEntry);
	uint32_t size = numRegs * 16 + 0x70;
	uint32_t count = tscUnpackHeader(entry, size);
	self->fillDecompressHeader((struct DecompressHeader *)(entry + 0x10), bin, shiny);
	tscFooter(entry + 0x10 + size);
	struct DecompressTexture *texture = (struct DecompressTexture *)(entry + 0x50);
	uint8 *finalAddr = tscPrivate(self)->finalAddr;
	if (kind == 32) self->fillDecompressTexture32(texture, finalAddr, vramAddress, substance, tfx, tcc);
	else if (kind == 8) self->fillDecompressTexture8(texture, finalAddr, vramAddress, substance, tfx, tcc);
	else self->fillDecompressTexture4(texture, finalAddr, vramAddress, substance, tfx, tcc);
	self->copyRegisters((union A_D *)(entry + 0x80));
	tscW32(entry, 0x40, numRegs);                       // gifPacketLength
	tscW32(entry, 0x44, count - (numRegs - 0xb3));      // gifPacketAddr
	return (struct DmaEntry *)entry;
}
// ALPHA register setting matching (value & 0xcf) == blend among the first texture's register settings
static bool tscHasAlphaSetting(struct Substance *substance, uint64 blend) {
	struct Texture *texture = tscFirstTexture(substance);
	unsigned int numSettings = texture->compressionTypeAndNumRegisterSettings_m >> 4;
	struct RegisterSetting *setting = dpl_ptr32<struct RegisterSetting>(texture->_anon20.firstRegisterSetting_m);
	for (unsigned int i = 0; i < numSettings; i++, setting++) {
		if (setting->registerNumber_m == 0x42 && (setting->registerValue_m & 0xcf) == blend) return true;
	}
	return false;
}
// cvt.w.s: truncate toward zero, saturate out of range
static int32_t tscCvtW(float f) {
	if (f >= 2147483648.0f) return 0x7fffffff;
	if (f <= -2147483648.0f) return (int32_t)0x80000000u;
	if (f != f) return 0x7fffffff;
	return (int32_t)f;
}
// div: no trap on zero (HI = dividend); INT_MIN / -1 keeps HI = 0
static int32_t tscRem(int32_t a, int32_t b) {
	if (b == 0) return a;
	if (b == -1) return 0;
	return a % b;
}

// 0x319f48 initRealBinNumbers
void initRealBinNumbers() {
	// every game bin maps to bin 13 unless listed; entries are (bin*2 = real bin, bin*2+1 = alternative)
	static const struct { uint8 index; uint8 value; } realBins[] = {
		{0, 0x1}, {1, 0x1}, {2, 0x2}, {3, 0x2}, {4, 0x3}, {5, 0x4}, {6, 0x9}, {7, 0xb},
		{8, 0xd}, {9, 0x10}, {10, 0xe}, {11, 0x13}, {12, 0x16}, {13, 0x17}, {14, 0x31}, {15, 0x32},
		{16, 0x34}, {17, 0x35}, {18, 0x4b}, {19, 0x4b}, {20, 0x49}, {21, 0x49}, {22, 0x4d}, {23, 0x4d},
		{24, 0x37}, {25, 0x37}, {26, 0x38}, {27, 0x38}, {28, 0x39}, {29, 0x39}, {30, 0x3a}, {31, 0x3a},
		{32, 0x3b}, {33, 0x3b}, {34, 0x3c}, {35, 0x3c}, {36, 0x3d}, {37, 0x3d}, {38, 0x3e}, {39, 0x3e},
		{40, 0x1d}, {41, 0x1d}, {42, 0x19}, {43, 0x19}, {44, 0x11}, {45, 0x12}, {46, 0x14}, {47, 0x15},
		{48, 0x6}, {49, 0x6}, {50, 0x1f}, {51, 0x1f}, {52, 0x1c}, {53, 0x1c}, {54, 0x1a}, {55, 0x1a},
		{56, 0x3f}, {57, 0x3f}, {58, 0x40}, {59, 0x40}, {60, 0x27}, {61, 0x27}, {62, 0x41}, {63, 0x41},
		{64, 0x42}, {65, 0x42}, {66, 0x20}, {67, 0x21}, {68, 0x2e}, {69, 0x2e}, {70, 0xc}, {71, 0xc},
		{72, 0x4f}, {73, 0x4f}, {74, 0x1e}, {75, 0x1e}, {78, 0x18}, {79, 0x18}, {80, 0x46}, {81, 0x46},
		{82, 0x4a}, {83, 0x4a}, {84, 0x4c}, {85, 0x4c}, {86, 0x4e}, {87, 0x4e}, {88, 0x43}, {89, 0x43},
		{90, 0x44}, {91, 0x44}, {92, 0x45}, {93, 0x45}, {94, 0x36}, {95, 0x36}, {96, 0x2a}, {97, 0x2a},
		{98, 0x50}, {99, 0x50}, {100, 0x51}, {101, 0x51}, {102, 0x52}, {103, 0x52}, {104, 0x53}, {105, 0x53},
		{106, 0x54}, {107, 0x54}, {108, 0x55}, {109, 0x55}, {110, 0x56}, {111, 0x56}, {112, 0x57}, {113, 0x57},
		{114, 0x5}, {115, 0x5}, {116, 0x6}, {117, 0x6}, {118, 0x2c}, {119, 0x2c}, {120, 0x47}, {121, 0x47},
		{122, 0x48}, {123, 0x48}, {124, 0x29}, {125, 0x29}, {126, 0x2b}, {127, 0x2b},
	};
	// per-bin property flags (bit 0 half DIMX/no dither, bit 4 no DIMX, ...); unlisted bins are 0
	static const struct { uint8 index; uint16 value; } properties[] = {
		{1, 0x28}, {2, 0x8}, {3, 0x68}, {4, 0xe9}, {5, 0xe9}, {6, 0x41}, {9, 0x40}, {11, 0xc1},
		{12, 0x41}, {13, 0x40}, {14, 0x40}, {15, 0x40}, {16, 0x81}, {17, 0x40}, {18, 0x81}, {19, 0x81},
		{20, 0x40}, {21, 0xc1}, {22, 0x40}, {23, 0xc1}, {24, 0x51}, {25, 0x1}, {26, 0x41}, {27, 0x41},
		{28, 0x41}, {29, 0x1}, {30, 0x41}, {31, 0xc1}, {32, 0x2}, {33, 0x83}, {37, 0x81}, {39, 0x51},
		{41, 0x81}, {42, 0x181}, {43, 0x81}, {44, 0x81}, {46, 0x50}, {49, 0x12}, {50, 0x13}, {52, 0x10},
		{53, 0x11}, {54, 0x59}, {55, 0x59}, {56, 0x18}, {57, 0x18}, {58, 0x18}, {59, 0x18}, {60, 0x18},
		{61, 0x18}, {62, 0x59}, {63, 0x59}, {64, 0x18}, {65, 0x59}, {66, 0x59}, {67, 0x59}, {68, 0x59},
		{69, 0x59}, {70, 0x19}, {71, 0x59}, {72, 0x59}, {73, 0x19}, {74, 0x19}, {75, 0x19}, {76, 0x19},
		{77, 0x19}, {78, 0x19}, {79, 0x19}, {80, 0x59}, {81, 0x59}, {82, 0x59}, {83, 0x59}, {84, 0x59},
		{85, 0x59}, {86, 0x59}, {87, 0x59},
	};
	for (unsigned int i = 0; i < 256; i++) realBinNumber_g[i] = 0xd;
	for (unsigned int i = 0; i < sizeof(realBins) / sizeof(realBins[0]); i++) realBinNumber_g[realBins[i].index] = realBins[i].value;
	for (unsigned int i = 0; i < 91; i++) binProperties_g[i] = 0;
	for (unsigned int i = 0; i < sizeof(properties) / sizeof(properties[0]); i++) binProperties_g[properties[i].index] = properties[i].value;
}

// 0x31a530 initExtraRegisters
void initExtraRegisters() {
	extraRegistersData_g[0] = nullptr;
	extraRegistersCount_g[0] = 0;
	skyRegister._anon0.data = 0x51001;
	skyRegister._anon0.addr = 0x47;
	extraRegistersData_g[1] = &skyRegister;
	extraRegistersCount_g[1] = 1;
	specularRegisters[0]._anon0.data = 0x8000000064ull;
	specularRegisters[0]._anon0.addr = 0x42;
	specularRegisters[1]._anon0.data = 0x50000;
	specularRegisters[1]._anon0.addr = 0x47;
	extraRegistersData_g[2] = specularRegisters;
	extraRegistersCount_g[2] = 2;
	carARegister._anon0.data = 0x5120d;
	carARegister._anon0.addr = 0x47;
	extraRegistersData_g[3] = &carARegister;
	extraRegistersCount_g[3] = 1;
	carANoZRegister._anon0.data = 0x51001;
	carANoZRegister._anon0.addr = 0x47;
	extraRegistersData_g[4] = &carANoZRegister;
	extraRegistersCount_g[4] = 1;
	carRegister._anon0.data = 9;
	carRegister._anon0.addr = 0x42;
	extraRegistersData_g[5] = &carRegister;
	extraRegistersCount_g[5] = 1;
	lowPolyRegister._anon0.data = 0x5360d;
	lowPolyRegister._anon0.addr = 0x47;
	extraRegistersData_g[6] = &lowPolyRegister;
	extraRegistersCount_g[6] = 1;
	treeShadowRegister._anon0.data = 0x51001;
	treeShadowRegister._anon0.addr = 0x47;
	extraRegistersData_g[7] = &treeShadowRegister;
	extraRegistersCount_g[7] = 1;
	lightPoolRegister._anon0.data = 0x51001;
	lightPoolRegister._anon0.addr = 0x47;
	extraRegistersData_g[8] = &lightPoolRegister;
	extraRegistersCount_g[8] = 1;
	treeRegister._anon0.data = 0x5360d;
	treeRegister._anon0.addr = 0x47;
	extraRegistersData_g[9] = &treeRegister;
	extraRegistersCount_g[9] = 1;
	binaryAlphaRegisters[0]._anon0.data = 0x2a;
	binaryAlphaRegisters[0]._anon0.addr = 0x42;
	binaryAlphaRegisters[1]._anon0.data = 0x5040d;
	binaryAlphaRegisters[1]._anon0.addr = 0x47;
	extraRegistersData_g[10] = binaryAlphaRegisters;
	extraRegistersCount_g[10] = 2;
	mapMaskRegisters[0]._anon0.data = 0x8000000060ull;
	mapMaskRegisters[0]._anon0.addr = 0x42;
	mapMaskRegisters[1]._anon0.data = 0x31001;
	mapMaskRegisters[1]._anon0.addr = 0x47;
	extraRegistersData_g[11] = mapMaskRegisters;
	extraRegistersCount_g[11] = 2;
	mapRegister._anon0.data = 0x3f001;
	mapRegister._anon0.addr = 0x47;
	extraRegistersData_g[12] = &mapRegister;
	extraRegistersCount_g[12] = 1;
	headlightRegisters[0]._anon0.data = 0x3d001;
	headlightRegisters[0]._anon0.addr = 0x47;
	extraRegistersData_g[13] = headlightRegisters;
	extraRegistersCount_g[13] = 1;
}

// 0x31a790 Texture::initPrivateData
void Texture::initPrivateData() {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int w;
	// unsigned int h;
	// unsigned int numMipmaps;
	// unsigned int addr;
	// unsigned int finalSizeInPages;
	// int b;
	// int result;
	// unsigned int i;
	// unsigned int width;
	// unsigned int height;
	// int widthInPixels;
	// int heightInPixels;
	// unsigned int numCompressedMipmaps;
	// unsigned int widthInPages;
	// unsigned int heightInPages;
	// unsigned int endOfBase;
	// int a;
	// unsigned int result;
	if (this->k_m == 0) this->k_m = 0xfc5;
	// mip levels that stay compressed: halve while both sides are > 16, at most 3 times
	unsigned int w = this->widthInPixels_m;
	unsigned int h = this->heightInPixels_m;
	int32_t numCompressedMipmaps = 0;
	if (w >= 0x11 && h >= 0x11) {
		w >>= 1;
		for (;;) {
			numCompressedMipmaps++;
			bool wSmall = w < 0x11;
			h >>= 1;
			if (wSmall || h < 0x11 || numCompressedMipmaps >= 3) break;
			w >>= 1;
		}
	}
	uint8 b8 = this->numPixmapsAndNumMipmaps_m;
	this->numPixmapsAndNumMipmaps_m = (uint8)((b8 & 0xf) | (tscMinW((int32_t)(b8 >> 4), numCompressedMipmaps) << 4));
	for (unsigned int i = 0; i < 5; i++) {
		tscPrivate(this)->loadAddr[i] = 0;
		tscPrivate(this)->finalAddr[i] = 0;
		tscPrivate(this)->loadSize[i] = 0;
	}
	int32_t addr = 0;
	int32_t endOfBase = 0;
	switch (this->compressionTypeAndNumRegisterSettings_m & 0xf) {
	case 0: {   // 32-bit: every level loaded where it ends up
		unsigned int n4 = this->numPixmapsAndNumMipmaps_m & 0xf;
		this->numPixmapsAndNumMipmaps_m = (uint8)(n4 | ((uint32_t)tscMinW((int32_t)(this->numPixmapsAndNumMipmaps_m >> 4), (int32_t)n4 - 1) << 4));
		unsigned int width = this->widthInPixels_m, height = this->heightInPixels_m;
		for (unsigned int i = 0; i < (unsigned int)(this->numPixmapsAndNumMipmaps_m >> 4) + 1; i++) {
			uint32_t size = height * width;
			tscPrivate(this)->loadAddr[i] = (uint8)addr;
			tscPrivate(this)->finalAddr[i] = (uint8)addr;
			int32_t pages = tscPages(width, 0x3f, 64) * tscPages(height, 0x1f, 32);
			width >>= 1;
			height >>= 1;
			tscPrivate(this)->loadSize[i] = (uint16)(size >> 2);
			addr += pages;
			endOfBase = addr;
		}
		break;
	}
	case 1:     // PAL8 / PAL4: levels, then the CLUT page
	case 2: {
		bool pal8 = (this->compressionTypeAndNumRegisterSettings_m & 0xf) == 1;
		unsigned int n4 = this->numPixmapsAndNumMipmaps_m & 0xf;
		this->numPixmapsAndNumMipmaps_m = (uint8)(n4 | ((uint32_t)tscMinW((int32_t)(this->numPixmapsAndNumMipmaps_m >> 4), (int32_t)n4 - 2) << 4));
		unsigned int width = this->widthInPixels_m, height = this->heightInPixels_m;
		for (unsigned int i = 0; i < (unsigned int)(this->numPixmapsAndNumMipmaps_m >> 4) + 1; i++) {
			uint32_t size = width * (height << (pal8 ? 3 : 2));
			tscPrivate(this)->loadAddr[i] = (uint8)addr;
			tscPrivate(this)->finalAddr[i] = (uint8)addr;
			int32_t pages = tscPages(width, 0x7f, 128) * (pal8 ? tscPages(height, 0x3f, 64) : tscPages(height, 0x7f, 128));
			width >>= 1;
			height >>= 1;
			tscPrivate(this)->loadSize[i] = (uint16)(size >> 7);
			addr += pages;
		}
		endOfBase = addr + 2;
		tscPrivate(this)->loadAddr[4] = (uint8)addr;
		tscPrivate(this)->finalAddr[4] = (uint8)addr;
		addr = endOfBase;
		tscPrivate(this)->loadSize[4] = pal8 ? 0x40 : 4;
		break;
	}
	case 3: {   // VQ2: final levels, CLUT, then the compressed levels' load areas
		unsigned int n4 = this->numPixmapsAndNumMipmaps_m & 0xf;
		int32_t numMipmaps = tscMinW((int32_t)(this->numPixmapsAndNumMipmaps_m >> 4), (int32_t)n4 - 3);
		uint32_t numLevels = (uint32_t)numMipmaps + 1;
		this->numPixmapsAndNumMipmaps_m = (uint8)(n4 | ((uint32_t)numMipmaps << 4));
		unsigned int width = this->widthInPixels_m, height = this->heightInPixels_m;
		for (uint32_t i = 0; i < numLevels; i++) {
			int32_t pages = tscPages(width, 0x7f, 128) * tscPages(height, 0x3f, 64);
			width >>= 1;
			height >>= 1;
			tscPrivate(this)->finalAddr[i] = (uint8)addr;
			addr += pages;
		}
		endOfBase = addr + 2;
		tscPrivate(this)->loadAddr[4] = (uint8)addr;
		tscPrivate(this)->finalAddr[4] = (uint8)addr;
		addr = endOfBase;
		tscPrivate(this)->loadSize[4] = 0x40;
		uint32_t numCompressed = this->numCompressedMipmapsAndExtraRegisterIndex_m & 3;
		width = this->widthInPixels_m;
		height = this->heightInPixels_m;
		for (uint32_t j = 0; j < numCompressed + 1; j++) {
			unsigned int halfWidth = width >> 1;
			uint32_t size = width * (height << 1);
			height >>= 1;
			tscPrivate(this)->loadAddr[j] = (uint8)addr;
			int32_t pages = tscPages(halfWidth, 0x7f, 128) * tscPages(height, 0x3f, 64);
			tscPrivate(this)->loadSize[j] = (uint16)(size >> 7);
			width = halfWidth;
			addr += pages;
		}
		for (uint32_t i = numCompressed + 1; i < numLevels; i++) {
			uint32_t size = width * (height << 3);
			tscPrivate(this)->loadAddr[i] = (uint8)addr;
			int32_t pages = tscPages(width, 0x7f, 128) * tscPages(height, 0x3f, 64);
			tscPrivate(this)->loadSize[i] = (uint16)(size >> 7);
			width >>= 1;
			height >>= 1;
			addr += pages;
		}
		break;
	}
	case 4:     // VQ4 / HY2 / VQ4f: final levels, then the decompression work areas
	case 5:
	case 6: {
		bool vq4 = (this->compressionTypeAndNumRegisterSettings_m & 0xf) == 4;
		unsigned int width = this->widthInPixels_m, height = this->heightInPixels_m;
		int32_t base = tscPages(width, 0x3f, 64) * tscPages(height, 0x1f, 32);
		for (uint32_t i = 0; i < (uint32_t)numCompressedMipmaps + 1; i++) {
			int32_t pages = tscPages(width, 0x3f, 64) * tscPages(height, 0x1f, 32);
			width >>= 1;
			height >>= 1;
			tscPrivate(this)->finalAddr[i] = (uint8)addr;
			addr += pages;
		}
		endOfBase = addr;
		unsigned int W = this->widthInPixels_m, H = this->heightInPixels_m;
		int32_t a;
		if (vq4) {
			tscPrivate(this)->loadAddr[0] = 0;
			tscPrivate(this)->loadSize[0] = (uint16)((W * (H << 2)) >> 7);
			a = tscPages(W, 0x7f, 128) * tscPages(H >> 1, 0x3f, 64);
			a = tscMaxW(a, base);
			tscPrivate(this)->loadAddr[2] = (uint8)a;
			tscPrivate(this)->loadSize[2] = (uint16)((W * (H << 3)) >> 7);
			a = tscPages(W << 1, 0x7f, 128) * tscPages(H, 0x3f, 64) + a;
		} else {
			tscPrivate(this)->loadAddr[1] = (uint8)base;
			tscPrivate(this)->loadSize[1] = (uint16)((W * (H << 1)) >> 7);
			a = tscPages(W >> 1, 0x7f, 128) * tscPages(H >> 1, 0x3f, 64) + base;
			tscPrivate(this)->loadAddr[0] = (uint8)a;
			a = tscMaxW(a, base);
			tscPrivate(this)->loadSize[0] = (uint16)(((W >> 2) * ((H >> 2) << 3)) >> 7);
			tscPrivate(this)->loadAddr[2] = (uint8)a;
			tscPrivate(this)->loadSize[2] = (uint16)((W * (H << 3)) >> 7);
			a = tscPages(W, 0x7f, 128) * tscPages(H, 0x3f, 64) + a;
		}
		a = tscMaxW(a, endOfBase);
		tscPrivate(this)->loadAddr[3] = (uint8)a;
		tscPrivate(this)->finalAddr[4] = (uint8)a;
		addr = a + 1;
		tscPrivate(this)->loadSize[3] = 0x40;
		break;
	}
	case 7: {   // HY4-style single level
		unsigned int W = this->widthInPixels_m, H = this->heightInPixels_m;
		this->numPixmapsAndNumMipmaps_m = (uint8)(this->numPixmapsAndNumMipmaps_m & 0xf);
		this->numCompressedMipmapsAndExtraRegisterIndex_m = (uint8)(this->numCompressedMipmapsAndExtraRegisterIndex_m & 0xfc);
		tscPrivate(this)->finalAddr[0] = (uint8)addr;
		int32_t a = tscPages(W, 0x7f, 128) * tscPages(H, 0x3f, 64);
		tscPrivate(this)->loadAddr[0] = (uint8)a;
		int32_t b = tscPages(W >> 2, 0x3f, 64) * tscPages(H, 0x3f, 64);
		tscPrivate(this)->loadSize[0] = (uint16)((int32_t)(W * (H << 2)) / 128);
		addr = b + a;
		tscPrivate(this)->loadAddr[1] = (uint8)addr;
		addr += 1;
		endOfBase = addr + 2;
		tscPrivate(this)->loadSize[1] = 1;
		tscPrivate(this)->loadAddr[4] = (uint8)addr;
		tscPrivate(this)->finalAddr[4] = (uint8)addr;
		addr = endOfBase;
		tscPrivate(this)->loadSize[4] = 0x40;
		break;
	}
	default:
		break;
	}
	// twAndTh = log2 width | log2 height << 4 (plzcw), numCompressedMipmaps clamped to numMipmaps, VRAM pages
	int32_t log2w = 30 - tscPlzcw(this->widthInPixels_m);
	int32_t log2h = 30 - tscPlzcw(this->heightInPixels_m);
	uint8 twAndTh = (uint8)((log2w & 0xf) | ((log2h & 0xff) << 4));
	int32_t compressed = tscMinW((int32_t)(this->numCompressedMipmapsAndExtraRegisterIndex_m & 3), (int32_t)(this->numPixmapsAndNumMipmaps_m >> 4));
	uint8 extra = (uint8)((this->numCompressedMipmapsAndExtraRegisterIndex_m & 0xfc) | compressed);
	this->_anon10.twAndTh_m = twAndTh;
	this->numCompressedMipmapsAndExtraRegisterIndex_m = extra;
	this->_anon11.vramSizeInPages_m = (uint8)tscMaxW(addr, endOfBase);
}

// 0x31b260 initPixmapLoadSetupCommons
void initPixmapLoadSetupCommons() {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int format;
	// unsigned int bitsPerPixel;
	// unsigned int widthLog2;
	// unsigned int heightLog2;
	// unsigned int width;
	// unsigned int height;
	// unsigned int sizeInQW;
	// struct PixmapLoadSetupCommon *pixmapLoadSetup;
	// int rrw;
	// int rrh;
	// uint64 low;
	// unsigned int nloop;
	// uint64 tag;
	// one prebuilt upload header per (pixel size 4<<psm bits, width 1<<w, height 1<<h);
	// index = psm + 4*w + 36*h. The DMA tags' next words are left alone.
	for (unsigned int psm = 0; psm < 4; psm++) {
		unsigned int bitsPerPixel = 4u << psm;
		for (unsigned int w = 0; w < 10; w++) {
			unsigned int width = 1u << w;
			for (unsigned int h = 0; h < 10; h++) {
				unsigned int height = 1u << h;
				unsigned int index = psm + w * 4 + h * 0x24;
				// PS2: indices reach 363 in a 324-entry array; the last 40 entries overwrite the global that
				// follows (headLightGeometry_g, initialised later). Not reproducible on PC: skipped.
				if (index >= sizeof(pixmapLoadSetupCommons_g) / sizeof(pixmapLoadSetupCommons_g[0])) continue;
				struct PixmapLoadSetupCommon &common = pixmapLoadSetupCommons_g[index];
				common.ret.p[1] = 0;
				common.cnt.qwc = 3;
				common.cnt.id = 0x10;
				common.cnt.p[0] = 0;
				common.trxreg._anon0.data = (uint64)width | ((uint64)height << 32);
				common.trxreg._anon0.addr = 0x52;
				common.cnt.p[1] = 0x50000003;
				common.trxdir._anon0.data = 0;
				common.trxdir._anon0.addr = 0x53;
				common.ret.qwc = 0;
				common.ret.id = 0x60;
				common.ret.p[0] = 0;
				uint32_t qwords = (width * height * bitsPerPixel) >> 7;
				common.loadGiftag = (uint128)((uint64)qwords | 0x8000 | 0x0800000000000000ull);
			}
		}
	}
}

// 0x31b3c0 Texture::addPixmaps
struct DmaEntry *Texture::addPixmaps(struct DmaBuffer *buffer, unsigned int chain, unsigned int num, struct AddPixmapInfo *info, struct DmaEntry *prevEntry) {
	// locals in the PS2 build (incl. inlined callees):
	// struct PixmapLoader *pixmapLoadSetup;
	// uint32 gsTransferFormats;
	// struct DmaBuffer *buffer;
	// struct DmaEntry *prev;
	// unsigned int dataSizeInQW;
	// struct DmaEntry *thisEntry;
	// struct DmaEntry *link;
	// struct DmaEntry *result;
	// struct DmaEntry *nextEntry;
	// unsigned int i;
	// unsigned int format;
	// unsigned int x;
	// unsigned int result;
	// uint64 tag;
	// uint64 low;
	// int result;
	// unsigned int which;
	// unsigned int size;
	(void)chain;
	// dma.h addDmaNext (inlined): a NEXT entry of num*4+1 qwords spliced after prevEntry
	uint8 *entry = (uint8 *)buffer->firstEmpty;
	buffer->firstEmpty = (u_long128 *)(entry + (num * 4 + 1) * 16 + 0x10);
	tscW16(entry, 0, (uint16)(num * 4 + 1));
	entry[3] = 0x20;
	uint8 *link = (uint8 *)prevEntry;
	uint8 linkId = link[3];
	unsigned int offset = linkId & 0x10;
	if ((linkId & 0x40) != 0) offset = (offset + tscR16(link, 0)) & 0xff;
	uint32_t nextEntry = tscR32(link + offset, 4);
	dpl_store32(link + offset + 4, entry);
	tscW32(entry, 4, nextEntry);
	tscW32(entry, 8, 0);
	tscW32(entry, 0xc, 0);
	// the tag moves to the end of the packet (qwc 0, p 0); the head becomes a CNT with qwc 0
	uint8 *end = entry + 0x10 + num * 0x40;
	uint8 tag[16];
	memcpy(tag, entry, 16);
	memcpy(end, tag, 16);
	tscW32(end, 0xc, 0);
	tscW16(end, 0, 0);
	tscW32(end, 8, 0);
	entry[3] = 0x10;
	tscW16(entry, 0, 0);
	uint8 *cursor = entry + 0x10;
	for (unsigned int i = 0; i < num; i++, info++, cursor += 0x40) {
		int32_t log2h = 30 - tscPlzcw(info->transferHeight);
		int32_t log2w = 30 - tscPlzcw(info->transferWidth);
		uint32_t index = info->transferFormat + (uint32_t)((log2w + log2h * 9) * 4);
		// CALL tag into the prebuilt upload header, BITBLTBUF giftag
		tscW16(cursor, 0, 2);
		cursor[3] = 0x50;
		tscW32(cursor, 8, 0);
		tscW32(cursor, 0xc, 0x50000002);
		tscW32(cursor, 0x10, 3);
		tscW32(cursor, 0x14, 0x10000000);
		tscW32(cursor, 0x18, 0xe);
		tscW32(cursor, 0x1c, 0);
		tscW32(cursor, 4, dpl_word32(pixmapLoadSetupCommons_g) + index * (uint32_t)sizeof(struct PixmapLoadSetupCommon));
		// BITBLTBUF: DBP = vram >> 6, DBW = max(1, width >> 6), DPSM from the 0x21314 byte table
		int32_t tbw = tscMaxW(1, (int32_t)(info->transferWidth >> 6));
		uint32_t psm = (uint32_t)(0x21314 >> ((info->transferFormat << 3) & 0x1f));
		uint64 bitbltbuf = ((uint64)(info->vramAddress >> 6) << 32) | ((uint64)(uint32_t)tbw << 48) | ((uint64)psm << 56);
		tscW32(cursor, 0x20, (uint32_t)bitbltbuf);
		tscW32(cursor, 0x24, (uint32_t)(bitbltbuf >> 32));
		tscW32(cursor, 0x28, 0x50);
		tscW32(cursor, 0x2c, 0);
		// REF tag to the pixmap data
		cursor[0x33] = 0x30;
		tscW16(cursor, 0x30, (uint16)info->sizeInQW);
		uint32_t pixmap = this->_anon28.pixmap_m[info->which];
		tscW32(cursor, 0x38, 0);
		tscW32(cursor, 0x34, pixmap);
		tscW32(cursor, 0x3c, info->sizeInQW | 0x50000000);
	}
	return (struct DmaEntry *)entry;
}


// Texture::fillDecompressTexture32/8/4 share one body; the palettised forms use a minimum buffer width of 2,
// their PSM and a CLUT (CBP from vramAddress[4], CLD = 1).
static void tscFillDecompressTexture(struct Texture *self, struct DecompressTexture *texture, uint8 *vramAddress,
		unsigned int baseVramAddress, struct Substance *substance, unsigned int tfx, unsigned int tcc,
		int32_t minWidth, uint64 psmBits, bool palettised) {
	uint16 kBias = (uint16)k_bias_g;
	unsigned int width = self->widthInPixels_m;
	unsigned int numMipmaps = self->numPixmapsAndNumMipmaps_m >> 4;
	texture->numMipmaps = numMipmaps;
	int32_t tbw1 = (int32_t)(width >> 7), tbw2 = (int32_t)(width >> 8), tbw3 = (int32_t)(width >> 9);
	int32_t tbw0 = (int32_t)(width >> 6);
	tbw1 = tbw1 > minWidth ? tbw1 : minWidth; // pmaxw
	tbw2 = tbw2 > minWidth ? tbw2 : minWidth;
	tbw3 = tbw3 > minWidth ? tbw3 : minWidth;
	tbw0 = tbw0 > minWidth ? tbw0 : minWidth;
	texture->width = self->widthInPixels_m;
	texture->height = self->heightInPixels_m;
	texture->compression = self->compressionTypeAndNumRegisterSettings_m & 0xf;
	uint16 k = (uint16)(self->k_m + kBias);
	uint64 tbp1 = (uint32_t)(baseVramAddress + ((unsigned int)vramAddress[1] << 11)) >> 6;
	uint64 tbp2 = (uint32_t)(baseVramAddress + ((unsigned int)vramAddress[2] << 11)) >> 6;
	uint64 tbp3 = (uint32_t)(baseVramAddress + ((unsigned int)vramAddress[3] << 11)) >> 6;
	texture->miptbp1 = tbp1 | ((uint64)tbw1 << 14) | (tbp2 << 20) | ((uint64)tbw2 << 34) | (tbp3 << 40)
		| ((uint64)tbw3 << 54);
	uint64 tbp0 = (uint32_t)(baseVramAddress + ((unsigned int)vramAddress[0] << 11)) >> 6;
	uint8 twAndTh = self->_anon10.twAndTh_m;
	uint64 tex0 = tbp0 | ((uint64)tbw0 << 14) | psmBits | ((uint64)(twAndTh & 0xf) << 26) | ((uint64)(twAndTh >> 4) << 30)
		| ((uint64)(int64_t)(int32_t)tcc << 34) | ((uint64)(int64_t)(int32_t)tfx << 35);
	if (palettised) {
		uint64 cbp = (uint32_t)(baseVramAddress + ((unsigned int)vramAddress[4] << 11)) >> 6;
		tex0 |= (cbp << 37) | 0x2000000000000000ull;
	}
	texture->tex0 = tex0;
	uint64 tex1 = (uint64)numMipmaps << 2;
	if (enableTrilinear_g) tex1 |= 0x160;
	else if ((substance->substanceType_m & 0x10) == 0) tex1 |= 0x120;
	texture->tex1 = tex1 | ((uint64)k << 32);
	dpl_ptr32<struct Texture>(dpl_ptr32<struct TextureReference>(substance->_anon8.firstTextureReference_m)->_anon0.texture_m)->uid_m = texture->tex0;
}

// 0x31b5e8 Texture::fillDecompressTexture32
void Texture::fillDecompressTexture32(struct DecompressTexture *texture, uint8 *vramAddress, unsigned int baseVramAddress, struct Substance *substance, unsigned int tfx, unsigned int tcc) {
	// locals in the PS2 build (incl. inlined callees):
	// uint16 k;
	// int result;
	// int k;
	// uint64 value;
	tscFillDecompressTexture(this, texture, vramAddress, baseVramAddress, substance, tfx, tcc, 1, 0, false);
}

// 0x31b758 Texture::fillDecompressTexture8
void Texture::fillDecompressTexture8(struct DecompressTexture *texture, uint8 *vramAddress, unsigned int baseVramAddress, struct Substance *substance, unsigned int tfx, unsigned int tcc) {
	// locals in the PS2 build (incl. inlined callees):
	// uint16 k;
	// int result;
	// int k;
	// uint64 value;
	tscFillDecompressTexture(this, texture, vramAddress, baseVramAddress, substance, tfx, tcc, 2, 0x1300000, true);
}

// 0x31b910 Texture::fillDecompressTexture4
void Texture::fillDecompressTexture4(struct DecompressTexture *texture, uint8 *vramAddress, unsigned int baseVramAddress, struct Substance *substance, unsigned int tfx, unsigned int tcc) {
	// locals in the PS2 build (incl. inlined callees):
	// uint16 k;
	// int result;
	// int k;
	// uint64 value;
	tscFillDecompressTexture(this, texture, vramAddress, baseVramAddress, substance, tfx, tcc, 2, 0x1400000, true);
}

// 0x31bac8 Texture::fillDecompressHeader
void Texture::fillDecompressHeader(struct DecompressHeader *header, uint8 bin, unsigned int shiny) {
	// locals in the PS2 build (incl. inlined callees):
	// uint64 prim;
	// uint8 properties;
	// unsigned int aaMethod;
	// bool lineAA;
	header->type = 0;
	header->numTextures = 1;
	uint8 properties = (uint8)binProperties_g[bin];   // low byte
	unsigned int aaMethod = (properties & 0x40) != 0 ? 0 : 2;
	uint32 tme = 0x5c;
	bool lineAA = false;
	if ((properties & 1) == 0) {
		if ((properties & 4) == 0) {
			if (aaMethod == 2) tme = 0xdc;
		} else {
			if (aaMethod == 2) lineAA = true;
		}
	}
	if ((properties & 0x40) != 0) lineAA = false;
	header->tme = tme;
	uint8 index = (uint8)(bin - 7);
	if (index >= 0x20 || bin == 0x25) {
		header->numSubstancePasses = 1;
		header->pass1Packet = 0x3c;
		header->pass1Type = 0;
	} else if (shiny < 6) {
		switch (shiny) {
		case 0:
		case 3:
			header->numSubstancePasses = index < 0x20 ? 2 : 1;
			header->pass1Packet = 0x3c;
			header->pass2Type = 1;
			header->pass2Packet = 0x40;
			header->pass1Type = 0;
			break;
		case 1:
			header->numSubstancePasses = 4;
			header->pass1Type = 2;
			header->pass2Type = 3;
			header->pass4Type = 1;
			header->pass1Packet = 0x44;
			header->pass2Packet = 0x4c;
			header->pass3Packet = 0x3c;
			header->pass4Packet = 0x40;
			header->pass3Type = 0;
			break;
		case 2:
			header->numSubstancePasses = 3;
			header->pass2Type = 1;
			header->pass3Type = 2;
			header->pass1Packet = 0x3c;
			header->pass2Packet = 0x40;
			header->pass3Packet = 0x44;
			header->pass1Type = 0;
			break;
		case 5:
			header->numSubstancePasses = 1;
			header->pass1Packet = 0x40;
			header->pass1Type = 0;
			break;
		default:   // 4: passes left as they are
			break;
		}
	}
	if (lineAA) header->pass1Type |= 0x8000;
	header->gifPacketLength = 0;
}

// 0x31bcd8 Texture::add32Bit
struct DmaEntry *Texture::add32Bit(struct DmaBuffer *buffer, struct DmaEntry *geometryEntry, unsigned int chain, unsigned int vramAddress, struct Substance *substance, unsigned int shiny, unsigned int tfx, unsigned int tcc) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int bin;
	// unsigned int gifPacketLength;
	// unsigned int gifPacketAddr;
	// unsigned int width;
	// unsigned int height;
	// struct AddPixmapInfo pixmapInfo[5];
	// unsigned int numMipmaps;
	// unsigned int vuDataSize;
	// struct DecompressFooter *decompressFooter;
	// unsigned int i;
	// unsigned int which;
	// unsigned int vramAddress;
	// unsigned int transferWidth;
	// unsigned int transferHeight;
	// struct DmaBuffer *buffer;
	// struct DmaEntry *prev;
	// unsigned int dataSizeInQW;
	// struct DmaEntry *thisEntry;
	// struct DmaEntry *link;
	// struct DmaEntry *result;
	// struct DmaEntry *nextEntry;
	// unsigned int count;
	return tscAddSimple(this, buffer, geometryEntry, chain, vramAddress, substance, shiny, tfx, tcc, 32);
}

// 0x31bf20 Texture::addPAL8
struct DmaEntry *Texture::addPAL8(struct DmaBuffer *buffer, struct DmaEntry *geometryEntry, unsigned int chain, unsigned int vramAddress, struct Substance *substance, unsigned int shiny, unsigned int tfx, unsigned int tcc) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int bin;
	// unsigned int gifPacketLength;
	// unsigned int gifPacketAddr;
	// unsigned int width;
	// unsigned int height;
	// struct AddPixmapInfo pixmapInfo[5];
	// unsigned int numMipmaps;
	// unsigned int vuDataSize;
	// struct DecompressFooter *decompressFooter;
	// unsigned int i;
	// struct AddPixmapInfo *info;
	// unsigned int which;
	// unsigned int vramAddress;
	// unsigned int transferWidth;
	// unsigned int transferHeight;
	// struct DmaBuffer *buffer;
	// struct DmaEntry *prev;
	// unsigned int dataSizeInQW;
	// struct DmaEntry *thisEntry;
	// struct DmaEntry *link;
	// struct DmaEntry *result;
	// struct DmaEntry *nextEntry;
	// unsigned int count;
	return tscAddSimple(this, buffer, geometryEntry, chain, vramAddress, substance, shiny, tfx, tcc, 8);
}

// 0x31c1f0 Texture::addPAL4
struct DmaEntry *Texture::addPAL4(struct DmaBuffer *buffer, struct DmaEntry *geometryEntry, unsigned int chain, unsigned int vramAddress, struct Substance *substance, unsigned int shiny, unsigned int tfx, unsigned int tcc) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int bin;
	// unsigned int gifPacketLength;
	// unsigned int gifPacketAddr;
	// unsigned int width;
	// unsigned int height;
	// struct AddPixmapInfo pixmapInfo[5];
	// unsigned int numMipmaps;
	// unsigned int vuDataSize;
	// struct DecompressFooter *decompressFooter;
	// unsigned int i;
	// struct AddPixmapInfo *info;
	// unsigned int which;
	// unsigned int vramAddress;
	// unsigned int transferWidth;
	// unsigned int transferHeight;
	// struct DmaBuffer *buffer;
	// struct DmaEntry *prev;
	// unsigned int dataSizeInQW;
	// struct DmaEntry *thisEntry;
	// struct DmaEntry *link;
	// struct DmaEntry *result;
	// struct DmaEntry *nextEntry;
	// unsigned int count;
	return tscAddSimple(this, buffer, geometryEntry, chain, vramAddress, substance, shiny, tfx, tcc, 4);
}

// 0x31c4b8 Texture::addVQ2
struct DmaEntry *Texture::addVQ2(struct DmaBuffer *buffer, struct DmaEntry *geometryEntry, unsigned int chain, unsigned int vramAddress, struct Substance *substance, unsigned int shiny, unsigned int tfx, unsigned int tcc) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int bin;
	// unsigned int gifPacketLength;
	// unsigned int gifPacketAddr;
	// unsigned int width;
	// unsigned int height;
	// struct AddPixmapInfo pixmapInfo[5];
	// unsigned int pixmapInfoCounter;
	// unsigned int numCompressedMipmaps;
	// unsigned int numMipmaps;
	// unsigned int vuDataSize;
	// struct DecompressHeader *decompressHeader;
	// struct DecompressFooter *decompressFooter;
	// struct DecompressVQ2 *decompressVQ2;
	// unsigned int clutAddress;
	// unsigned int vramAddress;
	// unsigned int i;
	// struct DmaBuffer *buffer;
	// struct DmaEntry *prev;
	// struct DmaEntry *thisEntry;
	// struct DmaEntry *link;
	// struct DmaEntry *result;
	// struct DmaEntry *nextEntry;
	// unsigned int count;
	// int result;
	// int cbp;
	struct AddPixmapInfo pixmapInfo[6];
	unsigned int numRegs = tscNumRegs(this);
	uint8 bin = substance->bin_m;
	unsigned int w = this->widthInPixels_m;
	unsigned int h = this->heightInPixels_m;
	unsigned int n = 0;
	if (this->_anon28.pixmap_m[0] != this->_anon28.pixmap_m[1]) {   // codebook
		tscInfo(&pixmapInfo[0], 0, tscLoadAddr(this, 4) * 0x800 + vramAddress + 0x100, 3, 0x10, 0x10, tscLoadSize(this, 4));
		n = 1;
	}
	unsigned int numCompressed = this->numCompressedMipmapsAndExtraRegisterIndex_m & 3;
	uint32_t vram11 = vramAddress >> 11;
	uint32_t vram6 = vramAddress >> 6;
	for (unsigned int j = 0; j < numCompressed + 1; j++, n++) {   // compressed levels: index data
		tscInfo(&pixmapInfo[n], j + 2, tscLoadAddr(this, j) * 0x800 + vramAddress, 3, w >> 2, h >> 2, tscLoadSize(this, j));
		w >>= 1;
		h >>= 1;
	}
	unsigned int numLevels = (unsigned int)(this->numPixmapsAndNumMipmaps_m >> 4) + 1;
	for (unsigned int i = numCompressed + 1; i < numLevels; i++, n++) {   // small levels: final data
		w >>= 1;
		h >>= 1;
		tscInfo(&pixmapInfo[n], i + 2, tscFinalAddr(this, i) * 0x800 + vramAddress, 3, w, h, tscLoadSize(this, i));
	}
	uint8 *entry = tscOpenEntry(buffer, geometryEntry, numRegs + 0xc);
	this->addPixmaps(buffer, chain, n, pixmapInfo, geometryEntry);
	uint32_t size = (numRegs << 4) + 0xb0;
	uint32_t count = tscUnpackHeader(entry, size);
	this->fillDecompressHeader((struct DecompressHeader *)(entry + 0x10), bin, shiny);
	tscFooter(entry + 0x10 + size);
	this->fillDecompressTexture8((struct DecompressTexture *)(entry + 0x50), tscPrivate(this)->finalAddr, vramAddress, substance, tfx, tcc);
	tscW32(entry, 0x5c, numCompressed);   // textures[0].numMipmaps
	// TEX0 (PSMT8, CLUT after the codebook) + MIPTBP of the compressed levels
	unsigned int width = this->widthInPixels_m;
	uint8 twAndTh = this->_anon10.twAndTh_m;
	uint32_t cbp = (tscLoadAddr(this, 4) << 5) + vram6;
	if (this->_anon28.pixmap_m[0] != this->_anon28.pixmap_m[1]) cbp += 4;
	uint64 thField = tscSx((uint32_t)(twAndTh >> 4) - 1) << 30;
	uint64 tex0 = tscSx((tscLoadAddr(this, 0) << 5) + vram6) | ((uint64)(uint32_t)tscMaxW(2, (int32_t)(width >> 7)) << 14) | 0x1300000
		| (tscSx((uint32_t)(twAndTh & 0xf) - 1) << 26) | thField | (1ull << 34) | (1ull << 35) | (tscSx(cbp) << 37) | (1ull << 61);
	tscW64(entry, 0x80, tex0);
	tscW64(entry, 0x88, tscSx(vram11 + tscFinalAddr(this, 0)) | ((uint64)(uint32_t)tscMaxW(1, (int32_t)(this->widthInPixels_m >> 7)) << 16));
	unsigned int wk = this->widthInPixels_m >> 1;
	uint8 *out = entry + 0x90;
	for (unsigned int k = 1; k <= numCompressed; k++, out += 0x10) {
		uint32_t prev = k - 1;
		uint8 tt = this->_anon10.twAndTh_m;
		uint32_t tbw = wk >> 7;
		uint64 t = tscSx((tscLoadAddr(this, k) << 5) + vram6) | ((uint64)(uint32_t)tscMaxW(2, (int32_t)tbw) << 14) | 0x1300000
			| (tscSx((uint32_t)(tt & 0xf) - prev - 2) << 26) | (tscSx((uint32_t)(tt >> 4) - prev - 2) << 30)
			| (1ull << 34) | (1ull << 35) | (tscSx(cbp) << 37) | (1ull << 61);   // CBP: $11 = $5 = sx(cbp) << 37 (asm 0x31c86c, 0x31c8b8)
		uint64 mip = (uint64)(uint32_t)tscMaxW(1, (int32_t)tbw) << 16;
		wk >>= 1;
		tscW64(out, 0, t);
		tscW64(out, 8, tscSx(vram11 + tscFinalAddr(this, k)) | mip);
	}
	uint32_t gifAddr = count - (numRegs - 0xb3);
	this->copyRegisters((union A_D *)(entry + 0xc0));
	tscW32(entry, 0x44, gifAddr);
	tscW32(entry, 0x40, numRegs);
	return (struct DmaEntry *)entry;
}

// 0x31c9f0 Texture::addVQ4
struct DmaEntry *Texture::addVQ4(struct DmaBuffer *buffer, struct DmaEntry *geometryEntry, unsigned int chain, unsigned int vramAddress, struct Substance *substance, unsigned int shiny, unsigned int tfx, unsigned int tcc) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int bin;
	// unsigned int gifPacketLength;
	// unsigned int gifPacketAddr;
	// unsigned int width;
	// unsigned int height;
	// struct AddPixmapInfo pixmapInfo[5];
	// unsigned int vuDataSize;
	// struct DecompressHeader *decompressHeader;
	// struct DecompressFooter *decompressFooter;
	// struct DecompressVQ4 *decompressVQ4;
	// unsigned int numMipmaps;
	// unsigned int vramAddress;
	// struct DmaBuffer *buffer;
	// struct DmaEntry *prev;
	// unsigned int dataSizeInQW;
	// struct DmaEntry *thisEntry;
	// struct DmaEntry *link;
	// struct DmaEntry *result;
	// struct DmaEntry *nextEntry;
	// unsigned int count;
	// int result;
	// int cbp;
	// int tw;
	// unsigned int i;
	struct AddPixmapInfo pixmapInfo[3];
	unsigned int W = this->widthInPixels_m, H = this->heightInPixels_m;
	tscInfo(&pixmapInfo[0], 0, tscLoadAddr(this, 3) * 0x800 + vramAddress + 0x100, 3, 0x10, 0x10, tscLoadSize(this, 3));
	tscInfo(&pixmapInfo[1], 1, tscLoadAddr(this, 3) * 0x800 + vramAddress, 3, 0x10, 0x10, tscLoadSize(this, 3));
	unsigned int numRegs = tscNumRegs(this);
	tscInfo(&pixmapInfo[2], 2, tscLoadAddr(this, 0) * 0x800 + vramAddress, 3, W >> 1, H >> 2, tscLoadSize(this, 0));
	uint8 bin = substance->bin_m;
	uint8 *entry = tscOpenEntry(buffer, geometryEntry, numRegs + 0xd);
	this->addPixmaps(buffer, chain, 3, pixmapInfo, geometryEntry);
	uint32_t size = (numRegs << 4) + 0xc0;
	uint32_t count = tscUnpackHeader(entry, size);
	this->fillDecompressHeader((struct DecompressHeader *)(entry + 0x10), bin, shiny);
	tscFooter(entry + 0x10 + size);
	this->fillDecompressTexture32((struct DecompressTexture *)(entry + 0x50), tscPrivate(this)->finalAddr, vramAddress, substance, tfx, tcc);
	uint32_t vram6 = vramAddress >> 6;
	uint32_t vram11 = vramAddress >> 11;
	uint8 twAndTh = this->_anon10.twAndTh_m;
	unsigned int width = this->widthInPixels_m;
	uint64 tex0 = tscSx((tscLoadAddr(this, 0) << 5) + vram6) | ((uint64)(uint32_t)tscMaxW(2, (int32_t)(width >> 6)) << 14) | 0x1300000
		| ((uint64)(twAndTh & 0xf) << 26) | (tscSx((uint32_t)(twAndTh >> 4) - 1) << 30) | (1ull << 34) | (1ull << 35)
		| (tscSx((tscLoadAddr(this, 3) << 5) + vram6 + 4) << 37) | (1ull << 61);
	tscW64(entry, 0x80, tex0);
	tscW64(entry, 0x88, tscSx(vram11 + tscLoadAddr(this, 2)) | ((uint64)(uint32_t)tscMaxW(1, (int32_t)(this->widthInPixels_m >> 6)) << 16));
	width = this->widthInPixels_m;
	twAndTh = this->_anon10.twAndTh_m;
	uint64 tex0b = tscSx((tscLoadAddr(this, 2) << 5) + vram6) | ((uint64)(uint32_t)tscMaxW(2, (int32_t)width / 32) << 14) | 0x1300000
		| (tscSx((uint32_t)(twAndTh & 0xf) + 1) << 26) | ((uint64)(twAndTh >> 4) << 30) | (1ull << 34) | (1ull << 35)
		| (tscSx((tscLoadAddr(this, 3) << 5) + vram6) << 37) | (1ull << 61);
	tscW64(entry, 0x90, tex0b);
	tscW64(entry, 0x98, tscSx(vram11 + tscFinalAddr(this, 0)) | ((uint64)(uint32_t)tscMaxW(1, (int32_t)(this->widthInPixels_m >> 6)) << 16));
	tscMipLevels(this, entry + 0xa0, vram6, vram11);
	uint32_t gifAddr = count - (numRegs - 0xb3);
	this->copyRegisters((union A_D *)(entry + 0xd0));
	tscW32(entry, 0x44, gifAddr);
	tscW32(entry, 0x40, numRegs);
	return (struct DmaEntry *)entry;
}

// 0x31cec0 Texture::addHY2
struct DmaEntry *Texture::addHY2(struct DmaBuffer *buffer, struct DmaEntry *geometryEntry, unsigned int chain, unsigned int vramAddress, struct Substance *substance, unsigned int shiny, unsigned int tfx, unsigned int tcc) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int bin;
	// unsigned int gifPacketLength;
	// unsigned int gifPacketAddr;
	// struct AddPixmapInfo pixmapInfo[5];
	// unsigned int vuDataSize;
	// struct DecompressHeader *decompressHeader;
	// struct DecompressFooter *decompressFooter;
	// struct DecompressHY2 *decompressHY2;
	// unsigned int width;
	// unsigned int numMipmaps;
	// unsigned int vramAddress;
	// struct DmaBuffer *buffer;
	// struct DmaEntry *prev;
	// unsigned int dataSizeInQW;
	// struct DmaEntry *thisEntry;
	// struct DmaEntry *link;
	// struct DmaEntry *result;
	// struct DmaEntry *nextEntry;
	// unsigned int count;
	// int result;
	// int cbp;
	// unsigned int i;
	struct AddPixmapInfo pixmapInfo[5];
	unsigned int W = this->widthInPixels_m, H = this->heightInPixels_m;
	tscInfo(&pixmapInfo[0], 0, tscLoadAddr(this, 3) * 0x800 + vramAddress, 3, 0x10, 0x10, tscLoadSize(this, 3));
	tscInfo(&pixmapInfo[1], 1, tscLoadAddr(this, 0) * 0x800 + vramAddress, 3, W >> 3, H >> 3, tscLoadSize(this, 0));
	tscInfo(&pixmapInfo[2], 2, tscLoadAddr(this, 3) * 0x800 + vramAddress + 0x100, 3, 0x10, 0x10, tscLoadSize(this, 3));
	unsigned int numRegs = tscNumRegs(this);
	tscInfo(&pixmapInfo[3], 3, tscLoadAddr(this, 3) * 0x800 + vramAddress + 0x200, 3, 0x10, 0x10, tscLoadSize(this, 3));
	uint8 bin = substance->bin_m;
	tscInfo(&pixmapInfo[4], 4, tscLoadAddr(this, 1) * 0x800 + vramAddress, 3, W >> 2, H >> 2, tscLoadSize(this, 1));
	uint8 *entry = tscOpenEntry(buffer, geometryEntry, numRegs + 0xe);
	this->addPixmaps(buffer, chain, 5, pixmapInfo, geometryEntry);
	uint32_t size = (numRegs << 4) + 0xd0;
	uint32_t count = tscUnpackHeader(entry, size);
	this->fillDecompressHeader((struct DecompressHeader *)(entry + 0x10), bin, shiny);
	tscFooter(entry + 0x10 + size);
	this->fillDecompressTexture32((struct DecompressTexture *)(entry + 0x50), tscPrivate(this)->finalAddr, vramAddress, substance, tfx, tcc);
	uint32_t vram6 = vramAddress >> 6;
	uint32_t vram11 = vramAddress >> 11;
	uint8 tt = this->_anon10.twAndTh_m;
	uint64 tex0 = tscSx((tscFinalAddr(this, 0) << 5) + vram6) | ((uint64)(uint32_t)tscMaxW(2, (int32_t)(this->widthInPixels_m >> 7)) << 14)
		| (tscSx((uint32_t)(tt & 0xf) - 1) << 26) | (tscSx((uint32_t)(tt >> 4) - 1) << 30) | (1ull << 34) | (1ull << 35);
	tscW64(entry, 0x80, tex0);
	tscW64(entry, 0x88, tscSx(vram11 + tscFinalAddr(this, 0)) | ((uint64)(uint32_t)tscMaxW(1, (int32_t)(this->widthInPixels_m >> 6)) << 16));
	tscW64(entry, 0x88, tscSx(vram11 + tscFinalAddr(this, 0)) | ((uint64)(uint32_t)tscMaxW(1, (int32_t)(this->widthInPixels_m >> 6)) << 16));
	tt = this->_anon10.twAndTh_m;
	uint64 tex0b = tscSx((tscLoadAddr(this, 1) << 5) + vram6) | ((uint64)(uint32_t)tscMaxW(2, (int32_t)(this->widthInPixels_m >> 7)) << 14) | 0x1300000
		| (tscSx((uint32_t)(tt & 0xf) - 1) << 26) | (tscSx((uint32_t)(tt >> 4) - 1) << 30) | (1ull << 34) | (1ull << 35)
		| (tscSx((tscLoadAddr(this, 3) << 5) + vram6 + 4) << 37) | (1ull << 61);
	tscW64(entry, 0x90, tex0b);
	tscW64(entry, 0x98, tscSx(vram11 + tscLoadAddr(this, 2)) | ((uint64)(uint32_t)tscMaxW(1, (int32_t)(this->widthInPixels_m >> 7)) << 16));
	tt = this->_anon10.twAndTh_m;
	uint64 tex0c = tscSx((tscLoadAddr(this, 2) << 5) + vram6) | ((uint64)(uint32_t)tscMaxW(2, (int32_t)(this->widthInPixels_m >> 6)) << 14) | 0x1300000
		| ((uint64)(tt & 0xf) << 26) | ((uint64)(tt >> 4) << 30) | (1ull << 34) | (1ull << 35)
		| (tscSx((tscLoadAddr(this, 3) << 5) + vram6 + 8) << 37) | (1ull << 61);
	tscW64(entry, 0xa0, tex0c);
	tt = this->_anon10.twAndTh_m;
	int32_t tbw = tscMaxW(2, tscMaxW(2, (int32_t)(this->widthInPixels_m >> 8)));
	uint64 tex0d = tscSx((tscLoadAddr(this, 0) << 5) + vram6) | ((uint64)(uint32_t)tbw << 14) | 0x1300000
		| (tscSx((uint32_t)(tt & 0xf) - 2) << 26) | (tscSx((uint32_t)(tt >> 4) - 2) << 30) | (1ull << 34) | (1ull << 35)
		| (tscSx((tscLoadAddr(this, 3) << 5) + vram6) << 37) | (1ull << 61);
	tscW64(entry, 0xa8, tex0d);
	tscMipLevels(this, entry + 0xb0, vram6, vram11);
	uint32_t gifAddr = count - (numRegs - 0xb3);
	this->copyRegisters((union A_D *)(entry + 0xe0));
	tscW32(entry, 0x44, gifAddr);
	tscW32(entry, 0x40, numRegs);
	return (struct DmaEntry *)entry;
}

// 0x31d4c8 Texture::addVQ4f
struct DmaEntry *Texture::addVQ4f(struct DmaBuffer *buffer, struct DmaEntry *geometryEntry, unsigned int chain, unsigned int vramAddress, struct Substance *substance, unsigned int shiny, unsigned int tfx, unsigned int tcc) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int bin;
	// unsigned int gifPacketLength;
	// unsigned int gifPacketAddr;
	// unsigned int width;
	// unsigned int height;
	// struct AddPixmapInfo pixmapInfo[5];
	// unsigned int vuDataSize;
	// struct DecompressFooter *decompressFooter;
	// unsigned int vramAddress;
	// struct DmaBuffer *buffer;
	// struct DmaEntry *prev;
	// unsigned int dataSizeInQW;
	// struct DmaEntry *thisEntry;
	// struct DmaEntry *link;
	// struct DmaEntry *result;
	// struct DmaEntry *nextEntry;
	// unsigned int count;
	// int result;
	struct AddPixmapInfo pixmapInfo[2];
	tscInfo(&pixmapInfo[0], 1, tscLoadAddr(this, 1) * 0x800 + vramAddress, 3, 4, 1, tscLoadSize(this, 1));
	unsigned int numRegs = tscNumRegs(this);
	tscInfo(&pixmapInfo[1], 2, tscLoadAddr(this, 0) * 0x800 + vramAddress, 3, (unsigned int)this->widthInPixels_m >> 2,
		(unsigned int)this->heightInPixels_m >> 1, tscLoadSize(this, 0));
	uint8 bin = substance->bin_m;
	uint8 *entry = tscOpenEntry(buffer, geometryEntry, numRegs + 0xd);
	this->addPixmaps(buffer, chain, 2, pixmapInfo, geometryEntry);
	uint32_t size = (numRegs << 4) + 0xc0;
	uint32_t count = tscUnpackHeader(entry, size);
	this->fillDecompressHeader((struct DecompressHeader *)(entry + 0x10), bin, shiny);
	tscFooter(entry + 0x10 + size);
	this->fillDecompressTexture8((struct DecompressTexture *)(entry + 0x50), tscPrivate(this)->finalAddr, vramAddress, substance, tfx, tcc);
	tscW32(entry, 0x5c, this->numCompressedMipmapsAndExtraRegisterIndex_m & 3);   // textures[0].numMipmaps
	uint32_t vram6 = vramAddress >> 6;
	uint32_t vram11 = vramAddress >> 11;
	uint8 tt = this->_anon10.twAndTh_m;
	uint64 tex0 = tscSx((tscLoadAddr(this, 0) << 5) + vram6) | ((uint64)(uint32_t)tscMaxW(1, (int32_t)(this->widthInPixels_m >> 8)) << 14) | 0x200000
		| (tscSx((uint32_t)(tt & 0xf) - 2) << 26) | ((uint64)(tt >> 4) << 30) | (1ull << 34) | (1ull << 35) | (1ull << 61);
	tscW64(entry, 0x80, tex0);
	tscW64(entry, 0x88, tscSx(vram11 + tscFinalAddr(this, 0)) | ((uint64)(uint32_t)tscMaxW(1, (int32_t)(this->widthInPixels_m >> 7)) << 16) | 0x2000000);
	tscW64(entry, 0x90, tscSx((tscLoadAddr(this, 1) << 5) + vram6) | 0x4000 | 0x8000000 | (1ull << 34) | (1ull << 35) | (1ull << 61));
	uint32_t gifAddr = count - (numRegs - 0xb3);
	uint64 mip = (uint64)(uint32_t)tscMaxW(1, (int32_t)(this->widthInPixels_m >> 8)) << 16;
	tscW64(entry, 0x98, tscSx(vram11 + tscFinalAddr(this, 0)) | mip | 0xfefefefe00000000ull);
	this->copyRegisters((union A_D *)(entry + 0xd0));
	tscW32(entry, 0x40, numRegs);
	tscW32(entry, 0x44, gifAddr);
	return (struct DmaEntry *)entry;
}

// 0x31d830 Texture::addNormalTexture
struct DmaEntry *Texture::addNormalTexture(struct DmaBuffer *buffer, struct DmaEntry *geometryEntry, unsigned int chain, unsigned int vramAddress, struct Substance *substance) {
	// locals in the PS2 build (incl. inlined callees):
	// struct DmaEntry *decompressionEntry;
	// unsigned int tfx;
	// unsigned int tcc;
	// unsigned int shiny;
	// unsigned int &tcc;
	// unsigned int &tfx;
	// struct DmaBuffer *buffer;
	// unsigned int chain;
	// unsigned int vramAddress;
	// struct DmaEntry *prevEntry;
	// struct AddPixmapInfo pixmapInfo;
  byte bVar1;
  ushort uVar2;
  DmaEntry *pDVar3;
  uint shiny;
  AddPixmapInfo pixmapInfo;
  
  pDVar3 = nullptr;
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
  shiny = (uint)(substance->numTextures_m >> 5);
                    /* end of inlined section */
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
                    /* end of inlined section */
  switch(this->compressionTypeAndNumRegisterSettings_m & 0xf) {
  case 0:
    pDVar3 = this->add32Bit(buffer, geometryEntry, chain, vramAddress, substance, shiny, 0, 1);
    break;
  case 1:
    pDVar3 = this->addPAL8(buffer, geometryEntry, chain, vramAddress, substance, shiny, 0, 1);
    bVar1 = dpl_ptr32<struct TexturePrivateData>(this->privateData_m)->loadAddr[4];
    uVar2 = dpl_ptr32<struct TexturePrivateData>(this->privateData_m)->loadSize[4];
    pixmapInfo.transferHeight = 0x10;
    pixmapInfo.transferWidth = 0x10;
    pixmapInfo.which = 0;
    goto LAB_0031da58;
  case 2:
    pDVar3 = this->addPAL4(buffer, geometryEntry, chain, vramAddress, substance, shiny, 0, 1);
    bVar1 = dpl_ptr32<struct TexturePrivateData>(this->privateData_m)->loadAddr[4];
    uVar2 = dpl_ptr32<struct TexturePrivateData>(this->privateData_m)->loadSize[4];
    pixmapInfo.transferWidth = 8;
    pixmapInfo.transferHeight = 2;
    pixmapInfo.which = 0;
    goto LAB_0031da58;
  case 3:
    pDVar3 = this->addVQ2(buffer, geometryEntry, chain, vramAddress, substance, shiny, 0, 1);
    bVar1 = dpl_ptr32<struct TexturePrivateData>(this->privateData_m)->loadAddr[4];
    uVar2 = dpl_ptr32<struct TexturePrivateData>(this->privateData_m)->loadSize[4];
    pixmapInfo.which = 1;
    pixmapInfo.transferHeight = 0x10;
    pixmapInfo.transferWidth = 0x10;
LAB_0031da58:
    pixmapInfo.sizeInQW = (unsigned int)uVar2;
    pixmapInfo.vramAddress = (uint)bVar1 * 0x800 + vramAddress;
    pixmapInfo.transferFormat = 3;
    this->addPixmaps(buffer, chain, 1, &pixmapInfo, geometryEntry);
    return pDVar3;
  case 4:
    pDVar3 = this->addVQ4(buffer, geometryEntry, chain, vramAddress, substance, shiny, 0, 1);
    break;
  case 5:
  case 6:
    pDVar3 = this->addHY2(buffer, geometryEntry, chain, vramAddress, substance, shiny, 0, 1);
    break;
  case 7:
    pDVar3 = this->addVQ4f(buffer, geometryEntry, chain, vramAddress, substance, shiny, 0, 1);
    pixmapInfo.transferFormat = 3;
    pixmapInfo.vramAddress = (uint)dpl_ptr32<struct TexturePrivateData>(this->privateData_m)->loadAddr[4] * 0x800 + vramAddress;
    pixmapInfo.transferHeight = 0x10;
    pixmapInfo.sizeInQW = (unsigned int)(ushort)dpl_ptr32<struct TexturePrivateData>(this->privateData_m)->loadSize[4];
    pixmapInfo.transferWidth = 0x10;
    pixmapInfo.which = 0;
    this->addPixmaps(buffer, chain, 1, &pixmapInfo, geometryEntry);
  }
  return pDVar3;
}

// 0x31db60 Texture::addBlendedTextureClut
void Texture::addBlendedTextureClut(struct DmaBuffer *buffer, unsigned int chain, unsigned int vramAddress, unsigned int index, struct DmaEntry *geometryEntry) {
	// locals in the PS2 build (incl. inlined callees):
	// struct DmaBuffer *buffer;
	// unsigned int chain;
	// unsigned int vramAddress;
	// struct DmaEntry *prevEntry;
	// struct AddPixmapInfo pixmapInfo;
  ushort uVar1;
  byte bVar2;
  AddPixmapInfo pixmapInfo;
  
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
  bVar2 = this->compressionTypeAndNumRegisterSettings_m & 0xf;
                    /* end of inlined section */
  if (bVar2 == 2) {
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
                    /* end of inlined section */
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
                    /* end of inlined section */
    uVar1 = dpl_ptr32<struct TexturePrivateData>(this->privateData_m)->loadSize[4];
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
    pixmapInfo.transferWidth = 8;
    pixmapInfo.vramAddress =
         (uint)dpl_ptr32<struct TexturePrivateData>(this->privateData_m)->loadAddr[4] * 0x800 + vramAddress + 0x800 + index * 0x100;
    pixmapInfo.transferHeight = 2;
                    /* end of inlined section */
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
                    /* end of inlined section */
                    /* end of inlined section */
    pixmapInfo.which = 0;
  }
  else if (bVar2 < 3) {
    if (bVar2 != 1) {
      return;
    }
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
                    /* end of inlined section */
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
                    /* end of inlined section */
    uVar1 = dpl_ptr32<struct TexturePrivateData>(this->privateData_m)->loadSize[4];
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
    pixmapInfo.vramAddress =
         (uint)dpl_ptr32<struct TexturePrivateData>(this->privateData_m)->loadAddr[4] * 0x800 + vramAddress + 0x800 + index * 0x100;
    pixmapInfo.transferHeight = 0x10;
                    /* end of inlined section */
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
    pixmapInfo.which = 0;
                    /* end of inlined section */
                    /* end of inlined section */
    pixmapInfo.transferWidth = 0x10;
  }
  else {
    if (bVar2 != 3) {
      if (bVar2 == 7) {
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
                    /* end of inlined section */
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
        pixmapInfo.transferFormat = 3;
        pixmapInfo.sizeInQW = (unsigned int)(ushort)dpl_ptr32<struct TexturePrivateData>(this->privateData_m)->loadSize[4];
        pixmapInfo.vramAddress =
             (uint)dpl_ptr32<struct TexturePrivateData>(this->privateData_m)->loadAddr[4] * 0x800 + vramAddress + 0x800 + index * 0x100;
        pixmapInfo.transferHeight = 0x10;
                    /* end of inlined section */
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
        pixmapInfo.which = 0;
        pixmapInfo.transferWidth = 0x10;
                    /* end of inlined section */
        this->addPixmaps(buffer, chain, 1, &pixmapInfo, geometryEntry);
        return;
      }
      return;
    }
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
                    /* end of inlined section */
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
                    /* end of inlined section */
    uVar1 = dpl_ptr32<struct TexturePrivateData>(this->privateData_m)->loadSize[4];
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
    pixmapInfo.which = 1;
    pixmapInfo.vramAddress =
         (uint)dpl_ptr32<struct TexturePrivateData>(this->privateData_m)->loadAddr[4] * 0x800 + vramAddress + 0x800 + index * 0x100;
    pixmapInfo.transferHeight = 0x10;
                    /* end of inlined section */
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
                    /* end of inlined section */
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
    pixmapInfo.transferWidth = 0x10;
  }
  pixmapInfo.sizeInQW = (unsigned int)uVar1;
  pixmapInfo.transferFormat = 3;
  this->addPixmaps(buffer, chain, 1, &pixmapInfo, geometryEntry);
  return;
}

// 0x31dd20 processTexture
void processTexture(struct Texture *texture, ETextureProcess process) {
	// locals in the PS2 build (incl. inlined callees):
	// uint8 *pixmap;
	// unsigned int firstEntry;
	// unsigned int lastEntry;
	// uint8 *pixel;
	// uint8 *lastPixel;
	uint8 *palette;
	int first;
	int last;
	switch (texture->compressionTypeAndNumRegisterSettings_m & 0xf) {
	case 2:
		palette = dpl_ptr32<uint8>(texture->_anon28.pixmap_m[0]);
		first = 0;
		last = 0xf;
		break;
	case 1:
	case 7:
		palette = dpl_ptr32<uint8>(texture->_anon28.pixmap_m[0]);
		first = 0;
		last = 0xff;
		break;
	case 3:
		palette = dpl_ptr32<uint8>(texture->_anon28.pixmap_m[1]); // the second pixmap holds the CLUT
		first = 0xc0;
		last = 0xff;
		break;
	default:
		return;
	}
	uint8 *entry = palette + first * 4;
	uint8 *end = palette + (last + 1) * 4;
	switch ((int)process) {
	case TPMakeAlphaZero:
		for (; entry != end; entry += 4) entry[3] = 0x7f;
		break;
	case TPMakeAlphaOne:
		for (; entry != end; entry += 4) entry[3] = 0x80;
		break;
	case TPMakeTextureBlack:
		for (; entry != end; entry += 4) {
			entry[0] = 0;
			entry[1] = 0;
			entry[2] = 0;
		}
		break;
	case TPMakeTextureWhite:
		for (; entry != end; entry += 4) {
			entry[0] = 0xff;
			entry[1] = 0xff;
			entry[2] = 0xff;
		}
		break;
	default:
		break;
	}
}

// 0x31de88 Substance::resolvePointers
void Substance::resolvePointers(uint8 *base) {
	// locals in the PS2 build (incl. inlined callees):
	// uint8 index;
	// bool usesAlpha;
	// unsigned int textureIndex;
	// struct Texture *texture;
	// unsigned int which;
	// EEnvMapType result;
	this->_anon8.firstTextureReference_m = dpl_reloc32(base, this->_anon8.firstTextureReference_m);
	unsigned int usesAlpha = (unsigned int)this->bin_m >> 7;   // input bin bit 7: alpha variant
	unsigned int type = this->substanceType_m;
	if (((type >> 5) & 1) != 0) usesAlpha = 0;
	unsigned int index = (unsigned int)(this->bin_m & 0x7f) << 1;
	if (usesAlpha != 0) {
		index |= 1;
		this->substanceType_m = (uint8)(type | 0x80);
	}
	this->bin_m = realBinNumber_g[index];
	if ((binProperties_g[this->bin_m] & 8) != 0) {
		for (unsigned int textureIndex = 0; textureIndex < this->numTextures_m; textureIndex++) {
			struct Texture *texture = tscTextureAt(this, textureIndex);
			texture->numPixmapsAndNumMipmaps_m = (uint8)(texture->numPixmapsAndNumMipmaps_m & 0xf);
			texture->numCompressedMipmapsAndExtraRegisterIndex_m = (uint8)(texture->numCompressedMipmapsAndExtraRegisterIndex_m & 0xfc);
		}
	}
	if ((binProperties_g[this->bin_m] & 0x20) != 0) tscSetExtraIndex(tscFirstTexture(this), 1);
	if (this->bin_m == 0x2e && !renderer_g->moodSettings_m.enableLightGlow) this->bin_m = usesAlpha != 0 ? 0x13 : 0xe;
	if (this->bin_m == 0x36) tscSetExtraIndex(tscFirstTexture(this), 0xb);
	if ((unsigned int)this->bin_m - 0x37 < 0xf) tscSetExtraIndex(tscFirstTexture(this), 0xc);
	bool solid = false;
	if (this->bin_m == 0xc || this->bin_m == 0x25) solid = tscFirstTexture(this)->uid_m == ~(uint64)0;
	if (solid) {
		tscSetExtraIndex(tscFirstTexture(this), 0xd);
		this->bin_m = 0x25;
	}
	// bin 0x17, or (bin 0x1e and flags & 3 == 1): the word test (word0 & 0x0300ff00) == 0x01001e00
	if (this->bin_m == 0x17 || (this->bin_m == 0x1e && (this->flags_m & 3) == 1)) {
		if ((tscFirstTexture(this)->compressionTypeAndNumRegisterSettings_m >> 4) == 1) tscSetExtraIndex(tscFirstTexture(this), 4);
		else tscSetExtraIndex(tscFirstTexture(this), 3);
	}
	bool treeShadow = this->isTreeShadow();
	unsigned int which = treeShadow ? 5 : 0;
	unsigned int blend = this->flags_m & 3;
	if (this->bin_m == 0x2e) which = 4;
	if (blend == 1) which = (this->flags_m & 4) != 0 ? 1 : 2;
	else if (blend == 2) which = 3;
	uint8 numTextures = (uint8)(this->numTextures_m | (which << 5));
	this->numTextures_m = numTextures;
	if (this->bin_m == 0x19) processTexture(tscFirstTexture(this), TPMakeAlphaZero);
	if ((this->numTextures_m >> 5) == 3) {
		if (this->bin_m == 0xb) this->bin_m = 9;
		tscSetExtraIndex(tscFirstTexture(this), 2);
	}
	bool setBin = false;
	uint8 newBin = 0;
	if ((this->flags_m & 7) == 5) {
		tscSetExtraIndex(tscFirstTexture(this), 5);
		if ((this->flags_m & 7) == 5) { setBin = true; newBin = 0x16; }   // re-read after the texture store
	}
	if (!setBin && (this->flags_m & 3) == 1 && this->bin_m != 0x1e) { setBin = true; newBin = 0x17; }
	if (setBin) this->bin_m = newBin;
	if (this->isTreeShadow()) {
		processTexture(tscFirstTexture(this), TPMakeTextureBlack);
		struct Texture *texture = tscFirstTexture(this);
		texture->compressionTypeAndNumRegisterSettings_m = (uint8)(texture->compressionTypeAndNumRegisterSettings_m & 0xf);
		tscSetExtraIndex(tscFirstTexture(this), 7);
	}
	this->isLightPool();   // result unused
	uint8 bin = this->bin_m;
	if (((binProperties_g[bin] >> 8) & 1) != 0 || bin == 0x29) tscSetExtraIndex(tscFirstTexture(this), 9);
	if (((this->substanceType_m >> 5) & 1) != 0) tscSetExtraIndex(tscFirstTexture(this), 0xa);
}

// 0x31e450 Substance::initPrivateData
void Substance::initPrivateData() {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int i;
	// unsigned int which;
	for (unsigned int i = 0; i < 5; i++) {
		dpl_ptr32<struct SubstancePrivateData>(privateData_m)->routineSetsLow[i] = 0;
		dpl_ptr32<struct SubstancePrivateData>(privateData_m)->routineSetsHigh[i] = 0;
	}
	dpl_ptr32<struct SubstancePrivateData>(privateData_m)->routineSetUsed = 0;
	dpl_ptr32<struct SubstancePrivateData>(privateData_m)->vramAddress = 0;
	dpl_ptr32<struct SubstancePrivateData>(privateData_m)->lastFrame = 0xffff;
	switch (substanceType_m & 0xf) {
	case 0:
	case 2:
		dpl_ptr32<struct SubstancePrivateData>(privateData_m)->vramSizeInQWords =
			(uint16)((unsigned int)dpl_ptr32<struct Texture>(dpl_ptr32<struct TextureReference>(_anon8.firstTextureReference_m)->_anon0.texture_m)->_anon11.vramSizeInPages_m << 9);
		break;
	case 3:
	case 6:
		dpl_ptr32<struct SubstancePrivateData>(privateData_m)->vramSizeInQWords = 0;
		break;
	case 4:
		dpl_ptr32<struct SubstancePrivateData>(privateData_m)->vramSizeInQWords = (uint16)(getTextureBufferSizeInWords(0x22) >> 2);
		break;
	case 5:
		dpl_ptr32<struct SubstancePrivateData>(privateData_m)->vramSizeInQWords = 1;
		break;
	default:
		break;
	}
	if ((flags_m & 8) != 0) dpl_ptr32<struct SubstancePrivateData>(privateData_m)->vramSizeInQWords = dpl_ptr32<struct SubstancePrivateData>(privateData_m)->vramSizeInQWords + 0x4000;
}

// 0x31e550 Substance::addSubstance
struct DmaEntry *Substance::addSubstance(struct DmaBuffer *buffer, struct DmaEntry *geometryEntry, unsigned int chain, unsigned int vramAddr, struct MovieFrame *movieFrame, unsigned int viewport) {
	// locals in the PS2 build (incl. inlined callees):
	// struct Texture *texture;
	// struct DmaEntry *textureEntry;
	// unsigned int numTextures;
	// ESubstanceType substanceType;
	// unsigned int address;
	// struct DmaBuffer *buffer;
	// struct DmaEntry *geometryEntry;
	// unsigned int chain;
	// unsigned int vramAddress;
	// struct Substance *substance;
	// unsigned int shiny;
	// unsigned int tcc;
	// unsigned int tfx;
	// struct DmaEntry *decompressionEntry;
	// unsigned int &tfx;
	// unsigned int &tcc;
	// unsigned int i;
	// unsigned int which;
	// struct DecompressHeader *decompressHeader;
	// struct DecompressFooter *decompressFooter;
	// struct DmaEntry *prev;
	// struct DmaEntry *thisEntry;
	// struct DmaEntry *link;
	// struct DmaEntry *result;
	// struct DmaEntry *nextEntry;
	// unsigned int vuDataSize;
	// unsigned int dataSizeInQW;
	// unsigned int count;
	// int result;
	// uint32 addr;
	struct DmaEntry *result = nullptr;
	dpl_ptr32<struct SubstancePrivateData>(this->privateData_m)->vramAddress = (uint16)(vramAddr >> 11);
	unsigned int type = this->substanceType_m & 0xf;
	unsigned int numTextures = this->numTextures_m & 0x1f;
	if (flashAlpha_g && (this->substanceType_m & 0x80) != 0) {
		if (!(renderer_g->frameNumber_m % 0x1e < 0x10)) type = 3;   // flashing: drawn untextured half the time
	}
	if (this->bin_m == 9 && (this->numTextures_m & 0x1f) == 1
			&& (tscFirstTexture(this)->numCompressedMipmapsAndExtraRegisterIndex_m >> 2) == 2) enableTrilinear_g = true;
	else enableTrilinear_g = false;
	switch (type) {
	case 0: {   // normal
		struct Texture *texture = tscFirstTexture(this);
		if (useEnvMap) texture = getEnvMapTexture(1);
		result = texture->addNormalTexture(buffer, geometryEntry, chain, vramAddr, this);
		break;
	}
	case 2: {   // blended: the first texture decompressed, then every texture's CLUT
		struct Texture *texture = tscFirstTexture(this);
		unsigned int shiny = this->numTextures_m >> 5;
		switch (texture->compressionTypeAndNumRegisterSettings_m & 0xf) {
		case 1: result = texture->addPAL8(buffer, geometryEntry, chain, vramAddr, this, shiny, 0, 1); break;
		case 2: result = texture->addPAL4(buffer, geometryEntry, chain, vramAddr, this, shiny, 0, 1); break;
		case 3: result = texture->addVQ2(buffer, geometryEntry, chain, vramAddr, this, shiny, 0, 1); break;
		case 7: result = texture->addVQ4f(buffer, geometryEntry, chain, vramAddr, this, shiny, 0, 1); break;
		default: result = nullptr; break;
		}
		for (unsigned int i = 0; i < numTextures; i++)
			tscTextureAt(this, i)->addBlendedTextureClut(buffer, chain, vramAddr, i, geometryEntry);
		break;
	}
	case 3: {   // untextured
		uint8 *entry = tscOpenEntry(buffer, geometryEntry, 5);
		tscW32(entry, 0xc, 0x6c0440b3);   // UNPACK 4 qwords to 0xb3
		tscW32(entry, 8, 0);
		struct DecompressHeader *header = (struct DecompressHeader *)(entry + 0x10);
		header->type = 0;
		header->numTextures = 0;
		uint64 prim = getUntexturedPRIM((binProperties_g[this->bin_m] & 2) != 0 ? 6 : 4);
		header->tme = (uint32)prim;
		unsigned int shiny = this->numTextures_m >> 5;
		if (shiny < 6) {
			switch (shiny) {
			case 1:
				header->numSubstancePasses = 4;
				header->pass1Type = 2;
				header->pass2Type = 3;
				header->pass4Type = 1;
				header->pass1Packet = 0x44;
				header->pass2Packet = 0x4c;
				header->pass3Packet = 0x3c;
				header->pass4Packet = 0x40;
				header->pass3Type = 0;
				// fall through (as the PS2 code does)
			case 2:
				header->numSubstancePasses = 3;
				header->pass2Type = 1;
				header->pass3Type = 2;
				header->pass1Packet = 0x3c;
				header->pass2Packet = 0x40;
				header->pass3Packet = 0x44;
				header->pass1Type = 0;
				// fall through
			case 5:
				header->numSubstancePasses = 1;
				header->pass1Packet = 0x40;
				break;
			default:   // 0, 3, 4
				header->numSubstancePasses = (uint32_t)this->bin_m - 7 < 0x20 ? 2 : 1;
				header->pass1Packet = 0x3c;
				header->pass2Type = 1;
				header->pass2Packet = 0x40;
				break;
			}
			header->pass1Type = 0;
		}
		header->gifPacketLength = 0;
		tscW32(entry, 0x50, 0x14000139);   // MSCAL 0x139
		tscW32(entry, 0x58, 0x10000000);
		tscW32(entry, 0x5c, 0);
		tscW32(entry, 0x54, 0);
		result = (struct DmaEntry *)entry;
		break;
	}
	case 4: {   // movie frame
		result = movieFrame->addFrame(buffer, geometryEntry, chain, vramAddr);
		int32_t tbw = tscMaxW(1, (int32_t)(movieFrame->width_m >> 6));
		struct Texture *texture = dpl_ptr32<struct Texture>(dpl_ptr32<struct TextureReference>(this->_anon8.firstTextureReference_m)->_anon0.texture_m);
		texture->uid_m = (uint64)(vramAddr >> 6) | ((uint64)(uint32_t)tbw << 14) | 0x28000000 | 0x280000000ull | 0x400000000ull;
		break;
	}
	case 5: {   // shadow
		unsigned int numRegs = getNumShadowSubstanceRegs();
		uint8 *entry = tscOpenEntry(buffer, geometryEntry, numRegs + 8);
		uint32_t size = getNumShadowSubstanceRegs() * 16 + 0x70;
		uint32_t count = size >> 4;
		tscW32(entry, 8, 0);
		tscW32(entry, 0x10, 0);
		tscW32(entry, 0x14, 0);
		tscW32(entry, 0xc, 0x6c0040b3u | ((count != 0x100 ? count : 0u) << 16));
		uint64 prim = getShadowPRIM();
		tscW32(entry, 0x1c, 1);
		tscW32(entry, 0x20, 0);
		tscW32(entry, 0x30, 0x3c);
		tscW32(entry, 0x18, (uint32_t)prim);
		tscW32(entry, 0x40, getNumShadowSubstanceRegs());
		tscW32(entry, 0x44, 0xba);
		u_long128 *regs = getShadowSubstanceRegs();
		unsigned int n = getNumShadowSubstanceRegs();
		for (unsigned int i = 0; i < n; i++) memcpy(entry + 0x80 + i * 16, (const uint8 *)regs + i * 16, 16);
		uint8 *footer = entry + 0x10 + size;
		tscW32(footer, 0, 0x14000139);
		tscW32(footer, 8, 0x10000000);
		tscW32(footer, 0xc, 0);
		tscW32(footer, 4, 0);
		result = (struct DmaEntry *)entry;
		break;
	}
	default:   // 1 and >= 6: nothing
		break;
	}
	// five empty NEXT entries the routine sets are patched into later; their addresses go to privateData
	struct DmaEntry *prev = result;
	for (unsigned int i = 0; i < 5; i++) {
		uint8 *entry = tscOpenEntry(buffer, prev, 0);
		tscW32(entry, 8, 0);
		tscW32(entry, 0xc, 0);
		struct SubstancePrivateData *privateData = dpl_ptr32<struct SubstancePrivateData>(this->privateData_m);
		privateData->routineSetsLow[i] = (uint16)(dpl_word32(entry) >> 4);
		privateData->routineSetsHigh[i] = (uint8)(dpl_word32(entry) >> 20);
		prev = (struct DmaEntry *)entry;
	}
	return result;
}

// 0x31ecc8 Substance::fillMungerPacket
void Substance::fillMungerPacket(struct MungerPacket *packet, struct PackedFloat *weights, unsigned int vramAddress) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int numTextures;
	// unsigned int i;
	// unsigned int whichTexture;
	// unsigned int which;
	// unsigned int weight;
	unsigned int numTextures = this->numTextures_m & 0x1f;
	packet->numSources = numTextures;
	const float scale = 0.015625f;   // PackedFloat: data / 64 - 2
	unsigned int half = numTextures >> 1;
	for (unsigned int i = 0; i < numTextures; i++) {
		unsigned int which = i;
		if ((float)(int)weights[0].data_m * scale - 2.0f < 0.5f) which = (half + i) % numTextures;   // swapped halves
		struct Texture *texture = tscTextureAt(this, which);
		uint32_t base = vramAddress + ((uint32_t)tscPrivate(texture)->loadAddr[4] << 11) + (which << 8) + 0x800;
		packet->source[i].tex0 = (uint64)(base >> 6) | 0x4000 | 0x10000000 | 0x100000000ull | 0x400000000ull | 0x1800000000ull;
		if (i == 0) packet->source[0].alpha = 0xff000000a8ull;
		else if (0.0f <= (float)(int)weights[which + 1].data_m * scale - 2.0f) packet->source[i].alpha = 0xff00000068ull;
		else packet->source[i].alpha = 0xff00000062ull;
	}
	for (unsigned int j = numTextures; j < 8; j++) {   // unused sources repeat one texture
		uint64 tex0;
		if ((float)(int)weights[0].data_m * scale - 2.0f < 0.5f) tex0 = packet->source[numTextures >> 1].tex0;
		else tex0 = packet->source[0].tex0;
		packet->source[j].tex0 = tex0;
		packet->source[j].alpha = 0x6a;
	}
	struct Texture *first = tscFirstTexture(this);
	packet->frame = (uint64)((vramAddress + ((uint32_t)tscPrivate(first)->finalAddr[4] << 11)) >> 11) | 0x10000;
	for (unsigned int i = 0; i < 8; i++) {
		unsigned int which = i;
		if ((float)(int)weights[0].data_m * scale - 2.0f < 0.5f)
			which = numTextures != 0 ? (half + i) % numTextures : half + i;   // divu by 0: HI = dividend
		float g = (float)(int)weights[which + 1].data_m * scale - 2.0f;
		uint32_t weight = (uint32_t)tscCvtW(fabsf(g) * 64.0f);
		if (!(i < numTextures)) weight = 0;
		if (!(weight < 0x81)) weight = 0x80;
		packet->weight[i] = weight & 0xff;
	}
	packet->flushe = 0x10000000;
	packet->mscal = 0x140002c0;   // MSCAL 0x1600 >> 3
	packet->pad3[0] = 0;
	packet->pad3[1] = 0;
}

// 0x31f048 Substance::isAdditive
bool Substance::isAdditive() {
	// locals in the PS2 build (incl. inlined callees):
	// struct Texture *texture;
	// unsigned int numRegisterSettings;
	// unsigned int i;
	// unsigned int which;
	return tscHasAlphaSetting(this, 0x48);
}

// 0x31f0b8 Substance::isSubtractive
bool Substance::isSubtractive() {
	// locals in the PS2 build (incl. inlined callees):
	// struct Texture *texture;
	// unsigned int numRegisterSettings;
	// unsigned int i;
	// unsigned int which;
	return tscHasAlphaSetting(this, 0x42);
}

// 0x31f128 Tsc::resolvePointers
bool Tsc::resolvePointers(uint8 *base, uint8 containerID) {
	// locals in the PS2 build (incl. inlined callees):
	// struct Material *materials;
	// struct SubstanceReference *substanceReferences;
	// struct TextureReference *textureReferences;
	// struct Texture *thisTexture;
	// struct Substance *substances;
	// unsigned int i;
	// uint8 *base;
	// unsigned int numPixmaps;
	uint32_t identifier;
	memcpy(&identifier, this->identifier_m, 4);
	if (identifier != 0x32435354) return false;   // "TSC2"
	struct Material *materials = this->materialArray();
	uint32_t materialID = (uint32_t)containerID << 16;
	for (unsigned int i = 0; i < this->numMaterials_m; i++, materialID++) {
		materials[i].privateData_m = materialID;
		materials[i]._anon12.firstSubstanceReference_m = dpl_reloc32(base, materials[i]._anon12.firstSubstanceReference_m);
	}
	struct SubstanceReference *substanceReferences = this->substanceReferenceArray();
	for (unsigned int i = 0; i < this->numSubstanceReferences_m; i++)
		substanceReferences[i]._anon0.substance_m = dpl_reloc32(base, substanceReferences[i]._anon0.substance_m);
	struct TextureReference *textureReferences = this->textureReferenceArray();
	for (unsigned int i = 0; i < this->numTextureReferences_m; i++)
		textureReferences[i]._anon0.texture_m = dpl_reloc32(base, textureReferences[i]._anon0.texture_m);
	struct Texture *thisTexture = this->textureArray();
	for (unsigned int i = 0; i < this->numTextures_m; i++) {
		thisTexture->numPixmapsAndNumMipmaps_m = (uint8)((thisTexture->numPixmapsAndNumMipmaps_m & 0xf) | (thisTexture->_anon10.inputNumMipmaps_m << 4));
		thisTexture->compressionTypeAndNumRegisterSettings_m = (uint8)((thisTexture->compressionTypeAndNumRegisterSettings_m & 0xf) | (thisTexture->_anon11.inputNumRegisterSettings_m << 4));
		uint32_t settings = thisTexture->_anon20.firstRegisterSetting_m;
		thisTexture->_anon20.firstRegisterSetting_m = settings != 0 ? dpl_reloc32(base, settings) : 0;
		unsigned int numPixmaps = thisTexture->numPixmapsAndNumMipmaps_m & 0xf;
		for (unsigned int p = 0; p < numPixmaps; p++)
			thisTexture->_anon28.pixmap_m[p] = dpl_reloc32(base, thisTexture->_anon28.pixmap_m[p]);
		// next texture: after the pixmap words, 8-byte aligned
		uintptr_t next = (uintptr_t)thisTexture + (uintptr_t)((thisTexture->numPixmapsAndNumMipmaps_m & 0xf) * 4) + 0x23;
		thisTexture = (struct Texture *)(next & ~(uintptr_t)7);
	}
	struct Substance *substances = this->substanceArray();
	for (unsigned int i = 0; i < this->numSubstances_m; i++) substances[i].resolvePointers(base);
	return true;
}

// 0x31f338 getDIMX
uint64 getDIMX(unsigned int bin) {
  uint64 uVar1;
  
  uVar1 = 0;
  if ((binProperties_g[(int32_t)bin] & 0x10U) == 0) {
                    /* end of inlined section */
    if ((binProperties_g[(int32_t)bin] & 1U) == 0) {
      uVar1 = getFullDIMX();
    }
    else {
      uVar1 = getHalfDIMX();
    }
  }
  return uVar1;
}

// 0x31f390 Substance::getMIPTBP1
uint64 Substance::getMIPTBP1() {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int minWidth;
	// int a;
	// int result;
	unsigned int type = substanceType_m & 0xf;
	if (type != 0 && type != 2) return 0;
	struct Texture *texture = dpl_ptr32<struct Texture>(dpl_ptr32<struct TextureReference>(_anon8.firstTextureReference_m)->_anon0.texture_m);
	unsigned int base = (unsigned int)dpl_ptr32<struct SubstancePrivateData>(privateData_m)->vramAddress << 11;
	struct TexturePrivateData *texturePrivate = dpl_ptr32<struct TexturePrivateData>(texture->privateData_m);
	unsigned int width = texture->widthInPixels_m;
	int32_t minWidth = (texture->compressionTypeAndNumRegisterSettings_m & 0xf) == 0 ? 1 : 2;
	int32_t tbw1 = (int32_t)(width >> 7), tbw2 = (int32_t)(width >> 8), tbw3 = (int32_t)(width >> 9);
	tbw1 = tbw1 > minWidth ? tbw1 : minWidth; // pmaxw
	tbw2 = tbw2 > minWidth ? tbw2 : minWidth;
	tbw3 = tbw3 > minWidth ? tbw3 : minWidth;
	uint64 tbp1 = (uint64)(int64_t)(int32_t)(base + ((unsigned int)texturePrivate->finalAddr[1] << 11));
	uint64 tbp2 = (uint64)(int64_t)(int32_t)(base + ((unsigned int)texturePrivate->finalAddr[2] << 11));
	uint64 tbp3 = (uint64)(int64_t)(int32_t)(base + ((unsigned int)texturePrivate->finalAddr[3] << 11));
	return (tbp1 >> 6) | ((uint64)(int64_t)tbw1 << 14) | (tbp2 << 14) | ((uint64)(int64_t)tbw2 << 34)
		| (tbp3 << 34) | ((uint64)(int64_t)tbw3 << 54);
}

// 0x31f458 getRealBinNumber
unsigned int getRealBinNumber(unsigned int gameBin) {
  return (unsigned int)realBinNumber_g[(int32_t)(gameBin * 2)]; // 32-bit address arithmetic as on the PS2
}

// 0x31f470 Texture::setRegisters
void Texture::setRegisters(struct RegisterSetting *registerOffset, unsigned int numRegisters) {
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
                    /* end of inlined section */
  (this->_anon20).firstRegisterSetting_m = dpl_word32(registerOffset);
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
  this->compressionTypeAndNumRegisterSettings_m =
       this->compressionTypeAndNumRegisterSettings_m & 0xf | (byte)(numRegisters << 4);
  return;
}

// 0x31f4a0 Texture::initDummyTexture32bit
void Texture::initDummyTexture32bit(uint8 *pixmap, struct TexturePrivateData *privateData, unsigned int width, unsigned int height) {
	numPixmapsAndNumMipmaps_m = 1;
	widthInPixels_m = (uint16)width;
	heightInPixels_m = (uint16)height;
	numCompressedMipmapsAndExtraRegisterIndex_m = numCompressedMipmapsAndExtraRegisterIndex_m & 0xfc;
	flags_m = 1;
	privateData_m = dpl_word32(privateData);
	_anon28.pixmap_m[0] = dpl_word32(pixmap);
	uid_m = 0;
	compressionTypeAndNumRegisterSettings_m = 0;
	k_m = 0;
	_anon20.firstRegisterSetting_m = 0;
	initPrivateData();
}

// 0x31f520 Texture::getWidth
unsigned int Texture::getWidth() {
  return (unsigned int)(ushort)this->widthInPixels_m;
}

// 0x31f528 Texture::getHeight
unsigned int Texture::getHeight() {
  return (unsigned int)(ushort)this->heightInPixels_m;
}

// 0x31f530 TextureReference::initDummyTextureReference
void TextureReference::initDummyTextureReference(struct Texture *texture) {
  (this->_anon0).texture_m = dpl_word32(texture);
  return;
}

// 0x31f538 Texture::copyRegisters
void Texture::copyRegisters(union A_D *dest) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int numRegisters;
	// struct RegisterSetting *source;
	// union A_D *extraSource;
	// unsigned int i;
	unsigned int numSettings = compressionTypeAndNumRegisterSettings_m >> 4;
	struct RegisterSetting *setting = dpl_ptr32<struct RegisterSetting>(_anon20.firstRegisterSetting_m);
	for (unsigned int i = 0; i < numSettings; i++) {
		dest->_anon0.data = setting->registerValue_m;
		dest->_anon0.addr = setting->registerNumber_m;
		setting++;
		dest++;
	}
	unsigned int extra = (numCompressedMipmapsAndExtraRegisterIndex_m & 0xfc) >> 2;
	unsigned int numExtra = extraRegistersCount_g[extra];
	union A_D *source = extraRegistersData_g[extra];
	for (unsigned int i = 0; i < numExtra; i++) {
		*dest = *source;
		source++;
		dest++;
	}
}

// 0x31f5e0 Substance::initDummySubstance
void Substance::initDummySubstance(unsigned int bin, struct SubstancePrivateData *privateData, struct TextureReference *textureReference) {
  this->substanceType_m = '\x03';
  this->bin_m = (uint8)bin;
  this->privateData_m = dpl_word32(privateData);
  (this->_anon8).firstTextureReference_m = dpl_word32(textureReference);
  this->numTextures_m = '\0';
  this->initPrivateData();
  return;
}

// 0x31f618 Substance::initShadowSubstance
void Substance::initShadowSubstance(unsigned int bin, struct SubstancePrivateData *privateData, struct TextureReference *textureReference) {
  this->substanceType_m = '\x05';
  this->bin_m = (uint8)bin;
  this->privateData_m = dpl_word32(privateData);
  (this->_anon8).firstTextureReference_m = dpl_word32(textureReference);
  this->numTextures_m = '\0';
  this->initPrivateData();
  return;
}

// 0x31f650 Substance::initMovieFrameSubstance
void Substance::initMovieFrameSubstance(unsigned int bin, struct SubstancePrivateData *privateData, struct TextureReference *textureReference) {
  this->substanceType_m = '\x04';
  this->bin_m = (uint8)bin;
  this->privateData_m = dpl_word32(privateData);
  (this->_anon8).firstTextureReference_m = dpl_word32(textureReference);
  this->numTextures_m = '\0';
  this->initPrivateData();
  return;
}

// 0x31f688 Substance::getWidth
unsigned int Substance::getWidth() {
	switch (substanceType_m & 0xf) {
	case 0:
	case 2:
		return tscFirstTexture(this)->widthInPixels_m;
	default:
		return 0;
	}
}

// 0x31f6f0 Substance::getHeight
unsigned int Substance::getHeight() {
	switch (substanceType_m & 0xf) {
	case 0:
	case 2:
		return tscFirstTexture(this)->heightInPixels_m;
	default:
		return 0;
	}
}

// 0x31f758 Substance::isTreeShadow
bool Substance::isTreeShadow() {
  bool bVar1;
  
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
                    /* end of inlined section */
  bVar1 = false;
  if (this->bin_m == '\f') {
    bVar1 = this->isSubtractive();
  }
  return bVar1;
}

// 0x31f790 Substance::isLightPool
bool Substance::isLightPool() {
  bool bVar1;
  
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
                    /* end of inlined section */
  bVar1 = false;
  if (this->bin_m == '\f') {
    bVar1 = this->isAdditive();
  }
  return bVar1;
}

// 0x31f7c8 Substance::isPortal
bool Substance::isPortal() {
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
                    /* end of inlined section */
  return this->bin_m == '\x02';
}

// 0x31f7d8 Material::getAnimatedSubstance
struct Substance *Material::getAnimatedSubstance() {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int frame;
	float speed = animationSpeed_m;
	int32_t index;
	if (0.0f < speed) {
		int32_t frame = tscCvtW(renderer_g->gameTime_m * speed);
		index = tscRem(frame, numSubstances_m);
	} else {
		int32_t count = (int32_t)numSubstances_m * 2;
		int32_t frame = tscCvtW(renderer_g->gameTime_m * speed);
		index = tscRem(frame, count);
		// ping-pong: play the substances backwards on the second half
		if (!((uint32_t)index < (uint32_t)numSubstances_m)) index = count - (index + 1);
	}
	return dpl_ptr32<struct Substance>(dpl_ptr32<struct SubstanceReference>(_anon12.firstSubstanceReference_m)[index]._anon0.substance_m);
}

// 0x31f870 Tsc::materialArray
struct Material *Tsc::materialArray() {
  return (Material *)&this->dataStart_m;
}

// 0x31f878 Tsc::substanceReferenceArray
struct SubstanceReference *Tsc::substanceReferenceArray() {
  return (SubstanceReference *)(this->identifier_m + (uint)(ushort)this->numMaterials_m * 0x10 + 0x14);
}

// 0x31f890 Tsc::substanceArray
struct Substance *Tsc::substanceArray() {
  return (Substance *)(this->identifier_m + (uint)(ushort)this->numSubstanceReferences_m * 4 + (uint)(ushort)this->numMaterials_m * 0x10 + 0x14);
}

// 0x31f8b0 Tsc::textureReferenceArray
struct TextureReference *Tsc::textureReferenceArray() {
  return (TextureReference *)(this->identifier_m + (uint)(ushort)this->numSubstances_m * 0xc + (uint)(ushort)this->numSubstanceReferences_m * 4 + (uint)(ushort)this->numMaterials_m * 0x10 + 0x14);
}

// 0x31f8e0 Tsc::textureArray
struct Texture *Tsc::textureArray() {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int firstTexture;
	uintptr_t end = (uintptr_t)&dataStart_m + (uintptr_t)numMaterials_m * 0x10 + (uintptr_t)numSubstanceReferences_m * 4
		+ (uintptr_t)numSubstances_m * 0xc + (uintptr_t)numTextureReferences_m * 4;
	return (struct Texture *)((end + 7) & ~(uintptr_t)7);
}

// 0x31f928 SubstanceReference::initDummySubstanceReference
void SubstanceReference::initDummySubstanceReference(struct Substance *substance) {
  (this->_anon0).substance_m = dpl_word32(substance);
  return;
}

// 0x31f930 Material::initDummyMaterial
void Material::initDummyMaterial(struct SubstanceReference *substanceReference) {
  (this->_anon12).firstSubstanceReference_m = dpl_word32(substanceReference);
  this->numSubstances_m = '\x01';
  this->materialType_m = '\x02';
  this->pad = 0;
  this->animationSpeed_m = 0.0f;
  this->privateData_m = 0;
  return;
}

// 0x31f958 resetTextureDebugging
void resetTextureDebugging() {
  return;
}

// 0x31f960 Substance::removeSpecular
void Substance::removeSpecular() {
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
                    /* end of inlined section */
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
                    /* end of inlined section */
  if (this->numTextures_m >> 5 == 3) {
    this->numTextures_m = this->numTextures_m & 0x1f;
    this->flags_m = this->flags_m & 0xfc;
  }
  return;
}

