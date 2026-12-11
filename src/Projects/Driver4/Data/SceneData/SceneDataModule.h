// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Data/SceneData/SceneDataModule.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/SceneData/SceneDataModule.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x39b8e8 SceneDataModule::~SceneDataModule
SceneDataModule::~SceneDataModule() {
	// empty in original (behaviourally)
	// PS2: only the vtable pointer store and the deleting-destructor `__in_chrg & 1 -> delete` (C++ delete does it).
}

// 0x39b920 SceneDataModule::AreYouDoneYet
bool SceneDataModule::AreYouDoneYet() {
  return true;
}

// 0x39b928 SceneDataModule::GetChunkID
uint32_t SceneDataModule::GetChunkID() {
  return 0x444e4353;
}

