// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Sfx/sfxSeaSparkles.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Sfx/sfxSeaSparkles.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3aefb0 CSfxSeaSparkles::GetActiveParticleNumber
unsigned int CSfxSeaSparkles::GetActiveParticleNumber() {
  return this->m_Sparkles->m_uiParticlesCurrentNumber;
}

