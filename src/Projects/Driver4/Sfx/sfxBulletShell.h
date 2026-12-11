// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Sfx/sfxBulletShell.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Sfx/sfxBulletShell.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3aefc0 CSfxBulletShell::GetActiveParticleNumber
unsigned int CSfxBulletShell::GetActiveParticleNumber() {
  return this->m_Shells->m_uiParticlesCurrentNumber;
}

