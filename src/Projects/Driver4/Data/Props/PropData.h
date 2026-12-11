// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Data/Props/PropData.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/Props/PropData.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x39a240 PropDataModule::~PropDataModule
PropDataModule::~PropDataModule() {
	// empty in original (behaviourally)
	// PS2: only the vtable pointer store and the deleting-destructor `__in_chrg & 1 -> delete` (C++ delete does it).
}

// 0x39a270 PropDataModule::AreYouDoneYet
bool PropDataModule::AreYouDoneYet() {
  return true;
}

// 0x39a278 PropDataModule::GetChunkID
uint32_t PropDataModule::GetChunkID() {
  return 0x504f5250;
}

// 0x39a570 PropDataManager::~PropDataManager
PropDataManager::~PropDataManager() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
	// int __in_chrg;
	// empty in original (behaviourally)
	// PS2: vtable pointer stores, plus two count-down loops over m_observers and m_module that destroy
	// trivially-destructible elements (no observable effect); delete is C++'s job.
}

