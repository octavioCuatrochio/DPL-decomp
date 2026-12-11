// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Hamster/02.28_D4/Hamster/Interfaces/IGetPosition.h
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/Interfaces/IGetPosition.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x38b770 IGetPosition::GetPosition
struct MAv4 IGetPosition::GetPosition(EGetPositionFeature unused0) {
  MAv4 MVar1;
  
  MVar1 = (this)->GetPosition();
  return AP_VEC<MAv4>(MVar1.m_Vector);
}

