// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Life/Interfaces/ILifeAtom_HasCreationData.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Interfaces/ILifeAtom_HasCreationData.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3a3228 ILifeAtom_HasCreationData::~ILifeAtom_HasCreationData
ILifeAtom_HasCreationData::~ILifeAtom_HasCreationData() {
	// empty in original (behaviourally)
	// PS2: two IInterface vtable pointer stores (both bases) and `__in_chrg & 1 -> delete` (C++ delete does it).
}

