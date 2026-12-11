// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Hamster/02.28_D4/Hamster/Interfaces/ITime.h
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/Interfaces/ITime.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3bdfd8 CGameTime::Reset
void CGameTime::Reset() {
  this->m_nGameFrame = 0;
  this->m_fStepFraction = 0.0f;
  return;
}

