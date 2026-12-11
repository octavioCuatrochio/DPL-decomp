// STATUS: PORTED
// note (regression 2026-12-11): DeleteModule FAILs only on the singleton deleter-list global (create_node...node.next): the PS2 first-use guard is a random global in the test, the port guard is a function static (see singleton.hpp status); bodies are the asm one-line forwards
// bucket: auto   PS2 file: Projects/Driver4/Attractor/AttractorManager.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Attractor/AttractorManager.h
#include "dpl.h"

// 0x3986e0 AttractorSuperRegionDataManager::~AttractorSuperRegionDataManager
AttractorSuperRegionDataManager::~AttractorSuperRegionDataManager() {
	// empty in original (only the vtable reset and optional delete, done by C++)
}

// 0x398710 AttractorSuperRegionDataManager::CreateModule
struct CAutoPtr_IChunkDataModule_int_ AttractorSuperRegionDataManager::CreateModule() {
	return ((AttractorManager *)_7hamster_g_aSingletons[ESingletonType_AttractorManager])->CreateSuperRegionModule();
}

// 0x398738 AttractorSuperRegionDataManager::DeleteModule
void AttractorSuperRegionDataManager::DeleteModule(struct CAutoPtr_IChunkDataModule_int_ &piModule) {
	((AttractorManager *)_7hamster_g_aSingletons[ESingletonType_AttractorManager])->DeleteSuperRegionModule(piModule);
}

// 0x398760 AttractorRegionDataManager::~AttractorRegionDataManager
AttractorRegionDataManager::~AttractorRegionDataManager() {
	// empty in original (only the vtable reset and optional delete, done by C++)
}

// 0x398790 AttractorRegionDataManager::CreateModule
struct CAutoPtr_IChunkDataModule_int_ AttractorRegionDataManager::CreateModule() {
	return ((AttractorManager *)_7hamster_g_aSingletons[ESingletonType_AttractorManager])->CreateRegionModule();
}

// 0x3987b8 AttractorRegionDataManager::DeleteModule
void AttractorRegionDataManager::DeleteModule(struct CAutoPtr_IChunkDataModule_int_ &piModule) {
	((AttractorManager *)_7hamster_g_aSingletons[ESingletonType_AttractorManager])->DeleteRegionModule(piModule);
}
