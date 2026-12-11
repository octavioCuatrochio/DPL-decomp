// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Hamster/02.28_d4/Hamster/Roads/CRoadData.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Roads/CRoadData.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2c73e8 CRoadData::RegisterData
void CRoadData::RegisterData(struct CFileChunker *pFileChunker, uint32 nChunk) {
  uint8 chunkVersion;
  void *bufferPtr;
  
  chunkVersion = pFileChunker->GetChunkVersion(nChunk);
  if (chunkVersion == '\x06') {
    bufferPtr = pFileChunker->GetChunkData(nChunk);
    AI__Game__importDriver4(bufferPtr);
  }
  else {
    AI__Game__importDriver4();
  }
  return;
}

// 0x2c7450 CRoadData::UnRegisterData
void CRoadData::UnRegisterData() {
  return;
}

// 0x2c7458 CRoadData::AreYouDoneYet
bool CRoadData::AreYouDoneYet() {
  return true;
}

// 0x2c7460 CRoadData::GetChunkID
uint32 CRoadData::GetChunkID() {
  return 0x58454941;
}

// 0x2c7470 CRoadData::CreateModule
struct CAutoPtr_IChunkDataModule_int_ CRoadData::CreateModule() {
	// PS2 asm: returns this + 4 (the IChunkDataModule base), or null when this is null (movz).
	// On PC the IChunkDataModule base is reached by the implicit upcast.
	CAutoPtr_IChunkDataModule_int_ result{};
	result.m_pPointer = this ? static_cast<IChunkDataModule *>(this) : nullptr;
	return result;
}

// 0x2c7480 CRoadData::DeleteModule
void CRoadData::DeleteModule(struct CAutoPtr_IChunkDataModule_int_ &unused0) {
	auto *param_2 = &unused0;
  return;
}

// 0x3cb8c8 CRoadData::~CRoadData
CRoadData::~CRoadData() {


  return;
}

