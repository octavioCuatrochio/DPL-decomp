// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Sfx/sfxWheelSmoke.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Sfx/sfxWheelSmoke.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3aef68 CSfxWheelSmoke::GetActiveParticleNumber
unsigned int CSfxWheelSmoke::GetActiveParticleNumber() {
  return this->m_Wheel->m_uiParticlesCurrentNumber;
}

