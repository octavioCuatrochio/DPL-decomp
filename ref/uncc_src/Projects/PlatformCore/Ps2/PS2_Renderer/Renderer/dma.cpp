// STATUS: NOT STARTED

#include "dma.h"

static uint32 *_dmaBaseAddr[10] = {
	/* [0] = */ 0x10008000,
	/* [1] = */ 0x10009000,
	/* [2] = */ 0x1000a000,
	/* [3] = */ 0x1000b000,
	/* [4] = */ 0x1000b400,
	/* [5] = */ 0x1000c000,
	/* [6] = */ 0x1000c400,
	/* [7] = */ 0x1000c800,
	/* [8] = */ 0x1000d000,
	/* [9] = */ 0x1000d400
};

uint8 *lastStarted[10];

void initialiseDmaBuffer(DmaBuffer *buffer, u_long128 *storage, unsigned int storageSizeInQW) {}

DmaEntry* addDmaRef(DmaBuffer *buffer, DmaEntry *prev, u_long128 *data, unsigned int dataSizeInQW) {
	DmaEntry *thisEntry;
	DmaEntry *prev;
	DmaEntry *link;
	DmaEntry *nextEntry;
	DmaEntry *result;
}

DmaEntry* addDmaRefNotHead(DmaBuffer *buffer, DmaEntry *prev, u_long128 *data, unsigned int dataSizeInQW) {
	DmaEntry *thisEntry;
	DmaEntry *prev;
	DmaEntry *link;
	DmaEntry *nextEntry;
	DmaEntry *result;
}

DmaEntry* addDmaNext(DmaBuffer *buffer, DmaEntry *prev, unsigned int dataSizeInQW) {
	DmaEntry *thisEntry;
	DmaEntry *prev;
	DmaEntry *link;
	DmaEntry *nextEntry;
	DmaEntry *result;
}

DmaEntry* addDmaNextHead(DmaBuffer *buffer, unsigned int dataSizeInQW) {
	DmaEntry *thisEntry;
	DmaEntry *prev;
	DmaEntry *prev;
	DmaEntry *link;
	DmaEntry *nextEntry;
	DmaEntry *result;
}

DmaEntry* addDmaRefNext(DmaBuffer *buffer, DmaEntry *prev, u_long128 *data, unsigned int refDataSizeInQW, unsigned int nextDataSizeInQW) {
	DmaEntry *thisEntry;
	DmaEntry *prev;
	DmaEntry *link;
	DmaEntry *nextEntry;
	DmaEntry *result;
}

DmaEntry* addDmaCallToNext(DmaBuffer *buffer, DmaEntry *prev, DmaEntry **next, unsigned int nextDataSizeInQW) {
	DmaEntry *thisEntry;
	DmaEntry *prev;
	DmaEntry *link;
	DmaEntry *nextEntry;
	DmaEntry *result;
}

DmaEntry* addDmaRet(DmaBuffer *buffer, DmaEntry *prev) {
	DmaEntry *thisEntry;
	DmaEntry *prev;
	DmaEntry *link;
	DmaEntry *nextEntry;
	DmaEntry *result;
}

DmaEntry* getEndDmaChain(DmaBuffer *dmaBuffer_m) {
	DmaEntry *entry;
	DmaEntry *next;
	DmaEntry *entry;
	DmaEntry *entry;
}

void startDma(uint8 *data, unsigned int channel, bool tte) {
	uint32 *dmaBase;
}

void startDmaChain(DmaBuffer *buffer, unsigned int channel, bool tte) {
	unsigned int channel;
	uint32 *dmaBase;
}

void waitForDma() {}

void copyToScratchpad(void *dest, void *source, unsigned int size) {}

void copyFromScratchpad(void *dest, void *source, unsigned int size) {}
