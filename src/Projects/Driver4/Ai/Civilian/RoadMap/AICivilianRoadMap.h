// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Ai/Civilian/RoadMap/AICivilianRoadMap.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/Civilian/RoadMap/AICivilianRoadMap.h
#include "dpl.h"

// 0x38ce30 AICivilianRoadMapClass::~AICivilianRoadMapClass
AICivilianRoadMapClass::~AICivilianRoadMapClass() {
	// empty in original: the PS2 code only walks m_blockageList (element destructors are trivial,
	// no side effects), resets the vtable to the base interface and frees `this` when
	// (__in_chrg & 1) -- both of which the C++ compiler emits for this destructor.
}
