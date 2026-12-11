// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Data/ProjectedMeshes/ProjectedMeshData.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/ProjectedMeshes/ProjectedMeshData.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x39bd78 ProjectedMeshDataModule::~ProjectedMeshDataModule
ProjectedMeshDataModule::~ProjectedMeshDataModule() {
	// empty in original (behaviourally)
	// PS2: only the vtable pointer store and the deleting-destructor `__in_chrg & 1 -> delete` (C++ delete does it).
}

// 0x39bdc8 ProjectedMeshDataModule::AreYouDoneYet
bool ProjectedMeshDataModule::AreYouDoneYet() {
  return true;
}

// 0x39bdd0 ProjectedMeshDataModule::GetChunkID
uint32_t ProjectedMeshDataModule::GetChunkID() {
  return 0x544a5250;
}

// 0x39c0c0 ProjectedMeshDataManager::~ProjectedMeshDataManager
ProjectedMeshDataManager::~ProjectedMeshDataManager() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;
	// size_t size;
	// empty in original (behaviourally)
	// PS2: a count-down loop over m_module destroying trivially-destructible elements (no observable
	// effect), the vtable pointer store, and delete (C++'s job).
}

