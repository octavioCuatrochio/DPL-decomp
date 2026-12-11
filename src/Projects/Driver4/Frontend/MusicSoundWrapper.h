// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Frontend/MusicSoundWrapper.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Frontend/MusicSoundWrapper.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x39c388 CMusicSoundWrapper::SoundCallback
void CMusicSoundWrapper::SoundCallback(ESoundCallbackCause cause, int param) {
  if (cause == CAUSE_ENDOFSAMPLE) {
    *(uint32_t *)param = 0;
  }
  return;
}

// 0x39c3f8 CMusicSoundWrapper::Stop
void CMusicSoundWrapper::Stop() {
  CSoundChannel *this_00;
  
  this_00 = (this->m_piChannel).m_pPointer;
  if (this_00 != nullptr) {
    this_00->Release();
    (this->m_piChannel).m_pPointer = nullptr;
  }
  return;
}

