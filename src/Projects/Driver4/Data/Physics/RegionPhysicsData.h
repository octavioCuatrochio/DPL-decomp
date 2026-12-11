// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Data/Physics/RegionPhysicsData.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/Physics/RegionPhysicsData.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x398f60 RegionPhysicsDataModule::~RegionPhysicsDataModule
RegionPhysicsDataModule::~RegionPhysicsDataModule() {
	// empty in original (behaviourally)
	// PS2: only the vtable pointer store and the deleting-destructor `__in_chrg & 1 -> delete` (C++ delete does it).
}

// 0x398fa8 RegionPhysicsDataModule::AreYouDoneYet
bool RegionPhysicsDataModule::AreYouDoneYet() {
  return true;
}

// 0x398fb0 RegionPhysicsDataModule::GetChunkID
uint32_t RegionPhysicsDataModule::GetChunkID() {
  return 0x21524e4a;
}

// 0x3992c8 RegionPhysicsDataManager::~RegionPhysicsDataManager
RegionPhysicsDataManager::~RegionPhysicsDataManager() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
	// int __in_chrg;
	// empty in original (behaviourally)
	// PS2: vtable pointer stores, plus two count-down loops over m_observers (0x48) and m_module (0x3c)
	// that destroy trivially-destructible elements (no observable effect); delete is C++'s job.
}

