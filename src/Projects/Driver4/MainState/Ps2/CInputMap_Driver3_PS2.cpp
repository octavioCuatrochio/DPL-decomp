// STATUS: PORTED
// bucket: platform   PS2 file: Projects/Driver4/MainState/Ps2/CInputMap_Driver3_PS2.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/MainState/Ps2/CInputMap_Driver3_PS2.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1dae20 CInputMap_Driver3::DefineInputMap
void CInputMap_Driver3::DefineInputMap(struct CAutoPtr_IRegisterInputMap_int_ piInputMap, GAMEPAD_ID unused1) {
	IRegisterInputMap *map = piInputMap.m_pPointer;
	map->SetManager((ESingletonType)0x76); // vtable[13]
	for (int action = 5; action <= 0xd; action++) {
		map->RegisterAction((EInputAction)action); // vtable[12]
	}
}

// 0x3aac90 CInputMap_Driver3::~CInputMap_Driver3
CInputMap_Driver3::~CInputMap_Driver3() {
	// empty in original (behaviourally)
	// PS2: only the vtable pointer store and `__in_chrg & 1 -> delete` (C++ delete does it).
}

