// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Hamster/02.28_D4/Hamster/Random/hamsterRandom.h
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/Random/hamsterRandom.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x38bac0 HamsterRandomClass::seed
void HamsterRandomClass::seed(int seed) {
	// locals in the PS2 build (incl. inlined callees):
	// int i;
  HamsterRandomClass *pHVar1;
  uint uVar2;
  int iVar3;
  
  uVar2 = seed | 1;
  this->m_index = 0;
  iVar3 = 0x10;
  pHVar1 = this;
  do {
    pHVar1 = (HamsterRandomClass *)pHVar1->m_state;
    *(uint *)pHVar1 = uVar2;
    iVar3 = iVar3 + -1;
    uVar2 = uVar2 * 0x1e0f3 + 0x23ec4e;
  } while (-1 < iVar3);
  iVar3 = 0x13;
  do {
    iVar3 = iVar3 + -1;
    this->asInt32();
  } while (-1 < iVar3);
  return;
}

// 0x38bb48 HamsterRandomClass::asInt32
int32 HamsterRandomClass::asInt32() {
  int iVar1;
  
  iVar1 = 0x10;
  if (this->m_index != 0) {
    iVar1 = this->m_index + -1;
  }
  this->m_index = iVar1;
  this->m_state[iVar1] = this->m_state[iVar1] + this->m_state[(iVar1 + 5) % 0x11];
  return this->m_state[this->m_index];
}

