// STATUS: PORTED intended: PC sizes (PlacementConstructObjects<CMenuEffects> 4 trials: objects placed in raw bytes with PC size/vptr). Serialise reads into m_BaseExpData (PS2 offset 0)
// bucket: auto   PS2 file: Projects/Driver4/Menu/CMenuElement_Base.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Menu/CMenuElement_Base.cpp
#include "dpl.h"
#include <new>
#include <string.h>

// 0x1ea328 CMenuElement_Base::AllocateEffectsMemoryAndInit
void CMenuElement_Base::AllocateEffectsMemoryAndInit() {
  bool bVar1;
  CMenuEffects *pCVar2;
  
  if (this->m_pCEffects == (CMenuEffects *)0x0) {
    if (((-1 < (short)(this->m_BaseExpData).nOnActivate) || (-1 < (short)(this->m_BaseExpData).nOnStepping)) || (-1 < (short)(this->m_BaseExpData).nOnDeactivate)) {
      if ((_7hamster_g_aSingletons[0x4b] == 0) || (bVar1 = ((SpoolManager *)(_7hamster_g_aSingletons[0x4b]))->SpoolManager::SuperRegionBufferIsLocked(), !bVar1)) {
        pCVar2 = (CMenuEffects *)(operator_new(sizeof(CMenuEffects),(char *)"z:/Projects/Driver4/Menu/CMenuElement_Base.cpp",0x75));
        pCVar2 = new ((void *)(pCVar2)) CMenuEffects();
        this->m_pCEffects = pCVar2;
      }
      else {
        pCVar2 = CMenuEffects___PlacementConstructObjects_CMenuEffects_(1);
        this->m_pCEffects = pCVar2;
      }
      ((CMenuEffects *)(this->m_pCEffects))->CMenuEffects::Initialise(CAutoPtr_IMenuGUI_int_{(decltype(CAutoPtr_IMenuGUI_int_::m_pPointer))((this->m_pGui).m_pPointer)}, &this->m_BaseExpData, &this->m_BackupData, false);
    }
  }
  else {
    ((CMenuEffects *)(this->m_pCEffects))->CMenuEffects::Initialise(CAutoPtr_IMenuGUI_int_{(decltype(CAutoPtr_IMenuGUI_int_::m_pPointer))((this->m_pGui).m_pPointer)}, &this->m_BaseExpData, &this->m_BackupData, false);
  }
  return;
}

// 0x1ea3f0 CMenuElement_Base::ReleaseEffectsMemory
void CMenuElement_Base::ReleaseEffectsMemory() {
  CMenuEffects *pCVar1;
  bool superRegionBufferIsLocked;
  
                    /* end of inlined section */
  if (this->m_pCEffects != nullptr) {
    if (_7hamster_g_aSingletons[ESingletonType_SpoolManager] == 0) {
      pCVar1 = this->m_pCEffects;
    }
    else {
      superRegionBufferIsLocked = ((SpoolManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolManager]))->SuperRegionBufferIsLocked();
      if (superRegionBufferIsLocked) {
        void_PlacementDeleteObjects_CMenuEffects_(this->m_pCEffects,1);
        this->m_pCEffects = nullptr;
        return;
      }
      pCVar1 = this->m_pCEffects;
    }
    if (pCVar1 != nullptr) {
      delete (pCVar1);
    }
    this->m_pCEffects = nullptr;
  }
  return;
}

// 0x1ea470 CMenuElement_Base::Draw
void CMenuElement_Base::Draw(struct CAutoPtr_IViewport_int_ piViewport, uint8 containerID) {
  return;
}

// 0x1ea478 CMenuElement_Base::Serialise
void CMenuElement_Base::Serialise(char *&pBuffer, struct SMenuDataSizes *pDataSizes, struct IMenuGUI *pOwner) {
	// locals in the PS2 build (incl. inlined callees):
	// struct IMenuGUI *rhs;
	// struct IMenuGUI *from;
	// struct IMenuGUI *p;
	auto *pBuffer__p = &pBuffer;
  this->m_pCEffects = (CMenuEffects *)0x0;
  ReadMenuData(&this->m_BaseExpData, pDataSizes->nBaseElement, 0x30, *pBuffer__p);
  (this->m_pGui).m_pPointer = pOwner;
  return;
}

// 0x1ea4c0 CMenuElement_Base::GetPosition
void CMenuElement_Base::GetPosition(MAreal &xPos, MAreal &yPos) {
  xPos = (this->m_BaseExpData).fTopLeftX;
  yPos = (this->m_BaseExpData).fTopLeftY;
  return;
}

// 0x1ea4d8 CMenuElement_Base::FillBackupData
void CMenuElement_Base::FillBackupData(uint8 nFlag) {
  MAreal MVar1;
  MAreal MVar2;
  
  MVar2 = (this->m_BaseExpData).fTopLeftX;
  MVar1 = (this->m_BaseExpData).fTopLeftY;
  (this->m_BackupData).nFlags = nFlag;
  (this->m_BackupData).fX = MVar2;
  (this->m_BackupData).fY = MVar1;
  return;
}

// 0x1ea4f0 CMenuElement_Base::RestoreBackupPosition
void CMenuElement_Base::RestoreBackupPosition() {
  MAreal MVar1;
  
  MVar1 = (this->m_BackupData).fY;
  (this->m_BaseExpData).fTopLeftX = (this->m_BackupData).fX;
  (this->m_BaseExpData).fTopLeftY = MVar1;
  return;
}

// 0x1ea508 ReadMenuData
void ReadMenuData(void *pDest, uint32 dataSize, char *&pBuffer) {
  memset(pDest,0,dataSize);
  memcpy(pDest,pBuffer,dataSize);
  pBuffer = pBuffer + dataSize;
  return;
}

// 0x1ea568 ReadMenuData
void ReadMenuData(void *pDest, uint32 wantedLoadSize, uint32 dataSize, char *&pBuffer) {
	// locals in the PS2 build (incl. inlined callees):
	// void *pDest;
	// uint32 dataSize;
	// char *&pBuffer;
  char *pcVar1;
  
  if (wantedLoadSize < dataSize) {
    memset(pDest,0,wantedLoadSize);
    memcpy(pDest,pBuffer,wantedLoadSize);
    pcVar1 = pBuffer;
  }
  else {
    memset(pDest,0,dataSize);
    memcpy(pDest,pBuffer,dataSize);
    pcVar1 = pBuffer;
  }
  pBuffer = pcVar1 + wantedLoadSize;
  return;
}

// 0x3ac8e0 CMenuEffects * PlacementConstructObjects<CMenuEffects>
struct CMenuEffects *CMenuEffects___PlacementConstructObjects_CMenuEffects_(size_t num) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CMenuEffects *base;
	// size_t i;
	// void *place;
  CMenuEffects *base;
  CMenuEffects *this_;
  size_t i;
  
  i = 0;
  base = (CMenuEffects *)(((SpoolManager *)(_7hamster_g_aSingletons[0x4b]))->SpoolManager::SuperRegionBufferAlloc(num * sizeof(CMenuEffects)));   // PS2 0x70 each
  if (num != 0) {
    this_ = base;
    do {
      i = i + 1;
      new ((void *)(this_)) CMenuEffects();
      this_ = this_ + 1;
    } while (i != num);
  }
  return base;
}

// 0x3ac960 void PlacementDeleteObjects<CMenuEffects>
void void_PlacementDeleteObjects_CMenuEffects_(struct CMenuEffects *base, size_t num) {
	// locals in the PS2 build (incl. inlined callees):
	for (size_t i = 0; i < num; i++) {
		CMenuEffects *item = base + i;
		item->~CMenuEffects();
	}
	((SpoolManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolManager]))->SuperRegionBufferAlignedFree(base);
}

