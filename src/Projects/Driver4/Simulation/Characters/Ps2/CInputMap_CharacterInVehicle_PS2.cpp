// STATUS: PORTED
// bucket: platform   PS2 file: Projects/Driver4/Simulation/Characters/Ps2/CInputMap_CharacterInVehicle_PS2.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Characters/Ps2/CInputMap_CharacterInVehicle_PS2.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x26bdf8 CInputMap_CharacterInVehicle::DefineInputMap
void CInputMap_CharacterInVehicle::DefineInputMap(struct CAutoPtr_IRegisterInputMap_int_ piInputMap, GAMEPAD_ID unused1) {
	IRegisterInputMap *map = piInputMap.m_pPointer;
	map->SetManager((ESingletonType)0x74); // vtable[13]
	map->RegisterAction((EInputAction)0x51); // vtable[12]
	map->RegisterAction((EInputAction)0x52);
	for (int action = 0x3d; action <= 0x41; action++) {
		map->RegisterAction((EInputAction)action);
	}
}

// 0x3b5848 CInputMap_CharacterInVehicle::~CInputMap_CharacterInVehicle
CInputMap_CharacterInVehicle::~CInputMap_CharacterInVehicle() {
	// empty in original (behaviourally)
	// PS2: only the vtable pointer store and `__in_chrg & 1 -> delete` (C++ delete does it).
}

