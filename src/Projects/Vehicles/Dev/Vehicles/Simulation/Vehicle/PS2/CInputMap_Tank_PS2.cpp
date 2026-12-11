// STATUS: PORTED
// bucket: platform   PS2 file: Projects/Vehicles/Dev/Vehicles/Simulation/Vehicle/PS2/CInputMap_Tank_PS2.cpp
// Bodies: python3 -I tools/agent.py body Projects/Vehicles/Dev/Vehicles/Simulation/Vehicle/PS2/CInputMap_Tank_PS2.cpp
#include "dpl.h"
#include "ninput_pool.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2ca8a0 CInputMap_Tank::DefineInputMap
void CInputMap_Tank::DefineInputMap(struct CAutoPtr_IRegisterInputMap_int_ piInputMap, GAMEPAD_ID ePadID) {
	(void)ePadID;
	IRegisterInputMap *map = piInputMap.m_pPointer;
	map->SetManager((ESingletonType)0x74); // vtable[13]
	IInputManager_detail *manager = (IInputManager_detail *)_7hamster_g_aSingletons[0x74];
	// steering: analogue stick 0x24, or digital left/right 0x25 / 0x26
	{
		struct RemappedInput stick;
		stick.impl_ = manager->get_input((EInputAction)0x24);
		struct CInputModifier_AnalogueSteer_RemappedInput_ analogue = CInputModifier_AnalogueSteer_RemappedInput__InputModifier_AnalogueSteer_RemappedInput_(stick);
		struct RemappedInput left, right;
		left.impl_ = manager->get_input((EInputAction)0x25);
		right.impl_ = manager->get_input((EInputAction)0x26);
		struct CInputModifier_DigitalSteer_RemappedInput__RemappedInput_ digital = CInputModifier_DigitalSteer_RemappedInput__RemappedInput__InputModifier_DigitalSteer_RemappedInput__RemappedInput_(left, right);
		struct CInputModifier_Either_CInputModifier_AnalogueSteer_RemappedInput___CInputModifier_DigitalSteer_RemappedInput__RemappedInput___ either =
			CInputModifier_Either_CInputModifier_AnalogueSteer_RemappedInput___CInputModifier_DigitalSteer_RemappedInput__RemappedInput____InputModifier_Either_CInputModifier_AnalogueSteer_RemappedInput___CInputModifier_DigitalSteer_RemappedInput__RemappedInput___(analogue, digital);
		map->RegisterInputAction(this->m_getStick(either), (EInputAction)0x24, 7); // vtable[11]
	}
	// two scaled buttons
	{
		struct RemappedInput in;
		in.impl_ = manager->get_input((EInputAction)0x2c);
		struct CInputModifier_Scale_RemappedInput_ scaled = CInputModifier_Scale_RemappedInput__InputModifier_Scale_RemappedInput_(in, 1.0f);
		map->RegisterInputAction(this->m_getButton(scaled), (EInputAction)0x2c, 3); // vtable[9]
	}
	{
		struct RemappedInput in;
		in.impl_ = manager->get_input((EInputAction)0x27);
		struct CInputModifier_Scale_RemappedInput_ scaled = CInputModifier_Scale_RemappedInput__InputModifier_Scale_RemappedInput_(in, 6.6666665f); // 0x40d55555
		map->RegisterInputAction(this->m_getButton(scaled), (EInputAction)0x27, 4);
	}
	static const int actions[] = {0x29, 0x2b, 0x3c, 0x2e, 0x2f, 0x30};
	for (int action : actions) map->RegisterAction((EInputAction)action); // vtable[12]
	// two analogue sticks 0x39 / 0x3a
	for (int action = 0x39; action <= 0x3a; action++) {
		struct RemappedInput in;
		in.impl_ = manager->get_input((EInputAction)action);
		struct CInputModifier_AnalogueSteer_RemappedInput_ analogue = CInputModifier_AnalogueSteer_RemappedInput__InputModifier_AnalogueSteer_RemappedInput_(in);
		map->RegisterInputAction(this->m_getStick(analogue), (EInputAction)action, 8);
	}
	map->RegisterAction((EInputAction)0x3b);
}

// 0x3cc0e0 CInputMap_Tank::~CInputMap_Tank
CInputMap_Tank::~CInputMap_Tank() {
	// locals in the PS2 build (incl. inlined callees):
	// TValueType *i;
	// size_t index;
	// struct CAutoPtr_IInput_int_ &r;
	// size_t size;
	// int __in_chrg;
	// the stick inputs (m_getStick) then the button inputs (m_getButton) are destroyed (deleting destructor,
	// flag 3); `__in_chrg & 1 -> delete this` is done by C++ delete.
	for (uint32 i = 0; i != (uint32)this->m_getStick.m_vInputs.m_size; i++) {
		struct IInput *in = this->m_getStick.m_vInputs.m_array[i].m_pPointer;
		if (in != (struct IInput *)0) ninput_pooled_delete(in);
	}
	for (uint32 i = 0; i != (uint32)this->m_getButton.m_vInputs.m_size; i++) {
		struct IInput *in = this->m_getButton.m_vInputs.m_array[i].m_pPointer;
		if (in != (struct IInput *)0) ninput_pooled_delete(in);
	}
}

