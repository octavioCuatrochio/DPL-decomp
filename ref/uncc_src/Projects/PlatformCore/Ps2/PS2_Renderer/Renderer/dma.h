// STATUS: NOT STARTED

#ifndef PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_DMA_H
#define PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_DMA_H

typedef long long unsigned int u_long128;
extern uint8 *lastStarted[10];

void initialiseDmaBuffer(DmaBuffer *buffer, u_long128 *storage, unsigned int storageSizeInQW);
DmaEntry* addDmaRef(DmaBuffer *buffer, DmaEntry *prev, u_long128 *data, unsigned int dataSizeInQW);
DmaEntry* addDmaRefNotHead(DmaBuffer *buffer, DmaEntry *prev, u_long128 *data, unsigned int dataSizeInQW);
DmaEntry* addDmaNext(DmaBuffer *buffer, DmaEntry *prev, unsigned int dataSizeInQW);
DmaEntry* addDmaNextHead(DmaBuffer *buffer, unsigned int dataSizeInQW);
DmaEntry* addDmaRefNext(DmaBuffer *buffer, DmaEntry *prev, u_long128 *data, unsigned int refDataSizeInQW, unsigned int nextDataSizeInQW);
DmaEntry* addDmaCallToNext(DmaBuffer *buffer, DmaEntry *prev, DmaEntry **next, unsigned int nextDataSizeInQW);
DmaEntry* addDmaRet(DmaBuffer *buffer, DmaEntry *prev);
DmaEntry* getEndDmaChain(DmaBuffer *dmaBuffer_m);
void startDma(uint8 *data, unsigned int channel, bool tte);
void startDmaChain(DmaBuffer *buffer, unsigned int channel, bool tte);
void waitForDma();
void copyToScratchpad(void *dest, void *source, unsigned int size);
void copyFromScratchpad(void *dest, void *source, unsigned int size);

#endif // PROJECTS_PLATFORMCORE_PS2_PS2_RENDERER_RENDERER_DMA_H
