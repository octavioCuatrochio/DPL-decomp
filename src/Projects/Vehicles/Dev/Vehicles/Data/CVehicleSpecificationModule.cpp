// STATUS: PORTED intended: PC sizes (RegisterData appends to a pointer array in raw bytes: m_pNext steps 8 bytes on PC, 4 on PS2)
// bucket: auto   PS2 file: Projects/Vehicles/Dev/Vehicles/Data/CVehicleSpecificationModule.cpp
// Bodies: python3 -I tools/agent.py body Projects/Vehicles/Dev/Vehicles/Data/CVehicleSpecificationModule.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2cc8f0 {anonymous}::CVehicleSpecificationModule::RegisterData
void _anonymous___CVehicleSpecificationModule::RegisterData(struct CFileChunker *pFileChunker, uint32 nChunk) {
	// locals in the PS2 build (incl. inlined callees):
	// void *pData;
  SOldVehicleHierarchyHeader **ppSVar1;
  SOldVehicleHierarchyHeader *pSVar2;
  
  pSVar2 = (SOldVehicleHierarchyHeader *)(((CFileChunker *)(pFileChunker))->CFileChunker::GetChunkData(nChunk));
  ppSVar1 = (this->m_vehicleData).m_pNext;
  *ppSVar1 = pSVar2;
  (this->m_vehicleData).m_pNext = ppSVar1 + 1;
  ((CVehicleSpecificationManager_Proper *)(_7hamster_g_aSingletons[0xc1]))->AddVehicleType(pSVar2);
  return;
}

// 0x2cc950 {anonymous}::CVehicleSpecificationModule::RegisterData
void _anonymous___CVehicleSpecificationModule::RegisterData(uint32 nContainerId, struct CFileChunker *pFileChunker, uint32 nChunk) {
	// locals in the PS2 build (incl. inlined callees):
	// void *pData;
  SOldVehicleHierarchyHeader **ppSVar1;
  SOldVehicleHierarchyHeader *pSVar2;
  
  pSVar2 = (SOldVehicleHierarchyHeader *)(((CFileChunker *)(pFileChunker))->CFileChunker::GetChunkData(nChunk));
  ppSVar1 = (this->m_vehicleData).m_pNext;
  *ppSVar1 = pSVar2;
  (this->m_vehicleData).m_pNext = ppSVar1 + 1;
  ((CVehicleSpecificationManager_Proper *)(_7hamster_g_aSingletons[0xc1]))->AddVehicleType(pSVar2, nContainerId);
  return;
}

// 0x2cc9c0 {anonymous}::CVehicleSpecificationModule::UnRegisterData
void _anonymous___CVehicleSpecificationModule::UnRegisterData() {
  ((CVehicleSpecificationManager_Proper *)(_7hamster_g_aSingletons[ESingletonType_VehicleSpecificationManager]))->RemoveVehicleType((this->m_vehicleData).m_pNext[-1]);
  (this->m_vehicleData).m_pNext = (this->m_vehicleData).m_pNext + -1;
  return;
}

// 0x2cca10 {anonymous}::CVehicleSpecificationModule::AreYouDoneYet
bool _anonymous___CVehicleSpecificationModule::AreYouDoneYet() {
  return true;
}

// 0x2cca18 {anonymous}::CVehicleSpecificationModule::GetChunkID
uint32 _anonymous___CVehicleSpecificationModule::GetChunkID() {
  return 0x48565055;
}

// 0x3d04a8 {anonymous}::CVehicleSpecificationModule::~CVehicleSpecificationModule
_anonymous___CVehicleSpecificationModule::~_anonymous___CVehicleSpecificationModule() {


  return;
}

