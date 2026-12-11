// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Overlays/COverheadMap.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Overlays/COverheadMap.h
#include "dpl.h"

// 0x3acc30 COverheadMap::~COverheadMap
COverheadMap::~COverheadMap() {
	// empty in original: only resets the base vtable pointers; delete is done by C++.
}
