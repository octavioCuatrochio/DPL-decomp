// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Vehicles/Dev/Vehicles/Simulation/Vehicle/LeanFB.h
// Bodies: python3 -I tools/agent.py body Projects/Vehicles/Dev/Vehicles/Simulation/Vehicle/LeanFB.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3d90a8 RegisterLeanFBAction
void RegisterLeanFBAction(struct CAutoPtr_IRegisterInputMap_int_ piInputMap, struct CGetInput_Stick &getStick) {
	IInputManager_detail *mgr = (IInputManager_detail *)_7hamster_g_aSingletons[ESingletonType_InputManager_Simulation];
	struct RemappedInput first;
	struct RemappedInput minus;
	struct RemappedInput plus;
	first.impl_ = mgr->get_input((EInputAction)0x31);
	minus.impl_ = mgr->get_input((EInputAction)0x33);
	plus.impl_ = mgr->get_input((EInputAction)0x32);
	struct CInputModifier_DigitalSteerBike_RemappedInput__RemappedInput_ steer = CInputModifier_DigitalSteerBike_RemappedInput__RemappedInput__InputModifier_DigitalSteerBike_RemappedInput__RemappedInput_(minus, plus);
	struct CInputModifier_Either_RemappedInput_CInputModifier_DigitalSteerBike_RemappedInput_RemappedInput___ either = CInputModifier_Either_RemappedInput__CInputModifier_DigitalSteerBike_RemappedInput__RemappedInput____InputModifier_Either_RemappedInput__CInputModifier_DigitalSteerBike_RemappedInput__RemappedInput___(first, steer);
	struct CAutoPtr_IStickInput_int_ stick = getStick(either);
	// PS2 asm: arg2 = 0x31, arg3 = 5
	piInputMap.m_pPointer->RegisterInputAction(stick, (EInputAction)0x31, 5);
}

