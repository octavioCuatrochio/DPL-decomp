// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Data/Sound/CSpooledVehicleSoundManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/Sound/CSpooledVehicleSoundManager.cpp
#include "dpl.h"

// 0x163ee8 CSpooledVehicleSoundManager::CreateModule
struct CAutoPtr_IChunkDataModule_int_ CSpooledVehicleSoundManager::CreateModule() {
	struct CAutoPtr_IChunkDataModule_int_ result;
	result.m_pPointer = (struct IChunkDataModule *)hamster__CreateObject(EFactoryType_SpooledVehicleSoundModule);
	hamster__GetFactoryName(EFactoryType_SpooledVehicleSoundModule);
	return result;
}

// 0x163f20 CSpooledVehicleSoundManager::DeleteModule
void CSpooledVehicleSoundManager::DeleteModule(struct CAutoPtr_IChunkDataModule_int_ &piModule) {
	struct void_hamster__SHamsterDelete d;
	d(piModule.m_pPointer);
}

// 0x39b968 CSpooledVehicleSoundManager::~CSpooledVehicleSoundManager
CSpooledVehicleSoundManager::~CSpooledVehicleSoundManager() {
	// empty in original (only the vtable reset and optional delete, done by C++)
}
