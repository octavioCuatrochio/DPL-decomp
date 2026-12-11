// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Simulation/Audio/ObjectSound.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Audio/ObjectSound.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x21fa48 CObjectSound::CObjectSound
CObjectSound::CObjectSound() {
  (this->m_piChannel).m_pPointer = nullptr;
}

// 0x21fa58 CObjectSound::~CObjectSound
CObjectSound::~CObjectSound() {
  CSoundChannel *this_00;
  
  this_00 = (this->m_piChannel).m_pPointer;
  if (this_00 != nullptr) {
    this_00->Release();
  }
  return;
}

// 0x21fab0 CObjectSound::Stop
void CObjectSound::Stop() {
  CSoundChannel *this_00;
  
  this_00 = (this->m_piChannel).m_pPointer;
  if (this_00 != nullptr) {
    this_00->Release();
    (this->m_piChannel).m_pPointer = nullptr;
  }
  return;
}

