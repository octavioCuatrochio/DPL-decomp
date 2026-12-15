// STATUS: PORTED untested: 0x32aba0 0x32ae88 0x32b138 0x32b288 0x32b3c8 0x32b870 (PS2 crashes on random substances/materials) 0x32aaa0 0x32b658 (garbage DMA storage) | all untested asm-reviewed line by line 2026-12-12
// bucket: platform   PS2 file: Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/displaylist.cpp
// Bodies: python3 -I tools/agent.py body Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/displaylist.cpp
#include "dpl.h"
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "ps2_hw.h"
#include "ps2_sdk.h"
#include "ps2_vu0_regs.h"
#include <cstring>

// dma.h addDmaNext (inlined): a NEXT entry of dataSizeInQW qwords spliced after prev; p[0] = 0 (VIF NOP),
// p[1] = DIRECT dataSizeInQW (0x50000000). The caller has already fetched thisEntry and advanced firstEmpty.
static void dlLinkDirect(struct DmaEntry *prev, struct DmaEntry *thisEntry, uint32_t direct) {
	uint8 *link = (uint8 *)prev;
	uint8 id = link[3];
	unsigned int offset = id & 0x10;
	if ((id & 0x40) != 0) offset = (offset + prev->_anon0.refEntry.refTag.qwc) & 0xff;
	uint32_t nextEntry;
	memcpy(&nextEntry, link + offset + 4, 4);
	dpl_store32(link + offset + 4, thisEntry);
	thisEntry->_anon0.refEntry.refTag.next = nextEntry;
	thisEntry->_anon0.refEntry.refTag.p[0] = 0;
	thisEntry->_anon0.refEntry.refTag.p[1] = direct;
}

static struct DmaEntry *dlTakeEntry(struct DmaBuffer *buffer, unsigned int dataSizeInQW) {
	struct DmaEntry *thisEntry = (struct DmaEntry *)buffer->firstEmpty;
	buffer->firstEmpty = (u_long128 *)((uint8 *)thisEntry + dataSizeInQW * 16 + 0x10);
	return thisEntry;
}

// the sprite's substance: animated material, or substance whichSubstance % numSubstances (divu)
static struct Substance *dlSpriteSubstance(struct Material *material, int whichSubstance) {
	if (material->materialType_m == 1) return material->getAnimatedSubstance();
	unsigned int n = material->numSubstances_m;
	unsigned int which = (unsigned int)whichSubstance;
	unsigned int index = n != 0 ? which % n : which;   // divu by 0: HI = rs
	return dpl_ptr32<struct Substance>(dpl_ptr32<struct SubstanceReference>(material->_anon12.firstSubstanceReference_m)[index]._anon0.substance_m);
}

static struct Substance *dlStripSubstance(struct Material *material) {
	if (material->materialType_m == 1) return material->getAnimatedSubstance();
	return dpl_ptr32<struct Substance>(dpl_ptr32<struct SubstanceReference>(material->_anon12.firstSubstanceReference_m)[0]._anon0.substance_m);
}

// 0x32aaa0 DisplayList::resetDisplayList
void DisplayList::resetDisplayList() {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
  unsigned int firstChain;
  DmaBuffer *buffer;
  BinData *binData;
  unsigned int bin;
  
  buffer = &this->dmaBuffer_m;
  bin = 0x5a;
  initialiseDmaBuffer(buffer,this->dmaBufferStorage_m,this->dmaBufferSizeInQW_m);
  ((TextureChains *)(&this->textureChains_m))->initTextureChains(this->renderer_m, buffer);
  ((GeometryChain *)(&this->geometryChain_m))->initGeometryChain(this->renderer_m, buffer);
  this->numVsyncsSeen_m = 0;
  this->running_m = false;
  this->completed_m = false;
  this->numFrames_m = 2;
  ((GeometryChain *)(&this->geometryChain_m))->makeBinInformation();
  binData = this->binData_m + 0x5a;
  do {
    firstChain = ((TextureChains *)(&this->textureChains_m))->allocateChainPair(bin, 0);
    ((GeometryChain *)(&this->geometryChain_m))->addBin((DmaEntry *)0x0, bin, binData, firstChain);
    bin = bin - 1;
    binData = binData + -1;
  } while (-1 < (int)bin);
  this->wantScreenShot_m = false;
  this->zShotBuffer_m = 0;
  this->currentViewport_m = nullptr;
  this->polyCount_m = 0;
  this->textureCount_m = 0;
  textureTotal_g = 0;
  this->subModelCount_m = 0;
  ((MungedCluts *)(&this->mungedCluts_m))->init();
  this->numRoutineSetLoaders_m = 0;
  return;
}

// 0x32aba0 DisplayList::addSubstance
struct DmaEntry *DisplayList::addSubstance(struct Substance *substance, unsigned int routineSet, struct MAv4 *mungeColour, float mungeDamage, bool *isNew) {
	// locals in the PS2 build (incl. inlined callees):
	// struct DmaEntry *result;
	// struct BinData *binData;
	// unsigned int thisFrame;
	// unsigned int vramAddress;
	// uint32 data;
	// uint128_t t1;
	// uint128_t t2;
	// unsigned int routineSet;
	// unsigned int which;
	// unsigned int bit;
  byte bVar1;
  uint frameNumber_m2;
  unsigned int vramAddr;
  DmaEntry *pDVar3;
  ulong uVar4;
  SubstancePrivateData *pSVar5;
  MAv4 colour;
  
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/displaylist.h
                        */
                    /* end of inlined section */
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
  bVar1 = substance->bin_m;
                    /* inlined from z:/projects/shared-all/include/ps2/renderer.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/shared-all/include/ps2/renderer.h */
  frameNumber_m2 = this->renderer_m->frameNumber_m;
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/displaylist.h
                        */
                    /* end of inlined section */
  vramAddr = getTextureBufferAddress((uint)bVar1);
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/displaylist.h
                        */
  if (isNew != nullptr) {
    *isNew = false;
  }
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
                    /* end of inlined section */
  if ((uint)(ushort)dpl_ptr32<struct SubstancePrivateData>(substance->privateData_m)->lastFrame == (frameNumber_m2 & 0xffff)) {
    bVar1 = substance->substanceType_m;
  }
  else {
    if (isNew != nullptr) {
      *isNew = true;
    }
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
                    /* end of inlined section */
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
    dpl_ptr32<struct SubstancePrivateData>(substance->privateData_m)->lastFrame = (uint16)frameNumber_m2;
                    /* inlined from z:/projects/shared-all/include/ps2/viewport.h */
                    /* end of inlined section */
    ((TextureChains *)(&this->textureChains_m))->addSubstance(substance, this->binData_m[bVar1].currentChainPair.firstChainIndex, vramAddr, this->binData_m[bVar1].currentChainPair.chain.flusha, this->currentViewport_m->index_m);
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
    dpl_ptr32<struct SubstancePrivateData>(substance->privateData_m)->routineSetUsed = '\0';
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
    bVar1 = substance->substanceType_m;
  }
                    /* end of inlined section */
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
                    /* end of inlined section */
  if ((bVar1 & 0xf) == 2) {
    if (mungeColour == nullptr) {
                    /* inlined from z:/projects/maths/maConstructors.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/maConstructors.h */
                    /* end of inlined section */
                    /* inlined from z:/projects/maths/PS2/ma4vectors.h */
      uVar4 = SUB168(ZEXT416(0x3f800000),0) << 0x20 | SUB168(ZEXT416(0x3f800000),0);
      AP_SET4(colour.m_Vector, BITCAST(float,(int)uVar4), BITCAST(float,(int)(uVar4 >> 0x20)), 1.0f, 0.0f);
                    /* end of inlined section */
    }
    else {
      colour = *mungeColour;
    }
    pDVar3 = ((MungedCluts *)(&this->mungedCluts_m))->addMunger(&this->dmaBuffer_m, vramAddr, substance, colour, mungeDamage, routineSet, isNew);
    pSVar5 = dpl_ptr32<struct SubstancePrivateData>(substance->privateData_m);
  }
  else {
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
    pDVar3 = dpl_ptr32<DmaEntry>((uint)dpl_ptr32<struct SubstancePrivateData>(substance->privateData_m)->routineSetsHigh[routineSet] << 0x14 | (uint)(ushort)dpl_ptr32<struct SubstancePrivateData>(substance->privateData_m)->routineSetsLow[routineSet] << 4);
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
    pSVar5 = dpl_ptr32<struct SubstancePrivateData>(substance->privateData_m);
  }
                    /* end of inlined section */
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
                    /* end of inlined section */
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
                    /* end of inlined section */
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
  pSVar5->routineSetUsed = pSVar5->routineSetUsed | (byte)(1 << (routineSet & 0x1f));
                    /* end of inlined section */
  return pDVar3;
}

// 0x32ad40 DisplayList::addRoutineSetPackets
void DisplayList::addRoutineSetPackets() {
	// locals in the PS2 build (incl. inlined callees):
	// int lastRoutineSetUsed;
	// unsigned int chain;
	// struct Substance *substance;
	// unsigned int routineSet;
	// unsigned int bit;
	// unsigned int which;
	unsigned int thisChain = this->textureChains_m.firstChain_m[0];
	unsigned int lastRoutineSetUsed = 0xffffffff;   // kept across substances and chains (as the PS2 does)
	while (thisChain != 0) {
		struct Substance *substance = this->textureChains_m.firstSubstance_m[thisChain];
		while (substance != nullptr) {
			for (unsigned int routineSet = 0; routineSet < 5; routineSet++) {
				struct SubstancePrivateData *privateData = dpl_ptr32<struct SubstancePrivateData>(substance->privateData_m);
				if ((privateData->routineSetUsed & (1u << (routineSet & 0x1f))) == 0) continue;
				if (routineSet == lastRoutineSetUsed) continue;
				uint32_t routines = (uint32_t)privateData->routineSetsHigh[routineSet] << 0x14 | (uint32_t)privateData->routineSetsLow[routineSet] << 4;
				lastRoutineSetUsed = routineSet;
				addRoutineSetLoader(&this->dmaBuffer_m, dpl_ptr32<DmaEntry>(routines), routineSet);
				this->numRoutineSetLoaders_m = this->numRoutineSetLoaders_m + 1;
			}
			struct SubstancePrivateData *privateData = dpl_ptr32<struct SubstancePrivateData>(substance->privateData_m);
			uint32_t next = (uint32_t)privateData->nextSubstanceHigh << 0x12 | (uint32_t)privateData->nextSubstanceLow << 2;
			substance = dpl_ptr32<struct Substance>(next);
		}
		thisChain = this->textureChains_m.getNextChain(thisChain);
	}
}

// 0x32ae88 DisplayList::addSprites
struct DmaEntry *DisplayList::addSprites(struct SSpriteInstance *sprites, struct PS2Viewport *viewport) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SSpriteInstance *sprites;
	// struct Material *material;
	// unsigned int which;
	// struct DmaEntry *prev;
	// unsigned int packetSize;
	// unsigned int dataSizeInQW;
	// struct DmaEntry *thisEntry;
	// struct DmaEntry *link;
	// struct DmaEntry *result;
	// struct DmaEntry *nextEntry;
	// unsigned int size;
	struct Material *material = findMaterial(sprites->materialID, nullptr);
	struct Substance *substance = dlSpriteSubstance(material, sprites->whichSubstance);
	if (substance == nullptr) return nullptr;
	struct DmaBuffer *buffer = &this->dmaBuffer_m;
	if ((substance->flags_m & 8) != 0) {
		struct DmaEntry *prev = this->addSubstance(substance, 0, nullptr, 0.0f, nullptr);
		struct DmaEntry *thisEntry = dlTakeEntry(buffer, 0xd9);
		thisEntry->_anon0.refEntry.refTag.qwc = 0xd9;
		thisEntry->_anon0.refEntry.refTag.id = 0x20;
		dlLinkDirect(prev, thisEntry, 0x500000d9);
		((OccludedSpritePacket *)&thisEntry->_anon0.refEntry.nextTag)->init(substance, sprites, viewport);
		return thisEntry;
	}
	if (substance->bin_m < 0x22) {
		// the lighting-buffer pass first (its entry is not returned)
		struct DmaEntry *prev = this->addSubstance(substance, 0, nullptr, 0.0f, nullptr);
		unsigned int dataSizeInQW = ((sprites->numSprites * 0x28 + 0xf) >> 4) + 0xf;
		struct DmaEntry *thisEntry = dlTakeEntry(buffer, dataSizeInQW);
		thisEntry->_anon0.refEntry.refTag.id = 0x20;
		thisEntry->_anon0.refEntry.refTag.qwc = (uint16)dataSizeInQW;
		dlLinkDirect(prev, thisEntry, dataSizeInQW | 0x50000000);
		((SpritePacket *)&thisEntry->_anon0.refEntry.nextTag)->init(substance, sprites, viewport, true);
	}
	struct DmaEntry *prev = this->addSubstance(substance, 0, nullptr, 0.0f, nullptr);
	unsigned int dataSizeInQW = ((sprites->numSprites * 0x28 + 0xf) >> 4) + 0xf;
	struct DmaEntry *thisEntry = dlTakeEntry(buffer, dataSizeInQW);
	thisEntry->_anon0.refEntry.refTag.id = 0x20;
	thisEntry->_anon0.refEntry.refTag.qwc = (uint16)dataSizeInQW;
	dlLinkDirect(prev, thisEntry, dataSizeInQW | 0x50000000);
	((SpritePacket *)&thisEntry->_anon0.refEntry.nextTag)->init(substance, sprites, viewport, false);
	return thisEntry;
}

// 0x32b138 DisplayList::addUntexturedSprites
struct DmaEntry *DisplayList::addUntexturedSprites(struct SSpriteInstance *sprites, struct PS2Viewport *viewport) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SSpriteInstance *sprites;
	// struct Material *material;
	// unsigned int which;
	// struct DmaEntry *prev;
	// unsigned int packetSize;
	// unsigned int dataSizeInQW;
	// struct DmaEntry *thisEntry;
	// struct DmaEntry *link;
	// struct DmaEntry *result;
	// struct DmaEntry *nextEntry;
	// unsigned int size;
	struct Material *material = findMaterial(sprites->materialID, nullptr);
	struct Substance *substance = dlSpriteSubstance(material, sprites->whichSubstance);
	if (substance == nullptr) return nullptr;
	struct DmaEntry *prev = this->addSubstance(substance, 0, nullptr, 0.0f, nullptr);
	unsigned int dataSizeInQW = ((sprites->numSprites * 0x18 + 0xf) >> 4) + 0xa;
	struct DmaEntry *thisEntry = dlTakeEntry(&this->dmaBuffer_m, dataSizeInQW);
	thisEntry->_anon0.refEntry.refTag.id = 0x20;
	thisEntry->_anon0.refEntry.refTag.qwc = (uint16)dataSizeInQW;
	dlLinkDirect(prev, thisEntry, dataSizeInQW | 0x50000000);
	((UntexturedSpritePacket *)&thisEntry->_anon0.refEntry.nextTag)->init(substance, sprites, viewport);
	return thisEntry;
}

// 0x32b288 DisplayList::addStrips
struct DmaEntry *DisplayList::addStrips(struct PS2StripInstance *strips, struct PS2Viewport *viewport) {
	// locals in the PS2 build (incl. inlined callees):
	// struct PS2StripInstance *strips;
	// struct Material *material;
	// struct DmaEntry *prev;
	// unsigned int dataSizeInQW;
	// struct DmaEntry *thisEntry;
	// struct DmaEntry *link;
	// struct DmaEntry *result;
	// struct DmaEntry *nextEntry;
	// unsigned int size;
	struct Material *material = findMaterial(strips->materialID, nullptr);
	struct Substance *substance = dlStripSubstance(material);
	if (substance == nullptr) return nullptr;
	struct DmaEntry *prev = this->addSubstance(substance, 0, nullptr, 0.0f, nullptr);
	unsigned int dataSizeInQW = strips->numVertices * 3 + 0xa;
	struct DmaEntry *thisEntry = dlTakeEntry(&this->dmaBuffer_m, dataSizeInQW);
	thisEntry->_anon0.refEntry.refTag.qwc = (uint16)dataSizeInQW;
	thisEntry->_anon0.refEntry.refTag.id = 0x20;
	// the DIRECT size is recomputed from strips->numVertices after the link store
	uint8 *link = (uint8 *)prev;
	uint8 id = link[3];
	unsigned int offset = id & 0x10;
	if ((id & 0x40) != 0) offset = (offset + prev->_anon0.refEntry.refTag.qwc) & 0xff;
	uint32_t nextEntry;
	memcpy(&nextEntry, link + offset + 4, 4);
	dpl_store32(link + offset + 4, thisEntry);
	thisEntry->_anon0.refEntry.refTag.next = nextEntry;
	thisEntry->_anon0.refEntry.refTag.p[0] = 0;
	thisEntry->_anon0.refEntry.refTag.p[1] = (strips->numVertices * 3 + 0xa) | 0x50000000;
	((StripPacket *)&thisEntry->_anon0.refEntry.nextTag)->init(substance, strips, viewport);
	return thisEntry;
}

// 0x32b3c8 DisplayList::addUntexturedStrips
struct DmaEntry *DisplayList::addUntexturedStrips(struct PS2StripInstance *strips, struct PS2Viewport *viewport) {
	// locals in the PS2 build (incl. inlined callees):
	// struct PS2StripInstance *strips;
	// struct Material *material;
	// struct DmaEntry *prev;
	// unsigned int dataSizeInQW;
	// struct DmaEntry *thisEntry;
	// struct DmaEntry *link;
	// struct DmaEntry *result;
	// struct DmaEntry *nextEntry;
	// unsigned int size;
	struct Material *material = findMaterial(strips->materialID, nullptr);
	struct Substance *substance = dlStripSubstance(material);
	if (substance == nullptr) return nullptr;
	struct DmaEntry *prev = this->addSubstance(substance, 0, nullptr, 0.0f, nullptr);
	unsigned int dataSizeInQW = strips->numVertices * 2 + 0x8;
	struct DmaEntry *thisEntry = dlTakeEntry(&this->dmaBuffer_m, dataSizeInQW);
	thisEntry->_anon0.refEntry.refTag.qwc = (uint16)dataSizeInQW;
	thisEntry->_anon0.refEntry.refTag.id = 0x20;
	// the DIRECT size is recomputed from strips->numVertices after the link store
	uint8 *link = (uint8 *)prev;
	uint8 id = link[3];
	unsigned int offset = id & 0x10;
	if ((id & 0x40) != 0) offset = (offset + prev->_anon0.refEntry.refTag.qwc) & 0xff;
	uint32_t nextEntry;
	memcpy(&nextEntry, link + offset + 4, 4);
	dpl_store32(link + offset + 4, thisEntry);
	thisEntry->_anon0.refEntry.refTag.next = nextEntry;
	thisEntry->_anon0.refEntry.refTag.p[0] = 0;
	thisEntry->_anon0.refEntry.refTag.p[1] = (strips->numVertices * 2 + 0x8) | 0x50000000;
	((UntexturedStripPacket *)&thisEntry->_anon0.refEntry.nextTag)->init(substance, strips, viewport);
	return thisEntry;
}

// 0x32b500 DisplayList::addEnvMapTextures
void DisplayList::addEnvMapTextures() {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int i;
	// struct Texture *envMap;
	// struct AddPixmapInfo pixmapInfo;
  Texture *envMap;
  unsigned int which;
  DmaBuffer *buffer;
  AddPixmapInfo pixmapInfo;
  
  which = 0;
  buffer = &this->dmaBuffer_m;
  do {
    envMap = getEnvMapTexture(which);
    pixmapInfo.vramAddress = getEnvMapAddr(which);
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
                    /* end of inlined section */
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
    pixmapInfo.which = 0;
                    /* end of inlined section */
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
    pixmapInfo.transferFormat = 3;
                    /* end of inlined section */
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
    pixmapInfo.transferWidth = 0x20;
    pixmapInfo.transferHeight = 0x20;
                    /* end of inlined section */
    pixmapInfo.sizeInQW = 0x100;
    envMap->addPixmaps(buffer, this->binData_m[0x16].currentChainPair.firstChainIndex + 1, 1, &pixmapInfo, this->binData_m[0x16].binHead);
    envMap = getEnvMapTexture(which);
    pixmapInfo.vramAddress = getEnvMapAddr(which);
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
    pixmapInfo.which = 0;
                    /* end of inlined section */
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
    pixmapInfo.transferFormat = 3;
                    /* end of inlined section */
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
    pixmapInfo.transferWidth = 0x20;
    pixmapInfo.transferHeight = 0x20;
                    /* end of inlined section */
    pixmapInfo.sizeInQW = 0x100;
    envMap->addPixmaps(buffer, this->binData_m[0x17].currentChainPair.firstChainIndex + 1, 1, &pixmapInfo, this->binData_m[0x17].binHead);
    envMap = getEnvMapTexture(which);
    pixmapInfo.vramAddress = getEnvMapAddr(which);
    which = which + 1;
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
                    /* end of inlined section */
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
    pixmapInfo.which = 0;
                    /* end of inlined section */
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
    pixmapInfo.transferFormat = 3;
                    /* end of inlined section */
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
    pixmapInfo.transferWidth = 0x20;
    pixmapInfo.transferHeight = 0x20;
                    /* end of inlined section */
    pixmapInfo.sizeInQW = 0x100;
    envMap->addPixmaps(buffer, this->binData_m[0x1e].currentChainPair.firstChainIndex + 1, 1, &pixmapInfo, this->binData_m[0x1e].binHead);
  } while (which < 2);
  return;
}

// 0x32b658 DisplayList::initDisplayList
void DisplayList::initDisplayList(struct PS2Renderer *renderer, u_long128 *dmaStorage, unsigned int storageSizeInQW) {
  this->renderer_m = renderer;
  this->dmaBufferSizeInQW_m = storageSizeInQW;
  this->dmaBufferStorage_m = dmaStorage;
  this->resetDisplayList();
  return;
}

// 0x32b680 DisplayList::finished
bool DisplayList::finished() {
  return (bool)(this->running_m ^ 1);
}

// 0x32b690 DisplayList::vsyncHandler
void DisplayList::vsyncHandler() {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 fbrst;
	if (stopVU1) {
		stopRenderer = true;
		stopVU1 = false;
		dpl_hw_w32(0x10003c10, 1);   // VIF1_FBRST: reset VIF1
		g_vu0_vi[28] = 0x504;        // ctc2 vi28 (FBRST): force break VU1
	}
	this->numVsyncsSeen_m = this->numVsyncsSeen_m + 1;
	if (this->completed_m && this->numFrames_m - 1 < this->numVsyncsSeen_m) {
		this->copy();
		this->running_m = false;
		this->completed_m = false;
	}
	if (5 < this->numVsyncsSeen_m && enable5SyncTrigger_g) TRIGGER_PA();
}

// 0x32b738 DisplayList::copy
void DisplayList::copy() {
                    /* inlined from z:/projects/shared-all/include/ps2/renderer.h */
                    /* end of inlined section */
  if (this->renderer_m->drawingEnabled_m == 0) {
    copyToDisplayBuffer();
  }
  return;
}

// 0x32b768 DisplayList::startDrawing
void DisplayList::startDrawing() {
	if (stopRenderer) return;
	this->dmaStartTime_m = AP_COP0_COUNT();   // mfc0 Count
	this->running_m = true;
	this->numVsyncsSeen_m = 0;
	this->completed_m = false;
	FlushCache(0);
	this->textureChains_m.startFirstChain(0);
	this->geometryChain_m.startDma();
	resetTextureDebugging();
}

// 0x32b7d0 DisplayList::vif1InterruptHandler
void DisplayList::vif1InterruptHandler() {
	if (stopRenderer) return;
	uint32_t code = dpl_hw_r32(0x10003c80);   // VIF1_CODE: the MARK/interrupting code
	uint32_t code2 = dpl_hw_r32(0x10003c80);
	unsigned int lastChainOfFrame = ((int32_t)code2 >> 0xf) & 1;
	this->textureChains_m.startNextChain(code & 0xff);
	this->geometryChain_m.unstallDma();
	if (lastChainOfFrame == 0) return;
	if (this->numFrames_m - 1 < this->numVsyncsSeen_m) {
		if (this->renderer_m->drawingEnabled_m == 0) copyToDisplayBuffer();
		this->running_m = false;
	} else {
		this->completed_m = true;
	}
}

// 0x32b870 DisplayList::addGifPacket
struct DmaEntry *DisplayList::addGifPacket(struct GifPacket *packet, struct Substance *substance, unsigned int bin, unsigned int packetSizeInQW) {
	// locals in the PS2 build (incl. inlined callees):
	// struct DmaEntry *prev;
	// struct DmaEntry *entry;
	// unsigned int size;
  DmaEntry *pDVar1;
  
  if (substance == nullptr) {
    pDVar1 = this->binData_m[bin].currentChainPair.chain.flusha;
  }
  else {
    pDVar1 = this->addSubstance(substance, 0, (MAv4 *)0x0, 0.0f, (bool *)0x0);
  }
  if (packetSizeInQW == 0) {
    packetSizeInQW = packet->getSizeInQW();
  }
  pDVar1 = addDmaRef(&this->dmaBuffer_m,pDVar1,&packet->tag_m,packetSizeInQW);
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/vif.h */
                    /* end of inlined section */
  (pDVar1->_anon0).refEntry.refTag.p[0] = bin;
  (pDVar1->_anon0).refEntry.refTag.p[1] = packetSizeInQW | 0x50000000;
  (pDVar1->_anon0).refEntry.nextTag.p[0] = 0;
  (pDVar1->_anon0).refEntry.nextTag.p[1] = 0;
  return pDVar1;
}

// 0x32b950 vif1InterruptHandler
int vif1InterruptHandler(int cause) {
	inInterrupt_g = true;
	displayListPrivate.renderer->vif1InterruptHandler();
	inInterrupt_g = false;
	dpl_hw_sync();   // sync
	EI();
	return 0;
}

// 0x32b990 initDisplayListInterrupts
void initDisplayListInterrupts(struct PS2Renderer *renderer) {
	displayListPrivate.renderer = renderer;
	dpl_hw_w32(0x10003c20, 2);   // VIF1_ERR: ignore DMAtag mismatch
	vifHandlerID_g = AddIntcHandler(5, vif1InterruptHandler, 0);   // INTC_VIF1
	EnableIntc(5);
}

// 0x32b9e0 removeDisplayListInterrupts
void removeDisplayListInterrupts() {
	RemoveIntcHandler(5, vifHandlerID_g);
	DisableIntc(5);
}

// 0x32ba18 DisplayList::addFogTextures
void DisplayList::addFogTextures() {
	// locals in the PS2 build (incl. inlined callees):
	// struct Texture *fogTexture;
	// struct AddPixmapInfo pixmapInfo;
  Texture *fogTexture;
  AddPixmapInfo pixmapInfo;
  
  fogTexture = getFogClutTexture();
  pixmapInfo.vramAddress = getFogClutAddr();
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
                    /* end of inlined section */
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
  pixmapInfo.sizeInQW = 0x40;
                    /* end of inlined section */
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
                    /* end of inlined section */
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
  pixmapInfo.transferFormat = 3;
                    /* end of inlined section */
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
  pixmapInfo.transferHeight = 0x10;
                    /* end of inlined section */
                    /* inlined from z:/Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/tsc.h */
  pixmapInfo.which = 0;
                    /* end of inlined section */
  pixmapInfo.transferWidth = 0x10;
  fogTexture->addPixmaps(&this->dmaBuffer_m, this->binData_m[0x27].currentChainPair.firstChainIndex + 1, 1, &pixmapInfo, this->binData_m[0x27].binHead);
  return;
}

// 0x32ba90 DisplayList::captureNextFrame
void DisplayList::captureNextFrame() {
  this->capturingNextFrame_m = true;
  return;
}

