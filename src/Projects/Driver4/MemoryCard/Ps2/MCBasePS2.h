// STATUS: PORTED
// bucket: platform   PS2 file: Projects/Driver4/MemoryCard/Ps2/MCBasePS2.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/MemoryCard/Ps2/MCBasePS2.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3ab050 CMemoryUnitBase::~CMemoryUnitBase
CMemoryUnitBase::~CMemoryUnitBase() {
	// empty in original (behaviourally)
	// PS2: only the IInterface vtable pointer store and `__in_chrg & 1 -> delete` (C++ delete does it).
}

