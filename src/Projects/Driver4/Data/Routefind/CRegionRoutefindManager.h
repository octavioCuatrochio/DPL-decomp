// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Data/Routefind/CRegionRoutefindManager.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/Routefind/CRegionRoutefindManager.h
#include "dpl.h"

// 0x39a088 CRegionRoutefindManager::~CRegionRoutefindManager
CRegionRoutefindManager::~CRegionRoutefindManager() {
	// empty in original: the PS2 code only destroys the RegionMapData[10] members (backwards, with
	// __in_chrg 0), then resets the vtable and frees `this` when (__in_chrg & 1). C++ emits all of
	// that for the implicit member array and a virtual destructor.
}
