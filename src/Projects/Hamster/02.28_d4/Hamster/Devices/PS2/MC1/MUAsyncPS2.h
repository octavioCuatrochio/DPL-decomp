// STATUS: PORTED
// bucket: platform   PS2 file: Projects/Hamster/02.28_d4/Hamster/Devices/PS2/MC1/MUAsyncPS2.h
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Devices/PS2/MC1/MUAsyncPS2.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3c7028 CMUAsynchronous::IsBusy
bool CMUAsynchronous::IsBusy() {
  return (this->m_cmd).command != MU_CMD_None;
}

