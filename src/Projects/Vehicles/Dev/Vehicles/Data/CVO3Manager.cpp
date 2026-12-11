// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Vehicles/Dev/Vehicles/Data/CVO3Manager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Vehicles/Dev/Vehicles/Data/CVO3Manager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2cb620 CVO3Manager::CVO3Manager
CVO3Manager::CVO3Manager() {
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;
  
                    /* end of inlined section */
  pfVar1 = &(this->m_lModules).m_end;
  pfVar2 = &(this->m_VO3Store).m_list.m_end;
  (this->m_lModules).m_allocator.m_next_free = (fixed_list_node_pointers *)&this->m_lModules;
  (this->m_lModules).m_end.prev = pfVar1;
  this->m_eModuleType = EFactoryType_VO3Module;
  this->m_eSpoolType = ESpoolType_Vehicle;

  (this->m_VO3Store).m_list.m_allocator.m_next_free = (fixed_list_node_pointers *)&this->m_VO3Store;
  (this->m_VO3Store).m_list.m_end.prev = pfVar2;
  (this->m_lModules).m_allocator.m_num_freed = 0;
  (this->m_lModules).m_allocator.m_size = 0;
  (this->m_lModules).m_end.next = pfVar1;
  (this->m_VO3Store).m_list.m_allocator.m_num_freed = 0;
  (this->m_VO3Store).m_list.m_allocator.m_size = 0;
  (this->m_VO3Store).m_list.m_end.next = pfVar2;
}

// 0x2cb680 CVO3Manager::RemoveVO3
void CVO3Manager::RemoveVO3(void *pData) {
  if (pData == nullptr) return;
  tVehicleModelUID tuid = *(tVehicleModelUID *)pData;
  auto erc = m_VO3Store.equal_range__c(tuid);
  if (erc.first.debug.ptr == erc.second.debug.ptr) return;
  void *&stored = m_VO3Store.operator[](tuid);
  if (pData != stored) return;
  auto er = m_VO3Store.equal_range(tuid);
  if (er.first.debug.ptr == er.second.debug.ptr) return;
  // the inlined erase: unlink the node, push it on the allocator's free list
  fixed_list_node_pointers *node = er.first.debug.ptr;
  fixed_list_node_pointers *prev = node->prev;
  fixed_list_node_pointers *next = node->next;
  prev->next = next;
  next->prev = prev;
  node->prev = m_VO3Store.m_list.m_allocator.m_next_free;
  m_VO3Store.m_list.m_allocator.m_next_free = node;
  m_VO3Store.m_list.m_allocator.m_num_freed = m_VO3Store.m_list.m_allocator.m_num_freed + 1;
  m_VO3Store.m_list.m_allocator.m_size = m_VO3Store.m_list.m_allocator.m_size - 1;
}

// 0x2cbe88 CVO3Module::RegisterData
void CVO3Module::RegisterData(struct CFileChunker *pFileChunker, uint32 nChunk) {
  void *pData;
  
                    /* end of inlined section */
  pData = pFileChunker->GetChunkData(nChunk);
  this->m_pData = pData;
  ((CVO3Manager *)(_7hamster_g_aSingletons[ESingletonType_VO3Manager]))->AddVO3(pData);
  return;
}

// 0x2cbec8 CVO3Module::RegisterData
void CVO3Module::RegisterData(unsigned int unused0, struct CFileChunker *pFileChunker, uint32 nChunk) {
  (this)->RegisterData(pFileChunker, nChunk);
  return;
}

// 0x2cbef8 CVO3Module::UnRegisterData
void CVO3Module::UnRegisterData() {
  ((CVO3Manager *)(_7hamster_g_aSingletons[ESingletonType_VO3Manager]))->RemoveVO3(this->m_pData);
  return;
}

// 0x2cbf20 CVO3Module::AreYouDoneYet
bool CVO3Module::AreYouDoneYet() {
  return true;
}

// 0x2cbf28 CVO3Module::GetChunkID
uint32 CVO3Module::GetChunkID() {
  return 0x44334f56;
}

// 0x2cbf38 CVO3Manager::AddVO3
void CVO3Manager::AddVO3(void *pData) {
  if (pData != nullptr) {
    tVehicleModelUID tuid = *(tVehicleModelUID *)pData;
    void *&slot = m_VO3Store.operator[](tuid);
    slot = pData;
  }
}

// 0x2cbf78 CVO3Manager::GetVO3Data
void *CVO3Manager::GetVO3Data(tVehicleModelUID tuid) {
  auto er = m_VO3Store.equal_range__c(tuid);
  if (er.first.debug.ptr == er.second.debug.ptr) return nullptr;
  void *&stored = m_VO3Store.operator[](tuid);
  return (void *)((char *)stored + 4);
}

