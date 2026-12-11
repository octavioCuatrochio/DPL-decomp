// STATUS: PORTED
// bucket: platform   PS2 file: Projects/Driver4/GameState/Ps2/CInputMap_Pause_PS2.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/GameState/Ps2/CInputMap_Pause_PS2.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x17f038 CInputMap_Pause::DefineInputMap
void CInputMap_Pause::DefineInputMap(struct CAutoPtr_IRegisterInputMap_int_ piInputMap, GAMEPAD_ID unused1) {
	// vtable[8]: RegisterInputAction(GAMEPAD_BUTTON, EInputAction, unsigned int)
	IRegisterInputMap *map = piInputMap.m_pPointer;
	map->RegisterInputAction((GAMEPAD_BUTTON)0x8, (EInputAction)0, 0x20u);
	map->RegisterInputAction((GAMEPAD_BUTTON)0x10, (EInputAction)1, 0x20u);
}

// 0x39f050 CInputMap_Pause::~CInputMap_Pause
CInputMap_Pause::~CInputMap_Pause() {
	// empty in original (behaviourally)
	// PS2: only the vtable pointer store and `__in_chrg & 1 -> delete` (C++ delete does it).
}

