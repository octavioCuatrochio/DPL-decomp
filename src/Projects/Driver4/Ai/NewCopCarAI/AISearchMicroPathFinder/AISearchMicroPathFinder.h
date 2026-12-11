// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Ai/NewCopCarAI/AISearchMicroPathFinder/AISearchMicroPathFinder.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/NewCopCarAI/AISearchMicroPathFinder/AISearchMicroPathFinder.h
#include "dpl.h"

// 0x38f3b0 AISearchMicroPathFinderClass::~AISearchMicroPathFinderClass
AISearchMicroPathFinderClass::~AISearchMicroPathFinderClass() {
	// empty in original: the PS2 code only runs the (trivial) element-destruction loop of
	// m_NearestCivTemporaryBlockages and frees `this` when (__in_chrg & 1); C++ handles both.
}
