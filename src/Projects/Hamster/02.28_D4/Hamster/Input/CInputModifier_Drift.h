// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Hamster/02.28_D4/Hamster/Input/CInputModifier_Drift.h
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/Input/CInputModifier_Drift.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3c3d10 CInputModifier_Drift<NHamsterInput::CStick>::CInputModifier_Drift
CInputModifier_Drift_NHamsterInput__CStick_::CInputModifier_Drift_NHamsterInput__CStick_(struct NHamsterInput__CStick &input, float abs_increase_drift_factor, float abs_decrease_drift_factor) {
  float fValue;
  GAMEPAD_ID ePadID;
  
  ePadID = input.m_ePadID;
  fValue = input.m_fValue;
  (this->m_input).m_eStick = input.m_eStick;
  (this->m_input).m_ePadID = ePadID;
  (this->m_input).m_fValue = fValue;
  this->m_abs_increase_factor = abs_increase_drift_factor;
  this->m_abs_decrease_factor = abs_decrease_drift_factor;
  this->m_return = input.m_fValue;
}

// 0x3c3da0 CInputModifier_Drift<CInputModifier_TwoButtonsToStick<NHamsterInput::CButton, NHamsterInput::CButton> >::CInputModifier_Drift
CInputModifier_Drift_CInputModifier_TwoButtonsToStick_NHamsterInput__CButton__NHamsterInput__CButton___::CInputModifier_Drift_CInputModifier_TwoButtonsToStick_NHamsterInput__CButton__NHamsterInput__CButton___(struct CInputModifier_TwoButtonsToStick_NHamsterInput__CButton_NHamsterInput__CButton_ &input, float abs_increase_drift_factor, float abs_decrease_drift_factor) {
  float fValue;
  GAMEPAD_ID GVar2;
  GAMEPAD_ID GVar3;
  float fVar4;
  uint64_t uVar5;
  
  GVar2 = (input.m_minus).m_ePadID;
  uVar5 = *(uint64_t *)&(input.m_minus).m_fValue;
  GVar3 = (input.m_plus).m_ePadID;
  fVar4 = (input.m_plus).m_fValue;
  fValue = input.m_fValue;
  (this->m_input).m_minus.m_eButton = (input.m_minus).m_eButton;
  (this->m_input).m_minus.m_ePadID = GVar2;
  *(uint64_t *)&(this->m_input).m_minus.m_fValue = uVar5;
  (this->m_input).m_plus.m_ePadID = GVar3;
  (this->m_input).m_plus.m_fValue = fVar4;
  (this->m_input).m_fValue = fValue;
  this->m_abs_increase_factor = abs_increase_drift_factor;
  this->m_abs_decrease_factor = abs_decrease_drift_factor;
  this->m_return = input.m_fValue;
}

// 0x3c3e48 CInputModifier_Drift<CInputModifier_Either<CInputModifier_TwoButtonsToStick<NHamsterInput::CButton, NHamsterInput::CButton>, NHamsterInput::CStick> >::CInputModifier_Drift
CInputModifier_Drift_CInputModifier_Either_CInputModifier_TwoButtonsToStick_NHamsterInput__CButton__NHamsterInput__CButton___NHamsterInput__CStick___::CInputModifier_Drift_CInputModifier_Either_CInputModifier_TwoButtonsToStick_NHamsterInput__CButton__NHamsterInput__CButton___NHamsterInput__CStick___(struct CInputModifier_Either_CInputModifier_TwoButtonsToStick_NHamsterInput__CButton_NHamsterInput__CButton__NHamsterInput__CStick_ &input, float abs_increase_drift_factor, float abs_decrease_drift_factor) {
	// locals in the PS2 build (incl. inlined callees):
	// float fSecond;
	// float fFirst;
	// float &__b;
  bool bVar1;
  GAMEPAD_ID GVar2;
  GAMEPAD_ID GVar3;
  float *__b;
  uint64_t uVar5;
  uint64_t uVar6;
  float fVar7;
  float fFirst;
  float fSecond;
  
  GVar2 = (input.m_first).m_minus.m_ePadID;
  uVar5 = *(uint64_t *)&(input.m_first).m_minus.m_fValue;
  GVar3 = (input.m_first).m_plus.m_ePadID;
  fVar7 = (input.m_first).m_plus.m_fValue;
  uVar6 = *(uint64_t *)&(input.m_first).m_fValue;
  (this->m_input).m_first.m_minus.m_eButton = (input.m_first).m_minus.m_eButton;
  (this->m_input).m_first.m_minus.m_ePadID = GVar2;
  *(uint64_t *)&(this->m_input).m_first.m_minus.m_fValue = uVar5;
  (this->m_input).m_first.m_plus.m_ePadID = GVar3;
  (this->m_input).m_first.m_plus.m_fValue = fVar7;
  *(uint64_t *)&(this->m_input).m_first.m_fValue = uVar6;
  fVar7 = (input.m_second).m_fValue;
  __b = &fFirst;
  (this->m_input).m_second.m_ePadID = (input.m_second).m_ePadID;
  (this->m_input).m_second.m_fValue = fVar7;
  this->m_abs_increase_factor = abs_increase_drift_factor;
  this->m_abs_decrease_factor = abs_decrease_drift_factor;
  fFirst = (input.m_first).m_fValue;
  fSecond = (input.m_second).m_fValue;
  if (fFirst <= 0.0f == 0.0f < fSecond) {
    fVar7 = fFirst + fSecond;
  }
  else {
    if (0.0f < fFirst) {
      bVar1 = fFirst < fSecond;
    }
    else {
      bVar1 = fSecond < fFirst;
    }
    if (bVar1) {
      __b = &fSecond;
    }
    fVar7 = *__b;
  }
  this->m_return = fVar7;
}

// 0x3c3f78 CInputModifier_Drift<CInputModifier_Either<CInputModifier_TwoButtonsToStick<NHamsterInput::CButton, NHamsterInput::CButton>, NHamsterInput::CStick> >::Step
void CInputModifier_Drift_CInputModifier_Either_CInputModifier_TwoButtonsToStick_NHamsterInput__CButton__NHamsterInput__CButton___NHamsterInput__CStick___::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// float input;
	// float fSecond;
	// float fFirst;
	// float &__b;
  bool bVar1;
  float *__b;
  float fVar3;
  float fVar4;
  float fFirst;
  float fSecond;
  
  __b = &fFirst;
  (((NHamsterInput__CButton *)this))->NHamsterInput__CButton::Step();
  ((NHamsterInput__CButton *)(&(this->m_input).m_first.m_plus))->Step();
  (this->m_input).m_first.m_fValue =
       (this->m_input).m_first.m_plus.m_fValue - (this->m_input).m_first.m_minus.m_fValue;
  ((NHamsterInput__CStick *)(&(this->m_input).m_second))->Step();
  fFirst = (this->m_input).m_first.m_fValue;
  fSecond = (this->m_input).m_second.m_fValue;
  if (fFirst <= 0.0f == 0.0f < fSecond) {
    fVar3 = fFirst + fSecond;
  }
  else {
    if (0.0f < fFirst) {
      bVar1 = fFirst < fSecond;
    }
    else {
      bVar1 = fSecond < fFirst;
    }
    if (bVar1) {
      __b = &fSecond;
    }
    fVar3 = *__b;
  }
  fVar4 = this->m_return;
  if (fVar4 == 0.0f) {
    fVar4 = this->m_return;
  }
  else {
    if (fVar4 <= fVar3 != 0.0f < fVar4) {
      fVar4 = fVar4 + (fVar3 - fVar4) * this->m_abs_decrease_factor;
      goto LAB_003c40ac;
    }
    fVar4 = this->m_return;
  }
  fVar4 = fVar4 + (fVar3 - fVar4) * this->m_abs_increase_factor;
LAB_003c40ac:
  this->m_return = fVar4;
  fVar4 = this->m_return - fVar3;
  if ((fVar4 < 0.01f) && (-0.01f < fVar4)) {
    this->m_return = fVar3;
  }
  return;
}

// 0x3c4108 CInputModifier_Drift<CInputModifier_TwoButtonsToStick<NHamsterInput::CButton, NHamsterInput::CButton> >::Step
void CInputModifier_Drift_CInputModifier_TwoButtonsToStick_NHamsterInput__CButton__NHamsterInput__CButton___::Step() {
  float fVar1;
  float fVar2;
  
  (((NHamsterInput__CButton *)this))->NHamsterInput__CButton::Step();
  ((NHamsterInput__CButton *)(&(this->m_input).m_plus))->Step();
  fVar2 = this->m_return;
  fVar1 = (this->m_input).m_plus.m_fValue - (this->m_input).m_minus.m_fValue;
  (this->m_input).m_fValue = fVar1;
  if (fVar2 == 0.0f) {
    fVar2 = this->m_return;
  }
  else {
    if (fVar2 <= fVar1 != 0.0f < fVar2) {
      fVar2 = fVar2 + (fVar1 - fVar2) * this->m_abs_decrease_factor;
      goto LAB_003c41a8;
    }
    fVar2 = this->m_return;
  }
  fVar2 = fVar2 + (fVar1 - fVar2) * this->m_abs_increase_factor;
LAB_003c41a8:
  this->m_return = fVar2;
  fVar2 = this->m_return - fVar1;
  if ((fVar2 < 0.01f) && (-0.01f < fVar2)) {
    this->m_return = fVar1;
  }
  return;
}

