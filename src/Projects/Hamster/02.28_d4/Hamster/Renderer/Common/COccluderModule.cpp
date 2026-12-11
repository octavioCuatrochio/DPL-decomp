// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Hamster/02.28_d4/Hamster/Renderer/Common/COccluderModule.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Renderer/Common/COccluderModule.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2c5768 COccluderModule::GetOccluders
void COccluderModule::GetOccluders(uint32 *pNum, struct OCCLUDER **ppOcc) {
                    /* end of inlined section */
  *pNum = this->m_nNumOccluders;
  *ppOcc = this->m_pOccluders;
  return;
}

// 0x2c5780 COccluderModule::GetCentre
bool COccluderModule::GetCentre(struct MAv4 &centre) {
  SOccluderHeader *pHeader;
  float RegionCentre_y;
  float RegionCentre_z;
  float RegionCentre_w;
  
  pHeader = this->m_pHeader;
  if (pHeader == nullptr) {
    return false;
  }
  RegionCentre_y = AP_F4((pHeader->RegionCentre).m_Vector)[1];
  RegionCentre_z = AP_F4((pHeader->RegionCentre).m_Vector)[2];
  RegionCentre_w = AP_F4((pHeader->RegionCentre).m_Vector)[3];
  AP_SET4(centre.m_Vector, AP_F4((pHeader->RegionCentre).m_Vector)[0], RegionCentre_y, RegionCentre_z, RegionCentre_w);
  return true;
}

// 0x2c57a0 COccluderModule::RegisterData
void COccluderModule::RegisterData(struct CFileChunker *pChunk, uint32 nChunk) {
	// locals in the PS2 build (incl. inlined callees):
	// char *pData;
  uint8 uVar1;
  uint32 uVar2;
  SOccluderHeader *pSVar3;
  
  uVar2 = ((CFileChunker *)(pChunk))->CFileChunker::GetChunkContext(nChunk);
  if (uVar2 == 0x4447434f) {
    uVar1 = ((CFileChunker *)(pChunk))->CFileChunker::GetChunkVersion(nChunk);
    if (uVar1 == '\x02') {
      pSVar3 = (SOccluderHeader *)(((CFileChunker *)(pChunk))->CFileChunker::GetChunkData(nChunk));
      this->m_pHeader = pSVar3;
      uVar2 = pSVar3->nNumOccluders;
      this->m_pOccluders = (OCCLUDER *)(pSVar3 + 1);
      this->m_nNumOccluders = uVar2;
      this->m_pHeader = (SOccluderHeader *)0x0;
    }
    else if (uVar1 == '\x03') {
      pSVar3 = (SOccluderHeader *)(((CFileChunker *)(pChunk))->CFileChunker::GetChunkData(nChunk));
      this->m_pHeader = pSVar3;
      uVar2 = pSVar3->nNumOccluders;
      this->m_pOccluders = (OCCLUDER *)(pSVar3 + 1);
      this->m_nNumOccluders = uVar2;
    }
  }
  return;
}

// 0x2c5860 COccluderModule::UnRegisterData
void COccluderModule::UnRegisterData() {
  this->m_pOccluders = nullptr;
  this->m_nNumOccluders = 0;
  this->m_pHeader = nullptr;
  return;
}

// 0x2c5870 COccluderModule::GetChunkID
uint32 COccluderModule::GetChunkID() {
  return 0x4447434f;
}

// 0x2c5880 COccluderModule::AreYouDoneYet
bool COccluderModule::AreYouDoneYet() {
  return true;
}

// 0x3cafa8 COccluderModule::~COccluderModule
COccluderModule::~COccluderModule() {

  return;
}

