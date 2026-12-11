// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Data/Physics/SuperRegionPhysicsData.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/Physics/SuperRegionPhysicsData.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x399380 SuperRegionPhysicsDataModule::~SuperRegionPhysicsDataModule
SuperRegionPhysicsDataModule::~SuperRegionPhysicsDataModule() {
	// empty in original (behaviourally)
	// PS2: only the vtable pointer store and the deleting-destructor `__in_chrg & 1 -> delete` (C++ delete does it).
}

// 0x3993c8 SuperRegionPhysicsDataModule::AreYouDoneYet
bool SuperRegionPhysicsDataModule::AreYouDoneYet() {
  return true;
}

// 0x3993d0 SuperRegionPhysicsDataModule::GetChunkID
uint32_t SuperRegionPhysicsDataModule::GetChunkID() {
  return 0x4d504547;
}

// 0x3996b8 SuperRegionPhysicsDataManager::~SuperRegionPhysicsDataManager
SuperRegionPhysicsDataManager::~SuperRegionPhysicsDataManager() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
	// int __in_chrg;
	// empty in original (behaviourally)
	// PS2: vtable pointer stores, plus two count-down loops over m_observers and m_module that destroy
	// trivially-destructible elements (no observable effect); delete is C++'s job.
}

