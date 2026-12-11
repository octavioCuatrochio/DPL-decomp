// STATUS: NOT STARTED

#include "movieframe.h"

struct MovieHeader {
private:
	uint128 gifTag_m;
	A_D bitBltBuf_m;
	A_D trxreg_m;
	A_D trxpos_m;
	
public:
	MovieHeader& operator=();
	MovieHeader();
	MovieHeader();
	void init(unsigned int width, unsigned int height, unsigned int vramAddress);
};

struct MovieBlockCommon {
private:
	DmaTag headerTag_m;
	A_D trxdir_m;
	uint128 dataGifTag_m;
	DmaTag dataTag_m;
	DmaTag footerTag_m;
	uint128 setupGifTag_m;
	
public:
	MovieBlockCommon& operator=();
	MovieBlockCommon();
	MovieBlockCommon();
	void init(unsigned int width, unsigned int height, uint8 *imageData);
};

struct MovieBlock {
private:
	A_D trxPos_m;
	
public:
	MovieBlock& operator=();
	MovieBlock();
	MovieBlock();
	void init(unsigned int x, unsigned int y);
};

struct MovieFooter {
private:
	A_D texflush_m;
	A_D trxpos_m;
	uint32 flushai;
	unsigned int nops[3];
	
public:
	MovieFooter& operator=();
	MovieFooter();
	MovieFooter();
	void init();
};

static MovieBlockCommon movieCommonBlock[8];
static unsigned char movieBlockImageData[8192];
uint32 movieFailQWC;
uint32 ipuflags;
uint64 ipucmd;
uint64 iputop;
uint32 ipuctrl;
uint32 ipubp;
uint32 ipu_bp_g;
uint32 ipu_ctrl_g;
uint32 ipu_ctrl2_g;
long long unsigned int movieDrainBuffer[16];

DmaEntry* MovieFrame::addFrame(DmaBuffer *buffer, DmaEntry *geometryEntry, unsigned int chain, unsigned int vramAddr) {
	DmaEntry *movieEntry;
	DmaEntry *firstEntry;
	DmaEntry *previous;
	int numBlocks;
	DmaEntry *footerEntry;
	DmaEntry *retEntry;
	DmaNextEntry *entry;
	int i;
	unsigned int x;
	DmaEntry *blockEntry;
	DmaRefNextEntry *entry;
	DmaRefNextEntry *entry;
}

void MovieFrame::startFrameDma() {
	uint32 flags;
	unsigned int timeout;
}

void MovieFrame::startNextBlockDma() {
	unsigned int timeout;
	MovieFrame *this;
	unsigned int whichSet;
}

void MovieHeader::init(unsigned int width, unsigned int height, unsigned int vramAddress) {
	uint64 tag;
	uint64 low;
	uint64 low;
}

void MovieBlockCommon::init(unsigned int width, unsigned int height, uint8 *imageData) {
	uint64 low;
	uint64 tag;
	uint64 low;
}

MovieFrame* MovieFrame::MovieFrame() {
	unsigned int i;
}

void MovieFrame::init(void *frameData, unsigned int frameDataSize, unsigned int width, unsigned int height) {}

void MovieFrame::startDmaFromIPU(unsigned int whichSet) {}

unsigned int MovieFrame::getNumSets() {}

void MovieBlock::init(unsigned int x, unsigned int y) {}

void MovieFooter::init() {}
