// STATUS: PORTED untested: 0x336b78(addFrame: PS2 writes MovieHeader/MovieBlock/MovieFooter past the DmaEntry into the DMA buffer; random inputs crash; PC DmaTag is 24 bytes, see dma.cpp blocker) | untested asm-reviewed line by line 2026-12-12
// bucket: platform   PS2 file: Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/movieframe.cpp
// Bodies: python3 -I tools/agent.py body Projects/PlatformCore/Ps2/PS2_Renderer/Renderer/movieframe.cpp
#include "dpl.h"
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "ps2_hw.h"
#include "ps2_sdk.h"

static void mfSetAD(union A_D *ad, uint64 data, uint64 addr) {
	ad->_anon0.data = data;
	ad->_anon0.addr = addr;
}
static uint128 mfTag(uint64 lo, uint64 hi) { return ((uint128)hi << 64) | (uint128)lo; }

// 0x336b78 MovieFrame::addFrame
struct DmaEntry *MovieFrame::addFrame(struct DmaBuffer *buffer, struct DmaEntry *geometryEntry, unsigned int chain, unsigned int vramAddr) {
	// locals in the PS2 build (incl. inlined callees):
	// struct DmaEntry *movieEntry;
	// struct DmaEntry *firstEntry;
	// struct DmaEntry *previous;
	// int numBlocks;
	// struct DmaEntry *footerEntry;
	// struct DmaEntry *retEntry;
	// struct DmaNextEntry *entry;
	// int i;
	// unsigned int x;
	// struct DmaEntry *blockEntry;
	// struct DmaRefNextEntry *entry;
	struct DmaEntry *movieEntry;
	struct DmaEntry *callEntry = addDmaCallToNext(buffer, geometryEntry, &movieEntry, 4);
	callEntry->_anon0.refEntry.refTag.p[0] = 0;
	callEntry->_anon0.refEntry.refTag.p[1] = 0;
	callEntry->_anon0.refEntry.nextTag.p[0] = 0;
	callEntry->_anon0.refEntry.nextTag.p[1] = 0;
	movieEntry->_anon0.refEntry.refTag.p[0] = 0;
	movieEntry->_anon0.refEntry.refTag.p[1] = 0x50000004; // DIRECT 4
	((struct MovieHeader *)&movieEntry->_anon0.refEntry.nextTag)->init(width_m, height_m, vramAddr);
	int numBlocks = (int)((width_m >> 4) * (height_m >> 4));
	int last = numBlocks - 1;
	for (int i = 0; i < last; i++) {
		unsigned int blocksPerRow = width_m >> 4;
		unsigned int row = (unsigned int)(i + 1) / blocksPerRow; // divu
		movieEntry = addDmaRefNext(buffer, movieEntry, (u_long128 *)&movieCommonBlock[i % 8], 0, 1);
		movieEntry->_anon0.refEntry.refTag.id = 0x50;
		if ((i & 3) == 0) movieEntry->_anon0.refEntry.refTag.p[0] = (unsigned int)i - 0x80000000u;
		else movieEntry->_anon0.refEntry.refTag.p[0] = 0;
		movieEntry->_anon0.refEntry.refTag.p[1] = 0;
		movieEntry->_anon0.refEntry.nextTag.p[0] = 0;
		movieEntry->_anon0.refEntry.nextTag.p[1] = 0x50000001; // DIRECT 1
		((struct MovieBlock *)(movieEntry + 1))->init((unsigned int)i - (row * blocksPerRow - 1), row);
	}
	struct DmaEntry *footerEntry = addDmaRefNext(buffer, movieEntry, (u_long128 *)&movieCommonBlock[last % 8], 0, 3);
	footerEntry->_anon0.refEntry.refTag.p[0] = 0;
	footerEntry->_anon0.refEntry.refTag.p[1] = 0;
	footerEntry->_anon0.refEntry.nextTag.p[0] = 0;
	footerEntry->_anon0.refEntry.refTag.id = 0x50;
	footerEntry->_anon0.refEntry.nextTag.p[1] = 0x50000002; // DIRECT 2
	((struct MovieFooter *)(footerEntry + 1))->init();
	struct DmaEntry *retEntry = addDmaRet(buffer, footerEntry);
	retEntry->_anon0.refEntry.refTag.p[1] = 0;
	retEntry->_anon0.refEntry.refTag.p[0] = 0;
	return callEntry;
}

// 0x336db0 MovieFrame::startFrameDma
void MovieFrame::startFrameDma() {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 flags;
	// unsigned int timeout;
	// IPU registers: IPU_CMD 0x10002000, IPU_CTRL 0x10002010, IPU_BP 0x10002020; DMA channel 4 (toIPU) 0x1000b4x0
	(void)dpl_hw_r32(0x10002010);
	ipu_bp_g = dpl_hw_r32(0x10002020);
	ipu_ctrl_g = dpl_hw_r32(0x10002010);
	sceIpuInit();
	dpl_hw_w32(0x10002010, 0x40000000);                 // IPU_CTRL: reset
	sceIpuSync(0, 0);
	dpl_hw_w32(0x10002000, 0);                          // IPU_CMD: BCLR
	sceIpuSync(0, 0);
	dpl_hw_w32(0x1000b410, dpl_word32(frameData_m));    // D4_MADR
	dpl_hw_w32(0x1000b420, (frameDataSize_m + 0xf) >> 4); // D4_QWC
	dpl_hw_sync();
	dpl_hw_w32(0x1000b400, 0x101);                      // D4_CHCR: start, from memory
	sceIpuSync(0, 0);
	dpl_hw_w32(0x10002000, 0x40000000);                 // IPU_CMD: FDEC 0
	sceIpuSync(0, 0);
	uint32 flags = dpl_hw_r32(0x10002000);
	ipuflags = flags;
	unsigned int hi = flags >> 24;
	sceIpuSync(0, 0);
	unsigned int top = hi & 0xff;
	dpl_hw_w32(0x10002000, 0x40000008);                 // IPU_CMD: FDEC 8
	hi = hi & 0xfb;
	sceIpuSync(0, 0);
	dpl_hw_w32(0x10002010, hi << 16);                   // IPU_CTRL
	sceIpuSync(0, 0);
	dpl_hw_w32(0x10002000, (((top >> 2) & 1) << 24) | 0x10010000);   // IPU_CMD: SETIQ / IDEC
	currentSet_m = 1;
	numSetsSent_m = 0;
}

// 0x336f20 MovieFrame::startNextBlockDma
void MovieFrame::startNextBlockDma() {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int timeout;
	// unsigned int whichSet;
	// DMA channel 3 (fromIPU): D3_CHCR 0x1000b000, D3_MADR 0x1000b010, D3_QWC 0x1000b020
	volatile unsigned int timeout = 0;                  // a stack variable on the PS2 (lw/sw each time)
	if ((dpl_hw_r32(0x1000b000) & 0x100) != 0 && !(99999u < timeout)) {
		for (;;) {
			timeout = timeout + 1;
			if ((dpl_hw_r32(0x1000b000) & 0x100) == 0) break;
			if (99999u < timeout) break;
		}
	}
	unsigned int set;
	if (timeout == 100000) {                            // the previous block never finished: keep the IPU state
		uint64 cmd = dpl_hw_r64(0x10002000);
		uint64 topv = dpl_hw_r64(0x10002030);
		movieFailQWC = dpl_hw_r32(0x1000b020);
		ipucmd = cmd;
		iputop = topv;
		ipuctrl = dpl_hw_r32(0x10002010);
		ipubp = dpl_hw_r32(0x10002020);
	}
	set = currentSet_m;
	currentSet_m = (set + 1) & 1;
	unsigned int numSets = getNumSets();
	if (numSetsSent_m != numSets) {
		dpl_hw_w32(0x1000b010, dpl_word32(&movieBlockImageData[currentSet_m << 12]));
		dpl_hw_w32(0x1000b020, 0x100);
		dpl_hw_sync();
		dpl_hw_w32(0x1000b000, 0x100);
		if (timeout != 100000) numSetsSent_m = numSetsSent_m + 1;
	}
}

// 0x3370a0 MovieHeader::init
void MovieHeader::init(unsigned int width, unsigned int height, unsigned int vramAddress) {
	// locals in the PS2 build (incl. inlined callees):
	// uint64 tag;
	// uint64 low;
	(void)height;
	gifTag_m = mfTag(0x1000000000008004ull, 0xe); // NLOOP 4, EOP, A+D
	mfSetAD(&bitBltBuf_m, ((uint64)(vramAddress >> 6) << 32) | ((uint64)(width >> 6) << 48), 0x50);
	mfSetAD(&trxreg_m, 0x1000000010ull, 0x52); // 16x16
	mfSetAD(&trxpos_m, 0, 0x51);
}

// 0x337118 MovieBlockCommon::init
void MovieBlockCommon::init(unsigned int width, unsigned int height, uint8 *imageData) {
	// locals in the PS2 build (incl. inlined callees):
	// uint64 low;
	// uint64 tag;
	(void)width;
	(void)height;
	headerTag_m.qwc = 2;
	headerTag_m.mark = 0;
	headerTag_m.id = 0x20;
	headerTag_m.next = dpl_word32(&dataTag_m);
	headerTag_m.p[0] = 0;
	headerTag_m.p[1] = 0x50000002;
	mfSetAD(&trxdir_m, 0, 0x53);
	dataGifTag_m = mfTag(0x0800000000008040ull, 0xe); // NLOOP 0x40, IMAGE
	dataTag_m.qwc = 0x40;
	dataTag_m.mark = 0;
	dataTag_m.id = 0x30;
	dataTag_m.next = dpl_word32(imageData);
	dataTag_m.p[0] = 0;
	dataTag_m.p[1] = 0x50000040;
	footerTag_m.qwc = 1;
	footerTag_m.mark = 0;
	footerTag_m.id = 0x60;
	footerTag_m.next = dpl_word32(&dataTag_m);
	footerTag_m.p[0] = 0;
	footerTag_m.p[1] = 0x50000001;
	setupGifTag_m = mfTag(0x1000000000008002ull, 0xe);
}

// 0x3371e8 MovieFrame::MovieFrame
MovieFrame::MovieFrame() {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int i;
  int iVar1;
  unsigned char *i2;
  unsigned char *puVar3;
  uint uVar4;
  
  uVar4 = 0;
  iVar1 = 0;
  do {
    uVar4 = uVar4 + 1;
    i2 = movieBlockImageData + iVar1;
    puVar3 = i2;
    do {
      *puVar3 = '\0';
      i2 = i2 + 1;
      puVar3 = puVar3 + 1;
    } while (i2 < movieBlockImageData + iVar1 + 0x400);
    iVar1 = uVar4 * 0x400;
  } while (uVar4 < 8);
}

// 0x337238 MovieFrame::init
void MovieFrame::init(void *frameData, unsigned int frameDataSize, unsigned int width, unsigned int height) {
	frameData_m = frameData;
	frameDataSize_m = frameDataSize;
	currentSet_m = 0;
	width_m = width;
	height_m = height;
	for (unsigned int i = 0; i < 8; i++) movieCommonBlock[i].init(width, height, movieBlockImageData + i * 0x400);
}

// 0x3372d8 MovieFrame::getNumSets
unsigned int MovieFrame::getNumSets() {
  return (this->width_m + 0xf >> 4) * (this->height_m + 0xf >> 4) >> 2;
}

// 0x337300 MovieBlock::init
void MovieBlock::init(unsigned int x, unsigned int y) {
	mfSetAD(&trxPos_m, ((uint64)(uint32_t)(x << 4) << 32) | ((uint64)(uint32_t)(y << 4) << 48), 0x51);
}

// 0x337330 MovieFooter::init
void MovieFooter::init() {
	mfSetAD(&texflush_m, 0, 0x3f);
	mfSetAD(&trxpos_m, 0, 0x51);
	flushai = 0x93000000u; // VIF FLUSHA
	nops[0] = 0;
	nops[1] = 0;
	nops[2] = 0;
}

