// STATUS: NOT STARTED

#ifndef PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_DISPLAYLIST_H
#define PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_DISPLAYLIST_H

struct SSpriteInstance {
	unsigned int numSprites;
	PI_MATERIAL_HANDLE materialID;
	Sprite *sprites;
	int whichSubstance;
};

typedef struct {
	float positionX;
	float positionY;
	unsigned int positionZ;
	MAv4 colour;
	float u;
	float v;
} PS2StripVertex;

typedef struct {
	unsigned int numVertices;
	PI_MATERIAL_HANDLE materialID;
	PS2StripVertex *vertices;
	EStripType stripType;
} PS2StripInstance;

struct DisplayList {
private:
	PS2Renderer *renderer_m;
	PS2Viewport *currentViewport_m;
	DmaBuffer dmaBuffer_m;
	unsigned int dmaBufferSizeInQW_m;
	u_long128 *dmaBufferStorage_m;
	uint32 dmaStartTime_m;
	uint32 dmaTime_m;
	unsigned int vuCount_m;
	unsigned int gsCount_m;
	unsigned int totalCount_m;
	bool running_m;
	bool completed_m;
	unsigned int numFrames_m;
	unsigned int numVsyncsSeen_m;
	unsigned int polyCount_m;
	unsigned int textureCount_m;
	unsigned int subModelCount_m;
	TextureChains textureChains_m;
	GeometryChain geometryChain_m;
	MungedCluts mungedCluts_m;
	BinData binData_m[91];
	bool wantScreenShot_m;
	void *zShotBuffer_m;
	bool capturingNextFrame_m;
	unsigned int numRoutineSetLoaders_m;
	
public:
	DisplayList& operator=();
	DisplayList();
	DisplayList();
	void resetDisplayList();
	void setNumFrames();
	void initDisplayList(PS2Renderer *renderer, u_long128 *dmaStorage, unsigned int storageSizeInQW);
	bool finished();
	void vsyncHandler();
	void startDrawing();
	void vif1InterruptHandler();
	DmaEntry* addSubstance(Substance *substance, unsigned int routineSet, MAv4 *mungeColour, float mungeDamage, bool *isNew);
	void addRoutineSetPackets();
	void addEnvMapTextures();
	void addFogTextures();
	TextureChains* getTextureChains();
	GeometryChain* getGeometryChain();
	DmaBuffer* getDmaBuffer();
	BinData* getBinData();
	PS2Renderer* getRenderer();
	DmaEntry* addGifPacket(GifPacket *packet, Substance *substance, unsigned int bin, unsigned int packetSizeInQW);
	DmaEntry* addSprites(SSpriteInstance *sprites, PS2Viewport *viewport);
	DmaEntry* addUntexturedSprites(SSpriteInstance *sprites, PS2Viewport *viewport);
	DmaEntry* addStrips(PS2StripInstance *strips, PS2Viewport *viewport);
	DmaEntry* addUntexturedStrips(PS2StripInstance *strips, PS2Viewport *viewport);
	unsigned int getDmaTime();
	float getVURatio();
	float getGSRatio();
	void copy();
	void screenShot();
	void zShot(void *buffer);
	void addPolyCount(unsigned int count);
	void addTextureCount(unsigned int count);
	unsigned int getPolyCount();
	unsigned int getTextureCount();
	unsigned int getSubmodelCount();
	void incrementSubmodelCount(unsigned int num);
	void setCurrentViewport();
	void captureNextFrame();
};

extern bool stopVU1;
extern bool stopRenderer;
extern bool enable5SyncTrigger_g;
extern int vifHandlerID_g;

int vif1InterruptHandler(int cause);
void initDisplayListInterrupts(PS2Renderer *renderer);
void removeDisplayListInterrupts();

#endif // PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_DISPLAYLIST_H
