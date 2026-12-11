// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Hamster/02.28_D4/Hamster/Input/CInputModifier_Either.h
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/Input/CInputModifier_Either.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3c3df0 CInputModifier_Either<CInputModifier_TwoButtonsToStick<NHamsterInput::CButton, NHamsterInput::CButton>, NHamsterInput::CStick> InputModifier_Either<CInputModifier_TwoButtonsToStick<NHamsterInput::CButton, NHamsterInput::CButton>, NHamsterInput::CStick>
struct CInputModifier_Either_CInputModifier_TwoButtonsToStick_NHamsterInput__CButton_NHamsterInput__CButton__NHamsterInput__CStick_ CInputModifier_Either_CInputModifier_TwoButtonsToStick_NHamsterInput__CButton__NHamsterInput__CButton___NHamsterInput__CStick__InputModifier_Either_CInputModifier_TwoButtonsToStick_NHamsterInput__CButton__NHamsterInput__CButton___NHamsterInput__CStick_(struct CInputModifier_TwoButtonsToStick_NHamsterInput__CButton_NHamsterInput__CButton_ &first, struct NHamsterInput__CStick &second) {
	struct CInputModifier_Either_CInputModifier_TwoButtonsToStick_NHamsterInput__CButton_NHamsterInput__CButton__NHamsterInput__CStick_ __ret;
	struct CInputModifier_Either_CInputModifier_TwoButtonsToStick_NHamsterInput__CButton_NHamsterInput__CButton__NHamsterInput__CStick_ *__return_storage_ptr__ = &__ret;
  float fVar1;
  GAMEPAD_ID GVar2;
  GAMEPAD_ID GVar3;
  float fVar4;
  uint64_t uVar5;
  
  GVar2 = (first.m_minus).m_ePadID;
  uVar5 = *(uint64_t *)&(first.m_minus).m_fValue;
  GVar3 = (first.m_plus).m_ePadID;
  fVar4 = (first.m_plus).m_fValue;
  fVar1 = first.m_fValue;
  (__return_storage_ptr__->m_first).m_minus.m_eButton = (first.m_minus).m_eButton;
  (__return_storage_ptr__->m_first).m_minus.m_ePadID = GVar2;
  *(uint64_t *)&(__return_storage_ptr__->m_first).m_minus.m_fValue = uVar5;
  (__return_storage_ptr__->m_first).m_plus.m_ePadID = GVar3;
  (__return_storage_ptr__->m_first).m_plus.m_fValue = fVar4;
  (__return_storage_ptr__->m_first).m_fValue = fVar1;
  GVar2 = second.m_ePadID;
  fVar1 = second.m_fValue;
  (__return_storage_ptr__->m_second).m_eStick = second.m_eStick;
  (__return_storage_ptr__->m_second).m_ePadID = GVar2;
  (__return_storage_ptr__->m_second).m_fValue = fVar1;
  return __ret;
}

// 0x3cf560 CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteer<RemappedInput, RemappedInput> > InputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteer<RemappedInput, RemappedInput> >
struct CInputModifier_Either_CInputModifier_AnalogueSteer_RemappedInput___CInputModifier_DigitalSteer_RemappedInput__RemappedInput___ CInputModifier_Either_CInputModifier_AnalogueSteer_RemappedInput___CInputModifier_DigitalSteer_RemappedInput__RemappedInput____InputModifier_Either_CInputModifier_AnalogueSteer_RemappedInput___CInputModifier_DigitalSteer_RemappedInput__RemappedInput___(struct CInputModifier_AnalogueSteer_RemappedInput_ &first, struct CInputModifier_DigitalSteer_RemappedInput__RemappedInput_ &second) {
	// PS2: two raw block copies (first 0xc bytes, second 0x18 bytes); the copies make no calls
	struct CInputModifier_Either_CInputModifier_AnalogueSteer_RemappedInput___CInputModifier_DigitalSteer_RemappedInput__RemappedInput___ __ret{};
	__ret.m_first = first;
	__ret.m_second = second;
	return __ret;
}

// 0x3cf8f0 CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteer<RemappedInput, RemappedInput> >::Step
void CInputModifier_Either_CInputModifier_AnalogueSteer_RemappedInput___CInputModifier_DigitalSteer_RemappedInput__RemappedInput___::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// float maxSlew;
  float fVar1;
  float fVar2;
  
  fVar1 = ((this->m_first).m_steer.impl_.m_pPointer)->value_;
  (this->m_first).m_fValue = fVar1;
  if (fVar1 < 0.0f) {
    (this->m_first).m_fValue = -fVar1;
    fVar2 = (this->m_first).m_fValue;
  }
  else {
    fVar2 = (this->m_first).m_fValue;
  }
  (this->m_first).m_fValue = fVar2 * fVar2;
  if (fVar1 < 0.0f) {
    (this->m_first).m_fValue = -(fVar2 * fVar2);
  }
  fVar1 = (this->m_first).m_fPreviousValue;
  fVar2 = (this->m_first).m_fValue - fVar1;
  if (0.4f < fVar2) {
    fVar1 = fVar1 + 0.4f;
  }
  else {
    if (-0.4f <= fVar2) {
      fVar1 = (this->m_first).m_fValue;
      goto LAB_003cf994;
    }
    fVar1 = fVar1 - 0.4f;
  }
  (this->m_first).m_fValue = fVar1;
  fVar1 = (this->m_first).m_fValue;
LAB_003cf994:
  (this->m_first).m_fPreviousValue = fVar1;
  ((CInputModifier_DigitalSteer_RemappedInput__RemappedInput_ *)(&this->m_second))->Step();
  return;
}

// 0x3d8d18 CInputModifier_Either<CInputModifier_Scale<RemappedInput>, RemappedInput> InputModifier_Either<CInputModifier_Scale<RemappedInput>, RemappedInput>
struct CInputModifier_Either_CInputModifier_Scale_RemappedInput___RemappedInput_ CInputModifier_Either_CInputModifier_Scale_RemappedInput___RemappedInput__InputModifier_Either_CInputModifier_Scale_RemappedInput___RemappedInput_(struct CInputModifier_Scale_RemappedInput_ &first, struct RemappedInput &second) {
	// PS2 asm: 8-byte copy of first to offset 0, 4-byte copy of second to offset 8
	struct CInputModifier_Either_CInputModifier_Scale_RemappedInput___RemappedInput_ __ret{};
	__ret.m_first = first;
	__ret.m_second = second;
	return __ret;
}

// 0x3d8d70 CInputModifier_Either<CInputModifier_Scale<RemappedInput>, RemappedInput>::GetValue
float CInputModifier_Either_CInputModifier_Scale_RemappedInput___RemappedInput_::GetValue() {
	// locals in the PS2 build (incl. inlined callees):
	// float fFirst;
	// float fSecond;
	// float fValue;
	// float &__b;
  float *pfVar1;
  float *pfVar2;
  float fValue;
  float fFirst;
  float fSecond;
  
  fFirst = ((this->m_first).m_input.impl_.m_pPointer)->value_ * (this->m_first).m_fScale;
  pfVar1 = &fFirst;
  pfVar2 = &fFirst;
  if (1.0f < fFirst) {
    fFirst = 1.0f;
  }
  else if (fFirst < -1.0f) {
    fFirst = -1.0f;
  }
  fSecond = ((this->m_second).impl_.m_pPointer)->value_;
  if (fFirst <= 0.0f == 0.0f < fSecond) {
    fValue = fFirst + fSecond;
  }
  else if (0.0f < fFirst) {
    if (fFirst < fSecond) {
      pfVar1 = &fSecond;
    }
    fValue = *pfVar1;
  }
  else {
    if (fSecond < fFirst) {
      pfVar2 = &fSecond;
    }
    fValue = *pfVar2;
  }
  return fValue;
}

// 0x3d9328 CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteerBike<RemappedInput, RemappedInput> > InputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteerBike<RemappedInput, RemappedInput> >
struct CInputModifier_Either_CInputModifier_AnalogueSteer_RemappedInput___CInputModifier_DigitalSteerBike_RemappedInput__RemappedInput___ CInputModifier_Either_CInputModifier_AnalogueSteer_RemappedInput___CInputModifier_DigitalSteerBike_RemappedInput__RemappedInput____InputModifier_Either_CInputModifier_AnalogueSteer_RemappedInput___CInputModifier_DigitalSteerBike_RemappedInput__RemappedInput___(struct CInputModifier_AnalogueSteer_RemappedInput_ &first, struct CInputModifier_DigitalSteerBike_RemappedInput__RemappedInput_ &second) {
	// PS2: two raw block copies (first 0xc bytes, second 0x18 bytes); the copies make no calls
	struct CInputModifier_Either_CInputModifier_AnalogueSteer_RemappedInput___CInputModifier_DigitalSteerBike_RemappedInput__RemappedInput___ __ret{};
	__ret.m_first = first;
	__ret.m_second = second;
	return __ret;
}

// 0x3d93b0 CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteerBike<RemappedInput, RemappedInput> >::Step
void CInputModifier_Either_CInputModifier_AnalogueSteer_RemappedInput___CInputModifier_DigitalSteerBike_RemappedInput__RemappedInput___::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// float maxSlew;
  float fVar1;
  float fVar2;
  
  fVar1 = ((this->m_first).m_steer.impl_.m_pPointer)->value_;
  (this->m_first).m_fValue = fVar1;
  if (fVar1 < 0.0f) {
    (this->m_first).m_fValue = -fVar1;
    fVar2 = (this->m_first).m_fValue;
  }
  else {
    fVar2 = (this->m_first).m_fValue;
  }
  (this->m_first).m_fValue = fVar2 * fVar2;
  if (fVar1 < 0.0f) {
    (this->m_first).m_fValue = -(fVar2 * fVar2);
  }
  fVar1 = (this->m_first).m_fPreviousValue;
  fVar2 = (this->m_first).m_fValue - fVar1;
  if (0.4f < fVar2) {
    fVar1 = fVar1 + 0.4f;
  }
  else {
    if (-0.4f <= fVar2) {
      fVar1 = (this->m_first).m_fValue;
      goto LAB_003d9454;
    }
    fVar1 = fVar1 - 0.4f;
  }
  (this->m_first).m_fValue = fVar1;
  fVar1 = (this->m_first).m_fValue;
LAB_003d9454:
  (this->m_first).m_fPreviousValue = fVar1;
  ((CInputModifier_DigitalSteerBike_RemappedInput__RemappedInput_ *)(&this->m_second))->Step();
  return;
}

// 0x3d9558 CInputModifier_Either<RemappedInput, CInputModifier_DigitalSteerBike<RemappedInput, RemappedInput> > InputModifier_Either<RemappedInput, CInputModifier_DigitalSteerBike<RemappedInput, RemappedInput> >
struct CInputModifier_Either_RemappedInput_CInputModifier_DigitalSteerBike_RemappedInput_RemappedInput___ CInputModifier_Either_RemappedInput__CInputModifier_DigitalSteerBike_RemappedInput__RemappedInput____InputModifier_Either_RemappedInput__CInputModifier_DigitalSteerBike_RemappedInput__RemappedInput___(struct RemappedInput &first, struct CInputModifier_DigitalSteerBike_RemappedInput__RemappedInput_ &second) {
	// PS2 asm: first (4 bytes) to offset 0, second (0x18 bytes) to offset 4; no calls
	struct CInputModifier_Either_RemappedInput_CInputModifier_DigitalSteerBike_RemappedInput_RemappedInput___ __ret{};
	__ret.m_first = first;
	__ret.m_second = second;
	return __ret;
}

