// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Data/Routefind/CRegionRoutefindModule.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/Routefind/CRegionRoutefindModule.cpp
#include "dpl.h"

// 0x15f578 CRegionRoutefindModule::~CRegionRoutefindModule
CRegionRoutefindModule::~CRegionRoutefindModule() {
	m_piCopRoutefindMap.m_pPointer = nullptr;
}

// 0x15f5b0 CRegionRoutefindModule::RegisterData
void CRegionRoutefindModule::RegisterData(struct CFileChunker *pFileChunker, uint32 nChunk) {
	struct SRoutefindData *pData = (struct SRoutefindData *)pFileChunker->GetChunkData(nChunk);
	if (pFileChunker->GetChunkVersion(nChunk) == 0) {
		pRoutefindData = pData;
		m_piCopRoutefindMap.m_pPointer->LoadRoutefindMaps(pData);
	}
}

// 0x15f638 CRegionRoutefindModule::UnRegisterData
void CRegionRoutefindModule::UnRegisterData() {
	m_piCopRoutefindMap.m_pPointer->RemoveRoutefindMaps(pRoutefindData);
}

// 0x15f668 CRegionRoutefindModule::GetChunkID
uint32 CRegionRoutefindModule::GetChunkID() {
	return 0x52424547;
}

// 0x15f678 CRegionRoutefindModule::AreYouDoneYet
bool CRegionRoutefindModule::AreYouDoneYet() {
	return true;
}
