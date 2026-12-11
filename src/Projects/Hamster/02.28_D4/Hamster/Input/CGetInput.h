// STATUS: PORTED intended: PC sizes (remaining FAILs are only allocation sizes / raw bytes holding 8-byte pointers or vptrs; reviewed 2026-12-11)
// bucket: vecmath   PS2 file: Projects/Hamster/02.28_D4/Hamster/Input/CGetInput.h
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/Input/CGetInput.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3c3a70 hamster::CAutoPtr<IStickInput, int> NHamsterInput::CGetInput_Stick::operator()<CInputModifier_Drift<NHamsterInput::CStick> >
struct CAutoPtr_IStickInput_int_ CGetInput_Stick::operator()(struct CInputModifier_Drift_NHamsterInput__CStick_ &input) {
	NHamsterInput__CAllocation &allocation = NHamsterInput__CAllocation::get();
	NHamsterInput__CStickWrapper_CInputModifier_Drift_NHamsterInput__CStick___ *wrapper = new (allocation.Allocate(sizeof(NHamsterInput__CStickWrapper_CInputModifier_Drift_NHamsterInput__CStick___))) NHamsterInput__CStickWrapper_CInputModifier_Drift_NHamsterInput__CStick___();
	wrapper->m_input = input;
	m_vInputs.m_array[m_vInputs.m_size].m_pPointer = wrapper;
	m_vInputs.m_size = m_vInputs.m_size + 1;
	CAutoPtr_IStickInput_int_ result;
	result.m_pPointer = wrapper;
	return result;
}

// 0x3c3b08 hamster::CAutoPtr<IStickInput, int> NHamsterInput::CGetInput_Stick::operator()<CInputModifier_Drift<CInputModifier_TwoButtonsToStick<NHamsterInput::CButton, NHamsterInput::CButton> > >
struct CAutoPtr_IStickInput_int_ CGetInput_Stick::operator()(struct CInputModifier_Drift_CInputModifier_TwoButtonsToStick_NHamsterInput__CButton__NHamsterInput__CButton___ &input) {
	NHamsterInput__CAllocation &allocation = NHamsterInput__CAllocation::get();
	NHamsterInput__CStickWrapper_CInputModifier_Drift_CInputModifier_TwoButtonsToStick_NHamsterInput__CButton__NHamsterInput__CButton_____ *wrapper = new (allocation.Allocate(sizeof(NHamsterInput__CStickWrapper_CInputModifier_Drift_CInputModifier_TwoButtonsToStick_NHamsterInput__CButton__NHamsterInput__CButton_____))) NHamsterInput__CStickWrapper_CInputModifier_Drift_CInputModifier_TwoButtonsToStick_NHamsterInput__CButton__NHamsterInput__CButton_____();
	wrapper->m_input = input;
	m_vInputs.m_array[m_vInputs.m_size].m_pPointer = wrapper;
	m_vInputs.m_size = m_vInputs.m_size + 1;
	CAutoPtr_IStickInput_int_ result;
	result.m_pPointer = wrapper;
	return result;
}

// 0x3c3bc0 hamster::CAutoPtr<IStickInput, int> NHamsterInput::CGetInput_Stick::operator()<CInputModifier_Drift<CInputModifier_Either<CInputModifier_TwoButtonsToStick<NHamsterInput::CButton, NHamsterInput::CButton>, NHamsterInput::CStick> > >
struct CAutoPtr_IStickInput_int_ CGetInput_Stick::operator()(struct CInputModifier_Drift_CInputModifier_Either_CInputModifier_TwoButtonsToStick_NHamsterInput__CButton__NHamsterInput__CButton___NHamsterInput__CStick___ &input) {
	NHamsterInput__CAllocation &allocation = NHamsterInput__CAllocation::get();
	NHamsterInput__CStickWrapper_CInputModifier_Drift_CInputModifier_Either_CInputModifier_TwoButtonsToStick_NHamsterInput__CButton__NHamsterInput__CButton___NHamsterInput__CStick_____ *wrapper = new (allocation.Allocate(sizeof(NHamsterInput__CStickWrapper_CInputModifier_Drift_CInputModifier_Either_CInputModifier_TwoButtonsToStick_NHamsterInput__CButton__NHamsterInput__CButton___NHamsterInput__CStick_____))) NHamsterInput__CStickWrapper_CInputModifier_Drift_CInputModifier_Either_CInputModifier_TwoButtonsToStick_NHamsterInput__CButton__NHamsterInput__CButton___NHamsterInput__CStick_____();
	wrapper->m_input = input;
	m_vInputs.m_array[m_vInputs.m_size].m_pPointer = wrapper;
	m_vInputs.m_size = m_vInputs.m_size + 1;
	CAutoPtr_IStickInput_int_ result;
	result.m_pPointer = wrapper;
	return result;
}

// 0x3c3c90 hamster::CAutoPtr<IButtonInput, int> NHamsterInput::CGetInput_Button::operator()<NHamsterInput::CNullButton>
struct CAutoPtr_IButtonInput_int_ CGetInput_Button::operator()(struct CNullButton &input) {
	NHamsterInput__CAllocation &allocation = NHamsterInput__CAllocation::get();
	NHamsterInput__CButtonWrapper_NHamsterInput__CNullButton_ *wrapper = new (allocation.Allocate(sizeof(NHamsterInput__CButtonWrapper_NHamsterInput__CNullButton_))) NHamsterInput__CButtonWrapper_NHamsterInput__CNullButton_();
	wrapper->m_input = input;
	m_vInputs.m_array[m_vInputs.m_size].m_pPointer = wrapper;
	m_vInputs.m_size = m_vInputs.m_size + 1;
	CAutoPtr_IButtonInput_int_ result;
	result.m_pPointer = wrapper;
	return result;
}

// 0x3c42b0 NHamsterInput::CStickWrapper<CInputModifier_Drift<NHamsterInput::CStick> >::~CStickWrapper
NHamsterInput__CStickWrapper_CInputModifier_Drift_NHamsterInput__CStick___::~NHamsterInput__CStickWrapper_CInputModifier_Drift_NHamsterInput__CStick___() {
	// empty in original: only the vtable reset and the pooled CAllocation::Deallocate on delete, which C++ does itself
	// empty in original once C++ sets the vtables and runs base/member constructors and destructors itself
}

// 0x3c4348 NHamsterInput::CStickWrapper<CInputModifier_Drift<CInputModifier_TwoButtonsToStick<NHamsterInput::CButton, NHamsterInput::CButton> > >::~CStickWrapper
NHamsterInput__CStickWrapper_CInputModifier_Drift_CInputModifier_TwoButtonsToStick_NHamsterInput__CButton__NHamsterInput__CButton_____::~NHamsterInput__CStickWrapper_CInputModifier_Drift_CInputModifier_TwoButtonsToStick_NHamsterInput__CButton__NHamsterInput__CButton_____() {
	// empty in original: only the vtable reset and the pooled CAllocation::Deallocate on delete, which C++ does itself
	// empty in original once C++ sets the vtables and runs base/member constructors and destructors itself
}

// 0x3c4390 NHamsterInput::CStickWrapper<CInputModifier_Drift<CInputModifier_Either<CInputModifier_TwoButtonsToStick<NHamsterInput::CButton, NHamsterInput::CButton>, NHamsterInput::CStick> > >::~CStickWrapper
NHamsterInput__CStickWrapper_CInputModifier_Drift_CInputModifier_Either_CInputModifier_TwoButtonsToStick_NHamsterInput__CButton__NHamsterInput__CButton___NHamsterInput__CStick_____::~NHamsterInput__CStickWrapper_CInputModifier_Drift_CInputModifier_Either_CInputModifier_TwoButtonsToStick_NHamsterInput__CButton__NHamsterInput__CButton___NHamsterInput__CStick_____() {
	// empty in original: only the vtable reset and the pooled CAllocation::Deallocate on delete, which C++ does itself
	// empty in original once C++ sets the vtables and runs base/member constructors and destructors itself
}

// 0x3c43d8 NHamsterInput::CButtonWrapper<NHamsterInput::CNullButton>::~CButtonWrapper
NHamsterInput__CButtonWrapper_NHamsterInput__CNullButton_::~NHamsterInput__CButtonWrapper_NHamsterInput__CNullButton_() {
	// empty in original: only the vtable reset and the pooled CAllocation::Deallocate on delete, which C++ does itself
	// empty in original once C++ sets the vtables and runs base/member constructors and destructors itself
}

// 0x3c4420 NHamsterInput::CButtonWrapper<NHamsterInput::CNullButton>::GetValue
float NHamsterInput__CButtonWrapper_NHamsterInput__CNullButton_::GetValue() {
  return 0.0f;
}

// 0x3c4430 NHamsterInput::CButtonWrapper<NHamsterInput::CNullButton>::Step
void NHamsterInput__CButtonWrapper_NHamsterInput__CNullButton_::Step() {
  return;
}

// 0x3c4438 NHamsterInput::CButtonWrapper<NHamsterInput::CNullButton>::IsPressed
bool NHamsterInput__CButtonWrapper_NHamsterInput__CNullButton_::IsPressed() {
  return false;
}

// 0x3c4440 NHamsterInput::CStickWrapper<CInputModifier_Drift<CInputModifier_Either<CInputModifier_TwoButtonsToStick<NHamsterInput::CButton, NHamsterInput::CButton>, NHamsterInput::CStick> > >::GetValue
float NHamsterInput__CStickWrapper_CInputModifier_Drift_CInputModifier_Either_CInputModifier_TwoButtonsToStick_NHamsterInput__CButton__NHamsterInput__CButton___NHamsterInput__CStick_____::GetValue() {
  return (this->m_input).m_return;
}

// 0x3c4448 NHamsterInput::CStickWrapper<CInputModifier_Drift<CInputModifier_Either<CInputModifier_TwoButtonsToStick<NHamsterInput::CButton, NHamsterInput::CButton>, NHamsterInput::CStick> > >::Step
void NHamsterInput__CStickWrapper_CInputModifier_Drift_CInputModifier_Either_CInputModifier_TwoButtonsToStick_NHamsterInput__CButton__NHamsterInput__CButton___NHamsterInput__CStick_____::Step() {
	(this->m_input).Step();
}

// 0x3c4468 NHamsterInput::CStickWrapper<CInputModifier_Drift<CInputModifier_TwoButtonsToStick<NHamsterInput::CButton, NHamsterInput::CButton> > >::GetValue
float NHamsterInput__CStickWrapper_CInputModifier_Drift_CInputModifier_TwoButtonsToStick_NHamsterInput__CButton__NHamsterInput__CButton_____::GetValue() {
  return (this->m_input).m_return;
}

// 0x3c4470 NHamsterInput::CStickWrapper<CInputModifier_Drift<CInputModifier_TwoButtonsToStick<NHamsterInput::CButton, NHamsterInput::CButton> > >::Step
void NHamsterInput__CStickWrapper_CInputModifier_Drift_CInputModifier_TwoButtonsToStick_NHamsterInput__CButton__NHamsterInput__CButton_____::Step() {
	(this->m_input).Step();
}

// 0x3c4490 NHamsterInput::CStickWrapper<CInputModifier_Drift<NHamsterInput::CStick> >::GetValue
float NHamsterInput__CStickWrapper_CInputModifier_Drift_NHamsterInput__CStick___::GetValue() {
  return (this->m_input).m_return;
}

// 0x3c4498 NHamsterInput::CStickWrapper<CInputModifier_Drift<NHamsterInput::CStick> >::Step
void NHamsterInput__CStickWrapper_CInputModifier_Drift_NHamsterInput__CStick___::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// float input;
  float fVar1;
  float fVar2;
  
  ((NHamsterInput__CStick *)(&(this->m_input).m_input))->Step();
  fVar2 = (this->m_input).m_return;
  fVar1 = (this->m_input).m_input.m_fValue;
  if (fVar2 == 0.0f) {
    fVar2 = (this->m_input).m_return;
  }
  else {
    if (fVar2 <= fVar1 != 0.0f < fVar2) {
      (this->m_input).m_return = fVar2 + (fVar1 - fVar2) * (this->m_input).m_abs_decrease_factor;
      goto LAB_003c453c;
    }
    fVar2 = (this->m_input).m_return;
  }
  (this->m_input).m_return = fVar2 + (fVar1 - fVar2) * (this->m_input).m_abs_increase_factor;
LAB_003c453c:
  fVar2 = (this->m_input).m_return - fVar1;
  if ((fVar2 < 0.01f) && (-0.01f < fVar2)) {
    (this->m_input).m_return = fVar1;
  }
  return;
}

// 0x3c4b28 hamster::CAutoPtr<IStickInput, int> NHamsterInput::CGetInput_Stick::operator()<input_modifier::ps2_camera_horz_t<CInputModifier_Scale<RemappedInput>, CInputModifier_Scale<RemappedInput> > >
struct CAutoPtr_IStickInput_int_ CGetInput_Stick::operator()(struct ps2_camera_horz_t_CInputModifier_Scale_RemappedInput__CInputModifier_Scale_RemappedInput___ &input) {
	NHamsterInput__CAllocation &allocation = NHamsterInput__CAllocation::get();
	NHamsterInput__CStickWrapper_input_modifier__ps2_camera_horz_t_CInputModifier_Scale_RemappedInput___CInputModifier_Scale_RemappedInput_____ *wrapper = new (allocation.Allocate(sizeof(NHamsterInput__CStickWrapper_input_modifier__ps2_camera_horz_t_CInputModifier_Scale_RemappedInput___CInputModifier_Scale_RemappedInput_____))) NHamsterInput__CStickWrapper_input_modifier__ps2_camera_horz_t_CInputModifier_Scale_RemappedInput___CInputModifier_Scale_RemappedInput_____();
	wrapper->m_input = input;
	m_vInputs.m_array[m_vInputs.m_size].m_pPointer = wrapper;
	m_vInputs.m_size = m_vInputs.m_size + 1;
	CAutoPtr_IStickInput_int_ result;
	result.m_pPointer = wrapper;
	return result;
}

// 0x3c4bb8 hamster::CAutoPtr<IStickInput, int> NHamsterInput::CGetInput_Stick::operator()<input_modifier::ps2_camera_vert_t<CInputModifier_Scale<RemappedInput>, CInputModifier_Scale<RemappedInput> > >
struct CAutoPtr_IStickInput_int_ CGetInput_Stick::operator()(struct ps2_camera_vert_t_CInputModifier_Scale_RemappedInput__CInputModifier_Scale_RemappedInput___ &input) {
	NHamsterInput__CAllocation &allocation = NHamsterInput__CAllocation::get();
	NHamsterInput__CStickWrapper_input_modifier__ps2_camera_vert_t_CInputModifier_Scale_RemappedInput___CInputModifier_Scale_RemappedInput_____ *wrapper = new (allocation.Allocate(sizeof(NHamsterInput__CStickWrapper_input_modifier__ps2_camera_vert_t_CInputModifier_Scale_RemappedInput___CInputModifier_Scale_RemappedInput_____))) NHamsterInput__CStickWrapper_input_modifier__ps2_camera_vert_t_CInputModifier_Scale_RemappedInput___CInputModifier_Scale_RemappedInput_____();
	wrapper->m_input = input;
	m_vInputs.m_array[m_vInputs.m_size].m_pPointer = wrapper;
	m_vInputs.m_size = m_vInputs.m_size + 1;
	CAutoPtr_IStickInput_int_ result;
	result.m_pPointer = wrapper;
	return result;
}

// 0x3c4c90 NHamsterInput::CStickWrapper<input_modifier::ps2_camera_horz_t<CInputModifier_Scale<RemappedInput>, CInputModifier_Scale<RemappedInput> > >::~CStickWrapper
NHamsterInput__CStickWrapper_input_modifier__ps2_camera_horz_t_CInputModifier_Scale_RemappedInput___CInputModifier_Scale_RemappedInput_____::~NHamsterInput__CStickWrapper_input_modifier__ps2_camera_horz_t_CInputModifier_Scale_RemappedInput___CInputModifier_Scale_RemappedInput_____() {
	// empty in original: only the vtable reset and the pooled CAllocation::Deallocate on delete, which C++ does itself
	// empty in original once C++ sets the vtables and runs base/member constructors and destructors itself
}

// 0x3c4cd8 NHamsterInput::CStickWrapper<input_modifier::ps2_camera_vert_t<CInputModifier_Scale<RemappedInput>, CInputModifier_Scale<RemappedInput> > >::~CStickWrapper
NHamsterInput__CStickWrapper_input_modifier__ps2_camera_vert_t_CInputModifier_Scale_RemappedInput___CInputModifier_Scale_RemappedInput_____::~NHamsterInput__CStickWrapper_input_modifier__ps2_camera_vert_t_CInputModifier_Scale_RemappedInput___CInputModifier_Scale_RemappedInput_____() {
	// empty in original: only the vtable reset and the pooled CAllocation::Deallocate on delete, which C++ does itself
	// empty in original once C++ sets the vtables and runs base/member constructors and destructors itself
}

// 0x3c4d20 NHamsterInput::CStickWrapper<input_modifier::ps2_camera_vert_t<CInputModifier_Scale<RemappedInput>, CInputModifier_Scale<RemappedInput> > >::GetValue
float NHamsterInput__CStickWrapper_input_modifier__ps2_camera_vert_t_CInputModifier_Scale_RemappedInput___CInputModifier_Scale_RemappedInput_____::GetValue() {
	float left = (this->m_input).m_left.m_input.impl_.m_pPointer->value_ * (this->m_input).m_left.m_fScale;
	if (1.0f < left) {
		left = 1.0f;
	}
	else if (left < -1.0f) {
		left = -1.0f;
	}
	float right = (this->m_input).m_right.m_input.impl_.m_pPointer->value_ * (this->m_input).m_right.m_fScale;
	if (1.0f < right) {
		right = 1.0f;
	}
	else if (right < -1.0f) {
		right = -1.0f;
	}
	if ((left != 0.0f) && (right != 0.0f)) {
		return -1.0f;
	}
	if ((left == 0.0f) && (right == 0.0f)) {
		return 1.0f;
	}
	return vu0_cos((left + right) * (this->m_input).m_angle);
}

// 0x3c4e48 NHamsterInput::CStickWrapper<input_modifier::ps2_camera_vert_t<CInputModifier_Scale<RemappedInput>, CInputModifier_Scale<RemappedInput> > >::Step
void NHamsterInput__CStickWrapper_input_modifier__ps2_camera_vert_t_CInputModifier_Scale_RemappedInput___CInputModifier_Scale_RemappedInput_____::Step() {
  return;
}

// 0x3c4e50 NHamsterInput::CStickWrapper<input_modifier::ps2_camera_horz_t<CInputModifier_Scale<RemappedInput>, CInputModifier_Scale<RemappedInput> > >::GetValue
float NHamsterInput__CStickWrapper_input_modifier__ps2_camera_horz_t_CInputModifier_Scale_RemappedInput___CInputModifier_Scale_RemappedInput_____::GetValue() {
	float left = (this->m_input).m_left.m_input.impl_.m_pPointer->value_ * (this->m_input).m_left.m_fScale;
	if (1.0f < left) {
		left = 1.0f;
	}
	else if (left < -1.0f) {
		left = -1.0f;
	}
	float right = (this->m_input).m_right.m_input.impl_.m_pPointer->value_ * (this->m_input).m_right.m_fScale;
	if (1.0f < right) {
		right = 1.0f;
	}
	else if (right < -1.0f) {
		right = -1.0f;
	}
	if (((left == 0.0f) || (right == 0.0f)) && ((left != 0.0f || (right != 0.0f)))) {
		return vu0_sin((right - left) * (this->m_input).m_angle);
	}
	return 0.0f;
}

// 0x3c4f60 NHamsterInput::CStickWrapper<input_modifier::ps2_camera_horz_t<CInputModifier_Scale<RemappedInput>, CInputModifier_Scale<RemappedInput> > >::Step
void NHamsterInput__CStickWrapper_input_modifier__ps2_camera_horz_t_CInputModifier_Scale_RemappedInput___CInputModifier_Scale_RemappedInput_____::Step() {
  return;
}

// 0x3c9fc0 hamster::CAutoPtr<IButtonInput, int> NHamsterInput::CGetInput_Button::operator()<NHamsterInput::CButton>
struct CAutoPtr_IButtonInput_int_ CGetInput_Button::operator()(struct NHamsterInput__CButton &input) {
	NHamsterInput__CAllocation &allocation = NHamsterInput__CAllocation::get();
	NHamsterInput__CButtonWrapper_NHamsterInput__CButton_ *wrapper = new (allocation.Allocate(sizeof(NHamsterInput__CButtonWrapper_NHamsterInput__CButton_))) NHamsterInput__CButtonWrapper_NHamsterInput__CButton_();
	wrapper->m_input = input;
	m_vInputs.m_array[m_vInputs.m_size].m_pPointer = wrapper;
	m_vInputs.m_size = m_vInputs.m_size + 1;
	CAutoPtr_IButtonInput_int_ result;
	result.m_pPointer = wrapper;
	return result;
}

// 0x3ca128 hamster::CAutoPtr<IStickInput, int> NHamsterInput::CGetInput_Stick::operator()<NHamsterInput::CStick>
struct CAutoPtr_IStickInput_int_ CGetInput_Stick::operator()(struct NHamsterInput__CStick &input) {
	NHamsterInput__CAllocation &allocation = NHamsterInput__CAllocation::get();
	NHamsterInput__CStickWrapper_NHamsterInput__CStick_ *wrapper = new (allocation.Allocate(sizeof(NHamsterInput__CStickWrapper_NHamsterInput__CStick_))) NHamsterInput__CStickWrapper_NHamsterInput__CStick_();
	wrapper->m_input = input;
	m_vInputs.m_array[m_vInputs.m_size].m_pPointer = wrapper;
	m_vInputs.m_size = m_vInputs.m_size + 1;
	CAutoPtr_IStickInput_int_ result;
	result.m_pPointer = wrapper;
	return result;
}

// 0x3ca348 hamster::CAutoPtr<IButtonInput, int> NHamsterInput::CGetInput_Button::operator()<RemappedInput>
struct CAutoPtr_IButtonInput_int_ CGetInput_Button::operator()(struct RemappedInput &input) {
	NHamsterInput__CAllocation &allocation = NHamsterInput__CAllocation::get();
	NHamsterInput__CButtonWrapper_RemappedInput_ *wrapper = new (allocation.Allocate(sizeof(NHamsterInput__CButtonWrapper_RemappedInput_))) NHamsterInput__CButtonWrapper_RemappedInput_();
	wrapper->m_input = input;
	m_vInputs.m_array[m_vInputs.m_size].m_pPointer = wrapper;
	m_vInputs.m_size = m_vInputs.m_size + 1;
	CAutoPtr_IButtonInput_int_ result;
	result.m_pPointer = wrapper;
	return result;
}

// 0x3ca560 NHamsterInput::CButtonWrapper<NHamsterInput::CButton>::~CButtonWrapper
NHamsterInput__CButtonWrapper_NHamsterInput__CButton_::~NHamsterInput__CButtonWrapper_NHamsterInput__CButton_() {
	// empty in original: only the vtable reset and the pooled CAllocation::Deallocate on delete, which C++ does itself
	// empty in original once C++ sets the vtables and runs base/member constructors and destructors itself
}

// 0x3ca638 NHamsterInput::CStickWrapper<NHamsterInput::CStick>::~CStickWrapper
NHamsterInput__CStickWrapper_NHamsterInput__CStick_::~NHamsterInput__CStickWrapper_NHamsterInput__CStick_() {
	// empty in original: only the vtable reset and the pooled CAllocation::Deallocate on delete, which C++ does itself
	// empty in original once C++ sets the vtables and runs base/member constructors and destructors itself
}

// 0x3ca7a0 NHamsterInput::CButtonWrapper<RemappedInput>::~CButtonWrapper
NHamsterInput__CButtonWrapper_RemappedInput_::~NHamsterInput__CButtonWrapper_RemappedInput_() {
	// empty in original: only the vtable reset and the pooled CAllocation::Deallocate on delete, which C++ does itself
	// empty in original once C++ sets the vtables and runs base/member constructors and destructors itself
}

// 0x3ca7e8 NHamsterInput::CButtonWrapper<RemappedInput>::GetValue
float NHamsterInput__CButtonWrapper_RemappedInput_::GetValue() {
  return ((this->m_input).impl_.m_pPointer)->value_;
}

// 0x3ca7f8 NHamsterInput::CButtonWrapper<RemappedInput>::Step
void NHamsterInput__CButtonWrapper_RemappedInput_::Step() {
  return;
}

// 0x3ca800 NHamsterInput::CButtonWrapper<RemappedInput>::IsPressed
bool NHamsterInput__CButtonWrapper_RemappedInput_::IsPressed() {
  bool isPressed;
  
  isPressed = ((Input_impl *)((this->m_input).impl_.m_pPointer))->IsPressed();
  return isPressed;
}

// 0x3ca820 NHamsterInput::CStickWrapper<NHamsterInput::CStick>::GetValue
float NHamsterInput__CStickWrapper_NHamsterInput__CStick_::GetValue() {
  return (this->m_input).m_fValue;
}

// 0x3ca828 NHamsterInput::CStickWrapper<NHamsterInput::CStick>::Step
void NHamsterInput__CStickWrapper_NHamsterInput__CStick_::Step() {
  ((NHamsterInput__CStick *)(&this->m_input))->Step();
  return;
}

// 0x3ca848 NHamsterInput::CButtonWrapper<NHamsterInput::CButton>::GetValue
float NHamsterInput__CButtonWrapper_NHamsterInput__CButton_::GetValue() {
  return (this->m_input).m_fValue;
}

// 0x3ca850 NHamsterInput::CButtonWrapper<NHamsterInput::CButton>::Step
void NHamsterInput__CButtonWrapper_NHamsterInput__CButton_::Step() {
  ((NHamsterInput__CButton *)(&this->m_input))->Step();
  return;
}

// 0x3ca870 NHamsterInput::CButtonWrapper<NHamsterInput::CButton>::IsPressed
bool NHamsterInput__CButtonWrapper_NHamsterInput__CButton_::IsPressed() {
  return 0.0f < (this->m_input).m_fValue;
}

// 0x3cf090 hamster::CAutoPtr<IStickInput, int> NHamsterInput::CGetInput_Stick::operator()<CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteer<RemappedInput, RemappedInput> > >
struct CAutoPtr_IStickInput_int_ CGetInput_Stick::operator()(struct CInputModifier_Either_CInputModifier_AnalogueSteer_RemappedInput___CInputModifier_DigitalSteer_RemappedInput__RemappedInput___ &input) {
	NHamsterInput__CAllocation &allocation = NHamsterInput__CAllocation::get();
	NHamsterInput__CStickWrapper_CInputModifier_Either_CInputModifier_AnalogueSteer_RemappedInput___CInputModifier_DigitalSteer_RemappedInput__RemappedInput_____ *wrapper = new (allocation.Allocate(sizeof(NHamsterInput__CStickWrapper_CInputModifier_Either_CInputModifier_AnalogueSteer_RemappedInput___CInputModifier_DigitalSteer_RemappedInput__RemappedInput_____))) NHamsterInput__CStickWrapper_CInputModifier_Either_CInputModifier_AnalogueSteer_RemappedInput___CInputModifier_DigitalSteer_RemappedInput__RemappedInput_____();
	wrapper->m_input = input;
	m_vInputs.m_array[m_vInputs.m_size].m_pPointer = wrapper;
	m_vInputs.m_size = m_vInputs.m_size + 1;
	CAutoPtr_IStickInput_int_ result;
	result.m_pPointer = wrapper;
	return result;
}

// 0x3cf140 hamster::CAutoPtr<IButtonInput, int> NHamsterInput::CGetInput_Button::operator()<CInputModifier_Scale<RemappedInput> >
struct CAutoPtr_IButtonInput_int_ CGetInput_Button::operator()(struct CInputModifier_Scale_RemappedInput_ &input) {
	NHamsterInput__CAllocation &allocation = NHamsterInput__CAllocation::get();
	NHamsterInput__CButtonWrapper_CInputModifier_Scale_RemappedInput___ *wrapper = new (allocation.Allocate(sizeof(NHamsterInput__CButtonWrapper_CInputModifier_Scale_RemappedInput___))) NHamsterInput__CButtonWrapper_CInputModifier_Scale_RemappedInput___();
	wrapper->m_input = input;
	m_vInputs.m_array[m_vInputs.m_size].m_pPointer = wrapper;
	m_vInputs.m_size = m_vInputs.m_size + 1;
	CAutoPtr_IButtonInput_int_ result;
	result.m_pPointer = wrapper;
	return result;
}

// 0x3cf1b8 hamster::CAutoPtr<IStickInput, int> NHamsterInput::CGetInput_Stick::operator()<CInputModifier_AnalogueSteer<RemappedInput> >
struct CAutoPtr_IStickInput_int_ CGetInput_Stick::operator()(struct CInputModifier_AnalogueSteer_RemappedInput_ &input) {
	NHamsterInput__CAllocation &allocation = NHamsterInput__CAllocation::get();
	NHamsterInput__CStickWrapper_CInputModifier_AnalogueSteer_RemappedInput___ *wrapper = new (allocation.Allocate(sizeof(NHamsterInput__CStickWrapper_CInputModifier_AnalogueSteer_RemappedInput___))) NHamsterInput__CStickWrapper_CInputModifier_AnalogueSteer_RemappedInput___();
	wrapper->m_input = input;
	m_vInputs.m_array[m_vInputs.m_size].m_pPointer = wrapper;
	m_vInputs.m_size = m_vInputs.m_size + 1;
	CAutoPtr_IStickInput_int_ result;
	result.m_pPointer = wrapper;
	return result;
}

// 0x3cfb10 NHamsterInput::CStickWrapper<CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteer<RemappedInput, RemappedInput> > >::~CStickWrapper
NHamsterInput__CStickWrapper_CInputModifier_Either_CInputModifier_AnalogueSteer_RemappedInput___CInputModifier_DigitalSteer_RemappedInput__RemappedInput_____::~NHamsterInput__CStickWrapper_CInputModifier_Either_CInputModifier_AnalogueSteer_RemappedInput___CInputModifier_DigitalSteer_RemappedInput__RemappedInput_____() {
	// empty in original: only the vtable reset and the pooled CAllocation::Deallocate on delete, which C++ does itself
	// empty in original once C++ sets the vtables and runs base/member constructors and destructors itself
}

// 0x3cfb58 NHamsterInput::CButtonWrapper<CInputModifier_Scale<RemappedInput> >::~CButtonWrapper
NHamsterInput__CButtonWrapper_CInputModifier_Scale_RemappedInput___::~NHamsterInput__CButtonWrapper_CInputModifier_Scale_RemappedInput___() {
	// empty in original: only the vtable reset and the pooled CAllocation::Deallocate on delete, which C++ does itself
	// empty in original once C++ sets the vtables and runs base/member constructors and destructors itself
}

// 0x3cfba0 NHamsterInput::CStickWrapper<CInputModifier_AnalogueSteer<RemappedInput> >::~CStickWrapper
NHamsterInput__CStickWrapper_CInputModifier_AnalogueSteer_RemappedInput___::~NHamsterInput__CStickWrapper_CInputModifier_AnalogueSteer_RemappedInput___() {
	// empty in original: only the vtable reset and the pooled CAllocation::Deallocate on delete, which C++ does itself
	// empty in original once C++ sets the vtables and runs base/member constructors and destructors itself
}

// 0x3cfc48 NHamsterInput::CStickWrapper<CInputModifier_AnalogueSteer<RemappedInput> >::GetValue
float NHamsterInput__CStickWrapper_CInputModifier_AnalogueSteer_RemappedInput___::GetValue() {
  return (this->m_input).m_fValue * 0.9289773f;
}

// 0x3cfc60 NHamsterInput::CStickWrapper<CInputModifier_AnalogueSteer<RemappedInput> >::Step
void NHamsterInput__CStickWrapper_CInputModifier_AnalogueSteer_RemappedInput___::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// float maxSlew;
  float fVar1;
  float fVar2;
  
  fVar1 = ((this->m_input).m_steer.impl_.m_pPointer)->value_;
  (this->m_input).m_fValue = fVar1;
  if (fVar1 < 0.0f) {
    (this->m_input).m_fValue = -fVar1;
    fVar2 = (this->m_input).m_fValue;
  }
  else {
    fVar2 = (this->m_input).m_fValue;
  }
  (this->m_input).m_fValue = fVar2 * fVar2;
  if (fVar1 < 0.0f) {
    (this->m_input).m_fValue = -(fVar2 * fVar2);
  }
  fVar1 = (this->m_input).m_fPreviousValue;
  fVar2 = (this->m_input).m_fValue - fVar1;
  if (0.4f < fVar2) {
    fVar1 = fVar1 + 0.4f;
  }
  else {
    if (-0.4f <= fVar2) {
      fVar1 = (this->m_input).m_fValue;
      goto LAB_003cfcfc;
    }
    fVar1 = fVar1 - 0.4f;
  }
  (this->m_input).m_fValue = fVar1;
  fVar1 = (this->m_input).m_fValue;
LAB_003cfcfc:
  (this->m_input).m_fPreviousValue = fVar1;
  return;
}

// 0x3cfd08 NHamsterInput::CButtonWrapper<CInputModifier_Scale<RemappedInput> >::GetValue
float NHamsterInput__CButtonWrapper_CInputModifier_Scale_RemappedInput___::GetValue() {
	// locals in the PS2 build (incl. inlined callees):
	// float fValue;
  float fValue;
  
  fValue = ((this->m_input).m_input.impl_.m_pPointer)->value_ * (this->m_input).m_fScale;
  if (fValue <= 1.0f) {
    if (fValue < -1.0f) {
      fValue = -1.0f;
    }
    return fValue;
  }
  return 1.0f;
}

// 0x3cfd60 NHamsterInput::CButtonWrapper<CInputModifier_Scale<RemappedInput> >::Step
void NHamsterInput__CButtonWrapper_CInputModifier_Scale_RemappedInput___::Step() {
  return;
}

// 0x3cfd68 NHamsterInput::CButtonWrapper<CInputModifier_Scale<RemappedInput> >::IsPressed
bool NHamsterInput__CButtonWrapper_CInputModifier_Scale_RemappedInput___::IsPressed() {
  bool isPressed;
  
  isPressed = ((Input_impl *)((this->m_input).m_input.impl_.m_pPointer))->IsPressed();
  return isPressed;
}

// 0x3cfd88 NHamsterInput::CStickWrapper<CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteer<RemappedInput, RemappedInput> > >::GetValue
float NHamsterInput__CStickWrapper_CInputModifier_Either_CInputModifier_AnalogueSteer_RemappedInput___CInputModifier_DigitalSteer_RemappedInput__RemappedInput_____::GetValue() {
	// locals in the PS2 build (incl. inlined callees):
	// float fSecond;
	// float fFirst;
	// float &__b;
  bool bVar1;
  float *__b;
  float fVar3;
  float fFirst;
  float fSecond;
  
  __b = &fFirst;
  fFirst = (this->m_input).m_first.m_fValue * 0.9289773f;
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
  return fVar3;
}

// 0x3cfe30 NHamsterInput::CStickWrapper<CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteer<RemappedInput, RemappedInput> > >::Step
void NHamsterInput__CStickWrapper_CInputModifier_Either_CInputModifier_AnalogueSteer_RemappedInput___CInputModifier_DigitalSteer_RemappedInput__RemappedInput_____::Step() {
	(this->m_input).Step();
}

// 0x3d8c98 hamster::CAutoPtr<IButtonInput, int> NHamsterInput::CGetInput_Button::operator()<CInputModifier_Either<CInputModifier_Scale<RemappedInput>, RemappedInput> >
struct CAutoPtr_IButtonInput_int_ CGetInput_Button::operator()(struct CInputModifier_Either_CInputModifier_Scale_RemappedInput___RemappedInput_ &input) {
	NHamsterInput__CAllocation &allocation = NHamsterInput__CAllocation::get();
	NHamsterInput__CButtonWrapper_CInputModifier_Either_CInputModifier_Scale_RemappedInput___RemappedInput___ *wrapper = new (allocation.Allocate(sizeof(NHamsterInput__CButtonWrapper_CInputModifier_Either_CInputModifier_Scale_RemappedInput___RemappedInput___))) NHamsterInput__CButtonWrapper_CInputModifier_Either_CInputModifier_Scale_RemappedInput___RemappedInput___();
	wrapper->m_input = input;
	m_vInputs.m_array[m_vInputs.m_size].m_pPointer = wrapper;
	m_vInputs.m_size = m_vInputs.m_size + 1;
	CAutoPtr_IButtonInput_int_ result;
	result.m_pPointer = wrapper;
	return result;
}

// 0x3d8e58 NHamsterInput::CButtonWrapper<CInputModifier_Either<CInputModifier_Scale<RemappedInput>, RemappedInput> >::~CButtonWrapper
NHamsterInput__CButtonWrapper_CInputModifier_Either_CInputModifier_Scale_RemappedInput___RemappedInput___::~NHamsterInput__CButtonWrapper_CInputModifier_Either_CInputModifier_Scale_RemappedInput___RemappedInput___() {
	// empty in original: only the vtable reset and the pooled CAllocation::Deallocate on delete, which C++ does itself
	// empty in original once C++ sets the vtables and runs base/member constructors and destructors itself
}

// 0x3d8ea0 NHamsterInput::CButtonWrapper<CInputModifier_Either<CInputModifier_Scale<RemappedInput>, RemappedInput> >::GetValue
float NHamsterInput__CButtonWrapper_CInputModifier_Either_CInputModifier_Scale_RemappedInput___RemappedInput___::GetValue() {
	return (this->m_input).GetValue();
}

// 0x3d8ec0 NHamsterInput::CButtonWrapper<CInputModifier_Either<CInputModifier_Scale<RemappedInput>, RemappedInput> >::Step
void NHamsterInput__CButtonWrapper_CInputModifier_Either_CInputModifier_Scale_RemappedInput___RemappedInput___::Step() {
  return;
}

// 0x3d8ec8 NHamsterInput::CButtonWrapper<CInputModifier_Either<CInputModifier_Scale<RemappedInput>, RemappedInput> >::IsPressed
bool NHamsterInput__CButtonWrapper_CInputModifier_Either_CInputModifier_Scale_RemappedInput___RemappedInput___::IsPressed() {
  bool bVar1;
  
  bVar1 = ((Input_impl *)((this->m_input).m_first.m_input.impl_.m_pPointer))->IsPressed();
  if ((bVar1) || (bVar1 = ((Input_impl *)((this->m_input).m_second.impl_.m_pPointer))->IsPressed(), bVar1))
  {
    return true;
  }
  return false;
}

// 0x3d91b8 hamster::CAutoPtr<IStickInput, int> NHamsterInput::CGetInput_Stick::operator()<CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteerBike<RemappedInput, RemappedInput> > >
struct CAutoPtr_IStickInput_int_ CGetInput_Stick::operator()(struct CInputModifier_Either_CInputModifier_AnalogueSteer_RemappedInput___CInputModifier_DigitalSteerBike_RemappedInput__RemappedInput___ &input) {
	NHamsterInput__CAllocation &allocation = NHamsterInput__CAllocation::get();
	NHamsterInput__CStickWrapper_CInputModifier_Either_CInputModifier_AnalogueSteer_RemappedInput___CInputModifier_DigitalSteerBike_RemappedInput__RemappedInput_____ *wrapper = new (allocation.Allocate(sizeof(NHamsterInput__CStickWrapper_CInputModifier_Either_CInputModifier_AnalogueSteer_RemappedInput___CInputModifier_DigitalSteerBike_RemappedInput__RemappedInput_____))) NHamsterInput__CStickWrapper_CInputModifier_Either_CInputModifier_AnalogueSteer_RemappedInput___CInputModifier_DigitalSteerBike_RemappedInput__RemappedInput_____();
	wrapper->m_input = input;
	m_vInputs.m_array[m_vInputs.m_size].m_pPointer = wrapper;
	m_vInputs.m_size = m_vInputs.m_size + 1;
	CAutoPtr_IStickInput_int_ result;
	result.m_pPointer = wrapper;
	return result;
}

// 0x3d9470 hamster::CAutoPtr<IStickInput, int> NHamsterInput::CGetInput_Stick::operator()<CInputModifier_Either<RemappedInput, CInputModifier_DigitalSteerBike<RemappedInput, RemappedInput> > >
struct CAutoPtr_IStickInput_int_ CGetInput_Stick::operator()(struct CInputModifier_Either_RemappedInput_CInputModifier_DigitalSteerBike_RemappedInput_RemappedInput___ &input) {
	NHamsterInput__CAllocation &allocation = NHamsterInput__CAllocation::get();
	NHamsterInput__CStickWrapper_CInputModifier_Either_RemappedInput__CInputModifier_DigitalSteerBike_RemappedInput__RemappedInput_____ *wrapper = new (allocation.Allocate(sizeof(NHamsterInput__CStickWrapper_CInputModifier_Either_RemappedInput__CInputModifier_DigitalSteerBike_RemappedInput__RemappedInput_____))) NHamsterInput__CStickWrapper_CInputModifier_Either_RemappedInput__CInputModifier_DigitalSteerBike_RemappedInput__RemappedInput_____();
	wrapper->m_input = input;
	m_vInputs.m_array[m_vInputs.m_size].m_pPointer = wrapper;
	m_vInputs.m_size = m_vInputs.m_size + 1;
	CAutoPtr_IStickInput_int_ result;
	result.m_pPointer = wrapper;
	return result;
}

// 0x3d9510 NHamsterInput::CStickWrapper<CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteerBike<RemappedInput, RemappedInput> > >::~CStickWrapper
NHamsterInput__CStickWrapper_CInputModifier_Either_CInputModifier_AnalogueSteer_RemappedInput___CInputModifier_DigitalSteerBike_RemappedInput__RemappedInput_____::~NHamsterInput__CStickWrapper_CInputModifier_Either_CInputModifier_AnalogueSteer_RemappedInput___CInputModifier_DigitalSteerBike_RemappedInput__RemappedInput_____() {
	// empty in original: only the vtable reset and the pooled CAllocation::Deallocate on delete, which C++ does itself
	// empty in original once C++ sets the vtables and runs base/member constructors and destructors itself
}

// 0x3d9598 NHamsterInput::CStickWrapper<CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteerBike<RemappedInput, RemappedInput> > >::GetValue
float NHamsterInput__CStickWrapper_CInputModifier_Either_CInputModifier_AnalogueSteer_RemappedInput___CInputModifier_DigitalSteerBike_RemappedInput__RemappedInput_____::GetValue() {
	// locals in the PS2 build (incl. inlined callees):
	// float fSecond;
	// float fFirst;
	// float &__b;
  bool bVar1;
  float *__b;
  float fVar3;
  float fFirst;
  float fSecond;
  
  __b = &fFirst;
  fFirst = (this->m_input).m_first.m_fValue * 0.9289773f;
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
  return fVar3;
}

// 0x3d9640 NHamsterInput::CStickWrapper<CInputModifier_Either<CInputModifier_AnalogueSteer<RemappedInput>, CInputModifier_DigitalSteerBike<RemappedInput, RemappedInput> > >::Step
void NHamsterInput__CStickWrapper_CInputModifier_Either_CInputModifier_AnalogueSteer_RemappedInput___CInputModifier_DigitalSteerBike_RemappedInput__RemappedInput_____::Step() {
	(this->m_input).Step();
}

// 0x3d9660 NHamsterInput::CStickWrapper<CInputModifier_Either<RemappedInput, CInputModifier_DigitalSteerBike<RemappedInput, RemappedInput> > >::~CStickWrapper
NHamsterInput__CStickWrapper_CInputModifier_Either_RemappedInput__CInputModifier_DigitalSteerBike_RemappedInput__RemappedInput_____::~NHamsterInput__CStickWrapper_CInputModifier_Either_RemappedInput__CInputModifier_DigitalSteerBike_RemappedInput__RemappedInput_____() {
	// empty in original: only the vtable reset and the pooled CAllocation::Deallocate on delete, which C++ does itself
	// empty in original once C++ sets the vtables and runs base/member constructors and destructors itself
}

// 0x3d96a8 NHamsterInput::CStickWrapper<CInputModifier_Either<RemappedInput, CInputModifier_DigitalSteerBike<RemappedInput, RemappedInput> > >::GetValue
float NHamsterInput__CStickWrapper_CInputModifier_Either_RemappedInput__CInputModifier_DigitalSteerBike_RemappedInput__RemappedInput_____::GetValue() {
	// locals in the PS2 build (incl. inlined callees):
	// float fSecond;
	// float fFirst;
	// float &__b;
  bool bVar1;
  float *__b;
  float fVar3;
  float fFirst;
  float fSecond;
  
  __b = &fFirst;
  fFirst = ((this->m_input).m_first.impl_.m_pPointer)->value_;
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
  return fVar3;
}

// 0x3d9740 NHamsterInput::CStickWrapper<CInputModifier_Either<RemappedInput, CInputModifier_DigitalSteerBike<RemappedInput, RemappedInput> > >::Step
void NHamsterInput__CStickWrapper_CInputModifier_Either_RemappedInput__CInputModifier_DigitalSteerBike_RemappedInput__RemappedInput_____::Step() {
	(this->m_input).m_second.Step();
}

