// STATUS: NOT STARTED

#ifndef PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_TEXTURECHAIN_H
#define PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_TEXTURECHAIN_H

struct TextureChains {
private:
	PS2Renderer *renderer_m;
	DmaBuffer *dmaBuffer_m;
	MovieFrame movieFrame_m;
	bool running_m;
	MovieFrame *movieFrames_m[183];
	Substance *firstSubstance_m[183];
	short unsigned int movieBlockCounters_m[183];
	short unsigned int firstChain_m[91];
	short unsigned int lastChain_m[91];
	unsigned char textureChainLinks_m[183];
	uint8 firstUnusedTextureChain_m;
	uint8 currentChain_m;
	
public:
	TextureChains& operator=();
	TextureChains();
	TextureChains();
	void initTextureChains(PS2Renderer *renderer, DmaBuffer *dmaBuffer);
	unsigned int getFirstChain();
	unsigned int getNextChain(unsigned int thisChain);
	unsigned int getCurrentChain();
	unsigned int allocateChainPair(unsigned int bin, unsigned int prevFirstChainIndex);
	void startFirstChain(unsigned int bin);
	void startNextChain(unsigned int chain);
	bool isRunning();
	DmaEntry* addSubstance(Substance *substance, unsigned int chain, unsigned int vramAddr, DmaEntry *flusha, unsigned int viewport);
	void setChainLink(unsigned int chain, unsigned int next);
	void setMovieFrame(SPS2MovieInstance *frameData);
	bool currentChainIsMovie();
	Substance* getFirstSubstance();
};

#endif // PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_TEXTURECHAIN_H
