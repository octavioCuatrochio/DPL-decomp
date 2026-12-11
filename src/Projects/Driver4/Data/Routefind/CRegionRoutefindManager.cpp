// STATUS: PORTED
// note (regression 2026-12-11): DeleteModule FAILs only on the singleton deleter-list global (create_node...node.next): PS2 first-use guard is a random global in the test, the port guard a function static (see singleton.hpp)
// bucket: auto   PS2 file: Projects/Driver4/Data/Routefind/CRegionRoutefindManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/Routefind/CRegionRoutefindManager.cpp
#include "dpl.h"

// 0x15f3b0 CRegionRoutefindManager::CreateModule
struct CAutoPtr_IChunkDataModule_int_ CRegionRoutefindManager::CreateModule() {
	struct CAutoPtr_IChunkDataModule_int_ result;
	result.m_pPointer = (struct IChunkDataModule *)hamster__CreateObject(EFactoryType_RegionRoutefindModule);
	hamster__GetFactoryName(EFactoryType_RegionRoutefindModule);
	return result;
}

// 0x15f3e8 CRegionRoutefindManager::DeleteModule
void CRegionRoutefindManager::DeleteModule(struct CAutoPtr_IChunkDataModule_int_ &piRegister) {
	struct void_hamster__SHamsterDelete d;
	d(piRegister.m_pPointer);
}

// 0x15f410 CRegionRoutefindManager::LoadRoutefindMaps
void CRegionRoutefindManager::LoadRoutefindMaps(struct SRoutefindData *SRoutefindDataPointer) {
	// Highest free map slot; slot 0 if none is free.
	int arrayIndex = 10;
	while (arrayIndex > 0) {
		arrayIndex--;
		if (RegionMapData[arrayIndex].pPOD_m == nullptr) {
			break;
		}
	}
	RegionMapData[arrayIndex].setPOD(&SRoutefindDataPointer->CellMap);
	RegionMapData[arrayIndex].regionIndex_m = SRoutefindDataPointer->RegionIndex;
	RegionMapData[arrayIndex].regionPositionXCoord_m = SRoutefindDataPointer->RegionPositionXCoord;
	RegionMapData[arrayIndex].regionPositionZCoord_m = SRoutefindDataPointer->RegionPositionZCoord;
}

// 0x15f4b8 CRegionRoutefindManager::RemoveRoutefindMaps
void CRegionRoutefindManager::RemoveRoutefindMaps(struct SRoutefindData *SRoutefindDataPointer) {
	for (int arrayIndex = 9; arrayIndex >= 0; arrayIndex--) {
		if (RegionMapData[arrayIndex].pPOD_m == &SRoutefindDataPointer->CellMap) {
			RegionMapData[arrayIndex].setPOD(nullptr);
			return;
		}
	}
}

// 0x15f520 CRegionRoutefindManager::GetMaplistPointer
struct CompressedMap *CRegionRoutefindManager::GetMaplistPointer() {
	return RegionMapData;
}
