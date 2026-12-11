// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Data/Terrain/TerrainData.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/Terrain/TerrainData.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x399b58 TerrainDataModule::~TerrainDataModule
TerrainDataModule::~TerrainDataModule() {
	// empty in original (behaviourally)
	// PS2: only the vtable pointer store and the deleting-destructor `__in_chrg & 1 -> delete` (C++ delete does it).
}

// 0x399b90 TerrainDataModule::AreYouDoneYet
bool TerrainDataModule::AreYouDoneYet() {
  return true;
}

// 0x399b98 TerrainDataModule::GetChunkID
uint32_t TerrainDataModule::GetChunkID() {
  return 0x44545247;
}

// 0x399e80 TerrainDataManager::~TerrainDataManager
TerrainDataManager::~TerrainDataManager() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
	// int __in_chrg;
	// empty in original (behaviourally)
	// PS2: vtable pointer stores, plus two count-down loops over m_observers and m_module that destroy
	// trivially-destructible elements (no observable effect); delete is C++'s job.
}

