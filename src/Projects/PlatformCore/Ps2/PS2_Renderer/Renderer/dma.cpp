// STATUS: PORTED (retest 2026-12-11: RESULT OK) untested: 0x32baa0 0x32baf0 0x32bbd0 0x32bc48 (PS2 crashes on random input; reviewed vs asm)
// bucket: platform   PS2 file: Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/dma.cpp
// Bodies: python3 -I tools/agent.py body Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/dma.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "ps2_data.h"
#include "ps2_hw.h"
#include <cstring>

// dma.h link(): prev's next-address word sits after its tag, or after its qwc data qwords when prev->id has
// bit 0x40 (a CNT/NEXT-style tag whose next tag follows the data). Point it at thisEntry, return the old word.
static uint32_t dmaLink(struct DmaEntry *prev, struct DmaEntry *thisEntry) {
	uint8 *link = (uint8 *)prev;
	uint8 id = link[3];
	unsigned int offset = id & 0x10;
	if ((id & 0x40) != 0) offset = (offset + prev->_anon0.refEntry.refTag.qwc) & 0xff;
	uint32_t nextEntry;
	memcpy(&nextEntry, link + offset + 4, 4);
	dpl_store32(link + offset + 4, thisEntry);
	return nextEntry;
}

// the chain head (after the two qwords initialiseDmaBuffer reserves) when prev is null
static struct DmaEntry *dmaPrev(struct DmaBuffer *buffer, struct DmaEntry *prev) {
	if (prev != nullptr) return prev;
	return (struct DmaEntry *)(buffer->bufferStart + 3);
}

// 0x32baa0 initialiseDmaBuffer
void initialiseDmaBuffer(struct DmaBuffer *buffer, u_long128 *storage, unsigned int storageSizeInQW) {
	buffer->firstEmpty = storage + 3;
	buffer->bufferStart = storage;
	buffer->bufferEnd = (u_long128 *)((uint8 *)storage + storageSizeInQW * 16 - 0x10);
	struct DmaTag__751_1445 *end = (struct DmaTag__751_1445 *)storage;        // END tag
	struct DmaTag__751_1445 *head = (struct DmaTag__751_1445 *)(storage + 3); // NEXT tag, chain head
	end->id = 0x70;
	head->id = 0x20;
	head->p[1] = 0;
	end->qwc = 0;
	end->next = 0;
	end->p[0] = 0;
	end->p[1] = 0;
	head->qwc = 0;
	head->next = dpl_word32(storage);
	head->p[0] = 0;
}

// 0x32baf0 addDmaRef
struct DmaEntry *addDmaRef(struct DmaBuffer *buffer, struct DmaEntry *prev, u_long128 *data, unsigned int dataSizeInQW) {
	// locals in the PS2 build (incl. inlined callees):
	// struct DmaEntry *thisEntry;
	// struct DmaEntry *prev;
	// struct DmaEntry *link;
	// struct DmaEntry *nextEntry;
	// struct DmaEntry *result;
	struct DmaEntry *thisEntry = (struct DmaEntry *)buffer->firstEmpty;
	prev = dmaPrev(buffer, prev);
	buffer->firstEmpty = (u_long128 *)((uint8 *)thisEntry + 0x20);
	thisEntry->_anon0.refEntry.refTag.id = 0x30;   // REF
	thisEntry->_anon0.refEntry.refTag.qwc = (uint16)dataSizeInQW;
	thisEntry->_anon0.refEntry.refTag.next = dpl_word32(data);
	thisEntry->_anon0.refEntry.nextTag.id = 0x20;  // NEXT
	thisEntry->_anon0.refEntry.nextTag.qwc = 0;
	thisEntry->_anon0.refEntry.nextTag.next = dmaLink(prev, thisEntry);
	return thisEntry;
}

// 0x32bb60 addDmaNext
struct DmaEntry *addDmaNext(struct DmaBuffer *buffer, struct DmaEntry *prev, unsigned int dataSizeInQW) {
	// locals in the PS2 build (incl. inlined callees):
	// struct DmaEntry *thisEntry;
	// struct DmaEntry *prev;
	// struct DmaEntry *link;
	// struct DmaEntry *nextEntry;
	// struct DmaEntry *result;
	struct DmaEntry *thisEntry = (struct DmaEntry *)buffer->firstEmpty;
	prev = dmaPrev(buffer, prev);
	buffer->firstEmpty = (u_long128 *)((uint8 *)thisEntry + dataSizeInQW * 16 + 0x10);
	thisEntry->_anon0.nextEntry.nextTag.id = 0x20;
	thisEntry->_anon0.nextEntry.nextTag.qwc = (uint16)dataSizeInQW;
	thisEntry->_anon0.nextEntry.nextTag.next = dmaLink(prev, thisEntry);
	return thisEntry;
}

// 0x32bbd0 addDmaRefNext
struct DmaEntry *addDmaRefNext(struct DmaBuffer *buffer, struct DmaEntry *prev, u_long128 *data, unsigned int refDataSizeInQW, unsigned int nextDataSizeInQW) {
	// locals in the PS2 build (incl. inlined callees):
	// struct DmaEntry *thisEntry;
	// struct DmaEntry *prev;
	// struct DmaEntry *link;
	// struct DmaEntry *nextEntry;
	// struct DmaEntry *result;
	struct DmaEntry *thisEntry = (struct DmaEntry *)buffer->firstEmpty;
	prev = dmaPrev(buffer, prev);
	buffer->firstEmpty = (u_long128 *)((uint8 *)thisEntry + nextDataSizeInQW * 16 + 0x20);
	thisEntry->_anon0.refEntry.refTag.id = 0x30;
	thisEntry->_anon0.refEntry.refTag.qwc = (uint16)refDataSizeInQW;
	thisEntry->_anon0.refEntry.refTag.next = dpl_word32(data);
	thisEntry->_anon0.refEntry.nextTag.qwc = (uint16)nextDataSizeInQW;
	thisEntry->_anon0.refEntry.nextTag.id = 0x20;
	thisEntry->_anon0.refEntry.nextTag.next = dmaLink(prev, thisEntry);
	return thisEntry;
}

// 0x32bc48 addDmaCallToNext
struct DmaEntry *addDmaCallToNext(struct DmaBuffer *buffer, struct DmaEntry *prev, struct DmaEntry **next, unsigned int nextDataSizeInQW) {
	// locals in the PS2 build (incl. inlined callees):
	// struct DmaEntry *thisEntry;
	// struct DmaEntry *prev;
	// struct DmaEntry *link;
	// struct DmaEntry *nextEntry;
	// struct DmaEntry *result;
	struct DmaEntry *thisEntry = (struct DmaEntry *)buffer->firstEmpty;
	*next = (struct DmaEntry *)((uint8 *)thisEntry + 0x20);
	prev = dmaPrev(buffer, prev);
	buffer->firstEmpty = (u_long128 *)((uint8 *)buffer->firstEmpty + nextDataSizeInQW * 16 + 0x30);
	thisEntry->_anon0.refEntry.refTag.id = 0x50;   // CALL
	thisEntry->_anon0.refEntry.refTag.qwc = 0;
	thisEntry->_anon0.refEntry.refTag.next = dpl_word32(*next);
	thisEntry->_anon0.refEntry.nextTag.id = 0x20;
	thisEntry->_anon0.refEntry.nextTag.qwc = 0;
	thisEntry->_anon0.refEntry.nextTag.next = dmaLink(prev, thisEntry);
	(*next)->_anon0.nextEntry.nextTag.qwc = (uint16)nextDataSizeInQW;
	(*next)->_anon0.nextEntry.nextTag.id = 0x20;
	(*next)->_anon0.nextEntry.nextTag.next = 0;
	return thisEntry;
}

// 0x32bcf0 addDmaRet
struct DmaEntry *addDmaRet(struct DmaBuffer *buffer, struct DmaEntry *prev) {
	// locals in the PS2 build (incl. inlined callees):
	// struct DmaEntry *thisEntry;
	// struct DmaEntry *prev;
	// struct DmaEntry *link;
	// struct DmaEntry *nextEntry;
	// struct DmaEntry *result;
	struct DmaEntry *thisEntry = (struct DmaEntry *)buffer->firstEmpty;
	prev = dmaPrev(buffer, prev);
	buffer->firstEmpty = (u_long128 *)((uint8 *)thisEntry + 0x10);
	thisEntry->_anon0.retEntry.retTag.id = 0x60;    // RET
	thisEntry->_anon0.retEntry.retTag.qwc = 0;
	thisEntry->_anon0.retEntry.retTag.next = dmaLink(prev, thisEntry);
	return thisEntry;
}

// 0x32bd58 startDmaChain
void startDmaChain(struct DmaBuffer *buffer, unsigned int channel, bool tte) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int channel;
	// uint32 *dmaBase;
	// physical address of the chain head: & 0x0fffffff strips the KSEG/uncached bits, the identity for the
	// main-RAM addresses buffers live at, so the PC keeps the pointer itself
	u_long128 *chainHead = buffer->bufferStart + 3;
	uint32_t chain = dpl_word32(chainHead) & 0x0fffffff;
	uint32_t dmaBase = dpl_word32(_dmaBaseAddr[channel]);                 // D<n>_CHCR
	lastStarted[channel] = (uint8 *)chainHead;
	dpl_hw_w32(dmaBase + 0x20, 0);                                         // D<n>_QWC
	uint32_t pcr = dpl_hw_r32(0x1000e020);                                 // D_PCR
	dpl_hw_w32(0x1000e020, pcr | (1u << (channel & 0x1f)) | (1u << ((channel + 0x10) & 0x1f)));
	dpl_hw_w32(0x1000e010, 1u << (channel & 0x1f));                        // D_STAT: clear the channel's flag
	dpl_hw_w32(dmaBase + 0x30, chain & 0x0fffffff);                        // D<n>_TADR
	dpl_hw_w32(dmaBase, tte ? 0x145 : 0x105);                              // D<n>_CHCR: chain mode, start (TTE)
}

// 0x32be00 copyToScratchpad
void copyToScratchpad(void *dest, void *source, unsigned int size) {
	// toSPR DMA (channel 9), then wait for it (bc0f loop on CPCOND0)
	dpl_hw_w32(0x1000e010, 0x200);                                         // D_STAT
	dpl_hw_w32(0x1000e020, 0x200);                                         // D_PCR
	dpl_hw_w32(0x1000d420, size >> 4);                                     // D9_QWC
	dpl_hw_w32(0x1000d410, dpl_word32(source) & 0x0fffffff);              // D9_MADR
	dpl_hw_w32(0x1000d480, dpl_word32(dest) & 0x0fffffff);                // D9_SADR
	dpl_hw_w32(0x1000d400, 0x101);                                         // D9_CHCR: start
	dpl_hw_sync();                                                         // sync.p; bc0f (wait for the DMA)
}
