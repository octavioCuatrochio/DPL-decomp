// STATUS: NOT STARTED

#include "texturechain.h"

void TextureChains::initTextureChains(PS2Renderer *renderer, DmaBuffer *dmaBuffer) {
	unsigned int i;
}

unsigned int TextureChains::getNextChain(unsigned int thisChain) {}

void TextureChains::startFirstChain(unsigned int bin) {}

void TextureChains::startNextChain(unsigned int chain) {
	TextureChains *this;
}

bool TextureChains::isRunning() {}

unsigned int TextureChains::allocateChainPair(unsigned int bin, unsigned int prevFirstChainIndex) {
	unsigned int result;
	unsigned int lastChain;
}

DmaEntry* TextureChains::addSubstance(Substance *substance, unsigned int chain, unsigned int vramAddr, DmaEntry *flusha, unsigned int viewport) {
	DmaEntry *decompressionPacket;
	Substance *this;
	Substance *nextSubstance;
	Substance *data;
	SubstancePrivateData *this;
	uint32 addr;
	Substance *this;
}

void TextureChains::setChainLink(unsigned int chain, unsigned int next) {}

void TextureChains::setMovieFrame(SPS2MovieInstance *frameData) {}

bool TextureChains::currentChainIsMovie() {}
