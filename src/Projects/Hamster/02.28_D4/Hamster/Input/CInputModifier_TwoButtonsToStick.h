// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Hamster/02.28_D4/Hamster/Input/CInputModifier_TwoButtonsToStick.h
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/Input/CInputModifier_TwoButtonsToStick.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3c3d60 CInputModifier_TwoButtonsToStick<NHamsterInput::CButton, NHamsterInput::CButton> InputModifier_TwoButtonsToStick<NHamsterInput::CButton, NHamsterInput::CButton>
struct CInputModifier_TwoButtonsToStick_NHamsterInput__CButton_NHamsterInput__CButton_ CInputModifier_TwoButtonsToStick_NHamsterInput__CButton__NHamsterInput__CButton__InputModifier_TwoButtonsToStick_NHamsterInput__CButton__NHamsterInput__CButton_(struct NHamsterInput__CButton &minus, struct NHamsterInput__CButton &plus) {
	struct CInputModifier_TwoButtonsToStick_NHamsterInput__CButton_NHamsterInput__CButton_ __ret;
	struct CInputModifier_TwoButtonsToStick_NHamsterInput__CButton_NHamsterInput__CButton_ *__return_storage_ptr__ = &__ret;
  float fVar1;
  GAMEPAD_ID GVar2;
  
  GVar2 = minus.m_ePadID;
  fVar1 = minus.m_fValue;
  (__return_storage_ptr__->m_minus).m_eButton = minus.m_eButton;
  (__return_storage_ptr__->m_minus).m_ePadID = GVar2;
  (__return_storage_ptr__->m_minus).m_fValue = fVar1;
  GVar2 = plus.m_ePadID;
  fVar1 = plus.m_fValue;
  (__return_storage_ptr__->m_plus).m_eButton = plus.m_eButton;
  (__return_storage_ptr__->m_plus).m_ePadID = GVar2;
  (__return_storage_ptr__->m_plus).m_fValue = fVar1;
  __return_storage_ptr__->m_fValue = 0.0f;
  return __ret;
}

