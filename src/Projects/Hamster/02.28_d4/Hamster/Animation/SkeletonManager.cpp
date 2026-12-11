// STATUS: PORTED untested: 0x2a6768(RegisterData: PS2 loops in factory mock on random inputs; reviewed vs asm)
// bucket: auto   PS2 file: Projects/Hamster/02.28_d4/Hamster/Animation/SkeletonManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Animation/SkeletonManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2a66d0 CSkeletonManager::~CSkeletonManager
CSkeletonManager::~CSkeletonManager() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
  size_t sVar1;
  int iVar2;
  
                    /* end of inlined section */
  sVar1 = (this->m_skeletonVector).m_size;

  if (sVar1 != 0) {
    for (iVar2 = sVar1 - 2; iVar2 != -1; iVar2 = iVar2 + -1) {
    }
  }

  return;
}

// 0x2a6768 CSkeletonManager::RegisterData
void CSkeletonManager::RegisterData(struct CFileChunker *pChunker, uint32 nChunk) {
	// locals in the PS2 build (incl. inlined callees):
	// uint8 *pCurrent;
	// uint32 nSkeleton;
	// uint iSkeleton;
	// creator_function_return_type p;
	// size_t index;
	uint32 uCount = 0;
	uint32 *puVar2 = (uint32 *)pChunker->GetChunkData(nChunk);
	this->m_pChunkData = (uint8 *)puVar2;
	uint32 nSkeleton = *puVar2;
	uint8 *cursor = (uint8 *)(puVar2 + 4);
	if (nSkeleton != 0) {
		do {
			uCount = uCount + 1;
			IBufferedData *obj = (IBufferedData *)hamster__CreateObject(EFactoryType_Skeleton);
			hamster__GetFactoryName(EFactoryType_Skeleton);
			obj->Initialise(cursor);
			size_t index = this->m_skeletonVector.m_size;
			this->m_skeletonVector.m_array[index].m_pPointer = (CSkeleton *)obj;
			this->m_skeletonVector.m_size = this->m_skeletonVector.m_size + 1;
			cursor = cursor + obj->BufferSize();
		} while (uCount < nSkeleton);
	}
}

// 0x2a80e8 CSkeletonManager::GetSkeleton
struct CAutoPtr_const_CSkeleton_int_ CSkeletonManager::GetSkeleton(uint32 skeletonIndex) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
  if (skeletonIndex < (this->m_skeletonVector).m_size) {
    return CAutoPtr_const_CSkeleton_int_{(decltype(CAutoPtr_const_CSkeleton_int_::m_pPointer))((CSkeleton *)(((this->m_skeletonVector).m_array[skeletonIndex]).m_pPointer))};
  }
  return CAutoPtr_const_CSkeleton_int_{(decltype(CAutoPtr_const_CSkeleton_int_::m_pPointer))((CSkeleton *)(((this->m_skeletonVector).m_array[0]).m_pPointer))};
}

// 0x2a8118 CSkeletonManager::UnRegisterData
void CSkeletonManager::UnRegisterData() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
	// PS2: for_each(m_array, m_array + m_size, FDeleteFactoryObject) (0x3c6978, no source file defines it) inlined here
	// per element: slot = FindCageSlot(ptr); not in a cage -> delete ptr (vtable 3);
	// in a cage -> destructor (vtable 2) and FreeCageSlot(slot, ptr)
	CAutoPtr_CSkeleton_int_ *pCVar1 = this->m_skeletonVector.m_array;
	CAutoPtr_CSkeleton_int_ *pEnd = this->m_skeletonVector.m_array + this->m_skeletonVector.m_size;
	for (; pCVar1 != pEnd; ++pCVar1) {
		CSkeleton *ptr = pCVar1->m_pPointer;
		ECageType eCage = hamster__FindCageSlot(ptr);
		if (eCage == ECageType_End) {
			if (ptr != nullptr) {
				delete ptr;
			}
		} else {
			ptr->~CSkeleton();
			hamster__cage_detail__FreeCageSlot(eCage, ptr);
		}
	}
}

