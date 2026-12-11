// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Simulation/Audio/GameSoundCommon.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Audio/GameSoundCommon.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3b36e0 CSound3DWrapper::SoundCallback
void CSound3DWrapper::SoundCallback(ESoundCallbackCause cause, int param) {
  if (cause == CAUSE_ENDOFSAMPLE) {
    *(uint32_t *)param = 0;
  }
  return;
}

// 0x3b36f0 CSound3DWrapper::Release
void CSound3DWrapper::Release() {
  CSoundChannel *this_00;
  
  this_00 = (this->m_piChannel).m_pPointer;
  if (this_00 != nullptr) {
    this_00->Release();
    (this->m_piChannel).m_pPointer = nullptr;
  }
  return;
}

