// STATUS: NOT STARTED

#ifndef PROJECTS_HAMSTER_02_28_D4_HAMSTER_MEMORY_SOURCE_MEMORY_H
#define PROJECTS_HAMSTER_02_28_D4_HAMSTER_MEMORY_SOURCE_MEMORY_H

extern int g_game_memory_usage;
extern bool boost::mpl::bool_<false>::value;
extern size_t boost::mpl::size_t<0>::value;
extern size_t boost::mpl::size_t<4>::value;
extern size_t boost::mpl::size_t<16>::value;

void HeapSmallInit();
int HeapSmallGetBlockSize(void *pBlock);
int HeapSmallGetBlockAlignment(void *pBlock);
void* HeapSmallMalloc(int size);
int HeapSmallFree(void *pBlock);
int HeapSmallGetFreeSize();
void HeapBigDumpStats();
void* HeapBigMalloc(void *pRootBlock, int iSize);
void* HeapBigMemAlign(void *pRootBlock, int iAlignment, int iSize);
void HeapBigCompareMemoryUsage();
void HeapInitPS2();
void HeapSmallAllow();
void HeapSmallForbid();
void HeapSmallStats();
void HeapBigAllow();
void HeapBigForbid();
int HeapBigInit(void *pMemory, int iSize);
int HeapBigRemoveSubHeap(void *memory);
void HeapBigStats();
int HeapBigGetBlockSize(void *pBlock);
int HeapBigGetBlockAlignment(void *pBlock);
void HeapBigFree(void *pBlock);
int HeapBigGetFreeSize(void *pRootBlock);
void HeapStatsPS2();

#endif // PROJECTS_HAMSTER_02_28_D4_HAMSTER_MEMORY_SOURCE_MEMORY_H
