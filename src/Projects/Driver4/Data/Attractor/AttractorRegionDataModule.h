// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Data/Attractor/AttractorRegionDataModule.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/Attractor/AttractorRegionDataModule.h
#include "dpl.h"

// 0x39b138 AttractorRegionDataModule::~AttractorRegionDataModule
AttractorRegionDataModule::~AttractorRegionDataModule() {
	// empty in original (only the vtable reset and optional delete, done by C++)
}

// 0x39b168 AttractorRegionDataModule::UnRegisterData
void AttractorRegionDataModule::UnRegisterData() {
	m_header = nullptr;
}

// 0x39b170 AttractorRegionDataModule::AreYouDoneYet
bool AttractorRegionDataModule::AreYouDoneYet() {
	return true;
}

// 0x39b178 AttractorRegionDataModule::GetChunkID
uint32 AttractorRegionDataModule::GetChunkID() {
	return 0x44525441;
}
