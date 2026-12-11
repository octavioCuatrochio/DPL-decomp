// STATUS: NOT STARTED

#ifndef PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_TSC_H
#define PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_TSC_H

// warning: multiple differing types with the same name (type name not equal)
typedef struct {
	uint16 qwc;
	uint8 mark;
	uint8 id;
	u_long128 *next;
	unsigned int p[2];
} DmaTag;

typedef struct {
	DmaTag refTag;
	DmaTag nextTag;
} DmaRefEntry;

typedef struct {
	DmaTag callTag;
	DmaTag nextTag;
} DmaCallEntry;

typedef struct {
	DmaTag nextTag;
} DmaNextEntry;

typedef struct {
	DmaTag refTag;
	DmaTag nextTag;
} DmaRefNextEntry;

typedef struct {
	DmaTag retTag;
} DmaRetEntry;

struct DmaEntry {
	union {
		DmaRefEntry refEntry;
		DmaNextEntry nextEntry;
		DmaRefNextEntry refNextEntry;
		DmaCallEntry callEntry;
		DmaRetEntry retEntry;
	};
};

struct SubstancePrivateData {
private:
	uint16 vramAddress;
	uint16 vramSizeInQWords;
	uint16 lastFrame;
	uint16 decompressionEntryLow;
	uint16 nextSubstanceLow;
	short unsigned int routineSetsLow[5];
	unsigned char routineSetsHigh[5];
	uint8 decompressionEntryHigh;
	uint8 nextSubstanceHigh;
	uint8 routineSetUsed;
	
public:
	SubstancePrivateData& operator=();
	SubstancePrivateData();
	SubstancePrivateData();
	DmaEntry* getRoutineSet();
	void setRoutineSet();
	DmaEntry* getDecompressionEntry();
	void setDecompressionEntry();
	Substance* getNextSubstance();
	void setNextSubstance();
	uint16 getVramSizeInQWords();
	void setVramSizeInQWords();
	uint16 getLastFrame();
	void setLastFrame();
	void setVramAddress();
	unsigned int getVramAddress();
	void setRoutineSetUsed();
	void setRoutineSetUsedBit();
	unsigned int getRoutineSetUsed();
	unsigned int getRoutineSetUsedBit();
};

struct TexturePrivateData {
	short unsigned int loadSize[5];
	unsigned char loadAddr[5];
	unsigned char finalAddr[5];
};

struct RegisterSetting {
	uint64 registerValue_m;
	uint64 registerNumber_m;
};

struct Texture {
private:
	uint64 uid_m;
	uint8 numPixmapsAndNumMipmaps_m;
	uint8 compressionTypeAndNumRegisterSettings_m;
	union {
	private:
		uint8 inputNumMipmaps_m;
		uint8 twAndTh_m;
	};
	union {
	private:
		uint8 inputNumRegisterSettings_m;
		uint8 vramSizeInPages_m;
	};
	uint16 widthInPixels_m;
	uint16 heightInPixels_m;
	uint16 k_m;
	uint8 numCompressedMipmapsAndExtraRegisterIndex_m;
	uint8 flags_m;
	union {
	private:
		RegisterSetting *firstRegisterSetting_m;
		uint32 firstRegisterSettingOffset_m;
	};
	TexturePrivateData *privateData_m;
	union {
	private:
		uint8 *pixmap_m[0];
		unsigned int pixmapOffset_m[0];
	};
	
public:
	Texture& operator=();
	Texture();
	Texture();
	void resolvePointers(uint8 *base);
	void setPrivateData();
	TexturePrivateData* getPrivateData();
	void initPrivateData();
	unsigned int getNumPixmaps();
	void setNumPixmaps();
	ECompressionType getCompressionType();
	void setCompressionType();
	unsigned int getNumMipmaps();
	void setNumMipmaps();
	unsigned int getNumCompressedMipmaps();
	void setNumCompressedMipmaps();
	unsigned int getExtraRegisterIndex();
	void setExtraRegisterIndex();
	unsigned int getNumRegisterSettings();
	unsigned int getInputNumRegisterSettings();
	void setNumRegisterSettings();
	unsigned int getVramSizeInWords();
	uint8* getPixmap();
	RegisterSetting* getRegisterSetting();
	DmaEntry* addNormalTexture(DmaBuffer *buffer, DmaEntry *geometryEntry, unsigned int chain, unsigned int vramAddress, Substance *substance);
	DmaEntry* addBlendedTexture(DmaBuffer *buffer, DmaEntry *geometryEntry, unsigned int chain, unsigned int vramAddress, Substance *substance);
	void addBlendedTextureClut(DmaBuffer *buffer, unsigned int chain, unsigned int vramAddress, unsigned int index, DmaEntry *geometryEntry);
	void desaturate();
	unsigned int getWidth();
	unsigned int getHeight();
	unsigned int getClutLoadAddress();
	unsigned int getClutFinalAddress();
	unsigned int getVramAddress();
	void setRegisters(RegisterSetting *registerOffset, unsigned int numRegisters);
	void initDummyTexturePAL8(uint8 *pixmap, uint8 *clut, TexturePrivateData *privateData, unsigned int width, unsigned int height);
	void initDummyTexture32bit(uint8 *pixmap, TexturePrivateData *privateData, unsigned int width, unsigned int height);
	DmaEntry* addPixmaps(DmaBuffer *buffer, unsigned int chain, unsigned int num, AddPixmapInfo *info, DmaEntry *prevEntry);
	void setUID();
	uint64 getUID();
	void setTw();
	void setTh();
	uint8 getTw();
	uint8 getTh();
	uint16 getK();
private:
	void fillDecompressTexture32(DecompressTexture *texture, uint8 *vramAddress, unsigned int baseVramAddress, Substance *substance, unsigned int tfx, unsigned int tcc);
	void fillDecompressTexture8(DecompressTexture *texture, uint8 *vramAddress, unsigned int baseVramAddress, Substance *substance, unsigned int tfx, unsigned int tcc);
	void fillDecompressTexture4(DecompressTexture *texture, uint8 *vramAddress, unsigned int baseVramAddress, Substance *substance, unsigned int tfx, unsigned int tcc);
	void fillDecompressHeader(DecompressHeader *header, uint8 bin, unsigned int shiny);
	void fillDecompressFooter(DecompressFooter *decompressFooter);
	DmaEntry* add32Bit(DmaBuffer *buffer, DmaEntry *geometryEntry, unsigned int chain, unsigned int vramAddress, Substance *substance, unsigned int shiny, unsigned int tfx, unsigned int tcc);
	DmaEntry* addPAL8(DmaBuffer *buffer, DmaEntry *geometryEntry, unsigned int chain, unsigned int vramAddress, Substance *substance, unsigned int shiny, unsigned int tfx, unsigned int tcc);
	DmaEntry* addPAL4(DmaBuffer *buffer, DmaEntry *geometryEntry, unsigned int chain, unsigned int vramAddress, Substance *substance, unsigned int shiny, unsigned int tfx, unsigned int tcc);
	DmaEntry* addVQ2(DmaBuffer *buffer, DmaEntry *geometryEntry, unsigned int chain, unsigned int vramAddress, Substance *substance, unsigned int shiny, unsigned int tfx, unsigned int tcc);
	DmaEntry* addVQ4(DmaBuffer *buffer, DmaEntry *geometryEntry, unsigned int chain, unsigned int vramAddress, Substance *substance, unsigned int shiny, unsigned int tfx, unsigned int tcc);
	DmaEntry* addHY2(DmaBuffer *buffer, DmaEntry *geometryEntry, unsigned int chain, unsigned int vramAddress, Substance *substance, unsigned int shiny, unsigned int tfx, unsigned int tcc);
	DmaEntry* addVQ4f(DmaBuffer *buffer, DmaEntry *geometryEntry, unsigned int chain, unsigned int vramAddress, Substance *substance, unsigned int shiny, unsigned int tfx, unsigned int tcc);
	void addPAL8FinalClut(DmaBuffer *buffer, unsigned int chain, unsigned int vramAddress, unsigned int vramAddressOffset, unsigned int loadSize, DmaEntry *prevEntry);
	void addPAL4FinalClut(DmaBuffer *buffer, unsigned int chain, unsigned int vramAddress, unsigned int vramAddressOffset, unsigned int loadSize, DmaEntry *prevEntry);
	void addVQ2FinalClut(DmaBuffer *buffer, unsigned int chain, unsigned int vramAddress, unsigned int vramAddressOffset, unsigned int loadSize, DmaEntry *prevEntry);
	void addVQ4fFinalClut(DmaBuffer *buffer, unsigned int chain, unsigned int vramAddress, unsigned int vramAddressOffset, unsigned int loadSize, DmaEntry *prevEntry);
	void copyRegisters(A_D *dest);
};

struct TextureReference {
private:
	union {
	private:
		Texture *texture_m;
		uint32 textureOffset_m;
	};
	
public:
	TextureReference& operator=();
	TextureReference();
	TextureReference();
	void resolvePointers(uint8 *base);
	Texture* getTexture();
	void initDummyTextureReference(Texture *texture);
};

struct Substance {
private:
	uint8 substanceType_m;
	uint8 bin_m;
	uint8 numTextures_m;
	uint8 flags_m;
	SubstancePrivateData *privateData_m;
	union {
	private:
		TextureReference *firstTextureReference_m;
		uint32 firstTextureReferenceOffset_m;
	};
	
public:
	Substance& operator=();
	Substance();
	Substance();
	void resolvePointers(uint8 *base);
	void setPrivateData();
	SubstancePrivateData* getPrivateData();
	void initPrivateData();
	unsigned int getVramSizeInWords();
	ESubstanceType getSubstanceType();
	bool enableBilinear();
	bool binaryAlpha();
	ESubstanceEffect getSubstanceEffect();
	ESubstanceFlags getSubstanceFlags();
	EEnvMapType getEnvMapType();
	void setEnvMapType();
	float getEffectIntensity();
	bool usesTransparency();
	Texture* getTexture();
	DmaEntry* addSubstance(DmaBuffer *buffer, DmaEntry *geometryEntry, unsigned int chain, unsigned int vramAddr, MovieFrame *movieFrame, unsigned int viewport);
	unsigned int getBin();
	void setBin();
	void initDummySubstance(unsigned int bin, SubstancePrivateData *privateData, TextureReference *textureReference);
	void initShadowSubstance(unsigned int bin, SubstancePrivateData *privateData, TextureReference *textureReference);
	void initMovieFrameSubstance(unsigned int bin, SubstancePrivateData *privateData, TextureReference *textureReference);
	unsigned int getWidth();
	unsigned int getHeight();
	bool addedThisFrame();
	unsigned int getLastFrame();
	DmaEntry* getRoutineSetPacket();
	DmaEntry* getDecompressionEntry();
	void setUsedThisFrame();
	void clearRoutineSetEntries(DmaBuffer *buffer, DmaEntry *decompressionEntry);
	void resetRoutineSets();
	void useRoutineSet();
	bool routineSetUsed();
	void setNextSubstance();
	Substance* getNextSubstance();
	void fillMungerPacket(MungerPacket *packet, PackedFloat *weights, unsigned int vramAddress);
	unsigned int getNumTextures();
	unsigned int getVramAddress();
	unsigned int getOccludedBufferAddress();
	bool isAdditive();
	bool isSubtractive();
	bool isTreeShadow();
	bool isLightPool();
	bool isTree();
	bool isTreeWall();
	bool isBridgeWire();
	bool isMasked();
	bool isPortal();
	bool isHeadlight();
	void setTEX0();
	uint64 getTEX0();
	uint64 getTEX1();
	uint64 getMIPTBP1();
	void removeSpecular();
};

struct SubstanceReference {
private:
	union {
	private:
		Substance *substance_m;
		uint32 substanceOffset_m;
	};
	
public:
	SubstanceReference& operator=();
	SubstanceReference();
	SubstanceReference();
	void resolvePointers(uint8 *base);
	Substance* getSubstance();
	void initDummySubstanceReference(Substance *substance);
};

struct Material {
private:
	uint8 numSubstances_m;
	uint8 materialType_m;
	uint16 pad;
	float animationSpeed_m;
	uint32 privateData_m;
	union {
	private:
		SubstanceReference *firstSubstanceReference_m;
		uint32 firstSubstanceReferenceOffset_m;
	};
	
public:
	Material& operator=();
	Material();
	Material();
	void resolvePointers(uint8 *base);
	Substance* getSubstance();
	Substance* rawGetSubstance();
	Substance* getSubstance();
	Substance* getAnimatedSubstance();
	Substance* getSubstanceDebug();
	uint32 getPrivateData();
	void setPrivateData(uint32 data);
	void initDummyMaterial(SubstanceReference *substanceReference);
	unsigned int getNumSubstances();
	EMaterialType getMaterialType();
};

struct Tsc {
private:
	char identifier_m[4];
	uint16 numMaterials_m;
	uint16 numSubstanceReferences_m;
	uint16 numSubstances_m;
	uint16 numTextureReferences_m;
	uint16 numTextures_m;
	uint16 pad_m;
	uint32 privateData_m;
	char dataStart_m;
	
public:
	Tsc& operator=();
	Tsc();
	Tsc();
	bool resolvePointers(uint8 *base, uint8 containerID);
	unsigned int getNumMaterials();
	unsigned int getNumSubstances();
	unsigned int getNumTextures();
	Material* getMaterial();
	Substance* getSubstance();
	Texture* getTexture();
private:
	Material* materialArray();
	SubstanceReference* substanceReferenceArray();
	Substance* substanceArray();
	TextureReference* textureReferenceArray();
	Texture* textureArray();
};

struct PackedFloat {
private:
	uint8 data_m;
	
public:
	PackedFloat& operator=();
	PackedFloat();
	PackedFloat();
	void operator=();
	float operator float();
};

struct DmaBuffer {
	u_long128 *bufferStart;
	u_long128 *bufferEnd;
	u_long128 *firstEmpty;
};

typedef union {
	struct {
		uint64 data;
		uint64 addr;
	};
	uint128 a_d;
} A_D;

typedef struct {
	unsigned int which;
	unsigned int vramAddress;
	unsigned int transferFormat;
	unsigned int transferWidth;
	unsigned int transferHeight;
	unsigned int sizeInQW;
} AddPixmapInfo;

extern bool enableTrilinear_g;
extern bool flashAlpha_g;
extern A_D skyRegister;
extern A_D specularRegisters[2];
extern A_D headlightRegisters[2];
extern A_D carARegister;
extern A_D carANoZRegister;
extern A_D carRegister;
extern A_D lowPolyRegister;
extern A_D treeShadowRegister;
extern A_D lightPoolRegister;
extern A_D treeRegister;
extern A_D mapMaskRegisters[2];
extern A_D mapRegister;
extern A_D binaryAlphaRegisters[2];
extern unsigned int extraRegistersCount_g[14];
extern A_D *extraRegistersData_g[14];
extern PixmapLoadSetupCommon pixmapLoadSetupCommons_g[324];

void initRealBinNumbers();
void initExtraRegisters();
void initPixmapLoadSetupCommons();
void processTexture(Texture *texture, ETextureProcess process);
uint64 getDIMX(unsigned int bin);
unsigned int getRealBinNumber(unsigned int gameBin);
void substanceCopyRegisters(A_D *dest, RegisterSetting *source, unsigned int numRegisters);
void resetTextureDebugging();

#endif // PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_TSC_H
