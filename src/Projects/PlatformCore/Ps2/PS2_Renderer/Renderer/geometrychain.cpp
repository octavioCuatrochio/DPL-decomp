// STATUS: PORTED untested: 0x32ce88(addBin) 0x32bf80 0x32dd70 (PS2 crashes on random DMA buffers) | asm-reviewed line by line 2026-12-12: 0x32dd70 0x32ce88(fixed getDIMX call order) 0x32bf80
// bucket: platform   PS2 file: Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/geometrychain.cpp
// Bodies: python3 -I tools/agent.py body Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/geometrychain.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "ps2_hw.h"
#include "ps2_data.h"
#include <cstring>
#include "vu0_math.h"


static void gcSet(struct MAv4 &d, const struct MAv4 &s) {
	for (int i = 0; i < 4; i++) AP_F4(d.m_Vector)[i] = AP_F4(s.m_Vector)[i];
}
static void gcSet4(struct MAv4 &d, float x, float y, float z, float w) {
	AP_SET4(d.m_Vector, x, y, z, w);
}
static void gcScaled(struct MAv4 &d, const struct MAv4 &s, float k) {
	for (int i = 0; i < 4; i++) AP_F4(d.m_Vector)[i] = vu0_mul(AP_F4(s.m_Vector)[i], k);
}

static void gcSetAD(union A_D *ad, uint64 data, uint64 addr) {
	ad->_anon0.data = data;
	ad->_anon0.addr = addr;
}
static uint128 gcTag(uint64 lo, uint64 hi) {
	return ((uint128)hi << 64) | (uint128)lo;
}
// cvt.w.s: truncate toward zero, saturate out of range
static int32_t gcCvtW(float f) {
	if (f >= 2147483648.0f) return 0x7fffffff;
	if (f <= -2147483648.0f) return (int32_t)0x80000000u;
	if (f != f) return 0x7fffffff;
	return (int32_t)f;
}

// true when every lane of |a-b| - max(|a+b|, 1) * 5e-6 has its sign bit set (ppac5/ppach sign test)
static bool gcNearlyEqual(const struct MAv4 &a, const struct MAv4 &b) {
	const float tol = BITCAST(float, 0x36a7c5acu);
	for (int i = 0; i < 4; i++) {
		float x = AP_F4(a.m_Vector)[i], y = AP_F4(b.m_Vector)[i];
		float s = __builtin_fabsf(vu0_add(x, y));
		if (!(s >= 1.0f)) s = 1.0f; // vmaxw with vf0.w
		s = vu0_mul(s, tol);
		float d = vu0_sub(__builtin_fabsf(vu0_sub(x, y)), s);
		if ((vu0_bits(d) & 0x80000000u) == 0) return false;
	}
	return true;
}

// dma.h addDmaNext (inlined): a NEXT entry of qwc data qwords taken from the buffer and spliced after prev
static struct DmaEntry *gcNextEntry(struct DmaBuffer *buffer, struct DmaEntry *prev, unsigned int qwc) {
	struct DmaEntry *thisEntry = (struct DmaEntry *)buffer->firstEmpty;
	buffer->firstEmpty = (u_long128 *)((uint8 *)thisEntry + qwc * 16 + 0x10);
	thisEntry->_anon0.refEntry.refTag.qwc = (uint16)qwc;
	thisEntry->_anon0.refEntry.refTag.id = 0x20;
	uint8 *link = (uint8 *)prev;
	uint8 id = link[3];
	unsigned int offset = id & 0x10;
	if ((id & 0x40) != 0) offset = (offset + prev->_anon0.refEntry.refTag.qwc) & 0xff;
	uint32_t nextEntry;
	memcpy(&nextEntry, link + offset + 4, 4);
	dpl_store32(link + offset + 4, thisEntry);
	thisEntry->_anon0.refEntry.refTag.next = nextEntry;
	return thisEntry;
}
static void gcStoreAD(struct DmaEntry *entry, unsigned int at, uint64 data, uint64 addr) {
	memcpy((uint8 *)entry + at, &data, 8);
	memcpy((uint8 *)entry + at + 8, &addr, 8);
}
// DTHE register (A+D 0x45) to VU address 0x3e
static struct DmaEntry *gcAddDthe(struct DmaBuffer *buffer, struct DmaEntry *prev, uint64 dthe) {
	struct DmaEntry *entry = gcNextEntry(buffer, prev, 1);
	entry->_anon0.refEntry.refTag.p[1] = 0x3e | 0x14000 | 0x6c000000;
	entry->_anon0.refEntry.refTag.p[0] = 0;
	gcStoreAD(entry, 0x10, dthe, 0x45);
	return entry;
}
// FRAME (A+D 0x4c) + DTHE (0x45) to VU address vuAddr (0x3d: texture pass, 0x41: lighting pass)
static struct DmaEntry *gcAddFrame(struct DmaBuffer *buffer, struct DmaEntry *prev, unsigned int vuAddr, uint64 frame, uint64 dthe) {
	struct DmaEntry *entry = gcNextEntry(buffer, prev, 2);
	entry->_anon0.refEntry.refTag.p[0] = 0;
	entry->_anon0.refEntry.refTag.p[1] = (vuAddr | 0x24000) | 0x6c000000;
	gcStoreAD(entry, 0x10, frame, 0x4c);
	gcStoreAD(entry, 0x20, dthe, 0x45);
	return entry;
}
// FRAME register: FBP = address / 2048, FBW = screenWidth_g / 64
static uint64 gcFrame(unsigned int address) {
	return (uint64)(address >> 11) | ((uint64)(screenWidth_g >> 6) << 16);
}

// 0x32be90 GeometryChain::GeometryChain
GeometryChain::GeometryChain() {
  bool bVar1;
  int iVar2;
  int iVar3;
  
                    /* inlined from
                       z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/geometrychain.h */
                    /* end of inlined section */
                    /* end of inlined section */
  iVar3 = 5;
  do {
                    /* end of inlined section */
    iVar2 = 1;
    do {
      bVar1 = iVar2 != -1;
      iVar2 = iVar2 + -1;
    } while (bVar1);
                    /* end of inlined section */
    iVar2 = 1;
    do {
      bVar1 = iVar2 != -1;
      iVar2 = iVar2 + -1;
    } while (bVar1);
    bVar1 = iVar3 != -1;
    iVar3 = iVar3 + -1;
  } while (bVar1);
                    /* inlined from
                       z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/_geometrychain.h */
                    /* end of inlined section */
  iVar3 = 0;
  do {
                    /* end of inlined section */
    iVar2 = 3;
    do {
      bVar1 = iVar2 != -1;
      iVar2 = iVar2 + -1;
    } while (bVar1);
                    /* end of inlined section */
    iVar2 = 1;
    do {
      bVar1 = iVar2 != -1;
      iVar2 = iVar2 + -1;
    } while (bVar1);
                    /* end of inlined section */
    bVar1 = iVar3 != -1;
    iVar3 = iVar3 + -1;
  } while (bVar1);
  this->resetViewportFrameData();
}

// 0x32bf80 GeometryChain::addFrameData
void GeometryChain::addFrameData() {
	// locals in the PS2 build (incl. inlined callees):
	// struct DmaEntry *entry;
	// struct GifPacket *packet;
	// unsigned int packetSizeInQW;
	// unsigned int i;
	// int left;
	// int top;
	// int width;
	// int height;
	// float hyperlowMinZ;
	// float hyperlowMaxZ;
	// struct MAv4 hyperlowNearPlane;
	// unsigned int j;
	// unsigned int which;
	// MAreal dummy;
	// float *x;
	// struct MAv4 y;
	// uint64 tag;
	// uint64 low;
	// int scax0;
	// int scax1;
	// int scay0;
	// int scay1;
	// unsigned int size;
	struct VUFrameData &vu = this->vifFrameData_m.data;
	for (unsigned int which = 0; which < 2; which++) {
		struct PS2Viewport *viewport = this->rendererFrameData_m.viewport[which].viewport;
		if (viewport == nullptr) continue;
		struct VUViewportData &vd = vu.viewport[which];
		vd.worldToCamera = viewport->worldToCamera_m;
		struct MAm4 &worldToScreen = viewport->getWorldToScreen();
		vd.worldToScreen = worldToScreen;
		for (int j = 0; j < 5; j++) gcSet(vd.clipPlanes[j], this->rendererFrameData_m.viewport[which].viewport->clipPlanes_m[j]);
		for (int j = 0; j < 3; j++) {
			struct PS2Viewport *v = this->rendererFrameData_m.viewport[which].viewport;
			gcScaled(vd.lightColours[j], v->lightColours_m[j], v->brightness_m);
		}
		struct PS2Viewport *const *vpp = &this->rendererFrameData_m.viewport[which].viewport;
		struct MAv4 y;
		gcSet(y, (*vpp)->lightDirections_m[0]);
		vd.lightDirection0[1] = AP_F4(y.m_Vector)[1];
		vd.lightDirection0[0] = AP_F4(y.m_Vector)[0];
		vd.lightDirection0[2] = AP_F4(y.m_Vector)[2];
		gcSet(y, (*vpp)->lightDirections_m[1]);
		vd.lightDirection1[1] = AP_F4(y.m_Vector)[1];
		vd.lightDirection1[0] = AP_F4(y.m_Vector)[0];
		vd.lightDirection1[2] = AP_F4(y.m_Vector)[2];
		gcSet(y, (*vpp)->lightDirections_m[2]);
		vd.lightDirection2[1] = AP_F4(y.m_Vector)[1];
		vd.lightDirection2[0] = AP_F4(y.m_Vector)[0];
		vd.lightDirection2[2] = AP_F4(y.m_Vector)[2];
		gcSet(y, (*vpp)->ambientColour_m);
		vd.ambientColour[0] = AP_F4(y.m_Vector)[0];
		vd.ambientColour[1] = AP_F4(y.m_Vector)[1];
		vd.ambientColour[2] = AP_F4(y.m_Vector)[2];
		vd.effectiveNear = -(BITCAST(float, 0x3ea1af29u) / (*vpp)->fieldOfView_m);
		gcSet(vd.shadowDirection, (*vpp)->shadowDirection_m);
		vd.cameraScale = (*vpp)->getCameraScale();
		vd.gifPacket.tag = gcTag(0x1000000000008006ull, 0xe);
		int left = gcCvtW((*vpp)->xPosition_m * (float)screenWidth_g);
		int top = gcCvtW((*vpp)->yPosition_m * (float)screenHeight_g);
		int width = gcCvtW((*vpp)->width_m * (float)screenWidth_g);
		int height = gcCvtW((*vpp)->height_m * (float)screenHeight_g);
		int32_t offX = (int32_t)((uint32_t)(0x800 - left - width / 2) << 4);
		uint32_t offY = (uint32_t)(0x800 - top - height / 2) << 4;
		gcSetAD(&vd.gifPacket.xyoffset, (uint64)(int64_t)offX | ((uint64)offY << 32), 0x18);
		uint64 scissor = (uint64)(int64_t)left | ((uint64)(int64_t)(int32_t)((uint32_t)left + (uint32_t)width - 1) << 16) |
		                 ((uint64)(uint32_t)top << 32) | ((uint64)((uint32_t)top + (uint32_t)height - 1) << 48);
		gcSetAD(&vd.gifPacket.scissor, scissor, 0x40);
		if (enableAlpha_g) gcSetAD(&vd.gifPacket.test, 0x5360d, 0x47);
		else gcSetAD(&vd.gifPacket.test, 0x5360c, 0x47);
		if (enableAlpha_g) gcSetAD(&vd.gifPacket.alpha, 0x44, 0x42);
		else gcSetAD(&vd.gifPacket.alpha, 0x2a, 0x42);
		uint64 dimx = getFullDIMX();
		vd.gifPacket.dimx._anon0.data = dimx;
		gcSetAD(&vd.gifPacket.clamp, 0, 8);
		vd.gifPacket.dimx._anon0.addr = 0x44;
		float hyperlowMaxZ = (*vpp)->getHyperlowMaxZ();
		float range = hyperlowMaxZ - 0.5f;
		vd.hyperlowClipScaleZ = 2.0f / range;
		vd.hyperlowClipTranslateZ = -(hyperlowMaxZ + 0.5f) / range;
		AP_F4(vd.shadowDirection.m_Vector)[3] = AP_F4((*vpp)->hyperlowNearPlane_m.m_Vector)[3];
	}
	vu.texturePassGifPacket.tag = gcTag(0x1000000000008002ull, 0xe);
	vu.dummyGifPacket.tag = gcTag(0x1000000000008000ull, 0xe);
	unsigned int frameBuffer = getFrameBufferAddress();
	vu.lightingPassGifPacket.tag = gcTag(0x1000000000008002ull, 0xe);
	gcSetAD(&vu.texturePassGifPacket.dthe, 1, 0x45);
	gcSetAD(&vu.texturePassGifPacket.frame, (uint64)(frameBuffer >> 11) | ((uint64)(screenWidth_g >> 6) << 16), 0x4c);
	unsigned int lightingBuffer = getLightingBufferAddress();
	gcSetAD(&vu.lightingPassGifPacket.dthe, 1, 0x45);
	gcSetAD(&vu.lightingPassGifPacket.frame, (uint64)(lightingBuffer >> 11) | ((uint64)(screenWidth_g >> 6) << 16) | 0xa000000, 0x4c);
	uint64 envMapPrim = getEnvMapPRIM();
	vu.envmapPass1GifPacket.tag =
	    gcTag(((uint64)(int64_t)(int32_t)envMapPrim << 47) | 0x400000008006ull | 0x1000000000000000ull, 0xe);
	bool shadowed = false;
	if (this->renderer_m->shadowEnvMaps_m) shadowed = !this->renderer_m->moodSettings_m.indoors;
	unsigned int pass2Buffer;
	if (shadowed) {
		unsigned int lb = getLightingBufferAddress();
		gcSetAD(&vu.envmapPass1GifPacket.frame, (uint64)(lb >> 11) | ((uint64)(screenWidth_g >> 6) << 16) | 0xa000000, 0x4c);
		pass2Buffer = getFrameBufferAddress();
	} else {
		unsigned int fb = getFrameBufferAddress();
		gcSetAD(&vu.envmapPass1GifPacket.frame, (uint64)(fb >> 11) | ((uint64)(screenWidth_g >> 6) << 16) | 0xa000000, 0x4c);
		pass2Buffer = getLightingBufferAddress();
	}
	gcSetAD(&vu.envmapPass2GifPacket.frame, (uint64)(pass2Buffer >> 11) | ((uint64)(screenWidth_g >> 6) << 16) | 0xa000000, 0x4c);
	vu.envmapPass1GifPacket.dthe = vu.texturePassGifPacket.dthe;
	gcSetAD(&vu.envmapPass2GifPacket.dthe, 0, 0x45);
	gcSetAD(&vu.envmapPass2GifPacket.alpha, 0x88, 0x42);
	gcSetAD(&vu.substanceGifPacket.miptbp1, 0, 0x34);
	gcSetAD(&vu.substanceGifPacket.prim, 4, 0);
	vu.packedGifTag = gcTag(0x1000000000008000ull, 0xe);
	vu.spriteGifTag = gcTag(0x610b400000008001ull, 0x512512);
	vu.alphaSpriteGifTag = gcTag(0x612b400000008001ull, 0x512512);
	this->vifFrameData_m.mscal = 0x14000000u | (0xd0u >> 3);
	gcSetAD(&vu.envmapPass1GifPacket.test, 0x51001, 0x47);
	vu.envmapPass2GifPacket.tag = gcTag(0x1000000000008006ull, 0xe);
	gcSetAD(&vu.envmapPass2GifPacket.tex1, 0x61, 0x14);
	gcSetAD(&vu.envmapPass2GifPacket.test, 0x51000, 0x47);
	gcSetAD(&vu.substanceGifPacket.tex0, 0, 6);
	gcSetAD(&vu.substanceGifPacket.tex1, 0, 0x14);
	this->vifFrameData_m.base = 0x30001fe;
	this->vifFrameData_m.offset = 0x2000101;
	vu.substanceGifPacket.tag = gcTag(0x1000000000008004ull, 0xe);
	gcSetAD(&vu.envmapPass1GifPacket.alpha, 0x88, 0x42);
	gcSetAD(&vu.envmapPass1GifPacket.tex0, 0, 6);
	gcSetAD(&vu.envmapPass1GifPacket.tex1, 0x61, 0x14);
	gcSetAD(&vu.envmapPass2GifPacket.tex0, 0, 6);
	this->vifFrameData_m.nop3 = 0;
	struct DmaEntry *entry = addDmaRef(this->dmaBuffer_m, nullptr, (u_long128 *)&this->vifFrameData_m, 0x5f);
	entry->_anon0.refEntry.refTag.p[0] = 0x1000101;
	entry->_anon0.refEntry.refTag.p[1] = 0x6c5e4000;
	entry->_anon0.refEntry.nextTag.p[1] = 0;
	entry->_anon0.refEntry.nextTag.p[0] = 0;
	struct GifPacket *packet = getClearScreenPacket();
	unsigned int packetSizeInQW = packet->getSizeInQW();
	entry = addDmaRef(this->dmaBuffer_m, nullptr, (u_long128 *)packet, packetSizeInQW);
	entry->_anon0.refEntry.nextTag.p[1] = 0;
	entry->_anon0.refEntry.refTag.p[1] = packetSizeInQW | 0x50000000;
	entry->_anon0.refEntry.refTag.p[0] = 0;
	entry->_anon0.refEntry.nextTag.p[0] = 0;
	packet = getInitGSPacket();
	packetSizeInQW = packet->getSizeInQW();
	entry = addDmaRef(this->dmaBuffer_m, nullptr, (u_long128 *)packet, packetSizeInQW);
	entry->_anon0.refEntry.nextTag.p[1] = 0;
	entry->_anon0.refEntry.refTag.p[1] = packetSizeInQW | 0x50000000;
	entry->_anon0.refEntry.refTag.p[0] = 0;
	entry->_anon0.refEntry.nextTag.p[0] = 0;
	addGlobalRoutineSetLoader(this->dmaBuffer_m, nullptr, 0);
}

// 0x32c978 binLightingInformationDifferent
bool binLightingInformationDifferent(struct BinInformation *binInformationTable, uint8 *binInformationIndex, int binIndex) {
	// locals in the PS2 build (incl. inlined callees):
	// int indexA;
	// int indexB;
	// struct BinInformation *a;
	// struct BinInformation *b;
	// struct MAv4 &rhs;
	// uint64_t result64;
	// uint128_t resultI;
	// unsigned int i;
	if (binIndex == 0) return true;
	struct BinInformation &prev = binInformationTable[binInformationIndex[binIndex - 1]];
	struct BinInformation &cur = binInformationTable[binInformationIndex[binIndex]];
	if (!gcNearlyEqual(cur.ambientColour, prev.ambientColour)) return true;
	for (int i = 0; i < 3; i++) {
		if (!gcNearlyEqual(cur.lightColour[i], prev.lightColour[i])) return true;
	}
	return false;
}

// 0x32caa0 binDirectionInformationDifferent
bool binDirectionInformationDifferent(struct BinInformation *binInformationTable, uint8 *binInformationIndex, int binIndex) {
	// locals in the PS2 build (incl. inlined callees):
	// int indexA;
	// int indexB;
	// struct BinInformation *a;
	// struct BinInformation *b;
	// unsigned int i;
	// uint64_t result64;
	// uint128_t resultI;
	if (binIndex == 0) return true;
	struct BinInformation &prev = binInformationTable[binInformationIndex[binIndex - 1]];
	struct BinInformation &cur = binInformationTable[binInformationIndex[binIndex]];
	for (int i = 0; i < 3; i++) {
		if (!gcNearlyEqual(cur.lightDirection[i], prev.lightDirection[i])) return true;
	}
	return false;
}

// 0x32cb70 GeometryChain::makeBinInformation
void GeometryChain::makeBinInformation() {
	// locals in the PS2 build (incl. inlined callees):
	// struct PS2Viewport *viewport;
	// unsigned int i;
	// unsigned int light;
	// unsigned int which;
	// MAreal dummy;
	// uint128_t t1;
	// uint128_t t2;
	// unsigned int binIndex;
	// unsigned int viewport;
	struct FrameData &fd = this->rendererFrameData_m;
	struct PS2Viewport *vp = fd.viewport[1].viewport;
	if (vp == nullptr) return;
	for (int b = 0; b < 7; b++) {
		struct BinInformation &bi = fd.binInformation[b];
		gcSet(bi.ambientColour, vp->ambientColour_m);
		for (int k = 0; k < 3; k++) {
			gcScaled(bi.lightColour[k], vp->lightColours_m[k], vp->brightness_m);
			gcSet(bi.lightDirection[k], vp->lightDirections_m[k]);
		}
	}
	struct BinInformation *bins = fd.binInformation;
	gcSet4(bins[1].lightColour[0], 0.0f, 0.0f, 0.0f, 0.0f);
	gcSet4(bins[2].lightColour[0], 0.0f, 0.0f, 0.0f, 0.0f);
	gcScaled(bins[1].lightColour[1], vp->lightColours_m[0], vp->brightness_m);
	gcSet(bins[1].lightDirection[1], vp->lightDirections_m[0]);
	gcScaled(bins[2].lightColour[1], vp->lightColours_m[0], vp->brightness_m);
	gcSet4(bins[3].lightColour[0], 0.0f, 0.0f, 0.0f, 0.0f);
	gcSet4(bins[3].lightColour[1], 0.0f, 0.0f, 0.0f, 0.0f);
	gcSet(bins[2].lightDirection[1], vp->lightDirections_m[0]);
	gcSet4(bins[3].ambientColour, 1.0f, 1.0f, 1.0f, 0.0f);
	gcScaled(bins[3].lightColour[2], vp->lightColours_m[2], vp->brightness_m);
	gcScaled(bins[4].ambientColour, vp->ambientColour_m, carAmbientAmount_g);
	float carLight = carLightAmount_g;
	for (int k = 0; k < 3; k++) {
		struct MAv4 lit;
		gcScaled(lit, vp->lightColours_m[k], vp->brightness_m);
		gcScaled(bins[4].lightColour[k], lit, carLight);
	}
	gcSet4(bins[5].lightColour[0], 0.0f, 0.0f, 0.0f, 0.0f);
	gcSet4(bins[6].lightColour[0], 0.0f, 0.0f, 0.0f, 0.0f);
	gcScaled(bins[5].lightColour[2], vp->lightColours_m[2], vp->brightness_m);
	gcSet4(bins[6].ambientColour, 1.0f, 1.0f, 1.0f, 0.0f);
	gcScaled(bins[6].lightColour[2], vp->lightColours_m[2], vp->brightness_m);
	// per render bin: which BinInformation entry each viewport uses
	for (unsigned int bin = 0; bin < 91; bin++) {
		for (unsigned int v = 0; v < 2; v++) {
			struct ViewportData &vd = fd.viewport[v];
			if (vd.viewport == nullptr) continue;
			if (v != 1) {
				vd.binInformationIndex[bin] = 6;
				continue;
			}
			if (bin < 7) vd.binInformationIndex[bin] = 2;
			else if (bin < 0x27) vd.binInformationIndex[bin] = 0;
			else vd.binInformationIndex[bin] = 3;
			switch (bin) { // jump table 0x44da40 (bin - 6 < 0x29)
			case 6:
			case 27:
				vd.binInformationIndex[bin] = 1;
				break;
			case 21:
			case 22:
			case 23:
			case 31:
				vd.binInformationIndex[bin] = 4;
				break;
			case 46:
				vd.binInformationIndex[bin] = 5;
				break;
			default:
				break;
			}
		}
	}
}

// 0x32ce88 GeometryChain::addBin
void GeometryChain::addBin(struct DmaEntry *prev, unsigned int binIndex, struct BinData *binData, unsigned int firstChain) {
		// locals in the PS2 build (incl. inlined callees):
	// bool addedBinInformation;
	// struct DmaEntry *entry;
	// unsigned int viewport;
	// int index;
	// unsigned int destVUAddress;
	// struct DmaNextEntry *entry;
	// struct BinDirectioner *binDirectioner;
	// unsigned int i;
	// struct MAv4 y;
	// uint64 a;
	// struct DmaBuffer *buffer;
	// struct DmaEntry *thisEntry;
	// struct DmaEntry *link;
	// struct DmaEntry *result;
	// struct DmaEntry *nextEntry;
	// uint64 low;
	// uint64 tag;
	bool addedBinInformation = false;
	struct DmaEntry *entry = prev;
	for (unsigned int viewport = 0; viewport < 2; viewport++) {
		struct ViewportData *vd = &this->rendererFrameData_m.viewport[viewport];
		if (vd->viewport == nullptr) continue;
		if (binLightingInformationDifferent(this->rendererFrameData_m.binInformation, vd->binInformationIndex, (int)binIndex)) {
			// ambient (w = -0.31578946 / fov) and the three light colours: UNPACK V4-32 x4 to 0x10 + 0x1d * viewport
			entry = addDmaNext(this->dmaBuffer_m, entry, 4);
			entry->_anon0.refEntry.refTag.p[0] = binIndex;
			entry->_anon0.refEntry.refTag.p[1] = ((0x10 + viewport * 0x1d) | 0x4000 | 0x40000) | 0x6c000000;
			struct BinInformation *info = &this->rendererFrameData_m.binInformation[vd->binInformationIndex[binIndex]];
			uint8 *data = (uint8 *)entry + 0x10;
			memcpy(data + 0x30, &info->ambientColour, 16);
			float w = -(BITCAST(float, 0x3ea1af29) / vd->viewport->fieldOfView_m);
			memcpy(data + 0x3c, &w, 4);
			for (int k = 0; k < 3; k++) memcpy(data + k * 0x10, &info->lightColour[k], 16);
			addedBinInformation = true;
		}
		if (binDirectionInformationDifferent(this->rendererFrameData_m.binInformation, vd->binInformationIndex, (int)binIndex)) {
			// light directions: STMASK 0xc0c0c0c0 + UNPACK V3-32 (masked) x3 to 0xd + 0x1d * viewport
			entry = addDmaNext(this->dmaBuffer_m, entry, 3);
			entry->_anon0.refEntry.refTag.p[0] = 0x20000000;
			entry->_anon0.refEntry.refTag.p[1] = 0xc0c0c0c0;
			uint8 *data = (uint8 *)entry + 0x10;
			uint32_t unpack = (0xd + viewport * 0x1d) | 0x4000 | 0x30000 | 0x68000000 | 0x10000000;
			memcpy(data, &unpack, 4);
			struct BinInformation *info = &this->rendererFrameData_m.binInformation[vd->binInformationIndex[binIndex]];
			for (int k = 0; k < 3; k++) memcpy(data + 4 + k * 0xc, &info->lightDirection[k], 12);
			uint32_t zero = 0, stmask = 0x20000000;
			memcpy(data + 0x2c, &zero, 4);
			memcpy(data + 0x28, &stmask, 4);
			addedBinInformation = true;
		}
		bool dimxDifferent = true;
		if (binIndex != 0) {
			uint64 dimxThis = getDIMX(binIndex);   // PS2 calls getDIMX(binIndex) first
			dimxDifferent = dimxThis != getDIMX(binIndex - 1);
		}
		if (dimxDifferent) {
			// DIMX register (A+D 0x44) to 0x1a + 0x1d * viewport
			entry = addDmaNext(this->dmaBuffer_m, entry, 1);
			addedBinInformation = true;
			entry->_anon0.refEntry.refTag.p[0] = binIndex;
			entry->_anon0.refEntry.refTag.p[1] = ((0x1a + viewport * 0x1d) | 0x4000 | 0x10000) | 0x6c000000;
			uint64 dimx = getDIMX(binIndex);
			uint64 addr = 0x44;
			memcpy((uint8 *)entry + 0x10, &dimx, 8);
			memcpy((uint8 *)entry + 0x18, &addr, 8);
		}
	}
	if (!addedBinInformation) {
		entry = addDmaNext(this->dmaBuffer_m, entry, 0);
		entry->_anon0.refEntry.refTag.p[0] = binIndex;
		entry->_anon0.refEntry.refTag.p[1] = 0;
	}
	if (binIndex == 0x23) entry = gcAddDthe(this->dmaBuffer_m, entry, 0);
	if (binIndex == 0x24) entry = gcAddDthe(this->dmaBuffer_m, entry, 1);
	this->vifFrameData_m.data.texturePassGifPacket.dthe.a_d = gcTag(1, 0x45);
	this->vifFrameData_m.data.lightingPassGifPacket.tag = gcTag(0x1000000000008002ull, 0xe);
	if (binIndex == 0x27) entry = gcAddFrame(this->dmaBuffer_m, entry, 0x3d, gcFrame(getFrameBufferAddress()), 0);
	if (binIndex == 0x25) {
		if (renderer_g->moodSettings_m.enableHeadLights) entry = gcAddFrame(this->dmaBuffer_m, entry, 0x3d, gcFrame(getFrameBufferAddress()) | 0x8000000000000000ull, 0);
		else entry = gcAddFrame(this->dmaBuffer_m, entry, 0x3d, gcFrame(getFrameBufferAddress()) | 0xa000000 | 0x8000000000000000ull, 1);
	}
	if (binIndex == 0x26) {
		if (renderer_g->moodSettings_m.enableHeadLights) entry = gcAddFrame(this->dmaBuffer_m, entry, 0x3d, gcFrame(getFrameBufferAddress()), 0);
		else entry = gcAddFrame(this->dmaBuffer_m, entry, 0x3d, gcFrame(getFrameBufferAddress()) | 0xa000000, 1);
	}
	if (binIndex == 0x36) {
		entry = gcAddFrame(this->dmaBuffer_m, entry, 0x3d, gcFrame(getFrameBufferAddress()) | 0x7fffffff00000000ull, 0);
		entry = gcAddFrame(this->dmaBuffer_m, entry, 0x41, gcFrame(getLightingBufferAddress()) | 0x7fffffff00000000ull, 0);
	}
	if (binIndex == 0x37 || binIndex == 5 || binIndex == 0x27) {
		entry = gcAddFrame(this->dmaBuffer_m, entry, 0x3d, gcFrame(getFrameBufferAddress()) | 0x8000000000000000ull, 0);
		entry = gcAddFrame(this->dmaBuffer_m, entry, 0x41, gcFrame(getLightingBufferAddress()) | 0x8000000000000000ull, 0);
	}
	if (binIndex == 0x46 || binIndex == 9 || binIndex == 0x28) {
		if (binIndex == 9) entry = gcAddFrame(this->dmaBuffer_m, entry, 0x3d, gcFrame(getFrameBufferAddress()) | 0xa000000, 1);
		else entry = gcAddFrame(this->dmaBuffer_m, entry, 0x3d, gcFrame(getFrameBufferAddress()), 0);
		if (binIndex == 9) entry = gcAddFrame(this->dmaBuffer_m, entry, 0x41, gcFrame(getLightingBufferAddress()) | 0xa000000, 1);
		else entry = gcAddFrame(this->dmaBuffer_m, entry, 0x41, gcFrame(getLightingBufferAddress()), 0);
	}
	if (binIndex == 1 || binIndex == 7) {
		if (binIndex == 1) entry = gcAddFrame(this->dmaBuffer_m, entry, 0x3d, gcFrame(getFrameBufferAddress()) | 0x8000000000000000ull, 0);
		else entry = gcAddFrame(this->dmaBuffer_m, entry, 0x3d, gcFrame(getFrameBufferAddress()) | 0xa000000 | 0x8000000000000000ull, 1);
	}
	binData->binHead = entry;
	this->addChainPair(entry, firstChain, binData, binIndex);
}

// 0x32dd10 GeometryChain::initGeometryChain
void GeometryChain::initGeometryChain(struct PS2Renderer *renderer, struct DmaBuffer *dmaBuffer) {
  this->dmaBuffer_m = dmaBuffer;
  this->renderer_m = renderer;
  return;
}

// 0x32dd20 GeometryChain::setViewportFrameData
void GeometryChain::setViewportFrameData(struct PS2Viewport *viewport) {
                    /* inlined from z:/projects/shared-all/include/ps2/viewport.h */
                    /* end of inlined section */
  if (viewport->index_m < 2) {
    (this->rendererFrameData_m).viewport[viewport->index_m].viewport = viewport;
  }
  return;
}

// 0x32dd48 GeometryChain::resetViewportFrameData
void GeometryChain::resetViewportFrameData() {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int index;
  uint index;
  ViewportData *pVVar2;
  
  pVVar2 = (this->rendererFrameData_m).viewport;
  index = 0;
  do {
    pVVar2->viewport = nullptr;
    index = index + 1;
    pVVar2 = pVVar2 + 1;
  } while (index < 2);
  return;
}

// 0x32dd70 GeometryChain::addChainPair
void GeometryChain::addChainPair(struct DmaEntry *prev, unsigned int firstChainIndex, struct BinData *binData, unsigned int bin) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int endOfListFlag;
	// struct DmaEntry *entry;
  DmaEntry *entry;
  int iVar2;
  uint uVar3;
  unsigned int uVar4;
  uint uVar5;
  
  uVar5 = 0x8000;
  binData->firstChainPairIndex = firstChainIndex;
  if (bin != 0x5a) {
    uVar5 = 0;
  }
  (binData->currentChainPair).firstChainIndex = firstChainIndex;
  entry = addDmaNext(this->dmaBuffer_m,prev,0);
  // negu wraps: |INT_MIN| stays INT_MIN (< 2)
  uint32_t distance = bin - 0x22;
  if ((int32_t)distance < 0) {
    distance = 0u - distance;
  }
  iVar2 = (int)distance;
  (entry->_anon0).refEntry.refTag.p[0] = 0;
  if ((iVar2 < 2) || (uVar3 = 0x13000000, bin == 0x5a)) {
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/vif.h */
    uVar3 = 0x93000000;
                    /* end of inlined section */
  }
  (entry->_anon0).refEntry.refTag.p[1] = uVar5 | uVar3 | firstChainIndex + 1;
  (binData->currentChainPair).chain.flusha = entry;
  uVar4 = getTextureBufferAddress(bin);
  (binData->currentChainPair).chain.freeVramAddress = uVar4;
  uVar4 = getTextureBufferSizeInWords(bin);
  (binData->currentChainPair).chain.remainingVram = uVar4;
  return;
}

// 0x32de38 GeometryChain::startDma
void GeometryChain::startDma() {
  startDmaChain(this->dmaBuffer_m,1,true);
  return;
}

// 0x32de60 GeometryChain::unstallDma
void GeometryChain::unstallDma() {
	dpl_hw_w32(0x10003c10, 8);   // VIF1_FBRST: STC (cancel the stall)
}

