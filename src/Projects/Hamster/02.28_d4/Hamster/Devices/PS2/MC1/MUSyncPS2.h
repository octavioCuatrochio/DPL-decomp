// STATUS: PORTED
// bucket: platform   PS2 file: Projects/Hamster/02.28_d4/Hamster/Devices/PS2/MC1/MUSyncPS2.h
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Devices/PS2/MC1/MUSyncPS2.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3c7010 CMUSynchronous::GetResult
int CMUSynchronous::GetResult() {
  return this->m_lastRes;
}

// 0x3c7018 CMUSynchronous::IsBusy
bool CMUSynchronous::IsBusy() {
  return false;
}

