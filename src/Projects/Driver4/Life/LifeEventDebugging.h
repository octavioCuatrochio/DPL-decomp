// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Life/LifeEventDebugging.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/LifeEventDebugging.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x39c5a8 SLifeEventDebugging::Reset
void SLifeEventDebugging::Reset() {
  this->buffer[0] = '\0';
  this->p = this->buffer;
  return;
}

