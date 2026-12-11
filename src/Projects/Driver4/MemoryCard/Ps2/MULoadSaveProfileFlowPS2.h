// STATUS: PORTED
// bucket: platform   PS2 file: Projects/Driver4/MemoryCard/Ps2/MULoadSaveProfileFlowPS2.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/MemoryCard/Ps2/MULoadSaveProfileFlowPS2.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3ab138 CMULoadSaveProfileFlow::~CMULoadSaveProfileFlow
CMULoadSaveProfileFlow::~CMULoadSaveProfileFlow() {
	// empty in original (behaviourally)
	// PS2: only the three vtable pointer stores and `__in_chrg & 1 -> delete` (C++ delete does it).
}

// 0x3ab170 CMULoadSaveProfileFlow::WasDataLoaded
bool CMULoadSaveProfileFlow::WasDataLoaded() {
  return this->m_bDataWasLoaded;
}

