// STATUS: NOT STARTED

#include "displaylist.h"

typedef struct {
	PS2Renderer *renderer;
} DisplayListPrivate;

bool stopVU1 = false;
bool stopRenderer = false;
bool enable5SyncTrigger_g = false;
static DisplayListPrivate displayListPrivate;
int vifHandlerID_g;

void DisplayList::resetDisplayList() {
	int i;
}

DmaEntry* DisplayList::addSubstance(Substance *substance, unsigned int routineSet, MAv4 *mungeColour, float mungeDamage, bool *isNew) {
	DmaEntry *result;
	BinData *binData;
	unsigned int thisFrame;
	unsigned int vramAddress;
	Substance *this;
	DisplayList *this;
	PS2Renderer *this;
	Substance *this;
	unsigned int thisFrame;
	SubstancePrivateData *this;
	Substance *this;
	unsigned int thisFrame;
	uint32 data;
	SubstancePrivateData *this;
	PS2Viewport *this;
	Substance *this;
	SubstancePrivateData *this;
	Substance *this;
	uint128_t t1;
	uint128_t t2;
	Substance *this;
	unsigned int routineSet;
	unsigned int which;
	SubstancePrivateData *this;
	Substance *this;
	unsigned int routineSet;
	unsigned int bit;
	SubstancePrivateData *this;
}

void DisplayList::addRoutineSetPackets() {
	int lastRoutineSetUsed;
	unsigned int chain;
	Substance *substance;
	unsigned int chain;
	unsigned int routineSet;
	Substance *this;
	unsigned int routineSet;
	unsigned int bit;
	SubstancePrivateData *this;
	Substance *this;
	unsigned int routineSet;
	unsigned int which;
	SubstancePrivateData *this;
}

DmaEntry* DisplayList::addSprites(SSpriteInstance *sprites, PS2Viewport *viewport) {
	SSpriteInstance *sprites;
	Material *material;
	unsigned int which;
	Material *this;
	SubstanceReference *this;
	DmaEntry *prev;
	unsigned int packetSize;
	DmaEntry *prev;
	unsigned int dataSizeInQW;
	DmaEntry *thisEntry;
	DmaEntry *link;
	DmaEntry *prev;
	DmaEntry *result;
	DmaEntry *nextEntry;
	unsigned int size;
	DmaEntry *prev;
	unsigned int packetSize;
	DmaEntry *prev;
	unsigned int packetSize;
	DmaEntry *prev;
	unsigned int dataSizeInQW;
	DmaEntry *thisEntry;
	DmaEntry *link;
	DmaEntry *prev;
	DmaEntry *result;
	DmaEntry *nextEntry;
	unsigned int size;
	DmaEntry *prev;
	unsigned int dataSizeInQW;
	DmaEntry *thisEntry;
	DmaEntry *link;
	DmaEntry *prev;
	DmaEntry *result;
	DmaEntry *nextEntry;
	unsigned int size;
}

DmaEntry* DisplayList::addUntexturedSprites(SSpriteInstance *sprites, PS2Viewport *viewport) {
	SSpriteInstance *sprites;
	Material *material;
	unsigned int which;
	Material *this;
	SubstanceReference *this;
	DmaEntry *prev;
	unsigned int packetSize;
	DmaEntry *prev;
	unsigned int dataSizeInQW;
	DmaEntry *thisEntry;
	DmaEntry *link;
	DmaEntry *prev;
	DmaEntry *result;
	DmaEntry *nextEntry;
	unsigned int size;
}

DmaEntry* DisplayList::addStrips(PS2StripInstance *strips, PS2Viewport *viewport) {
	PS2StripInstance *strips;
	Material *material;
	Material *this;
	SubstanceReference *this;
	DmaEntry *prev;
	DmaEntry *prev;
	unsigned int dataSizeInQW;
	DmaEntry *thisEntry;
	DmaEntry *link;
	DmaEntry *prev;
	DmaEntry *result;
	DmaEntry *nextEntry;
	unsigned int size;
}

DmaEntry* DisplayList::addUntexturedStrips(PS2StripInstance *strips, PS2Viewport *viewport) {
	PS2StripInstance *strips;
	Material *material;
	Material *this;
	SubstanceReference *this;
	DmaEntry *prev;
	DmaEntry *prev;
	unsigned int dataSizeInQW;
	DmaEntry *thisEntry;
	DmaEntry *link;
	DmaEntry *prev;
	DmaEntry *result;
	DmaEntry *nextEntry;
	unsigned int size;
}

void DisplayList::addEnvMapTextures() {
	unsigned int i;
	Texture *envMap;
	AddPixmapInfo pixmapInfo;
}

void DisplayList::initDisplayList(PS2Renderer *renderer, u_long128 *dmaStorage, unsigned int storageSizeInQW) {}

bool DisplayList::finished() {}

void DisplayList::vsyncHandler() {
	uint32 fbrst;
}

void DisplayList::copy() {
	PS2Renderer *this;
}

void DisplayList::startDrawing() {}

void DisplayList::vif1InterruptHandler() {
	DisplayList *this;
	PS2Renderer *this;
}

DmaEntry* DisplayList::addGifPacket(GifPacket *packet, Substance *substance, unsigned int bin, unsigned int packetSizeInQW) {
	DmaEntry *prev;
	DmaEntry *entry;
	unsigned int size;
}

unsigned int DisplayList::getDmaTime() {}

float DisplayList::getVURatio() {}

float DisplayList::getGSRatio() {}

void DisplayList::screenShot() {}

void DisplayList::zShot(void *buffer) {}

int vif1InterruptHandler(int cause) {}

void initDisplayListInterrupts(PS2Renderer *renderer) {}

void removeDisplayListInterrupts() {}

void DisplayList::addPolyCount(unsigned int count) {}

void DisplayList::addTextureCount(unsigned int count) {}

unsigned int DisplayList::getPolyCount() {}

unsigned int DisplayList::getTextureCount() {}

unsigned int DisplayList::getSubmodelCount() {}

void DisplayList::incrementSubmodelCount(unsigned int num) {}

void DisplayList::addFogTextures() {
	Texture *fogTexture;
	AddPixmapInfo pixmapInfo;
}

void DisplayList::captureNextFrame() {}
