// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Data/SceneData/SceneDataManager.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/SceneData/SceneDataManager.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x39b7e8 SceneDataReceiver::~SceneDataReceiver
SceneDataReceiver::~SceneDataReceiver() {
	// empty in original (behaviourally)
	// PS2: only the vtable pointer store and the deleting-destructor `__in_chrg & 1 -> delete` (C++ delete does it).
}

// 0x39b818 SceneDataReceiver::CreateModule
struct CAutoPtr_IChunkDataModule_int_ SceneDataReceiver::CreateModule() {
	SceneDataManager *sceneManager = (SceneDataManager *)_7hamster_g_aSingletons[0x3e];
	return sceneManager->CreateSceneDataModule();
}

// 0x39b840 SceneDataReceiver::DeleteModule
void SceneDataReceiver::DeleteModule(struct CAutoPtr_IChunkDataModule_int_ &module) {
	SceneDataManager *sceneManager = (SceneDataManager *)_7hamster_g_aSingletons[0x3e];
	sceneManager->DeleteSceneDataModule(module);
}

// 0x39b868 InteriorSceneDataReceiver::~InteriorSceneDataReceiver
InteriorSceneDataReceiver::~InteriorSceneDataReceiver() {
	// empty in original (behaviourally)
	// PS2: only the vtable pointer store and the deleting-destructor `__in_chrg & 1 -> delete` (C++ delete does it).
}

// 0x39b898 InteriorSceneDataReceiver::CreateModule
struct CAutoPtr_IChunkDataModule_int_ InteriorSceneDataReceiver::CreateModule() {
	SceneDataManager *sceneManager = (SceneDataManager *)_7hamster_g_aSingletons[0x3e];
	return sceneManager->CreateInteriorSceneDataModule();
}

// 0x39b8c0 InteriorSceneDataReceiver::DeleteModule
void InteriorSceneDataReceiver::DeleteModule(struct CAutoPtr_IChunkDataModule_int_ &module) {
	SceneDataManager *sceneManager = (SceneDataManager *)_7hamster_g_aSingletons[0x3e];
	sceneManager->DeleteInteriorSceneDataModule(module);
}

