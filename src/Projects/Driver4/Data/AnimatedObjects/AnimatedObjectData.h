// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Data/AnimatedObjects/AnimatedObjectData.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/AnimatedObjects/AnimatedObjectData.h
#include "dpl.h"

// 0x39aa60 AnimatedObjectDataModule::~AnimatedObjectDataModule
AnimatedObjectDataModule::~AnimatedObjectDataModule() {
	// empty in original (only the vtable reset and optional delete, done by C++)
}

// 0x39aa90 AnimatedObjectDataModule::AreYouDoneYet
bool AnimatedObjectDataModule::AreYouDoneYet() {
	return true;
}

// 0x39aa98 AnimatedObjectDataModule::GetChunkID
uint32_t AnimatedObjectDataModule::GetChunkID() {
	return 0x444f4e41;
}

// 0x39ad90 AnimatedObjectDataManager::~AnimatedObjectDataManager
AnimatedObjectDataManager::~AnimatedObjectDataManager() {
	// empty in original: only inlined member destructors (vtable resets and element loops with no effect).
}
