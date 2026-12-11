// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Hamster/02.28_D4/Hamster/Input/NInput_CButton_CStick.h
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/Input/NInput_CButton_CStick.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3c3a00 NHamsterInput::CButton::Step
void NHamsterInput__CButton::Step() {
  float buttonF;
  
  buttonF = ((CGamepad *)(_7hamster_g_aSingletons[ESingletonType_Gamepad]))->GetButtonF(this->m_ePadID, this->m_eButton);
  this->m_fValue = buttonF;
  return;
}

// 0x3c3a38 NHamsterInput::CStick::Step
void NHamsterInput__CStick::Step() {
  float stickF;
  
  stickF = ((CGamepad *)(_7hamster_g_aSingletons[ESingletonType_Gamepad]))->GetStickF(this->m_ePadID, this->m_eStick);
  this->m_fValue = stickF;
  return;
}

