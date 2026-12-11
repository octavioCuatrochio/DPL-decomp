// STATUS: PORTED
// bucket: platform   PS2 file: Projects/Vehicles/Dev/Vehicles/Simulation/Vehicle/Ps2/CInputMap_VehicleBike_PS2.cpp
// Bodies: python3 -I tools/agent.py body Projects/Vehicles/Dev/Vehicles/Simulation/Vehicle/Ps2/CInputMap_VehicleBike_PS2.cpp
#include "dpl.h"
#include "ninput_pool.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x305988 CInputMap_VehicleBike::DefineInputMap
void CInputMap_VehicleBike::DefineInputMap(struct CAutoPtr_IRegisterInputMap_int_ piInputMap, GAMEPAD_ID ePadID) {
	(void)ePadID;
	IRegisterInputMap *map = piInputMap.m_pPointer;
	map->SetManager((ESingletonType)0x74); // vtable[13]
	IInputManager_detail *manager = (IInputManager_detail *)_7hamster_g_aSingletons[0x74];
	// steering: analogue stick 0x24, or digital (bike) left/right 0x25 / 0x26
	{
		struct RemappedInput stick;
		stick.impl_ = manager->get_input((EInputAction)0x24);
		struct CInputModifier_AnalogueSteer_RemappedInput_ analogue = CInputModifier_AnalogueSteer_RemappedInput__InputModifier_AnalogueSteer_RemappedInput_(stick);
		struct RemappedInput left, right;
		left.impl_ = manager->get_input((EInputAction)0x25);
		right.impl_ = manager->get_input((EInputAction)0x26);
		struct CInputModifier_DigitalSteerBike_RemappedInput__RemappedInput_ digital = CInputModifier_DigitalSteerBike_RemappedInput__RemappedInput__InputModifier_DigitalSteerBike_RemappedInput__RemappedInput_(left, right);
		struct CInputModifier_Either_CInputModifier_AnalogueSteer_RemappedInput___CInputModifier_DigitalSteerBike_RemappedInput__RemappedInput___ either =
			CInputModifier_Either_CInputModifier_AnalogueSteer_RemappedInput___CInputModifier_DigitalSteerBike_RemappedInput__RemappedInput____InputModifier_Either_CInputModifier_AnalogueSteer_RemappedInput___CInputModifier_DigitalSteerBike_RemappedInput__RemappedInput___(analogue, digital);
		map->RegisterInputAction(this->m_getStick(either), (EInputAction)0x24, 7); // vtable[11]
	}
	// two buttons: scaled input, or a second input (0x2c / 0x2d scale 1, 0x27 / 0x28 scale 6.6666665)
	static const struct { int first, second; float scale; unsigned int flags; } buttons[] = {
		{ 0x2c, 0x2d, 1.0f, 3 },
		{ 0x27, 0x28, 6.6666665f, 4 }, // 0x40d55555
	};
	for (const auto &button : buttons) {
		struct RemappedInput first, second;
		first.impl_ = manager->get_input((EInputAction)button.first);
		struct CInputModifier_Scale_RemappedInput_ scaled = CInputModifier_Scale_RemappedInput__InputModifier_Scale_RemappedInput_(first, button.scale);
		second.impl_ = manager->get_input((EInputAction)button.second);
		struct CInputModifier_Either_CInputModifier_Scale_RemappedInput___RemappedInput_ either =
			CInputModifier_Either_CInputModifier_Scale_RemappedInput___RemappedInput__InputModifier_Either_CInputModifier_Scale_RemappedInput___RemappedInput_(scaled, second);
		map->RegisterInputAction(this->m_getButton(either), (EInputAction)button.first, button.flags); // vtable[9]
	}
	static const int actions[] = {0x29, 0x2b, 0x3c, 0x2e, 0x2f, 0x30};
	for (int action : actions) map->RegisterAction((EInputAction)action); // vtable[12]
	RegisterLeanFBAction(piInputMap, this->m_getStick);
}

// 0x3d8f28 CInputMap_VehicleBike::~CInputMap_VehicleBike
CInputMap_VehicleBike::~CInputMap_VehicleBike() {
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

