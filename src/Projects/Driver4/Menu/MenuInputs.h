// STATUS: PORTED untested: 0x3ac6f0(PS2 null input-manager singleton) | 0x3ac6f0 asm-reviewed line by line 2026-12-12
// bucket: auto   PS2 file: Projects/Driver4/Menu/MenuInputs.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Menu/MenuInputs.h
#include "dpl.h"

// 0x3ac6f0 MenuInputs::MenuInputs
MenuInputs::MenuInputs() {
	IInputManager_detail *manager = (IInputManager_detail *)_7hamster_g_aSingletons[ESingletonType_InputManager_Frontend];
	for (int n = 0; n != 9; ++n) {
		inputs[n].input_ = manager->get_input((EInputAction)(5 + n));
		inputs[n].was_pressed_ = false;
	}
}
