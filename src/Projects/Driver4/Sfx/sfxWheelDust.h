// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Sfx/sfxWheelDust.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Sfx/sfxWheelDust.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3aef78 CSfxWheelDust::GetActiveParticleNumber
unsigned int CSfxWheelDust::GetActiveParticleNumber() {
  return this->m_Dust->m_uiParticlesCurrentNumber + this->m_Mud->m_uiParticlesCurrentNumber +
         this->m_Grass->m_uiParticlesCurrentNumber;
}

