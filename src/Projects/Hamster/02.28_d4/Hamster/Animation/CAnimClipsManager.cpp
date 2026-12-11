// STATUS: PORTED untested: 0x2a76e8(CreateModule: PS2 loops in factory mock on random inputs; reviewed vs asm)
// bucket: auto   PS2 file: Projects/Hamster/02.28_d4/Hamster/Animation/CAnimClipsManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Animation/CAnimClipsManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2a5e60 CAnimClipsManager::CAnimClipsManager
CAnimClipsManager::CAnimClipsManager() {
	// vtable stores have no PC equivalent
	this->m_uiEventBlock = 0xffff;
	this->m_piMissionBlock.m_pPointer = nullptr;
	this->m_uiMissionBlock = 0xffff;
	this->m_piEventBlock.m_pPointer = nullptr;
	this->m_uiNumBlocksCreated = 0;
	for (int i = 0; i < 3; i++) {
		this->m_a_piBlocks[i].m_pPointer = nullptr;
		this->m_a_BlockType[i] = EBlock_Static;
	}
}

// 0x2a76a8 CAnimClipsManager::~CAnimClipsManager
CAnimClipsManager::~CAnimClipsManager() {
                    /* end of inlined section */

  return;
}

// 0x2a76e8 CAnimClipsManager::CreateModule
struct CAutoPtr_IChunkDataModule_int_ CAnimClipsManager::CreateModule() {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
	// struct CAutoPtr_CAnimClipsModule_int_ &rcpToCopy;
	// struct CAutoPtr_CAnimClipsModule_int_ &from;
  uint32 uVar1;
  CAnimClipsModule *pCVar2;
  
  uVar1 = this->m_uiNumBlocksCreated;
  pCVar2 = (CAnimClipsModule *)(hamster__CreateObject(EFactoryType_AnimClipsModule));
  hamster__GetFactoryName(EFactoryType_AnimClipsModule);
  this->m_a_piBlocks[(int32_t)uVar1].m_pPointer = pCVar2;
  uVar1 = this->m_uiNumBlocksCreated;
  this->m_uiNumBlocksCreated = uVar1 + 1;
  return CAutoPtr_IChunkDataModule_int_{(decltype(CAutoPtr_IChunkDataModule_int_::m_pPointer))((IChunkDataModule *)this->m_a_piBlocks[(int32_t)uVar1].m_pPointer)};
}

// 0x2a7758 CAnimClipsManager::DeleteModule
void CAnimClipsManager::DeleteModule(struct CAutoPtr_IChunkDataModule_int_ &piModule) {
	// locals in the PS2 build (incl. inlined callees):
	// int32 i;
	// struct CAutoPtr_IChunkDataModule_int_ &rhs;
	// struct CAutoPtr_IChunkDataModule_int_ &rpiObject;
	// struct void_hamster__SHamsterDelete d;
	// struct CAutoPtr_IChunkDataModule_int_ &r;
  CAutoPtr_CAnimClipsModule_int_ *pCVar1;
  int i;
  void_hamster__SHamsterDelete d;
  
                    /* inlined from
                       z:/Projects/Hamster/02.28_D4/Hamster/HamsterObjectHandler/CAutoPtr_Hacky_Release_Policy_Remover.h
                        */
                    /* end of inlined section */
  i = 0;
  if (this->m_a_piBlocks[0].m_pPointer != (CAnimClipsModule *)piModule.m_pPointer) {
    pCVar1 = this->m_a_piBlocks;
    i = 1;
    while ((pCVar1 = pCVar1 + 1, i < 3 && (pCVar1->m_pPointer != (CAnimClipsModule *)piModule.m_pPointer))) {
      i = i + 1;
    }
  }
  this->m_a_piBlocks[i].m_pPointer = nullptr;
  this->m_a_BlockType[i] = EBlock_Static;
  d = void_hamster__SHamsterDelete();
  this->m_uiNumBlocksCreated = this->m_uiNumBlocksCreated - 1;
  (&d)->operator()(piModule.m_pPointer);
  return;
}

// 0x2a77e0 CAnimClipsManager::NominateReleaseEntryID
uint16_t CAnimClipsManager::NominateReleaseEntryID(uint16_t pendingLoadEntryID, ESpoolPriority pendingLoadPriority, bool unused2) {
  return -1;
}

// 0x2a77e8 CAnimClipsManager::NowUnregisteringData
void CAnimClipsManager::NowUnregisteringData(uint16_t pendingLoadEntryID, ESpoolPriority pendingLoadPriority, uint16_t nominatedEntryID) {
  return;
}

// 0x2a77f0 CAnimClipsManager::NowUnregisteringData
void CAnimClipsManager::NowUnregisteringData(uint16_t entryID) {
  return;
}

// 0x2a77f8 CAnimClipsManager::CancelNominatedRelease
void CAnimClipsManager::CancelNominatedRelease(uint16_t pendingLoadEntryID, ESpoolPriority pendingLoadPriority, uint16_t nominatedEntryID) {
  return;
}

// 0x2a7800 CAnimClipsManager::RegistrationCompleted
void CAnimClipsManager::RegistrationCompleted(uint16_t entryID, ESpoolPriority priority) {
	// locals in the PS2 build (incl. inlined callees):
	// int32 i;
  CAutoPtr_CAnimClipsModule_int_ *pCVar1;
  int i;
  
  pCVar1 = this->m_a_piBlocks;
  i = 0;
  do {
    i = i + 1;
    if (pCVar1->m_pPointer->m_uiEntryID == entryID) {
      return;
    }
    pCVar1 = pCVar1 + 1;
  } while (i < 3);
  return;
}

// 0x2a7838 CAnimClipsManager::SetEntityPriority
void CAnimClipsManager::SetEntityPriority(uint16_t entryID, ESpoolPriority priority) {
  return;
}

// 0x2a7840 CAnimClipsManager::ResetPreferredCycle
void CAnimClipsManager::ResetPreferredCycle() {
  return;
}

