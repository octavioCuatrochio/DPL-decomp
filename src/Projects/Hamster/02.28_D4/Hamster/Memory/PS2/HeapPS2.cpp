// STATUS: PORTED untested: 0x2c1c30(PS2 writes the heap root at fixed RAM 0x4d4720, outside the test world; PC uses ps2_ram.h) (HeapInitPS2 libc `jal` patches are PS2 machine code, kept as a comment) | asm-reviewed line by line 2026-12-12 (matches the PS2; header-size mix is why pc/rt/pc_alloc.cpp replaces this file in the PC build)
// bucket: platform   PS2 file: Projects/Hamster/02.28_D4/Hamster/Memory/PS2/HeapPS2.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/Memory/PS2/HeapPS2.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "ps2_sdk.h"
#include "ps2_ram.h"
#include <stdio.h>
#include <string.h>

// inlined: append achMessage to host0:HeapDump.txt
static void heapps2_log(char *achMessage) {
	int fd = sceOpen("host0:HeapDump.txt", 0x202);
	if (fd != -1) {
		sceLseek(fd, 0, 2);
		int len = (int)strlen(achMessage);
		sceWrite(fd, achMessage, len);
		sceClose(fd);
	}
}

// inlined HeapSmall size classes: blocks of up to 64 bytes with a matching alignment come from the small heap
static bool heapps2_is_small(int iSize, int iAlignment) {
	return (iSize < 5 && iAlignment < 5) || ((unsigned int)(iSize - 5) < 4 && iAlignment < 9) ||
	       ((unsigned int)(iSize - 9) < 8 && iAlignment < 0x11) ||
	       ((unsigned int)(iSize - 0x11) < 0x10 && iAlignment < 0x21) ||
	       ((unsigned int)(iSize - 0x21) < 0x20 && iAlignment < 0x41);
}

// inlined HeapBigFree (after HeapSmallFree refused the block)
static void heapps2_big_free(void *pBlock) {
	if (g_bHeapBigAllow == false) {
		__builtin_trap(); // PS2: break
		return;
	}
	if (g_pHeapRootBlockHeader == nullptr || pBlock == nullptr) return;
	MEMORY_BLOCK_HEADER *pBlockHeader = (MEMORY_BLOCK_HEADER *)pBlock - 1;
	if (0 < pBlockHeader->iBlockSize) return;
	if ((pBlockHeader->sFlags & 2) == 0) {
		HeapBigFreeBlock(pBlockHeader);
		return;
	}
	// deferred free: release the previously deferred block, defer this one
	if (g_pBlockToFree != nullptr) {
		MEMORY_BLOCK_HEADER *pFreed = HeapBigFreeBlock(g_pBlockToFree);
		if ((uintptr_t)pFreed < (uintptr_t)g_pFirstFreeBlock) {
			g_pFirstFreeBlock = pFreed;
		}
	}
	g_pBlockToFree = pBlockHeader;
}

// 0x2c18b8 HeapReallocPS2
void *HeapReallocPS2(void *pSonyHeap, void *pOldBlock, int iSize) {
	int iOldBlockSize = HeapSmallGetBlockSize(pOldBlock);
	if (iOldBlockSize == -1) {
		// inlined HeapBigGetBlockSize
		if (g_pHeapRootBlockHeader != nullptr && pOldBlock != nullptr) {
			int iBlockSize = ((MEMORY_BLOCK_HEADER *)pOldBlock - 1)->iBlockSize;
			if (iBlockSize < 1) {
				iOldBlockSize = (-1 < iBlockSize) ? iBlockSize : -iBlockSize;
			}
		}
		if (iOldBlockSize == -1) return nullptr;
	}
	int iOldBlockAlignment = HeapSmallGetBlockAlignment(pOldBlock);
	if (iOldBlockAlignment == -1) return nullptr;
	void *pNewBlock = nullptr;
	if (heapps2_is_small(iSize, iOldBlockAlignment)) {
		pNewBlock = HeapSmallMalloc(iSize);
		if (pNewBlock != nullptr) {
			memcpy(pNewBlock, pOldBlock, (iOldBlockSize < iSize) ? iOldBlockSize : iSize);
			if (HeapSmallFree(pOldBlock) != 0) {
				heapps2_big_free(pOldBlock);
			}
			memorylogging_alloc(pNewBlock, iSize);
			memorylogging_dealloc(pOldBlock);
			return pNewBlock;
		}
	}
	pNewBlock = HeapBigMemAlign(nullptr, iOldBlockAlignment, iSize);
	if (pNewBlock != nullptr) {
		memcpy(pNewBlock, pOldBlock, (iOldBlockSize < iSize) ? iOldBlockSize : iSize);
		if (HeapSmallFree(pOldBlock) != 0) {
			heapps2_big_free(pOldBlock);
		}
	}
	if (pNewBlock == nullptr) {
		char achMessage[2048];
		sprintf(achMessage, "***** HeapReallocPS2 - Out of memory (%u bytes)\n", iSize);
		heapps2_log(achMessage);
		HeapBigDumpStats();
		__builtin_trap(); // PS2: break
	}
	memorylogging_alloc(pNewBlock, iSize);
	memorylogging_dealloc(pOldBlock);
	return pNewBlock;
}

// 0x2c1c30 HeapInitPS2
void HeapInitPS2() {
	// the big heap takes all RAM between the end of the BSS and the main-thread stack
	unsigned char *pMemory = (unsigned char *)PS2_END_OF_BSS;
	int iSize = (int)(DPL_PS2_STACK_START - DPL_PS2_END_OF_BSS);
	HeapSmallInit();
	if (pMemory != nullptr) {
		uintptr_t uiAddress = (uintptr_t)pMemory;
		if ((uiAddress & ~(uintptr_t)0xf) != uiAddress) {
			uintptr_t uiOffset = uiAddress & 0xf;
			iSize = (iSize - 0x10) + (int)uiOffset;
			pMemory = (unsigned char *)((uiAddress + 0xf) & ~(uintptr_t)0xf);
		}
		iSize = iSize & -0x10;
		if (0x1f < iSize) {
			// inlined HeapBigInit(pMemory, iSize)
			MEMORY_BLOCK_HEADER *pRoot = (MEMORY_BLOCK_HEADER *)pMemory;
			MEMORY_BLOCK_HEADER *pEndingHeader = (MEMORY_BLOCK_HEADER *)(pMemory + iSize) - 1;
			g_pHeapRootBlockHeader = pRoot;
			pRoot->pNextBlockHeader = pEndingHeader;
			pRoot->iBlockSize = iSize - 0x20;
			pRoot->sFlags = 2;
			pRoot->pPreviousBlockHeader = nullptr;
			pRoot->sAlignement = 0;
			pEndingHeader->pPreviousBlockHeader = pRoot;
			pEndingHeader->sFlags = 0;
			pEndingHeader->pNextBlockHeader = nullptr;
			pEndingHeader->iBlockSize = 0;
			pEndingHeader->sAlignement = 0;
			g_iHeapRootTotalMemory = iSize;
		}
	}
	// PS2 code patch, no PC meaning: the `jal` in four newlib wrappers is redirected from the newlib allocator
	// to this heap: word = 0x0c000000 | ((word & 0xffffff) - (oldTarget - newTarget) / 4):
	//   0x36661c: jal 0x36ae50 -> HeapMallocPS2 (0x2c1ec8)      0x366ae0: jal 0x36b9e8 -> HeapReallocPS2 (0x2c18b8)
	//   0x3665c8: jal 0x36bf68 -> HeapMemAlignPS2 (0x2c1fa8)    0x36666c: jal 0x36b580 -> HeapFreePS2 (0x2c2100)
	// On the PC, malloc/realloc/memalign/free must be routed to these functions instead.
}

// 0x2c1ec8 HeapMallocPS2
void *HeapMallocPS2(void *pSonyHeap, int iSize) {
	void *pBlock;
	if (0x40 < iSize || (pBlock = HeapSmallMalloc(iSize)) == nullptr) {
		pBlock = HeapBigMalloc(nullptr, iSize);
		if (pBlock == nullptr) {
			char achMessage[2048];
			sprintf(achMessage, "***** HeapMallocPS2 - Out of memory (%u bytes)\n", iSize);
			heapps2_log(achMessage);
			HeapBigDumpStats();
			__builtin_trap(); // PS2: break
		}
	}
	memorylogging_alloc(pBlock, iSize);
	return pBlock;
}

// 0x2c1fa8 HeapMemAlignPS2
void *HeapMemAlignPS2(void *pSonyHeap, int iAlignment, int iSize) {
	void *pBlock;
	if (!heapps2_is_small(iSize, iAlignment) || (pBlock = HeapSmallMalloc(iSize)) == nullptr) {
		pBlock = HeapBigMemAlign(nullptr, iAlignment, iSize);
		if (pBlock == nullptr) {
			char achMessage[2048];
			sprintf(achMessage, "***** HeapMemAlignPS2 - Out of memory (%u bytes)\n", iSize);
			heapps2_log(achMessage);
			HeapBigDumpStats();
			__builtin_trap(); // PS2: break
		}
	}
	memorylogging_alloc(pBlock, iSize);
	return pBlock;
}

// 0x2c2100 HeapFreePS2
void HeapFreePS2(void *pSonyHeap, void *pBlock) {
	// locals in the PS2 build (incl. inlined callees):
	// void *pBlock;
	// MEMORY_BLOCK_HEADER *pBlockHeader;
	// MEMORY_BLOCK_HEADER *pFreeBlock;
	if (HeapSmallFree(pBlock) == 0) {
		memorylogging_dealloc(pBlock);
		return;
	}
	if (g_bHeapBigAllow == false) {
		__builtin_trap(); // PS2: break
	} else if (g_pHeapRootBlockHeader != nullptr && pBlock != nullptr) {
		// the block header sits just before the block
		MEMORY_BLOCK_HEADER *pBlockHeader = (MEMORY_BLOCK_HEADER *)pBlock - 1;
		if (pBlockHeader->iBlockSize < 1) {
			if ((pBlockHeader->sFlags & 2) == 0) {
				HeapBigFreeBlock(pBlockHeader);
			} else {
				// deferred free: release the previously deferred block, defer this one
				if (g_pBlockToFree != nullptr) {
					MEMORY_BLOCK_HEADER *pFreed = HeapBigFreeBlock(g_pBlockToFree);
					if ((uintptr_t)pFreed < (uintptr_t)g_pFirstFreeBlock) {
						g_pFirstFreeBlock = pFreed;
					}
				}
				g_pBlockToFree = pBlockHeader;
			}
		}
	}
	memorylogging_dealloc(pBlock);
}

