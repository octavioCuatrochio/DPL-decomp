// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Frontend/CGlobalTextures.cpp
#include "dpl.h"

// 0x167a68 CGlobalTextures::CGlobalTextures
CGlobalTextures::CGlobalTextures() {
	this->m_piChunkBuffer.m_pPointer = nullptr;
	CAutoPtr_IChunkDataManager_int_ aManager;
	aManager.m_pPointer = (IChunkDataManager *)_7hamster_g_aSingletons[4];
	if (m_fileChunker.OpenChunks((char *)"OVERLAYS\\WHITE.GFX")) {
		IChunkBuffer *p = (IChunkBuffer *)hamster__CreateObject(EFactoryType_ChunkBuffer);
		hamster__GetFactoryName(EFactoryType_ChunkBuffer);
		m_piChunkBuffer.m_pPointer = p;
		p->Initialise(&aManager, &aManager + 1, 0, CAutoPtr_IChunkMemoryPool_int_{nullptr});
		m_piChunkBuffer.m_pPointer->RegisterData(m_fileChunker, 0);
		((CTaskManager *)_7hamster_g_aSingletons[9])->AddTask(CAutoPtr_ITask_int_{this});
	}
}

// 0x167b60 CGlobalTextures::~CGlobalTextures
CGlobalTextures::~CGlobalTextures() {
	if (m_piChunkBuffer.m_pPointer != nullptr) {
		((IRenderer *)_7hamster_g_aSingletons[4])->SetRendererMode((ERendererMode)3);
		m_piChunkBuffer.m_pPointer->Deactivate();
		m_piChunkBuffer.m_pPointer->UnregisterData();
		IChunkBuffer *p;
		bool done;
		do {
			done = m_piChunkBuffer.m_pPointer->AreYouDoneYet();
			p = m_piChunkBuffer.m_pPointer;
		} while (!done);
		void_hamster__SHamsterDelete d;
		d(p);
	}
}

// 0x167c80 CGlobalTextures::AreYouDoneYet
bool CGlobalTextures::AreYouDoneYet() {
	bool b = m_piChunkBuffer.m_pPointer->AreYouDoneYet();
	if (b) {
		m_piChunkBuffer.m_pPointer->Activate();
		m_fileChunker.CloseChunks();
	}
	return b;
}
