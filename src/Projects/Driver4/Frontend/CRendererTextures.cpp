// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Frontend/CRendererTextures.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Frontend/CRendererTextures.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x167d08 CRendererTextures::CRendererTextures
CRendererTextures::CRendererTextures() {
	m_piChunkBuffer.m_pPointer = (IChunkBuffer *)0;
	// CFileChunker m_fileChunker constructed implicitly
	CAutoPtr_IChunkDataManager_int_ aManager;
	aManager.m_pPointer = (IChunkDataManager *)_7hamster_g_aSingletons[4];
	if (m_fileChunker.OpenChunks("SFX\\RENDERER.PMU")) {
		IChunkBuffer *pBuf = (IChunkBuffer *)hamster__CreateObject(EFactoryType_ChunkBuffer);
		hamster__GetFactoryName(EFactoryType_ChunkBuffer);
		m_piChunkBuffer.m_pPointer = pBuf;
		pBuf->Initialise(&aManager, &aManager + 1, 0, CAutoPtr_IChunkMemoryPool_int_{(IChunkMemoryPool *)0});
		m_piChunkBuffer.m_pPointer->RegisterData(m_fileChunker, 0);
		((CTaskManager *)_7hamster_g_aSingletons[9])->AddTask(CAutoPtr_ITask_int_{this});
	}
}

// 0x167e00 CRendererTextures::~CRendererTextures
CRendererTextures::~CRendererTextures() {
	// locals in the PS2 build (incl. inlined callees):
	// struct void_hamster__SHamsterDelete d;
	// int __in_chrg;
  IChunkBuffer *pIVar1;
  bool bVar3;
  void_hamster__SHamsterDelete d;

  if ((this->m_piChunkBuffer).m_pPointer != (IChunkBuffer *)0x0) {
    ((IRenderer *)(_7hamster_g_aSingletons[4]))->SetRendererMode((ERendererMode)(3));
    pIVar1 = (this->m_piChunkBuffer).m_pPointer;
    (pIVar1)->Deactivate();
    pIVar1 = (this->m_piChunkBuffer).m_pPointer;
    (pIVar1)->UnregisterData();
    pIVar1 = (this->m_piChunkBuffer).m_pPointer;
    do {
      bVar3 = (pIVar1)->AreYouDoneYet();
      pIVar1 = (this->m_piChunkBuffer).m_pPointer;
    } while (!bVar3);
    d = void_hamster__SHamsterDelete();
    (&d)->operator()(pIVar1);
  }

  return;
}

// 0x167f20 CRendererTextures::AreYouDoneYet
bool CRendererTextures::AreYouDoneYet() {
  IChunkBuffer *pIVar1;
  bool areYouDoneYet;
  
  pIVar1 = (this->m_piChunkBuffer).m_pPointer;
  areYouDoneYet = (pIVar1)->AreYouDoneYet();
  if (areYouDoneYet) {
    pIVar1 = (this->m_piChunkBuffer).m_pPointer;
    (pIVar1)->Activate();
    ((CFileChunker *)(&this->m_fileChunker))->CloseChunks();
  }
  return areYouDoneYet;
}

