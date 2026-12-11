// STATUS: NOT STARTED

#include "geometrychain.h"

bool enableAlpha_g = true;
unsigned int offset_g;
unsigned int lightingOffset_g;
float carAmbientAmount_g = 0.9f;
float carLightAmount_g = 0.75f;
bool brightAmbient_g;

GeometryChain* GeometryChain::GeometryChain() {}

void GeometryChain::addFrameData() {
	DmaEntry *entry;
	GifPacket *packet;
	unsigned int packetSizeInQW;
	unsigned int i;
	int left;
	int top;
	int width;
	int height;
	float hyperlowMinZ;
	float hyperlowMaxZ;
	MAv4 hyperlowNearPlane;
	unsigned int j;
	unsigned int which;
	unsigned int j;
	unsigned int which;
	MAv4 *this;
	MAreal dummy;
	float *x;
	MAv4 y;
	float *x;
	MAv4 y;
	float *x;
	MAv4 y;
	float *x;
	MAv4 y;
	PS2Viewport *this;
	uint64 tag;
	uint64 low;
	PS2Viewport *this;
	PS2Viewport *this;
	PS2Viewport *this;
	PS2Viewport *this;
	int scax0;
	int scax1;
	int scay0;
	int scay1;
	uint64 low;
	uint64 low;
	uint64 low;
	uint64 low;
	uint64 tag;
	uint64 low;
	uint64 tag;
	uint64 low;
	uint64 tag;
	uint64 low;
	PS2Renderer *this;
	uint64 low;
	uint64 low;
	uint64 low;
	uint64 low;
	uint64 tag;
	uint64 low;
	uint64 low;
	uint64 tag;
	uint64 low;
	uint64 tag;
	uint64 low;
	uint64 tag;
	uint64 low;
	GifPacket *packet;
	unsigned int packetSizeInQW;
	unsigned int size;
	unsigned int size;
}

static bool binLightingInformationDifferent(BinInformation *binInformationTable, uint8 *binInformationIndex, int binIndex) {
	int indexA;
	int indexB;
	BinInformation *a;
	BinInformation *b;
	MAv4 *this;
	MAv4 &rhs;
	uint64_t result64;
	uint128_t resultI;
	unsigned int i;
	uint64_t result64;
	uint128_t resultI;
}

static bool binDirectionInformationDifferent(BinInformation *binInformationTable, uint8 *binInformationIndex, int binIndex) {
	int indexA;
	int indexB;
	BinInformation *a;
	BinInformation *b;
	unsigned int i;
	uint64_t result64;
	uint128_t resultI;
}

void GeometryChain::makeBinInformation() {
	PS2Viewport *viewport;
	unsigned int i;
	PS2Viewport *this;
	unsigned int light;
	PS2Viewport *this;
	unsigned int which;
	MAreal dummy;
	PS2Viewport *this;
	unsigned int which;
	PS2Viewport *this;
	MAreal dummy;
	PS2Viewport *this;
	PS2Viewport *this;
	MAreal dummy;
	PS2Viewport *this;
	uint128_t t1;
	uint128_t t2;
	PS2Viewport *this;
	MAreal dummy;
	PS2Viewport *this;
	MAreal dummy;
	PS2Viewport *this;
	MAreal dummy;
	MAreal dummy;
	PS2Viewport *this;
	MAreal dummy;
	PS2Viewport *this;
	MAreal dummy;
	PS2Viewport *this;
	MAreal dummy;
	PS2Viewport *this;
	MAreal dummy;
	unsigned int binIndex;
	unsigned int viewport;
}

void GeometryChain::addBin(DmaEntry *prev, unsigned int binIndex, BinData *binData, unsigned int firstChain) {
	bool addedBinInformation;
	DmaEntry *entry;
	unsigned int viewport;
	int index;
	unsigned int destVUAddress;
	DmaNextEntry *entry;
	PS2Viewport *this;
	BinDirectioner *binDirectioner;
	int index;
	DmaNextEntry *entry;
	unsigned int destVUAddress;
	unsigned int i;
	MAv4 y;
	MAv4 *this;
	int index;
	uint64 a;
	unsigned int destVUAddress;
	DmaNextEntry *entry;
	DmaBuffer *buffer;
	DmaEntry *thisEntry;
	DmaEntry *link;
	DmaEntry *result;
	DmaEntry *nextEntry;
	DmaNextEntry *entry;
	uint64 low;
	DmaBuffer *buffer;
	DmaEntry *thisEntry;
	DmaEntry *link;
	DmaEntry *result;
	DmaEntry *nextEntry;
	DmaNextEntry *entry;
	uint64 low;
	uint64 low;
	uint64 tag;
	uint64 low;
	DmaBuffer *buffer;
	DmaEntry *thisEntry;
	DmaEntry *link;
	DmaEntry *result;
	DmaEntry *nextEntry;
	DmaNextEntry *entry;
	uint64 low;
	DmaBuffer *buffer;
	DmaEntry *thisEntry;
	DmaEntry *link;
	DmaEntry *result;
	DmaEntry *nextEntry;
	DmaNextEntry *entry;
	PS2Renderer *this;
	uint64 low;
	uint64 low;
	DmaBuffer *buffer;
	DmaEntry *thisEntry;
	DmaEntry *link;
	DmaEntry *result;
	DmaEntry *nextEntry;
	DmaNextEntry *entry;
	PS2Renderer *this;
	uint64 low;
	uint64 low;
	DmaBuffer *buffer;
	DmaEntry *thisEntry;
	DmaEntry *link;
	DmaEntry *result;
	DmaEntry *nextEntry;
	DmaNextEntry *entry;
	uint64 low;
	DmaBuffer *buffer;
	DmaEntry *thisEntry;
	DmaEntry *link;
	DmaEntry *result;
	DmaEntry *nextEntry;
	DmaNextEntry *entry;
	uint64 low;
	DmaBuffer *buffer;
	DmaEntry *thisEntry;
	DmaEntry *link;
	DmaEntry *result;
	DmaEntry *nextEntry;
	DmaNextEntry *entry;
	uint64 low;
	DmaBuffer *buffer;
	DmaEntry *thisEntry;
	DmaEntry *link;
	DmaEntry *result;
	DmaEntry *nextEntry;
	DmaNextEntry *entry;
	uint64 low;
	DmaBuffer *buffer;
	DmaEntry *thisEntry;
	DmaEntry *link;
	DmaEntry *result;
	DmaEntry *nextEntry;
	DmaNextEntry *entry;
	uint64 low;
	uint64 low;
	DmaBuffer *buffer;
	DmaEntry *thisEntry;
	DmaEntry *link;
	DmaEntry *result;
	DmaEntry *nextEntry;
	DmaNextEntry *entry;
	uint64 low;
	uint64 low;
	DmaBuffer *buffer;
	DmaEntry *thisEntry;
	DmaEntry *link;
	DmaEntry *result;
	DmaEntry *nextEntry;
	DmaNextEntry *entry;
	uint64 low;
	uint64 low;
}

void GeometryChain::initGeometryChain(PS2Renderer *renderer, DmaBuffer *dmaBuffer) {}

void GeometryChain::setViewportFrameData(PS2Viewport *viewport) {
	PS2Viewport *this;
}

void GeometryChain::resetViewportFrameData() {
	unsigned int index;
}

void GeometryChain::addChainPair(DmaEntry *prev, unsigned int firstChainIndex, BinData *binData, unsigned int bin) {
	unsigned int endOfListFlag;
	DmaEntry *entry;
}

void GeometryChain::startDma() {}

void GeometryChain::unstallDma() {}
