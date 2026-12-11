// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Sfx/sfxExhaustSmoke.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Sfx/sfxExhaustSmoke.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3aefa0 CSfxExhaustSmoke::GetActiveParticleNumber
unsigned int CSfxExhaustSmoke::GetActiveParticleNumber() {
  return this->m_Smoke->m_uiParticlesCurrentNumber;
}

