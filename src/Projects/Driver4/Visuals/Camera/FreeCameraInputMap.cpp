// STATUS: PORTED untested: 0x29fed8(PS2 did not return in emulator; reviewed twice vs asm)
// bucket: auto   PS2 file: Projects/Driver4/Visuals/Camera/FreeCameraInputMap.cpp
#include "dpl.h"
#include "ninput_pool.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

typedef struct CInputModifier_TwoButtonsToStick_NHamsterInput__CButton_NHamsterInput__CButton_ TwoBtn;
typedef struct CInputModifier_Either_CInputModifier_TwoButtonsToStick_NHamsterInput__CButton_NHamsterInput__CButton__NHamsterInput__CStick_ EitherStick;
typedef struct CInputModifier_Drift_NHamsterInput__CStick_ DriftStick;
typedef struct CInputModifier_Drift_CInputModifier_TwoButtonsToStick_NHamsterInput__CButton__NHamsterInput__CButton___ DriftTwoBtn;
typedef struct CInputModifier_Drift_CInputModifier_Either_CInputModifier_TwoButtonsToStick_NHamsterInput__CButton__NHamsterInput__CButton___NHamsterInput__CStick___ DriftEither;

#define InputModifier_TwoButtonsToStick CInputModifier_TwoButtonsToStick_NHamsterInput__CButton__NHamsterInput__CButton__InputModifier_TwoButtonsToStick_NHamsterInput__CButton__NHamsterInput__CButton_
#define InputModifier_Either CInputModifier_Either_CInputModifier_TwoButtonsToStick_NHamsterInput__CButton__NHamsterInput__CButton___NHamsterInput__CStick__InputModifier_Either_CInputModifier_TwoButtonsToStick_NHamsterInput__CButton__NHamsterInput__CButton___NHamsterInput__CStick_
static const unsigned int kPadN = 0x20;

// 0x29f810 camera::CFreeCamera_DefineInputMap::DefineInputMap
void camera__CFreeCamera_DefineInputMap::DefineInputMap(struct CAutoPtr_IRegisterInputMap_int_ piInputMap, GAMEPAD_ID ePadID) {
	struct NHamsterInput__CButton dpad_left, dpad_right, dpad_up, dpad_down, l1, l2, r1, r2, cross, square;
	struct NHamsterInput__CStick left_stick_horz, left_stick_vert, right_stick_horz, right_stick_vert;
	struct IRegisterInputMap *map = piInputMap.m_pPointer;
	const float kDriftA = 0.005f;
	const float kDriftB = 0.01f;
	const float kDecay = 0.05f;

	dpad_left.m_eButton = BUTTON_DPAD_LEFT;
	dpad_left.m_ePadID = ePadID;
	dpad_left.Step();
	dpad_right.m_eButton = BUTTON_DPAD_RIGHT;
	dpad_right.m_ePadID = ePadID;
	dpad_right.Step();
	dpad_up.m_eButton = BUTTON_DPAD_UP;
	dpad_up.m_ePadID = ePadID;
	dpad_up.Step();
	dpad_down.m_eButton = BUTTON_DPAD_DOWN;
	dpad_down.m_ePadID = ePadID;
	dpad_down.Step();
	l1.m_eButton = BUTTON_SHOULDER_L1;
	l1.m_ePadID = ePadID;
	l1.Step();
	l2.m_eButton = BUTTON_SHOULDER_L2;
	l2.m_ePadID = ePadID;
	l2.Step();
	r1.m_eButton = BUTTON_SHOULDER_R1;
	r1.m_ePadID = ePadID;
	r1.Step();
	r2.m_eButton = BUTTON_SHOULDER_R2;
	r2.m_ePadID = ePadID;
	r2.Step();
	cross.m_eButton = BUTTON_CROSS;
	cross.m_ePadID = ePadID;
	cross.Step();
	square.m_eButton = BUTTON_SQUARE;
	square.m_ePadID = ePadID;
	square.Step();
	left_stick_horz.m_eStick = STICK_LEFT_HORZ;
	left_stick_horz.m_ePadID = ePadID;
	left_stick_horz.Step();
	left_stick_vert.m_eStick = STICK_LEFT_VERT;
	left_stick_vert.m_ePadID = ePadID;
	left_stick_vert.Step();
	right_stick_horz.m_eStick = STICK_RIGHT_HORZ;
	right_stick_horz.m_ePadID = ePadID;
	right_stick_horz.Step();
	right_stick_vert.m_eStick = STICK_RIGHT_VERT;
	right_stick_vert.m_ePadID = ePadID;
	right_stick_vert.Step();

	if (_6camera_g_bExtraControls == false) {
		TwoBtn lr2 = InputModifier_TwoButtonsToStick(l2, r2);
		DriftTwoBtn d1(lr2, kDriftA, kDecay);
		map->RegisterInputAction(this->m_getStick(d1), (EInputAction)0x66, kPadN);

		DriftStick d2(left_stick_horz, kDriftA, kDecay);
		map->RegisterInputAction(this->m_getStick(d2), (EInputAction)0x62, kPadN);

		TwoBtn lr1 = InputModifier_TwoButtonsToStick(l1, r1);
		DriftTwoBtn d3(lr1, kDriftB, kDecay);
		map->RegisterInputAction(this->m_getStick(d3), (EInputAction)0x63, kPadN);

		DriftStick d4(left_stick_vert, kDriftA, kDecay);
		map->RegisterInputAction(this->m_getStick(d4), (EInputAction)0x61, kPadN);

		DriftStick d5(right_stick_horz, kDriftB, kDecay);
		map->RegisterInputAction(this->m_getStick(d5), (EInputAction)0x64, kPadN);

		DriftStick d6(right_stick_vert, kDriftB, kDecay);
		map->RegisterInputAction(this->m_getStick(d6), (EInputAction)0x65, kPadN);
	} else {
		DriftStick d1(left_stick_horz, kDriftA, kDecay);
		map->RegisterInputAction(this->m_getStick(d1), (EInputAction)0x62, kPadN);

		TwoBtn lr2 = InputModifier_TwoButtonsToStick(l2, r2);
		DriftTwoBtn d2(lr2, kDriftA, kDecay);
		map->RegisterInputAction(this->m_getStick(d2), (EInputAction)0x66, kPadN);

		TwoBtn lr1 = InputModifier_TwoButtonsToStick(l1, r1);
		DriftTwoBtn d3(lr1, kDriftB, kDecay);
		map->RegisterInputAction(this->m_getStick(d3), (EInputAction)0x63, kPadN);

		TwoBtn cs = InputModifier_TwoButtonsToStick(cross, square);
		EitherStick e4 = InputModifier_Either(cs, left_stick_vert);
		DriftEither d4(e4, kDriftA, kDecay);
		map->RegisterInputAction(this->m_getStick(d4), (EInputAction)0x61, kPadN);

		TwoBtn dlr = InputModifier_TwoButtonsToStick(dpad_left, dpad_right);
		EitherStick e5 = InputModifier_Either(dlr, right_stick_horz);
		DriftEither d5(e5, kDriftB, kDecay);
		map->RegisterInputAction(this->m_getStick(d5), (EInputAction)0x64, kPadN);

		TwoBtn dud = InputModifier_TwoButtonsToStick(dpad_down, dpad_up);
		EitherStick e6 = InputModifier_Either(dud, right_stick_vert);
		DriftEither d6(e6, kDriftB, kDecay);
		map->RegisterInputAction(this->m_getStick(d6), (EInputAction)0x65, kPadN);
	}

	struct CNullButton nullButton;
	map->RegisterInputAction(this->m_getButton(nullButton), (EInputAction)0x60, kPadN);
}

// 0x29fed8 camera::CreateFreeCameraInputMap
struct IInputMap *camera__CreateFreeCameraInputMap(GAMEPAD_ID ePad, bool bMcKennaOnly) {
	_6camera_g_bExtraControls = bMcKennaOnly;
	struct IRegisterInputMap *p = (struct IRegisterInputMap *)hamster__CreateObject(EFactoryType_InputMap);
	hamster__GetFactoryName(EFactoryType_InputMap);
	p->Initialise(ePad, (EFactoryType)0x57);
	return p;
}

// 0x3c3880 camera::CFreeCamera_DefineInputMap::~CFreeCamera_DefineInputMap
camera__CFreeCamera_DefineInputMap::~camera__CFreeCamera_DefineInputMap() {
	// getStick inputs are destroyed first, then getButton inputs (deleting destructor, flag 3)
	for (size_t i = 0; i < this->m_getStick.m_vInputs.m_size; i++) {
		struct IInput *in = this->m_getStick.m_vInputs.m_array[i].m_pPointer;
		if (in != (struct IInput *)0) ninput_pooled_delete(in);
	}
	for (size_t i = 0; i < this->m_getButton.m_vInputs.m_size; i++) {
		struct IInput *in = this->m_getButton.m_vInputs.m_array[i].m_pPointer;
		if (in != (struct IInput *)0) ninput_pooled_delete(in);
	}
}
