// STATUS: PORTED
// bucket: platform   PS2 file: Projects/Driver4/Simulation/Characters/Ps2/CInputMap_Character_PS2.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Characters/Ps2/CInputMap_Character_PS2.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x26bbe0 CInputMap_Character::DefineInputMap
void CInputMap_Character::DefineInputMap(struct CAutoPtr_IRegisterInputMap_int_ piInputMap, GAMEPAD_ID unused1) {
	IRegisterInputMap *map = piInputMap.m_pPointer;
	map->SetManager((ESingletonType)0x74); // vtable[13]
	static const int actions[] = {0x42, 0x43, 0x44, 0x45, 0x53, 0x49, 0x4a, 0x4b, 0x4c, 0x52, 0x4d, 0x50, 0x4f, 0x4e, 0x3c, 0x54};
	for (int action : actions) {
		map->RegisterAction((EInputAction)action); // vtable[12]
	}
}

// 0x3b57e8 CInputMap_Character::~CInputMap_Character
CInputMap_Character::~CInputMap_Character() {
	// empty in original (behaviourally)
	// PS2: only the vtable pointer store and `__in_chrg & 1 -> delete` (C++ delete does it).
}

