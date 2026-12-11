// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/LifeSystemRandom.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/LifeSystemRandom.cpp
#include "dpl.h"

// 0x18d4c8 CLifeSystemRandom::~CLifeSystemRandom
CLifeSystemRandom::~CLifeSystemRandom() {
	// empty in original (only the optional delete, done by C++)
}

// 0x18d4f0 CLifeSystemRandom::Initialise
struct CLifeSystemRandom *CLifeSystemRandom::Initialise() {
	return this;
}
