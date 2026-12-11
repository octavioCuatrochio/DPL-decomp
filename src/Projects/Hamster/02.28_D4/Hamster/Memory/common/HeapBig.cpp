// STATUS: PORTED (header size accounting kept at PS2 0x10 in block sizes; pointer layout uses sizeof header; HeapBigAllocBlock/HeapBigDumpStats translated from the PS2-only stubs)
// bucket: manual   PS2 file: Projects/Hamster/02.28_D4/Hamster/Memory/common/HeapBig.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/Memory/common/HeapBig.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "ps2_sdk.h"
#include <stdio.h>
#include <string.h>

// MIPS div remainder (mfhi): no trap; x % 0 = x, INT_MIN % -1 = 0
static inline int heapbig_rem(int a, int b) {
	if (b == 0) return a;
	if (b == -1) return 0;
	return a % b;
}

// inlined: encode log2(iAlignment) in sAlignement
static void heapbig_set_alignment(MEMORY_BLOCK_HEADER *h, int iAlignment) {
	h->sAlignement = 0;
	if (0xffff < iAlignment) {
		h->sAlignement = 0x10;
		iAlignment = iAlignment >> 0x10;
	}
	if (0xff < iAlignment) {
		iAlignment = iAlignment >> 8;
		h->sAlignement = (short)(h->sAlignement + 8);
	}
	if (0xf < iAlignment) {
		iAlignment = iAlignment >> 4;
		h->sAlignement = (short)(h->sAlignement + 4);
	}
	if (3 < iAlignment) {
		iAlignment = iAlignment >> 2;
		h->sAlignement = (short)(h->sAlignement + 2);
	}
	if (1 < iAlignment) {
		h->sAlignement = (short)(h->sAlignement + 1);
	}
}

// inlined: append achMessage to host0:HeapDump.txt
static void heapbig_log(char *achMessage) {
	int fd = sceOpen("host0:HeapDump.txt", 0x202);
	if (fd != -1) {
		sceLseek(fd, 0, 2);
		int len = (int)strlen(achMessage);
		sceWrite(fd, achMessage, len);
		sceClose(fd);
	}
}

// 0x2c0ba0 HeapBigAllocBlock
void *HeapBigAllocBlock(MEMORY_BLOCK_HEADER *pRootBlockHeader, int iAlignment, int iSize) {
	static const int HS = (int)sizeof(MEMORY_BLOCK_HEADER);
	MEMORY_BLOCK_HEADER *pBest = nullptr;
	int iBestSize = 0;
	MEMORY_BLOCK_HEADER *pCur = pRootBlockHeader;
	int iCurSize = pRootBlockHeader->iBlockSize;
	if (iAlignment < 0x11) {
		if (pRootBlockHeader->pNextBlockHeader != nullptr) {
			do {
				if (iCurSize < iSize) {
					pCur = pCur->pNextBlockHeader;
				} else if (iCurSize < iBestSize || iBestSize == 0) {
					iBestSize = iCurSize;
					pBest = pCur;
					pCur = pCur->pNextBlockHeader;
				} else {
					pCur = pCur->pNextBlockHeader;
				}
				iCurSize = pCur->iBlockSize;
			} while (pCur->pNextBlockHeader != nullptr);
		}
	} else if (pRootBlockHeader->pNextBlockHeader != nullptr) {
		do {
			bool fits = !(iCurSize < iSize) && heapbig_rem((int)(intptr_t)(pCur + 1), iAlignment) == 0;
			if (!fits && iCurSize < iSize + iAlignment) {
				pCur = pCur->pNextBlockHeader;
			} else if (iCurSize < iBestSize || iBestSize == 0) {
				iBestSize = iCurSize;
				pBest = pCur;
				pCur = pCur->pNextBlockHeader;
			} else {
				pCur = pCur->pNextBlockHeader;
			}
			iCurSize = pCur->iBlockSize;
		} while (pCur->pNextBlockHeader != nullptr);
	}
	if (iBestSize == 0) {
		char achMessage[2048];
		if (g_pHeapRootBlockHeader == pRootBlockHeader) {
			sprintf(achMessage, "HeapBig: root heap: %p, out of memory (%u bytes)\n", (void *)pRootBlockHeader, iSize);
		} else {
			sprintf(achMessage, "HeapBig: sub heap: %p, out of memory (%u bytes)\n", (void *)pRootBlockHeader, iSize);
		}
		heapbig_log(achMessage);
		HeapBigDumpStats();
		__builtin_trap() /* break 0 */;
		return nullptr;
	}
	if (heapbig_rem((int)(intptr_t)(pBest + 1), iAlignment) == 0) {
		if (iSize + 0x51 < iBestSize) {
			MEMORY_BLOCK_HEADER *pSplit = (MEMORY_BLOCK_HEADER *)((char *)pBest + HS + iSize);
			MEMORY_BLOCK_HEADER *pOldNext = pBest->pNextBlockHeader;
			pBest->iBlockSize = -iSize;
			MEMORY_BLOCK_HEADER *pHeapRoot = g_pHeapRootBlockHeader;
			pBest->pNextBlockHeader = pSplit;
			pSplit->iBlockSize = (iBestSize - iSize) - 0x10;
			pSplit->pPreviousBlockHeader = pBest;
			pSplit->pNextBlockHeader = pOldNext;
			pSplit->sAlignement = 0;
			pSplit->sFlags = 0;
			if (pRootBlockHeader == pHeapRoot) {
				pSplit->sFlags = 2;
			}
			pOldNext->pPreviousBlockHeader = pSplit;
		} else {
			pBest->iBlockSize = -iBestSize;
		}
		heapbig_set_alignment(pBest, iAlignment);
		return pBest;
	}
	// not aligned: move the header up to the first aligned position
	MEMORY_BLOCK_HEADER *pOldNext = pBest->pNextBlockHeader;
	MEMORY_BLOCK_HEADER *pOldPrev = pBest->pPreviousBlockHeader;
	uintptr_t uAligned = ((uintptr_t)(pBest + 1) + (uintptr_t)(intptr_t)iAlignment) & (uintptr_t)(intptr_t)-iAlignment;
	MEMORY_BLOCK_HEADER *pNew = (MEMORY_BLOCK_HEADER *)uAligned - 1;
	pNew->pNextBlockHeader = pOldNext;
	int iGap = (int)((char *)pNew - (char *)pBest);
	MEMORY_BLOCK_HEADER *pHeapRoot = g_pHeapRootBlockHeader;
	int iBestBlockSize = pBest->iBlockSize;
	pNew->sAlignement = 0;
	pNew->sFlags = 0;
	pNew->iBlockSize = iBestBlockSize - iGap;
	if (pRootBlockHeader == pHeapRoot) {
		pNew->sFlags = 2;
	}
	if (iGap < 0x51 && pBest->pPreviousBlockHeader != nullptr) {
		// small gap: give it to the previous block
		int iPrevSize = pOldPrev->iBlockSize;
		pOldPrev->pNextBlockHeader = pNew;
		pOldPrev->iBlockSize = iPrevSize - iGap;
		pNew->pPreviousBlockHeader = pOldPrev;
	} else {
		int iSizeNow = pBest->iBlockSize;
		pBest->pNextBlockHeader = pNew;
		pBest->iBlockSize = iSizeNow - (int)((char *)pOldNext - (char *)pNew);
		pNew->pPreviousBlockHeader = pBest;
	}
	if (iSize + 0x51 < pNew->iBlockSize) {
		pHeapRoot = g_pHeapRootBlockHeader;
		MEMORY_BLOCK_HEADER *pSplit = (MEMORY_BLOCK_HEADER *)((char *)pNew + HS + iSize);
		pSplit->pPreviousBlockHeader = pNew;
		pSplit->pNextBlockHeader = pOldNext;
		int iNewSize = pNew->iBlockSize;
		pSplit->sAlignement = 0;
		pSplit->sFlags = 0;
		pSplit->iBlockSize = (iNewSize - iSize) - 0x10;
		if (pRootBlockHeader == pHeapRoot) {
			pSplit->sFlags = 2;
		}
		pNew->pNextBlockHeader = pSplit;
		pNew->iBlockSize = -iSize;
		pOldNext->pPreviousBlockHeader = pSplit;
	} else {
		pNew->iBlockSize = -pNew->iBlockSize;
		pOldNext->pPreviousBlockHeader = pNew;
	}
	heapbig_set_alignment(pNew, iAlignment);
	return pNew;
}

// 0x2c1008 HeapBigFreeBlock
MEMORY_BLOCK_HEADER *HeapBigFreeBlock(MEMORY_BLOCK_HEADER *pBlockHeader) {
	// locals in the PS2 build (incl. inlined callees):
	// MEMORY_BLOCK_HEADER *pPreviousBlockHeader;
	// int iPreviousBlockSize;
	// int iCurrentBlockSize;
	// MEMORY_BLOCK_HEADER *pNextBlockHeader;
	// int iNextBlockSize;
	// int iCase;
  MEMORY_BLOCK_HEADER *pPreviousBlockHeader2;
  memory_block_header *pNextBlockHeader2;
  int iBlockSize2;
  byte bVar4;
  int iVar5;
  int iVar6;
  
  iVar5 = 0;
  iVar6 = 0;
  pPreviousBlockHeader2 = pBlockHeader->pPreviousBlockHeader;
  bVar4 = false;
  pNextBlockHeader2 = pBlockHeader->pNextBlockHeader;
  iBlockSize2 = -pBlockHeader->iBlockSize;
  if (pPreviousBlockHeader2 != nullptr) {
    iVar5 = pPreviousBlockHeader2->iBlockSize;
    bVar4 = 0 < iVar5;
  }
  if ((pNextBlockHeader2 != nullptr) && (iVar6 = pNextBlockHeader2->iBlockSize, 0 < iVar6)) {
    bVar4 = bVar4 + 2;
  }
  if (bVar4 == 1) {
    pPreviousBlockHeader2->pNextBlockHeader = pNextBlockHeader2;
    pNextBlockHeader2->pPreviousBlockHeader = pPreviousBlockHeader2;
    pPreviousBlockHeader2->iBlockSize = iVar5 + iBlockSize2 + 0x10;
    return pPreviousBlockHeader2;
  }
  if (bVar4 < 2) {
    if (bVar4 == 0) {
      pBlockHeader->iBlockSize = iBlockSize2;
      pBlockHeader->sAlignement = 0;
      pBlockHeader->sFlags = pBlockHeader->sFlags & 0xfffe;
      return pBlockHeader;
    }
  }
  else {
    if (bVar4 == 2) {
      pBlockHeader->pNextBlockHeader = pNextBlockHeader2->pNextBlockHeader;
      pNextBlockHeader2->pNextBlockHeader->pPreviousBlockHeader = pBlockHeader;
      pBlockHeader->iBlockSize = iBlockSize2 + iVar6 + 0x10;
      pBlockHeader->sAlignement = 0;
      pBlockHeader->sFlags = pBlockHeader->sFlags & 0xfffe;
      return pBlockHeader;
    }
    if (bVar4 == 3) {
      pPreviousBlockHeader2->pNextBlockHeader = pNextBlockHeader2->pNextBlockHeader;
      pNextBlockHeader2->pNextBlockHeader->pPreviousBlockHeader = pPreviousBlockHeader2;
      pPreviousBlockHeader2->iBlockSize = iVar5 + iBlockSize2 + iVar6 + 0x20;
      return pPreviousBlockHeader2;
    }
  }
  __builtin_trap() /* break 0 */;
  return nullptr;
}

// 0x2c1120 HeapBigDumpStats
void HeapBigDumpStats() {
	char achMessage[2048];
	int iUsed = 0;
	int iFree = 0;
	sprintf(achMessage, "\r\n");
	heapbig_log(achMessage);
	sprintf(achMessage, "Memory map:\r\n");
	heapbig_log(achMessage);
	sprintf(achMessage, "\r\n");
	heapbig_log(achMessage);
	int iSize = g_pHeapRootBlockHeader->iBlockSize;
	if (iSize < 1) {
		iUsed = -iSize;
		sprintf(achMessage, "%p\tUSED\t%d bytes\r\n", (void *)g_pHeapRootBlockHeader, iUsed);
	} else {
		iFree = iSize;
		sprintf(achMessage, "%p\tFREE\t%d bytes\r\n", (void *)g_pHeapRootBlockHeader, iFree);
	}
	heapbig_log(achMessage);
	MEMORY_BLOCK_HEADER *pBlock = g_pHeapRootBlockHeader->pNextBlockHeader;
	while (pBlock->iBlockSize != 0) {
		iSize = pBlock->iBlockSize;
		if (iSize < 1) {
			iUsed = iUsed - iSize;
			sprintf(achMessage, "%p\tUSED\t%d bytes\r\n", (void *)pBlock, -iSize);
		} else {
			iFree = iFree + iSize;
			sprintf(achMessage, "%p\tFREE\t%d bytes\r\n", (void *)pBlock, iSize);
		}
		heapbig_log(achMessage);
		pBlock = pBlock->pNextBlockHeader;
	}
	sprintf(achMessage, "\r\n");
	heapbig_log(achMessage);
	sprintf(achMessage, "Total used memory:        %u bytes\r\n", iUsed);
	heapbig_log(achMessage);
	sprintf(achMessage, "Total free memory:        %u bytes\r\n", iFree);
	heapbig_log(achMessage);
	sprintf(achMessage, "\r\n");
	heapbig_log(achMessage);
}

// 0x2c15b0 HeapBigMalloc
void *HeapBigMalloc(void *pRootBlock, int iSize) {
  static const int HS = (int)sizeof(MEMORY_BLOCK_HEADER);
  MEMORY_BLOCK_HEADER *pRootBlockHeader = g_pHeapRootBlockHeader;
  MEMORY_BLOCK_HEADER *pFreeBlock;
  if (!g_bHeapBigAllow) {
    __builtin_trap() /* trap(0) */;
    return nullptr;
  }
  if (g_pHeapRootBlockHeader == nullptr) {
    return nullptr;
  }
  if (pRootBlock != nullptr) {
    MEMORY_BLOCK_HEADER *pSub = (MEMORY_BLOCK_HEADER *)pRootBlock - 1;
    if (-1 < pSub->iBlockSize) {
      return nullptr;
    }
    if (((pSub->sFlags ^ 1) & 1) != 0) {
      int iBlockSize = -pSub->iBlockSize;
      MEMORY_BLOCK_HEADER *pStart = (MEMORY_BLOCK_HEADER *)pRootBlock;
      MEMORY_BLOCK_HEADER *pEnd = (MEMORY_BLOCK_HEADER *)((char *)pRootBlock + iBlockSize - HS);
      pStart->pPreviousBlockHeader = nullptr;
      pStart->sAlignement = 0;
      pStart->iBlockSize = iBlockSize - 0x20;
      pStart->pNextBlockHeader = pEnd;
      pStart->sFlags = 0;
      if (pRootBlock == (void *)pRootBlockHeader) {
        pStart->sFlags = 2;
      }
      pEnd->sFlags = 0;
      pEnd->pPreviousBlockHeader = pStart;
      pEnd->pNextBlockHeader = nullptr;
      pEnd->iBlockSize = 0;
      pEnd->sAlignement = 0;
      pSub->sFlags = pSub->sFlags | 1;
    }
    pRootBlockHeader = (MEMORY_BLOCK_HEADER *)pRootBlock;
  }
  pFreeBlock = g_pBlockToFree;
  if (iSize < 1) {
    return nullptr;
  }
  unsigned int iSizeRounded = (iSize + 0xfU) & 0xfffffff0;

    if (pRootBlockHeader == g_pHeapRootBlockHeader) {
      if (g_pBlockToFree == nullptr) {
        pFreeBlock = pRootBlockHeader;
      } else {
        if ((unsigned int)-g_pBlockToFree->iBlockSize == iSizeRounded) {
          g_pBlockToFree = nullptr;
          goto done;
        }
        pFreeBlock = HeapBigFreeBlock(g_pBlockToFree);
        if (pFreeBlock < g_pFirstFreeBlock) {
          g_pFirstFreeBlock = pFreeBlock;
        }
        g_pBlockToFree = nullptr;
        pFreeBlock = g_pFirstFreeBlock;
        if (g_pFirstFreeBlock == nullptr) {
          pFreeBlock = pRootBlockHeader;
        }
      }
    } else {
      pFreeBlock = pRootBlockHeader;
    }
    pFreeBlock = (MEMORY_BLOCK_HEADER *)HeapBigAllocBlock(pFreeBlock, 0x10, iSizeRounded);
done:
  if (pFreeBlock == nullptr) {
    return nullptr;
  }
  return pFreeBlock + 1;
}

// 0x2c1710 HeapBigMemAlign
void *HeapBigMemAlign(void *pRootBlock, int iAlignment, int iSize) {
  static const int HS = (int)sizeof(MEMORY_BLOCK_HEADER);
  MEMORY_BLOCK_HEADER *pRootBlockHeader = g_pHeapRootBlockHeader;
  MEMORY_BLOCK_HEADER *pFreeBlock;
  if (!g_bHeapBigAllow) {
    __builtin_trap() /* trap(0) */;
    return nullptr;
  }
  if (g_pHeapRootBlockHeader == nullptr) {
    return nullptr;
  }
  if (pRootBlock != nullptr) {
    MEMORY_BLOCK_HEADER *pSub = (MEMORY_BLOCK_HEADER *)pRootBlock - 1;
    if (-1 < pSub->iBlockSize) {
      return nullptr;
    }
    if (((pSub->sFlags ^ 1) & 1) != 0) {
      int iBlockSize = -pSub->iBlockSize;
      MEMORY_BLOCK_HEADER *pStart = (MEMORY_BLOCK_HEADER *)pRootBlock;
      MEMORY_BLOCK_HEADER *pEnd = (MEMORY_BLOCK_HEADER *)((char *)pRootBlock + iBlockSize - HS);
      pStart->pPreviousBlockHeader = nullptr;
      pStart->sAlignement = 0;
      pStart->iBlockSize = iBlockSize - 0x20;
      pStart->pNextBlockHeader = pEnd;
      pStart->sFlags = 0;
      if (pRootBlock == (void *)pRootBlockHeader) {
        pStart->sFlags = 2;
      }
      pEnd->sFlags = 0;
      pEnd->pPreviousBlockHeader = pStart;
      pEnd->pNextBlockHeader = nullptr;
      pEnd->iBlockSize = 0;
      pEnd->sAlignement = 0;
      pSub->sFlags = pSub->sFlags | 1;
    }
    pRootBlockHeader = (MEMORY_BLOCK_HEADER *)pRootBlock;
  }
  pFreeBlock = g_pBlockToFree;
  if (iAlignment < 1) {
    return nullptr;
  }
  if ((iAlignment & (iAlignment - 1U)) != 0) {
    return nullptr;
  }
  if (iAlignment < 0x10) {
    iAlignment = 0x10;
  }
  if (iSize < 1) {
    return nullptr;
  }
  unsigned int iSizeRounded = (iSize + 0xfU) & 0xfffffff0;

  if ((pRootBlockHeader == g_pHeapRootBlockHeader) && (g_pBlockToFree != nullptr)) {
    if (((unsigned int)-g_pBlockToFree->iBlockSize == iSizeRounded) &&
        (iAlignment <= (1 << ((int)(short)g_pBlockToFree->sAlignement & 0x1f)))) {
      g_pBlockToFree = nullptr;
      goto done;
    }
    pFreeBlock = HeapBigFreeBlock(g_pBlockToFree);
    if (pFreeBlock < g_pFirstFreeBlock) {
      g_pFirstFreeBlock = pFreeBlock;
    }
    g_pBlockToFree = nullptr;
    pFreeBlock = g_pFirstFreeBlock;
    if (g_pFirstFreeBlock == nullptr) {
      pFreeBlock = pRootBlockHeader;
    }
  } else {
    pFreeBlock = pRootBlockHeader;
  }
  pFreeBlock = (MEMORY_BLOCK_HEADER *)HeapBigAllocBlock(pFreeBlock, iAlignment, iSizeRounded);
done:
  if (pFreeBlock == nullptr) {
    return nullptr;
  }
  return pFreeBlock + 1;
}

// 0x2c1de0 HeapBigRemoveSubHeap
int HeapBigRemoveSubHeap(void *memory) {
  if (memory == nullptr) {
    return -2;
  }
  MEMORY_BLOCK_HEADER *pSub = (MEMORY_BLOCK_HEADER *)memory - 1;
  if ((pSub->sFlags & 1) == 0) {
    return -1;
  }
  pSub->sFlags = pSub->sFlags & 0xfffe;
  return 0;
}

// 0x2c1e18 HeapBigFree
void HeapBigFree(void *pBlock) {
  MEMORY_BLOCK_HEADER *pFreeBlock = g_pBlockToFree;
  if (g_bHeapBigAllow) {
    if ((g_pHeapRootBlockHeader != nullptr) && (pBlock != nullptr)) {
      MEMORY_BLOCK_HEADER *pBlockHeader = (MEMORY_BLOCK_HEADER *)pBlock - 1;
      if (pBlockHeader->iBlockSize < 1) {
        if ((pBlockHeader->sFlags & 2) == 0) {
          HeapBigFreeBlock(pBlockHeader);
          pFreeBlock = g_pBlockToFree;
        } else {
          pFreeBlock = pBlockHeader;
          if (g_pBlockToFree != nullptr) {
            MEMORY_BLOCK_HEADER *pMerged = HeapBigFreeBlock(g_pBlockToFree);
            if (pMerged < g_pFirstFreeBlock) {
              g_pFirstFreeBlock = pMerged;
            }
          }
        }
      }
    }
  } else {
    __builtin_trap() /* trap(0) */;
  }
  g_pBlockToFree = pFreeBlock;
  return;
}

