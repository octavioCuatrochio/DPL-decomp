// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Vehicles/Dev/Vehicles/Data/CVSCTManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Vehicles/Dev/Vehicles/Data/CVSCTManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2cbfe0 CVSCTModule::RegisterData
void CVSCTModule::RegisterData(struct CFileChunker *pFileChunker, uint32 nChunk) {
  void *pData;
  
                    /* end of inlined section */
  pData = pFileChunker->GetChunkData(nChunk);
  this->m_pData = pData;
  ((CVSCTManager *)(_7hamster_g_aSingletons[ESingletonType_VSCTManager]))->AddVSCT(pData);
  return;
}

// 0x2cc020 CVSCTModule::RegisterData
void CVSCTModule::RegisterData(unsigned int unused0, struct CFileChunker *pFileChunker, uint32 nChunk) {
  (this)->RegisterData(pFileChunker, nChunk);
  return;
}

// 0x2cc050 CVSCTModule::UnRegisterData
void CVSCTModule::UnRegisterData() {
  ((CVSCTManager *)(_7hamster_g_aSingletons[ESingletonType_VSCTManager]))->RemoveVSCT(this->m_pData);
  return;
}

// 0x2cc078 CVSCTModule::AreYouDoneYet
bool CVSCTModule::AreYouDoneYet() {
  return true;
}

// 0x2cc080 CVSCTModule::GetChunkID
uint32 CVSCTModule::GetChunkID() {
  return 0x54435356;
}

// 0x2cc098 CVSCTManager::AddVSCT
void CVSCTManager::AddVSCT(void *pData) {
  if (this->m_pData == 0) {
    this->m_pData = pData;
  }
  return;
}

// 0x2cc0b0 CVSCTManager::RemoveVSCT
void CVSCTManager::RemoveVSCT(void *pData) {
  if (pData == this->m_pData) {
    this->m_pData = 0;
  }
  return;
}

// 0x2cc0c8 CVSCTManager::GetNumEntries
uint CVSCTManager::GetNumEntries() {
	// PS2: header entry count is a uint16 at +6 of the VSCT blob; 0 when there is no blob
	if (this->m_pData != 0) {
		return *(uint16_t *)((char *)this->m_pData + 6);
	}
	return 0;
}

// 0x2cc0e8 CVSCTManager::GetVSCTEntry
tVSCTEntry *CVSCTManager::GetVSCTEntry(tVehicleModelUID tvuidin) {
	// PS2: index = uid & 0xfff; NULL if no blob or index > count (uint16 at +6); entries of 0x16 bytes from +8
	uint32 idx = (uint32)tvuidin & 0xfff;
	if (this->m_pData == 0) {
		return 0;
	}
	uint32 count = *(uint16_t *)((char *)this->m_pData + 6);
	if (count < idx) {
		return 0;
	}
	return (tVSCTEntry *)((char *)this->m_pData + 8 + idx * 0x16);
}

