// STATUS: NOT STARTED

#ifndef PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_GEOMETRYCHAIN_H
#define PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_GEOMETRYCHAIN_H

typedef struct {
	VUFrameData data;
	uint32 mscal;
	uint32 base;
	uint32 offset;
	uint32 nop3;
} VIFFrameData;

typedef struct {
	BinInformation binInformation[7];
	ViewportData viewport[2];
} FrameData;

struct GeometryChain {
private:
	PS2Renderer *renderer_m;
	DmaBuffer *dmaBuffer_m;
	FrameData rendererFrameData_m;
	VIFFrameData vifFrameData_m;
	
public:
	GeometryChain& operator=();
	GeometryChain();
	GeometryChain();
	void initGeometryChain(PS2Renderer *renderer, DmaBuffer *dmaBuffer);
	void setViewportFrameData(PS2Viewport *viewport);
	void resetViewportFrameData();
	void addFrameData();
	void makeBinInformation();
	void addBin(DmaEntry *prev, unsigned int binIndex, BinData *binData, unsigned int firstChain);
	void addChainPair(DmaEntry *prev, unsigned int firstChainIndex, BinData *binData, unsigned int bin);
	void startDma();
	void unstallDma();
};

struct ChainPairData {
	unsigned int firstChainIndex;
	ChainData chain;
};

struct BinData {
	unsigned int firstChainPairIndex;
	DmaEntry *binHead;
	ChainPairData currentChainPair;
};

extern bool enableAlpha_g;
extern unsigned int offset_g;
extern unsigned int lightingOffset_g;
extern float carAmbientAmount_g;
extern float carLightAmount_g;
extern bool brightAmbient_g;


#endif // PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_GEOMETRYCHAIN_H
