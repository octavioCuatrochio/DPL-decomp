// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Data/Attractor/AttractorSuperRegionDataModule.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/Attractor/AttractorSuperRegionDataModule.h
#include "dpl.h"

// 0x39b2d8 AttractorSuperRegionDataModule::~AttractorSuperRegionDataModule
AttractorSuperRegionDataModule::~AttractorSuperRegionDataModule() {
	// empty in original (only the vtable reset and optional delete, done by C++)
}

// 0x39b308 AttractorSuperRegionDataModule::UnRegisterData
void AttractorSuperRegionDataModule::UnRegisterData() {
	m_header = nullptr;
}

// 0x39b310 AttractorSuperRegionDataModule::AreYouDoneYet
bool AttractorSuperRegionDataModule::AreYouDoneYet() {
	return true;
}

// 0x39b318 AttractorSuperRegionDataModule::GetChunkID
uint32 AttractorSuperRegionDataModule::GetChunkID() {
	return 0x44525341;
}
