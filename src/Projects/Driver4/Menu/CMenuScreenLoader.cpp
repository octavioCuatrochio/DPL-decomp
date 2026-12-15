// STATUS: PORTED untested: 0x1ee248(ctor: PS2 hangs on random input; reviewed vs asm twice) | 2026-12-12: fixed the memorylogging tag literal (was "Spool Buffer: Menu _13sBulletHolder_materials"; asm 0x43c3f8 = "Spool Buffer: Menu materials")
// bucket: auto   PS2 file: Projects/Driver4/Menu/CMenuScreenLoader.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Menu/CMenuScreenLoader.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1ee248 CMenuScreenLoader::CMenuScreenLoader
CMenuScreenLoader::CMenuScreenLoader() {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
  void *pvVar2;
  IChunkBuffer *pIVar3;

  (this->m_piChunkDataManager).m_pPointer = (IChunkDataManager *)0x0;
  pvVar2 = _7hamster_g_aSingletons[4];
  (this->m_piChunkBuf).m_pPointer = (IChunkBuffer *)0x0;
  (this->m_piChunkDataManager).m_pPointer = (struct IChunkDataManager *)(pvVar2);
  pIVar3 = (IChunkBuffer *)(hamster__CreateObject(EFactoryType_ChunkBuffer));
  hamster__GetFactoryName(EFactoryType_ChunkBuffer);
  (this->m_piChunkBuf).m_pPointer = pIVar3;
  memorylogging_opentag((char *)"Spool Buffer: Menu materials");
  pIVar3 = (this->m_piChunkBuf).m_pPointer;
  (pIVar3)->Initialise(&this->m_piChunkDataManager, (CAutoPtr_IChunkDataManager_int_ *)this->m_strScreenLoading, 0x10000, CAutoPtr_IChunkMemoryPool_int_{(decltype(CAutoPtr_IChunkMemoryPool_int_::m_pPointer))(0x0)});
  memorylogging_closetag();
  this->m_eState = eMenuScrLoaderState_Idle;
  this->m_nQueuedIndex = 0xffff;
  this->m_bLoaded = false;
  this->m_bActivated = false;
  this->m_nContainerID = '\0';
  this->m_bFileOpened = false;
  this->m_strScreenLoading[0] = DAT_00452650;
  this->m_strScreenLoaded[0] = DAT_00452650;
  this->m_strScreenQueued[0] = DAT_00452650;
}

// 0x1ee340 CMenuScreenLoader::AreYouDoneYet
bool CMenuScreenLoader::AreYouDoneYet() {
	switch (m_eState) {
	case eMenuScrLoaderState_Loading:
		if (m_piChunkBuf.m_pPointer->AreYouDoneYet()) {
			m_bLoaded = true;
			strcpy(m_strScreenLoaded, m_strScreenLoading);
			if (strcasecmp(m_strScreenQueued, "") == 0) {
				m_piChunkBuf.m_pPointer->Activate();
				m_eState = eMenuScrLoaderState_Idle;
			} else {
				UnloadMaterials(m_strScreenLoading, false);
			}
			m_strScreenLoading[0] = DAT_00452650;
			return true;
		}
		return false;
	case eMenuScrLoaderState_Unloading:
		if (m_piChunkBuf.m_pPointer->AreYouDoneYet()) {
			m_eState = eMenuScrLoaderState_Idle;
			m_bLoaded = false;
			if (strcasecmp(m_strScreenQueued, "") == 0) {
				m_strScreenLoaded[0] = DAT_00452650;
				return true;
			}
			m_strScreenLoaded[0] = DAT_00452650;
			LoadMaterials(m_strScreenQueued, m_nQueuedIndex);
			return false;
		}
		return false;
	case eMenuScrLoaderState_Deactivate:
		if (m_piChunkBuf.m_pPointer->AreYouDoneYet()) {
			m_cFileChunker.CloseChunks();
			m_cFileChunker.Release();
			m_bFileOpened = false;
			m_eState = eMenuScrLoaderState_Idle;
			m_bLoaded = false;
			m_strScreenLoaded[0] = DAT_00452650;
			m_strScreenLoading[0] = DAT_00452650;
			char c = DAT_00452650;
			m_bActivated = false;
			m_strScreenQueued[0] = c;
			return true;
		}
		return false;
	default:
		return true;
	}
}

// 0x1ee518 CMenuScreenLoader::LoadMaterials
EMenuScrLoaderReturn CMenuScreenLoader::LoadMaterials(char *strScreenName, int16 nChunkIndex) {
	char szFilename[128];
	m_bActivated = true;
	if (m_bLoaded) {
		if (strcasecmp(strScreenName, m_strScreenLoaded) == 0) {
			return eMenuScrLoader_AlreadyLoaded;
		}
	}
	if ((int)m_eState < 1) {
		char *name = ((CMenuManager *)(_7hamster_g_aSingletons[0x4f]))->GetActiveMenuFilename();
		sprintf(szFilename, "TERR:%s.MEM", name);
		if (m_bFileOpened == false) {
			if (!m_cFileChunker.OpenChunks(szFilename)) {
				return eMenuScrLoader_Error;
			}
			m_bFileOpened = true;
		}
		m_nContainerID = 0x3d;
		m_piChunkBuf.m_pPointer->RegisterData(0x3d, m_cFileChunker, (uint32)(int)nChunkIndex);
		ITask *task = this;
		((CTaskManager *)(_7hamster_g_aSingletons[9]))->AddTask(CAutoPtr_ITask_int_{task});
		m_eState = eMenuScrLoaderState_Loading;
		strcpy(m_strScreenLoading, strScreenName);
		char c = DAT_00452650;
		m_nQueuedIndex = (int16)0xffff;
		m_strScreenQueued[0] = c;
		ForceComplete();
		return eMenuScrLoader_Success;
	}
	if (m_eState == eMenuScrLoaderState_Unloading) {
		m_strScreenQueued[0] = DAT_00452650;
		strcpy(m_strScreenQueued, strScreenName);
		m_nQueuedIndex = nChunkIndex;
		return eMenuScrLoader_Unloading;
	}
	if ((int)m_eState < 3) {
		if (m_eState == eMenuScrLoaderState_Loading) {
			m_strScreenQueued[0] = DAT_00452650;
			if (strcasecmp(strScreenName, m_strScreenLoading) != 0) {
				strcpy(m_strScreenQueued, strScreenName);
				m_nQueuedIndex = nChunkIndex;
			}
			return eMenuScrLoader_Loading;
		}
		return eMenuScrLoader_Error;
	}
	if (m_eState == eMenuScrLoaderState_Deactivate) {
		return eMenuScrLoader_Deactivating;
	}
	return eMenuScrLoader_Error;
}

// 0x1ee730 CMenuScreenLoader::UnloadMaterials
void CMenuScreenLoader::UnloadMaterials(char *strScreenName, bool bDeactivate) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CMenuScreenLoader *pToCopy;
	// struct CMenuScreenLoader *from;
	// struct CMenuScreenLoader *p;
  char cVar1;
  IChunkBuffer *pIVar2;
  EMenuScrLoaderState EVar4;
  ITask *ppIVar5;
  
  if (this->m_bActivated != false) {
    if (bDeactivate) {
      if (this->m_eState == eMenuScrLoaderState_Unloading) {
        this->m_eState = eMenuScrLoaderState_Deactivate;
        return;
      }
      cVar1 = this->m_bLoaded;
    }
    else {
      cVar1 = this->m_bLoaded;
    }
    if (cVar1 != '\0') {
      EVar4 = eMenuScrLoaderState_Unloading;
      if (bDeactivate) {
        EVar4 = eMenuScrLoaderState_Deactivate;
      }
      pIVar2 = (this->m_piChunkBuf).m_pPointer;
      this->m_eState = EVar4;
      (pIVar2)->Deactivate();
      pIVar2 = (this->m_piChunkBuf).m_pPointer;
      (pIVar2)->UnregisterData();
      ppIVar5 = this;
      if (this == (CMenuScreenLoader *)0x0) {
        ppIVar5 = (ITask *)0x0;
      }
      ((CTaskManager *)(_7hamster_g_aSingletons[9]))->AddTask(CAutoPtr_ITask_int_{(decltype(CAutoPtr_ITask_int_::m_pPointer))(ppIVar5)});
      this->ForceComplete();
    }
  }
  return;
}

// 0x1ee7f0 CMenuScreenLoader::ForceComplete
void CMenuScreenLoader::ForceComplete() {
	IRenderer *renderer = (IRenderer *)(_7hamster_g_aSingletons[4]);
	ERendererMode old = renderer->GetRendererMode();
	renderer->SetRendererMode(RM_QUIT);
	while (!((CTaskManager *)(_7hamster_g_aSingletons[9]))->AreYouDoneYet()) {
		((CTaskManager *)(_7hamster_g_aSingletons[9]))->Step();
	}
	((IRenderer *)(_7hamster_g_aSingletons[4]))->SetRendererMode(old);
}

// 0x1ee8f0 CMenuScreenLoader::~CMenuScreenLoader
CMenuScreenLoader::~CMenuScreenLoader() {
	// locals in the PS2 build (incl. inlined callees):
	// struct void_hamster__SHamsterDelete d;
	// int __in_chrg;
  IChunkBuffer *pPointer;
  void_hamster__SHamsterDelete d;

  pPointer = (this->m_piChunkBuf).m_pPointer;

  if (pPointer != nullptr) {
    d = void_hamster__SHamsterDelete();
    (&d)->operator()(pPointer);
    (this->m_piChunkBuf).m_pPointer = nullptr;
  }
  ((CFileChunker *)(&this->m_cFileChunker))->Release();

  return;
}

// 0x1ee990 CMenuScreenLoader::GetContainerID
uint8 CMenuScreenLoader::GetContainerID() {
  return this->m_nContainerID;
}

// 0x1ee998 CMenuScreenLoader::IsMaterialsLoaded
bool CMenuScreenLoader::IsMaterialsLoaded(char *strScreenName) {
  uint8_t uVar1;
  long strcasecmp2;
  
  strcasecmp2 = strcasecmp(strScreenName,this->m_strScreenLoaded);
  uVar1 = 0;
  if ((strcasecmp2 == 0) && (uVar1 = 0, this->m_eState == eMenuScrLoaderState_Idle)) {
    uVar1 = this->m_bLoaded;
  }
  return (bool)uVar1;
}

