// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Data/Instances/InstanceData.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/Instances/InstanceData.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x399770 InstanceDataModule::~InstanceDataModule
InstanceDataModule::~InstanceDataModule() {
	// empty in original (behaviourally)
	// PS2: only the vtable pointer store and the deleting-destructor `__in_chrg & 1 -> delete` (C++ delete does it).
}

// 0x3997b0 InstanceDataModule::AreYouDoneYet
bool InstanceDataModule::AreYouDoneYet() {
  return true;
}

// 0x3997b8 InstanceDataModule::GetChunkID
uint32_t InstanceDataModule::GetChunkID() {
  return 0x49424547;
}

// 0x399aa0 InstanceDataManager::~InstanceDataManager
InstanceDataManager::~InstanceDataManager() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
	// int __in_chrg;
	// empty in original (behaviourally)
	// PS2: vtable pointer stores, plus two count-down loops over m_observers (0x130) and m_module (0x3c)
	// that destroy trivially-destructible elements (no observable effect); delete is C++'s job.
}

