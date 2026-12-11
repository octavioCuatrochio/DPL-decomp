// STATUS: PORTED untested: 0x32e018(PS2 crashed on every input; reviewed twice). PORT CONSTRAINT: addSubstance packs the next Substance pointer into a 24-bit word address (displaylist.cpp unpacks it), so substances must live below 64 MB on PC (see ps2_data.h)
// bucket: platform   PS2 file: Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/texturechain.cpp
// Bodies: python3 -I tools/agent.py body Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/texturechain.cpp
#include "dpl.h"
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x32de78 TextureChains::initTextureChains
void TextureChains::initTextureChains(struct PS2Renderer *renderer, struct DmaBuffer *dmaBuffer) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int i;
  unsigned short *psVar1;
  Substance **ppSVar2;
  unsigned char *puVar3;
  uint i;
  
  this->renderer_m = renderer;
  i = 0;
  this->dmaBuffer_m = dmaBuffer;
  puVar3 = this->textureChainLinks_m;
  psVar1 = this->lastChain_m;
  ppSVar2 = this->firstSubstance_m;
  do {
    *puVar3 = '\0';
    i = i + 1;
    psVar1[-0x112] = 0;
    puVar3 = puVar3 + 1;
    ppSVar2[-0xb7] = nullptr;
    psVar1[-0x5b] = 0;
    *psVar1 = 0;
    *ppSVar2 = nullptr;
    psVar1 = psVar1 + 1;
    ppSVar2 = ppSVar2 + 1;
  } while (i < 0xb7);
  this->running_m = false;
  this->firstUnusedTextureChain_m = '\x01';
  return;
}

// 0x32ded0 TextureChains::getNextChain
unsigned int TextureChains::getNextChain(unsigned int thisChain) {
  return (unsigned int)textureChainLinks_m[(int32_t)thisChain]; // 32-bit address wrap as on the PS2
}

// 0x32dee0 TextureChains::startFirstChain
void TextureChains::startFirstChain(unsigned int bin) {
  unsigned short sVar1;
  
  sVar1 = this->firstChain_m[(int32_t)bin];
  this->running_m = true;
  this->currentChain_m = (uint8)sVar1;
  return;
}

// 0x32df00 TextureChains::startNextChain
void TextureChains::startNextChain(unsigned int chain) {
  unsigned char uVar1;
  short sVar2;
  
  sVar2 = this->movieBlockCounters_m[this->currentChain_m];
  if (sVar2 == 0) {
    this->currentChain_m = (uint8)chain;
    uVar1 = this->textureChainLinks_m[chain & 0xff];
    this->currentChain_m = uVar1;
    if (uVar1 == '\0') {
      this->running_m = false;
    }
    else if (this->movieFrames_m[this->currentChain_m] != nullptr) {
      ((MovieFrame *)(this->movieFrames_m[this->currentChain_m]))->startFrameDma();
    }
  }
  else {
    this->movieBlockCounters_m[this->currentChain_m] = sVar2 + -1;
    ((MovieFrame *)(this->movieFrames_m[this->currentChain_m]))->startNextBlockDma();
  }
  return;
}

// 0x32df90 TextureChains::allocateChainPair
unsigned int TextureChains::allocateChainPair(unsigned int bin, unsigned int prevFirstChainIndex) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int result;
	// unsigned int lastChain;
  byte firstUnusedTextureChain_m2;
  int lastChain;
  
  firstUnusedTextureChain_m2 = this->firstUnusedTextureChain_m;
  lastChain = firstUnusedTextureChain_m2 + 1;
  this->firstUnusedTextureChain_m = firstUnusedTextureChain_m2 + 2;
  this->textureChainLinks_m[firstUnusedTextureChain_m2] = (unsigned char)lastChain;
  this->textureChainLinks_m[firstUnusedTextureChain_m2 + 1] = (unsigned char)prevFirstChainIndex;
  this->firstChain_m[(int32_t)bin] = (ushort)firstUnusedTextureChain_m2;
  if ((bin < 0x5a) && (prevFirstChainIndex == 0)) {
    this->lastChain_m[bin] = (unsigned short)lastChain;
    this->textureChainLinks_m[firstUnusedTextureChain_m2 + 1] = (unsigned char)this->firstChain_m[bin + 1];
  }
  if ((bin != 0) && (prevFirstChainIndex != 0)) {
    this->textureChainLinks_m[(ushort)this->firstChain_m[(int32_t)(bin + 0x5a)]] = firstUnusedTextureChain_m2;
  }
  return (unsigned int)firstUnusedTextureChain_m2;
}

// 0x32e018 TextureChains::addSubstance
struct DmaEntry *TextureChains::addSubstance(struct Substance *substance, unsigned int chain, unsigned int vramAddr, struct DmaEntry *flusha, unsigned int viewport) {
	// locals in the PS2 build (incl. inlined callees):
	// struct DmaEntry *decompressionPacket;
	// struct Substance *nextSubstance;
	// struct Substance *data;
	// uint32 addr;
	struct MovieFrame *movieFrame = &movieFrame_m;
	// tsc.h (inlined): link the substance in front of the chain; the next pointer is kept as a 24-bit word
	// address split into high byte / low halfword
	uint32_t next = (uint32_t)(uintptr_t)firstSubstance_m[(int32_t)chain];
	struct SubstancePrivateData *privateData = dpl_ptr32<struct SubstancePrivateData>(substance->privateData_m);
	privateData->nextSubstanceHigh = (uint8)(next >> 18);
	privateData->nextSubstanceLow = (uint16)(next >> 2);
	firstSubstance_m[(int32_t)chain] = substance;
	struct DmaEntry *result = substance->addSubstance(dmaBuffer_m, flusha, chain, vramAddr, movieFrame, viewport);
	if ((substance->substanceType_m & 0xf) == 4) {
		unsigned int numSets = movieFrame->getNumSets();
		movieBlockCounters_m[(int32_t)chain] = (unsigned short)(numSets + 1);
		movieFrames_m[(int32_t)chain] = movieFrame;
	}
	return result;
}

// 0x32e0f8 TextureChains::setMovieFrame
void TextureChains::setMovieFrame(struct SPS2MovieInstance *frameData) {
  ((MovieFrame *)(&this->movieFrame_m))->init(frameData->frameData, frameData->frameDataSize, frameData->width, frameData->height);
  return;
}

