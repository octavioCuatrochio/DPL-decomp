// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Sfx/sfxLeaves.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Sfx/sfxLeaves.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3aefd0 CSfxLeaves::GetActiveParticleNumber
unsigned int CSfxLeaves::GetActiveParticleNumber() {
  return this->m_pDust->m_uiParticlesCurrentNumber;
}

