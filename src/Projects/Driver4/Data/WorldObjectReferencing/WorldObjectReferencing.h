// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Data/WorldObjectReferencing/WorldObjectReferencing.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/WorldObjectReferencing/WorldObjectReferencing.h
#include "dpl.h"

// 0x39c1e8 CWorldObjectReferencing::~CWorldObjectReferencing
CWorldObjectReferencing::~CWorldObjectReferencing() {
	// empty in original: the PS2 code only resets the two base vtable pointers and frees `this`
	// when (__in_chrg & 1); C++ emits both for the base destructors and a virtual destructor.
}

// 0x39c230 CWorldObjectReferencing::AreYouDoneYet
bool CWorldObjectReferencing::AreYouDoneYet() {
	return true;
}

// 0x39c238 CWorldObjectReferencing::GetChunkID
uint32_t CWorldObjectReferencing::GetChunkID() {
	return 0x4d524f57;
}
