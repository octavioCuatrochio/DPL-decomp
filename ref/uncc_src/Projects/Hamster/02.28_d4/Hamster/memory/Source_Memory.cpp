// STATUS: NOT STARTED

#include "Source_Memory.h"

typedef struct {
	unsigned char HeapSmall64Table[256][64];
	unsigned char HeapSmall48Table[128][48];
	unsigned char HeapSmall32Table[320][32];
	unsigned char HeapSmall16Table[256][16];
	unsigned char HeapSmall08Table[128][8];
	unsigned char HeapSmall04Table[128][4];
} tHeapSmallTable;

typedef struct {
	unsigned int HeapSmall64TableFlags[8];
	unsigned int HeapSmall48TableFlags[4];
	unsigned int HeapSmall32TableFlags[10];
	unsigned int HeapSmall16TableFlags[8];
	unsigned int HeapSmall08TableFlags[4];
	unsigned int HeapSmall04TableFlags[4];
} tHeapSmallTableFlags;

static bool g_bHeapSmallAllow = true;
static bool g_bHeapBigAllow = true;
static MEMORY_BLOCK_HEADER *g_pHeapRootBlockHeader = NULL;
static MEMORY_BLOCK_HEADER *g_pBlockToFree = NULL;
static MEMORY_BLOCK_HEADER *g_pFirstFreeBlock = NULL;
static int g_iHeapRootTotalMemory = -1;
int g_game_memory_usage;
static tHeapSmallTable g_HeapSmallTable;
static tHeapSmallTableFlags g_HeapSmallTableFlags;
static unsigned int g_uiHeapSmallTableStart;
static unsigned int g_uiHeapSmallTableEnd;
static unsigned int g_uiHeapSmallTable04Start;
static unsigned int g_uiHeapSmallTable08Start;
static unsigned int g_uiHeapSmallTable16Start;
static unsigned int g_uiHeapSmallTable32Start;
static unsigned int g_uiHeapSmallTable48Start;
static unsigned int g_uiHeapSmallTable64Start;
static unsigned int g_uiHeapSmallTable04End;
static unsigned int g_uiHeapSmallTable08End;
static unsigned int g_uiHeapSmallTable16End;
static unsigned int g_uiHeapSmallTable32End;
static unsigned int g_uiHeapSmallTable48End;
static unsigned int g_uiHeapSmallTable64End;
static unsigned int g_uiHeapSmallTable04CachedIndex;
static unsigned int g_uiHeapSmallTable08CachedIndex;
static unsigned int g_uiHeapSmallTable16CachedIndex;
static unsigned int g_uiHeapSmallTable32CachedIndex;
static unsigned int g_uiHeapSmallTable48CachedIndex;
static unsigned int g_uiHeapSmallTable64CachedIndex;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void HeapSmallInit() {}

int HeapSmallGetBlockSize(void *pBlock) {}

int HeapSmallGetBlockAlignment(void *pBlock) {}

void* HeapSmallMalloc(int size) {
	unsigned int ulIndex;
	unsigned int i;
	unsigned int j;
	unsigned int ulFlag;
	unsigned int ulIndex;
	unsigned int i;
	unsigned int j;
	unsigned int ulFlag;
	unsigned int ulIndex;
	unsigned int i;
	unsigned int j;
	unsigned int ulFlag;
	unsigned int ulIndex;
	unsigned int i;
	unsigned int j;
	unsigned int ulFlag;
	unsigned int ulIndex;
	unsigned int i;
	unsigned int j;
	unsigned int ulFlag;
	unsigned int ulIndex;
	unsigned int i;
	unsigned int j;
	unsigned int ulFlag;
}

int HeapSmallFree(void *pBlock) {
	unsigned int ulIndex;
	unsigned int ulIndex;
	unsigned int ulIndex;
	unsigned int ulIndex;
	unsigned int ulIndex;
}

int HeapSmallGetFreeSize() {
	int iFreeBlocks04;
	int iFreeBlocks08;
	int iFreeBlocks16;
	int iFreeBlocks32;
	int iFreeBlocks64;
	int i;
	unsigned int j;
	unsigned int ulFlag;
	unsigned int j;
	unsigned int ulFlag;
	unsigned int j;
	unsigned int ulFlag;
	unsigned int j;
	unsigned int ulFlag;
	unsigned int j;
	unsigned int j;
	unsigned int ulFlag;
}

static void* HeapBigAllocBlock(MEMORY_BLOCK_HEADER *pRootBlockHeader, int iAlignment, int iSize) {
	MEMORY_BLOCK_HEADER *pBestBlockHeader;
	int iBestBlockSize;
	MEMORY_BLOCK_HEADER *pCurrentBlockHeader;
	int iCurrentBlockSize;
	char achMessage[2048];
	int iLogFile;
	char achMessage[2048];
	int iLogFile;
	MEMORY_BLOCK_HEADER *pNextBlockHeader;
	MEMORY_BLOCK_HEADER *pNewNextBlockHeader;
	MEMORY_BLOCK_HEADER *pNewBlockHeader;
	MEMORY_BLOCK_HEADER *pPreviousBlockHeader;
	MEMORY_BLOCK_HEADER *pNextBlockHeader;
	MEMORY_BLOCK_HEADER *pNewNextBlockHeader;
}

static MEMORY_BLOCK_HEADER* HeapBigFreeBlock(MEMORY_BLOCK_HEADER *pBlockHeader) {
	MEMORY_BLOCK_HEADER *pPreviousBlockHeader;
	int iPreviousBlockSize;
	int iCurrentBlockSize;
	MEMORY_BLOCK_HEADER *pNextBlockHeader;
	int iNextBlockSize;
	int iCase;
}

void HeapBigDumpStats() {
	MEMORY_BLOCK_HEADER *pCurrentBlockHeader;
	int iCurrentBlockSize;
	int iTotalUsed;
	int iTotalFree;
	char achMessage[2048];
	int iLogFile;
	char achMessage[2048];
	int iLogFile;
	char achMessage[2048];
	int iLogFile;
	char achMessage[2048];
	int iLogFile;
	char achMessage[2048];
	int iLogFile;
	char achMessage[2048];
	int iLogFile;
	char achMessage[2048];
	int iLogFile;
	char achMessage[2048];
	int iLogFile;
	char achMessage[2048];
	int iLogFile;
	char achMessage[2048];
	int iLogFile;
	char achMessage[2048];
	int iLogFile;
}

void* HeapBigMalloc(void *pRootBlock, int iSize) {
	MEMORY_BLOCK_HEADER *pRootBlockHeader;
	MEMORY_BLOCK_HEADER *pReturnBlock;
	int newSize;
	int iSize;
	int iBlockSize;
	MEMORY_BLOCK_HEADER *pEndingHeader;
	MEMORY_BLOCK_HEADER *pFreeBlock;
}

void* HeapBigMemAlign(void *pRootBlock, int iAlignment, int iSize) {
	MEMORY_BLOCK_HEADER *pRootBlockHeader;
	MEMORY_BLOCK_HEADER *pReturnBlock;
	int iBlockSize;
	MEMORY_BLOCK_HEADER *pEndingHeader;
	MEMORY_BLOCK_HEADER *pFreeBlock;
}

void HeapBigCompareMemoryUsage() {
	int iFreeSize;
	int iCurrentBlockSize;
	MEMORY_BLOCK_HEADER *pCurrentBlockHeader;
	MEMORY_BLOCK_HEADER *pRootBlockHeader;
	int difference;
}

static void* HeapReallocPS2(void *pSonyHeap, void *pOldBlock, int iSize) {
	int iOldBlockSize;
	int iOldBlockAlignment;
	void *pNewBlock;
	void *pBlock;
	void *pBlock;
	void *pBlock;
	MEMORY_BLOCK_HEADER *pBlockHeader;
	MEMORY_BLOCK_HEADER *pFreeBlock;
	void *pBlock;
	MEMORY_BLOCK_HEADER *pBlockHeader;
	MEMORY_BLOCK_HEADER *pFreeBlock;
	char achMessage[2048];
	int iLogFile;
}

void HeapInitPS2() {
	unsigned int uiStackStart;
	unsigned int uiHeapSize;
	void *pMemory;
	int iSize;
	int iSize;
	MEMORY_BLOCK_HEADER *pEndingHeader;
	int iBlockSize;
	unsigned int uiOffset;
	unsigned int uiOffset;
	unsigned int uiOffset;
	unsigned int uiOffset;
}

void HeapSmallAllow() {}

void HeapSmallForbid() {}

void HeapSmallStats() {}

void HeapBigAllow() {}

void HeapBigForbid() {}

int HeapBigInit(void *pMemory, int iSize) {
	int iSize;
	int iBlockSize;
	MEMORY_BLOCK_HEADER *pEndingHeader;
}

int HeapBigRemoveSubHeap(void *memory) {}

void HeapBigStats() {
	MEMORY_BLOCK_HEADER *pCurrentBlockHeader;
	int iCurrentBlockSize;
}

int HeapBigGetBlockSize(void *pBlock) {
	MEMORY_BLOCK_HEADER *pBlockHeader;
}

int HeapBigGetBlockAlignment(void *pBlock) {}

void HeapBigFree(void *pBlock) {
	MEMORY_BLOCK_HEADER *pBlockHeader;
	MEMORY_BLOCK_HEADER *pFreeBlock;
}

int HeapBigGetFreeSize(void *pRootBlock) {
	MEMORY_BLOCK_HEADER *pRootBlockHeader;
	MEMORY_BLOCK_HEADER *pCurrentBlockHeader;
	int iCurrentBlockSize;
	int iFreeSize;
}

static void* HeapMallocPS2(void *pSonyHeap, int iSize) {
	void *pBlock;
	char achMessage[2048];
	int iLogFile;
}

static void* HeapMemAlignPS2(void *pSonyHeap, int iAlignment, int iSize) {
	void *pBlock;
	char achMessage[2048];
	int iLogFile;
}

static void HeapFreePS2(void *pSonyHeap, void *pBlock) {
	void *pBlock;
	MEMORY_BLOCK_HEADER *pBlockHeader;
	MEMORY_BLOCK_HEADER *pFreeBlock;
}

void HeapStatsPS2() {
	int iCurrentBlockSize;
	MEMORY_BLOCK_HEADER *pCurrentBlockHeader;
}
