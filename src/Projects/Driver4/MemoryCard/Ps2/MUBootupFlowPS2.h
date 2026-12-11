// STATUS: PORTED
// bucket: platform   PS2 file: Projects/Driver4/MemoryCard/Ps2/MUBootupFlowPS2.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/MemoryCard/Ps2/MUBootupFlowPS2.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3ab0f8 CMUBootupFlow::~CMUBootupFlow
CMUBootupFlow::~CMUBootupFlow() {
  // empty in original (behaviourally): the PS2 only stores the three vtable pointers
  // (+0x0, +0x47c, +0x480) and does `__in_chrg & 1 -> delete`, which C++ handles.
}

// 0x3ab130 CMUBootupFlow::WasDataLoaded
bool CMUBootupFlow::WasDataLoaded() {
  return false; // PS2: move $2, $zero
}

