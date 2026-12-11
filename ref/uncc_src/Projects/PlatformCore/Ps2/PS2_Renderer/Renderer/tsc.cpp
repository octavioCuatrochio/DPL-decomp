// STATUS: NOT STARTED

#include "tsc.h"

typedef struct {
	DmaTag cnt;
	A_D trxreg;
	A_D trxdir;
	uint128 loadGiftag;
	DmaTag ret;
} PixmapLoadSetupCommon;

typedef struct {
	DmaTag call;
	uint128 setupGiftag;
	A_D bitbltbuf;
	DmaTag ref;
} PixmapLoader;

struct DecompressTexture {
	uint32 width;
	uint32 height;
	uint32 compression;
	uint32 numMipmaps;
	uint64 tex0;
	uint64 tex1;
	uint64 miptbp1;
	unsigned int pad[2];
};

typedef struct {
	DecompressTexture texture;
	A_D gsRegisters[0];
} Decompress32Bit;

typedef struct {
	uint64 tex0;
	uint64 frame;
} mipmapRegs;

typedef struct {
	DecompressTexture texture;
	uint64 baseTex0;
	uint64 baseFrame;
	mipmapRegs mipmaps[3];
	A_D gsRegisters[0];
} DecompressVQ2;

typedef struct {
	DecompressTexture texture;
	uint64 baseTex0;
	uint64 intermediateFrame;
	uint64 intermediateTex0;
	uint64 finalFrame;
	mipmapRegs mipmaps[3];
	A_D gsRegisters[0];
} DecompressVQ4;

typedef struct {
	DecompressTexture texture;
	uint64 baseTex0;
	uint64 baseFrame;
	uint64 errorTex0;
	uint64 intermediateFrame;
	uint64 intermediateTex0;
	uint64 lowresTex0;
	mipmapRegs mipmaps[3];
	A_D gsRegisters[0];
} DecompressHY2;

struct DecompressHeader {
	uint32 type;
	uint32 numTextures;
	uint32 tme;
	uint32 numSubstancePasses;
	uint32 pass1Type;
	uint32 pass2Type;
	uint32 pass3Type;
	uint32 pass4Type;
	uint32 pass1Packet;
	uint32 pass2Packet;
	uint32 pass3Packet;
	uint32 pass4Packet;
	uint32 gifPacketLength;
	uint32 gifPacketAddr;
	unsigned int pad2[2];
	DecompressTexture textures[0];
};

struct DecompressFooter {
	uint32 mscal;
	uint32 pad0;
	uint32 flushe;
	uint32 pad1;
};

struct MungerPacket {
	uint32 numSources;
	unsigned int pad1[3];
	struct {
		uint64 tex0;
		uint64 alpha;
	} source[8];
	uint64 frame;
	uint64 pad2;
	unsigned int weight[8];
	uint32 mscal;
	uint32 flushe;
	unsigned int pad3[2];
};

enum ETextureProcess {
	TPMakeAlphaOne = 0,
	TPMakeAlphaZero = 1,
	TPMakeTextureBlack = 2,
	TPMakeTextureWhite = 3
};

bool enableTrilinear_g = false;
bool flashAlpha_g = false;
A_D skyRegister;
A_D specularRegisters[2];
A_D headlightRegisters[2];
A_D carARegister;
A_D carANoZRegister;
A_D carRegister;
A_D lowPolyRegister;
A_D treeShadowRegister;
A_D lightPoolRegister;
A_D treeRegister;
A_D mapMaskRegisters[2];
A_D mapRegister;
A_D binaryAlphaRegisters[2];
unsigned int extraRegistersCount_g[14];
A_D *extraRegistersData_g[14];
PixmapLoadSetupCommon pixmapLoadSetupCommons_g[324];

void initRealBinNumbers() {}

void initExtraRegisters() {}

void Texture::initPrivateData() {
	unsigned int w;
	unsigned int h;
	unsigned int numMipmaps;
	unsigned int addr;
	unsigned int finalSizeInPages;
	Texture *this;
	int b;
	int result;
	Texture *this;
	unsigned int i;
	unsigned int width;
	unsigned int height;
	Texture *this;
	Texture *this;
	int b;
	int result;
	Texture *this;
	unsigned int i;
	Texture *this;
	int widthInPixels;
	int result;
	int heightInPixels;
	int result;
	unsigned int width;
	unsigned int height;
	Texture *this;
	Texture *this;
	int b;
	int result;
	Texture *this;
	unsigned int i;
	Texture *this;
	int widthInPixels;
	int result;
	int heightInPixels;
	int result;
	unsigned int width;
	unsigned int height;
	Texture *this;
	Texture *this;
	int b;
	int result;
	Texture *this;
	unsigned int i;
	Texture *this;
	int widthInPixels;
	int result;
	int heightInPixels;
	int result;
	unsigned int numMipmaps;
	unsigned int width;
	unsigned int height;
	unsigned int numCompressedMipmaps;
	Texture *this;
	Texture *this;
	int b;
	Texture *this;
	unsigned int numMipmaps;
	unsigned int i;
	int widthInPixels;
	int result;
	int heightInPixels;
	int result;
	Texture *this;
	unsigned int i;
	int result;
	int result;
	unsigned int i;
	int widthInPixels;
	int result;
	int heightInPixels;
	int result;
	unsigned int width;
	unsigned int height;
	unsigned int widthInPages;
	unsigned int heightInPages;
	unsigned int endOfBase;
	int widthInPixels;
	int heightInPixels;
	unsigned int i;
	int widthInPixels;
	int heightInPixels;
	int b;
	int b;
	unsigned int width;
	unsigned int height;
	unsigned int widthInPages;
	unsigned int heightInPages;
	unsigned int endOfBase;
	int widthInPixels;
	int heightInPixels;
	unsigned int i;
	int widthInPixels;
	int heightInPixels;
	int b;
	int a;
	Texture *this;
	Texture *this;
	int result;
	int result;
	int result;
	int result;
	Texture *this;
	Texture *this;
	Texture *this;
	int result;
	Texture *this;
	int a;
	int b;
	int result;
	unsigned int result;
	Texture *this;
	unsigned int result;
	Texture *this;
}

void initPixmapLoadSetupCommons() {
	unsigned int format;
	unsigned int bitsPerPixel;
	unsigned int widthLog2;
	unsigned int heightLog2;
	unsigned int width;
	unsigned int height;
	unsigned int sizeInQW;
	PixmapLoadSetupCommon *pixmapLoadSetup;
	unsigned int format;
	unsigned int widthLog2;
	unsigned int heightLog2;
	int rrw;
	int rrh;
	uint64 low;
	unsigned int nloop;
	uint64 tag;
	uint64 low;
}

DmaEntry* Texture::addPixmaps(DmaBuffer *buffer, unsigned int chain, unsigned int num, AddPixmapInfo *info, DmaEntry *prevEntry) {
	PixmapLoader *pixmapLoadSetup;
	uint32 gsTransferFormats;
	DmaBuffer *buffer;
	DmaEntry *prev;
	unsigned int dataSizeInQW;
	DmaEntry *thisEntry;
	DmaEntry *link;
	DmaEntry *prev;
	DmaEntry *result;
	DmaEntry *nextEntry;
	unsigned int i;
	unsigned int format;
	unsigned int x;
	unsigned int result;
	unsigned int x;
	unsigned int result;
	unsigned int format;
	uint64 tag;
	uint64 low;
	int result;
	Texture *this;
	unsigned int which;
	unsigned int size;
}

void Texture::fillDecompressTexture32(DecompressTexture *texture, uint8 *vramAddress, unsigned int baseVramAddress, Substance *substance, unsigned int tfx, unsigned int tcc) {
	uint16 k;
	int result;
	int result;
	int result;
	int result;
	Texture *this;
	Texture *this;
	Texture *this;
	Texture *this;
	int k;
	Substance *this;
	int k;
	int k;
	Substance *this;
	uint64 value;
	TextureReference *this;
	uint64 value;
}

void Texture::fillDecompressTexture8(DecompressTexture *texture, uint8 *vramAddress, unsigned int baseVramAddress, Substance *substance, unsigned int tfx, unsigned int tcc) {
	uint16 k;
	int result;
	int result;
	int result;
	int result;
	Texture *this;
	Texture *this;
	Texture *this;
	Texture *this;
	int k;
	Substance *this;
	int k;
	int k;
	Substance *this;
	uint64 value;
	TextureReference *this;
	uint64 value;
}

void Texture::fillDecompressTexture4(DecompressTexture *texture, uint8 *vramAddress, unsigned int baseVramAddress, Substance *substance, unsigned int tfx, unsigned int tcc) {
	uint16 k;
	int result;
	int result;
	int result;
	int result;
	Texture *this;
	Texture *this;
	Texture *this;
	Texture *this;
	int k;
	Substance *this;
	int k;
	int k;
	Substance *this;
	uint64 value;
	TextureReference *this;
	uint64 value;
}

void Texture::fillDecompressHeader(DecompressHeader *header, uint8 bin, unsigned int shiny) {
	uint64 prim;
	uint8 properties;
	unsigned int aaMethod;
	bool lineAA;
}

DmaEntry* Texture::add32Bit(DmaBuffer *buffer, DmaEntry *geometryEntry, unsigned int chain, unsigned int vramAddress, Substance *substance, unsigned int shiny, unsigned int tfx, unsigned int tcc) {
	unsigned int bin;
	unsigned int gifPacketLength;
	unsigned int gifPacketAddr;
	unsigned int width;
	unsigned int height;
	AddPixmapInfo pixmapInfo[5];
	unsigned int numMipmaps;
	unsigned int vuDataSize;
	DecompressFooter *decompressFooter;
	Substance *this;
	Texture *this;
	Texture *this;
	Texture *this;
	unsigned int i;
	unsigned int which;
	unsigned int vramAddress;
	unsigned int transferWidth;
	unsigned int transferHeight;
	DmaBuffer *buffer;
	DmaEntry *prev;
	unsigned int dataSizeInQW;
	DmaEntry *thisEntry;
	DmaEntry *link;
	DmaEntry *prev;
	DmaEntry *result;
	DmaEntry *nextEntry;
	unsigned int count;
	Texture *this;
	DecompressFooter *decompressFooter;
}

DmaEntry* Texture::addPAL8(DmaBuffer *buffer, DmaEntry *geometryEntry, unsigned int chain, unsigned int vramAddress, Substance *substance, unsigned int shiny, unsigned int tfx, unsigned int tcc) {
	unsigned int bin;
	unsigned int gifPacketLength;
	unsigned int gifPacketAddr;
	unsigned int width;
	unsigned int height;
	AddPixmapInfo pixmapInfo[5];
	unsigned int numMipmaps;
	unsigned int vuDataSize;
	DecompressFooter *decompressFooter;
	Substance *this;
	Texture *this;
	Texture *this;
	Texture *this;
	unsigned int i;
	AddPixmapInfo *info;
	unsigned int which;
	unsigned int vramAddress;
	unsigned int transferWidth;
	unsigned int transferHeight;
	AddPixmapInfo *info;
	unsigned int which;
	unsigned int vramAddress;
	DmaBuffer *buffer;
	DmaEntry *prev;
	unsigned int dataSizeInQW;
	DmaEntry *thisEntry;
	DmaEntry *link;
	DmaEntry *prev;
	DmaEntry *result;
	DmaEntry *nextEntry;
	unsigned int count;
	Texture *this;
	DecompressFooter *decompressFooter;
}

DmaEntry* Texture::addPAL4(DmaBuffer *buffer, DmaEntry *geometryEntry, unsigned int chain, unsigned int vramAddress, Substance *substance, unsigned int shiny, unsigned int tfx, unsigned int tcc) {
	unsigned int bin;
	unsigned int gifPacketLength;
	unsigned int gifPacketAddr;
	unsigned int width;
	unsigned int height;
	AddPixmapInfo pixmapInfo[5];
	unsigned int numMipmaps;
	unsigned int vuDataSize;
	DecompressFooter *decompressFooter;
	Substance *this;
	Texture *this;
	Texture *this;
	Texture *this;
	unsigned int i;
	AddPixmapInfo *info;
	unsigned int which;
	unsigned int vramAddress;
	unsigned int transferWidth;
	unsigned int transferHeight;
	AddPixmapInfo *info;
	unsigned int which;
	unsigned int vramAddress;
	DmaBuffer *buffer;
	DmaEntry *prev;
	unsigned int dataSizeInQW;
	DmaEntry *thisEntry;
	DmaEntry *link;
	DmaEntry *prev;
	DmaEntry *result;
	DmaEntry *nextEntry;
	unsigned int count;
	Texture *this;
	DecompressFooter *decompressFooter;
}

DmaEntry* Texture::addVQ2(DmaBuffer *buffer, DmaEntry *geometryEntry, unsigned int chain, unsigned int vramAddress, Substance *substance, unsigned int shiny, unsigned int tfx, unsigned int tcc) {
	unsigned int bin;
	unsigned int gifPacketLength;
	unsigned int gifPacketAddr;
	unsigned int width;
	unsigned int height;
	AddPixmapInfo pixmapInfo[5];
	unsigned int pixmapInfoCounter;
	unsigned int numCompressedMipmaps;
	unsigned int numMipmaps;
	unsigned int vuDataSize;
	DecompressHeader *decompressHeader;
	DecompressFooter *decompressFooter;
	DecompressVQ2 *decompressVQ2;
	unsigned int clutAddress;
	Substance *this;
	Texture *this;
	Texture *this;
	unsigned int vramAddress;
	Texture *this;
	unsigned int i;
	unsigned int vramAddress;
	Texture *this;
	unsigned int i;
	unsigned int vramAddress;
	DmaBuffer *buffer;
	DmaEntry *prev;
	DmaEntry *thisEntry;
	DmaEntry *link;
	DmaEntry *prev;
	DmaEntry *result;
	DmaEntry *nextEntry;
	unsigned int count;
	Texture *this;
	DecompressFooter *decompressFooter;
	int result;
	Texture *this;
	Texture *this;
	int cbp;
	int result;
	unsigned int i;
	int result;
	Texture *this;
	Texture *this;
	int cbp;
	int result;
}

DmaEntry* Texture::addVQ4(DmaBuffer *buffer, DmaEntry *geometryEntry, unsigned int chain, unsigned int vramAddress, Substance *substance, unsigned int shiny, unsigned int tfx, unsigned int tcc) {
	unsigned int bin;
	unsigned int gifPacketLength;
	unsigned int gifPacketAddr;
	unsigned int width;
	unsigned int height;
	AddPixmapInfo pixmapInfo[5];
	unsigned int vuDataSize;
	DecompressHeader *decompressHeader;
	DecompressFooter *decompressFooter;
	DecompressVQ4 *decompressVQ4;
	unsigned int numMipmaps;
	Substance *this;
	Texture *this;
	Texture *this;
	unsigned int vramAddress;
	unsigned int vramAddress;
	unsigned int vramAddress;
	DmaBuffer *buffer;
	DmaEntry *prev;
	unsigned int dataSizeInQW;
	DmaEntry *thisEntry;
	DmaEntry *link;
	DmaEntry *prev;
	DmaEntry *result;
	DmaEntry *nextEntry;
	unsigned int count;
	Texture *this;
	DecompressFooter *decompressFooter;
	int result;
	Texture *this;
	Texture *this;
	int cbp;
	int result;
	int result;
	Texture *this;
	Texture *this;
	int tw;
	int result;
	Texture *this;
	unsigned int i;
	int result;
	Texture *this;
	Texture *this;
	int result;
}

DmaEntry* Texture::addHY2(DmaBuffer *buffer, DmaEntry *geometryEntry, unsigned int chain, unsigned int vramAddress, Substance *substance, unsigned int shiny, unsigned int tfx, unsigned int tcc) {
	unsigned int bin;
	unsigned int gifPacketLength;
	unsigned int gifPacketAddr;
	AddPixmapInfo pixmapInfo[5];
	unsigned int vuDataSize;
	DecompressHeader *decompressHeader;
	DecompressFooter *decompressFooter;
	DecompressHY2 *decompressHY2;
	unsigned int width;
	unsigned int numMipmaps;
	Substance *this;
	Texture *this;
	Texture *this;
	unsigned int vramAddress;
	unsigned int vramAddress;
	unsigned int vramAddress;
	unsigned int vramAddress;
	unsigned int vramAddress;
	DmaBuffer *buffer;
	DmaEntry *prev;
	unsigned int dataSizeInQW;
	DmaEntry *thisEntry;
	DmaEntry *link;
	DmaEntry *prev;
	DmaEntry *result;
	DmaEntry *nextEntry;
	unsigned int count;
	Texture *this;
	DecompressFooter *decompressFooter;
	int result;
	Texture *this;
	Texture *this;
	int result;
	int result;
	int result;
	Texture *this;
	Texture *this;
	int cbp;
	int result;
	int result;
	Texture *this;
	Texture *this;
	int cbp;
	int result;
	int result;
	Texture *this;
	Texture *this;
	Texture *this;
	unsigned int i;
	int result;
	Texture *this;
	Texture *this;
	int result;
}

DmaEntry* Texture::addVQ4f(DmaBuffer *buffer, DmaEntry *geometryEntry, unsigned int chain, unsigned int vramAddress, Substance *substance, unsigned int shiny, unsigned int tfx, unsigned int tcc) {
	unsigned int bin;
	unsigned int gifPacketLength;
	unsigned int gifPacketAddr;
	unsigned int width;
	unsigned int height;
	AddPixmapInfo pixmapInfo[5];
	unsigned int vuDataSize;
	DecompressFooter *decompressFooter;
	Substance *this;
	Texture *this;
	Texture *this;
	unsigned int vramAddress;
	unsigned int vramAddress;
	DmaBuffer *buffer;
	DmaEntry *prev;
	unsigned int dataSizeInQW;
	DmaEntry *thisEntry;
	DmaEntry *link;
	DmaEntry *prev;
	DmaEntry *result;
	DmaEntry *nextEntry;
	unsigned int count;
	Texture *this;
	DecompressFooter *decompressFooter;
	Texture *this;
	int result;
	Texture *this;
	Texture *this;
	int result;
	int result;
}

DmaEntry* Texture::addNormalTexture(DmaBuffer *buffer, DmaEntry *geometryEntry, unsigned int chain, unsigned int vramAddress, Substance *substance) {
	DmaEntry *decompressionEntry;
	unsigned int tfx;
	unsigned int tcc;
	unsigned int shiny;
	Substance *this;
	unsigned int shiny;
	unsigned int &tcc;
	unsigned int &tfx;
	Texture *this;
	DmaBuffer *buffer;
	unsigned int chain;
	unsigned int vramAddress;
	DmaEntry *prevEntry;
	AddPixmapInfo pixmapInfo;
	unsigned int vramAddress;
	Texture *this;
	DmaBuffer *buffer;
	unsigned int chain;
	unsigned int vramAddress;
	DmaEntry *prevEntry;
	AddPixmapInfo pixmapInfo;
	unsigned int vramAddress;
	Texture *this;
	DmaBuffer *buffer;
	unsigned int chain;
	unsigned int vramAddress;
	DmaEntry *prevEntry;
	AddPixmapInfo pixmapInfo;
	unsigned int vramAddress;
	Texture *this;
	DmaBuffer *buffer;
	unsigned int chain;
	unsigned int vramAddress;
	DmaEntry *prevEntry;
	AddPixmapInfo pixmapInfo;
	unsigned int vramAddress;
	Texture *this;
}

void Texture::addBlendedTextureClut(DmaBuffer *buffer, unsigned int chain, unsigned int vramAddress, unsigned int index, DmaEntry *geometryEntry) {
	Texture *this;
	DmaBuffer *buffer;
	unsigned int chain;
	unsigned int vramAddress;
	DmaEntry *prevEntry;
	AddPixmapInfo pixmapInfo;
	unsigned int vramAddress;
	Texture *this;
	DmaBuffer *buffer;
	unsigned int chain;
	unsigned int vramAddress;
	DmaEntry *prevEntry;
	AddPixmapInfo pixmapInfo;
	unsigned int vramAddress;
	Texture *this;
	DmaBuffer *buffer;
	unsigned int chain;
	unsigned int vramAddress;
	DmaEntry *prevEntry;
	AddPixmapInfo pixmapInfo;
	unsigned int vramAddress;
	Texture *this;
	DmaBuffer *buffer;
	unsigned int chain;
	unsigned int vramAddress;
	DmaEntry *prevEntry;
	AddPixmapInfo pixmapInfo;
	unsigned int vramAddress;
	Texture *this;
}

void processTexture(Texture *texture, ETextureProcess process) {
	uint8 *pixmap;
	unsigned int firstEntry;
	unsigned int lastEntry;
	uint8 *pixel;
	uint8 *lastPixel;
	Texture *this;
	Texture *this;
	Texture *this;
	Texture *this;
}

void Substance::resolvePointers(uint8 *base) {
	uint8 index;
	bool usesAlpha;
	Substance *this;
	unsigned int textureIndex;
	Texture *texture;
	Substance *this;
	unsigned int which;
	Substance *this;
	TextureReference *this;
	Texture *this;
	Texture *this;
	Substance *this;
	Substance *this;
	PS2Renderer *this;
	Substance *this;
	Substance *this;
	Substance *this;
	Substance *this;
	Substance *this;
	Substance *this;
	Substance *this;
	Substance *this;
	Substance *this;
	Substance *this;
	Substance *this;
	Substance *this;
	Substance *this;
	Substance *this;
	Substance *this;
	Substance *this;
	Substance *this;
	EEnvMapType result;
	Substance *this;
	Substance *this;
	Substance *this;
	Substance *this;
	Substance *this;
	Substance *this;
	Substance *this;
	Substance *this;
	Substance *this;
	Substance *this;
	Substance *this;
	Substance *this;
	Substance *this;
	Substance *this;
	Substance *this;
	Substance *this;
	Substance *this;
	Substance *this;
	Substance *this;
	Substance *this;
	Substance *this;
	Substance *this;
	Substance *this;
}

void Substance::initPrivateData() {
	unsigned int i;
	SubstancePrivateData *this;
	unsigned int which;
	SubstancePrivateData *this;
	SubstancePrivateData *this;
	SubstancePrivateData *this;
	TextureReference *this;
	SubstancePrivateData *this;
	SubstancePrivateData *this;
	SubstancePrivateData *this;
	SubstancePrivateData *this;
	SubstancePrivateData *this;
	Substance *this;
	SubstancePrivateData *this;
}

DmaEntry* Substance::addSubstance(DmaBuffer *buffer, DmaEntry *geometryEntry, unsigned int chain, unsigned int vramAddr, MovieFrame *movieFrame, unsigned int viewport) {
	Texture *texture;
	DmaEntry *textureEntry;
	unsigned int numTextures;
	ESubstanceType substanceType;
	SubstancePrivateData *this;
	unsigned int address;
	Substance *this;
	Substance *this;
	PS2Renderer *this;
	Substance *this;
	Substance *this;
	Substance *this;
	Substance *this;
	Substance *this;
	Substance *this;
	Substance *this;
	Substance *this;
	Texture *this;
	DmaBuffer *buffer;
	DmaEntry *geometryEntry;
	unsigned int chain;
	unsigned int vramAddress;
	Substance *substance;
	unsigned int shiny;
	unsigned int tcc;
	unsigned int tfx;
	DmaEntry *decompressionEntry;
	Substance *this;
	unsigned int &tfx;
	unsigned int &tcc;
	unsigned int shiny;
	Texture *this;
	unsigned int i;
	Substance *this;
	unsigned int which;
	Substance *this;
	TextureReference *this;
	DecompressHeader *decompressHeader;
	DecompressFooter *decompressFooter;
	DmaBuffer *buffer;
	DmaEntry *prev;
	DmaEntry *thisEntry;
	DmaEntry *link;
	DmaEntry *prev;
	DmaEntry *result;
	DmaEntry *nextEntry;
	Substance *this;
	unsigned int vuDataSize;
	DecompressHeader *decompressHeader;
	DecompressFooter *decompressFooter;
	DmaBuffer *buffer;
	DmaEntry *prev;
	unsigned int dataSizeInQW;
	DmaEntry *thisEntry;
	DmaEntry *link;
	DmaEntry *prev;
	DmaEntry *result;
	DmaEntry *nextEntry;
	unsigned int count;
	unsigned int i;
	MovieFrame *this;
	int result;
	Substance *this;
	TextureReference *this;
	Substance *this;
	DmaBuffer *buffer;
	DmaEntry *decompressionEntry;
	DmaEntry *prev;
	unsigned int i;
	DmaEntry *prev;
	DmaBuffer *buffer;
	DmaEntry *thisEntry;
	DmaEntry *prev;
	DmaEntry *link;
	DmaEntry *nextEntry;
	DmaEntry *result;
	unsigned int which;
	SubstancePrivateData *this;
	uint32 addr;
}

void Substance::fillMungerPacket(MungerPacket *packet, PackedFloat *weights, unsigned int vramAddress) {
	unsigned int numTextures;
	Substance *this;
	unsigned int i;
	unsigned int whichTexture;
	PackedFloat *this;
	Substance *this;
	unsigned int which;
	Substance *this;
	TextureReference *this;
	PackedFloat *this;
	unsigned int i;
	PackedFloat *this;
	Substance *this;
	Substance *this;
	unsigned int i;
	unsigned int whichTexture;
	unsigned int weight;
	PackedFloat *this;
	PackedFloat *this;
}

bool Substance::isAdditive() {
	Texture *texture;
	unsigned int numRegisterSettings;
	Substance *this;
	Substance *this;
	Texture *this;
	unsigned int i;
	Texture *this;
	unsigned int which;
}

bool Substance::isSubtractive() {
	Texture *texture;
	unsigned int numRegisterSettings;
	Substance *this;
	Substance *this;
	Texture *this;
	unsigned int i;
	Texture *this;
	unsigned int which;
}

bool Tsc::resolvePointers(uint8 *base, uint8 containerID) {
	Material *materials;
	SubstanceReference *substanceReferences;
	TextureReference *textureReferences;
	Texture *thisTexture;
	Substance *substances;
	unsigned int i;
	uint8 *base;
	unsigned int i;
	uint8 *base;
	unsigned int i;
	uint8 *base;
	unsigned int i;
	Texture *this;
	uint8 *base;
	unsigned int numPixmaps;
	Texture *this;
	Texture *this;
	Texture *this;
	unsigned int i;
	Texture *this;
	unsigned int i;
}

uint64 getDIMX(unsigned int bin) {}

uint64 Substance::getMIPTBP1() {
	unsigned int minWidth;
	TextureReference *this;
	SubstancePrivateData *this;
	int a;
	int result;
	int a;
	int result;
	int a;
	int result;
	Substance *this;
}

unsigned int getRealBinNumber(unsigned int gameBin) {}

void Texture::setRegisters(RegisterSetting *registerOffset, unsigned int numRegisters) {
	Texture *this;
}

void Texture::resolvePointers(uint8 *base) {
	unsigned int numPixmaps;
	Texture *this;
	Texture *this;
	Texture *this;
	unsigned int i;
}

void Texture::initDummyTexturePAL8(uint8 *pixmap, uint8 *clut, TexturePrivateData *privateData, unsigned int width, unsigned int height) {
	Texture *this;
	Texture *this;
	Texture *this;
	Texture *this;
	Texture *this;
}

void Texture::initDummyTexture32bit(uint8 *pixmap, TexturePrivateData *privateData, unsigned int width, unsigned int height) {
	Texture *this;
	Texture *this;
	Texture *this;
	Texture *this;
	Texture *this;
}

void TextureReference::resolvePointers(uint8 *base) {}

void Texture::fillDecompressFooter(DecompressFooter *decompressFooter) {}

void substanceCopyRegisters(A_D *dest, RegisterSetting *source, unsigned int numRegisters) {
	unsigned int i;
}

void Texture::addPAL8FinalClut(DmaBuffer *buffer, unsigned int chain, unsigned int vramAddress, unsigned int vramAddressOffset, unsigned int loadSize, DmaEntry *prevEntry) {
	AddPixmapInfo pixmapInfo;
	unsigned int vramAddress;
}

void Texture::addPAL4FinalClut(DmaBuffer *buffer, unsigned int chain, unsigned int vramAddress, unsigned int vramAddressOffset, unsigned int loadSize, DmaEntry *prevEntry) {
	AddPixmapInfo pixmapInfo;
	unsigned int vramAddress;
}

void Texture::addVQ2FinalClut(DmaBuffer *buffer, unsigned int chain, unsigned int vramAddress, unsigned int vramAddressOffset, unsigned int loadSize, DmaEntry *prevEntry) {
	AddPixmapInfo pixmapInfo;
	unsigned int vramAddress;
}

void Texture::addVQ4fFinalClut(DmaBuffer *buffer, unsigned int chain, unsigned int vramAddress, unsigned int vramAddressOffset, unsigned int loadSize, DmaEntry *prevEntry) {
	AddPixmapInfo pixmapInfo;
	unsigned int vramAddress;
}

DmaEntry* Texture::addBlendedTexture(DmaBuffer *buffer, DmaEntry *geometryEntry, unsigned int chain, unsigned int vramAddress, Substance *substance) {
	DmaEntry *decompressionEntry;
	unsigned int tfx;
	unsigned int tcc;
	unsigned int shiny;
	Substance *this;
	unsigned int shiny;
	unsigned int &tcc;
	unsigned int &tfx;
	Texture *this;
}

unsigned int Texture::getWidth() {}

unsigned int Texture::getHeight() {}

void TextureReference::initDummyTextureReference(Texture *texture) {}

void Substance::setEnvMapType() {
	EEnvMapType result;
	Substance *this;
	Substance *this;
	Substance *this;
}

void Texture::copyRegisters(A_D *dest) {
	unsigned int numRegisters;
	RegisterSetting *source;
	A_D *extraSource;
	Texture *this;
	unsigned int i;
	Texture *this;
	unsigned int i;
}

void Substance::clearRoutineSetEntries(DmaBuffer *buffer, DmaEntry *decompressionEntry) {
	DmaEntry *prev;
	unsigned int i;
	DmaBuffer *buffer;
	DmaEntry *prev;
	DmaEntry *thisEntry;
	DmaEntry *link;
	DmaEntry *prev;
	DmaEntry *result;
	DmaEntry *nextEntry;
	SubstancePrivateData *this;
	unsigned int which;
	uint32 addr;
}

void Substance::initDummySubstance(unsigned int bin, SubstancePrivateData *privateData, TextureReference *textureReference) {}

void Substance::initShadowSubstance(unsigned int bin, SubstancePrivateData *privateData, TextureReference *textureReference) {}

void Substance::initMovieFrameSubstance(unsigned int bin, SubstancePrivateData *privateData, TextureReference *textureReference) {}

void SubstanceReference::resolvePointers(uint8 *base) {}

unsigned int Substance::getWidth() {
	Substance *this;
	Substance *this;
	Substance *this;
}

unsigned int Substance::getHeight() {
	Substance *this;
	Substance *this;
	Substance *this;
}

bool Substance::isTreeShadow() {
	Substance *this;
}

bool Substance::isLightPool() {
	Substance *this;
}

bool Substance::isPortal() {}

void Material::resolvePointers(uint8 *base) {}

uint32 Material::getPrivateData() {}

void Material::setPrivateData(uint32 data) {}

Substance* Material::getAnimatedSubstance() {
	unsigned int frame;
	PS2Renderer *this;
	PS2Renderer *this;
	SubstanceReference *this;
}

Material* Tsc::materialArray() {}

SubstanceReference* Tsc::substanceReferenceArray() {
	Tsc *this;
}

Substance* Tsc::substanceArray() {
	Tsc *this;
	Tsc *this;
}

TextureReference* Tsc::textureReferenceArray() {
	Tsc *this;
	Tsc *this;
	Tsc *this;
}

Texture* Tsc::textureArray() {
	unsigned int firstTexture;
	Tsc *this;
	Tsc *this;
	Tsc *this;
	Tsc *this;
}

void SubstanceReference::initDummySubstanceReference(Substance *substance) {}

void Material::initDummyMaterial(SubstanceReference *substanceReference) {}

void resetTextureDebugging() {}

void Substance::removeSpecular() {
	Substance *this;
}
