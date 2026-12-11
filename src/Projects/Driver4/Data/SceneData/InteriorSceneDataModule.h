// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Data/SceneData/InteriorSceneDataModule.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/SceneData/InteriorSceneDataModule.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x39b5f8 InteriorSceneDataModule::~InteriorSceneDataModule
InteriorSceneDataModule::~InteriorSceneDataModule() {
	// empty in original (behaviourally)
	// PS2: only the vtable pointer store and the deleting-destructor `__in_chrg & 1 -> delete` (C++ delete does it).
}

// 0x39b638 InteriorSceneDataModule::AreYouDoneYet
bool InteriorSceneDataModule::AreYouDoneYet() {
  return true;
}

// 0x39b640 InteriorSceneDataModule::GetChunkID
uint32_t InteriorSceneDataModule::GetChunkID() {
  return 0x54445249;
}

