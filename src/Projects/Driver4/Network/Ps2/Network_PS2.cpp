// STATUS: PORTED
// bucket: platform   PS2 file: Projects/Driver4/Network/Ps2/Network_PS2.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Network/Ps2/Network_PS2.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1eea90 GetPS2NetworkProfile
void GetPS2NetworkProfile() {
  // empty in original (jr $ra; nop)
}
