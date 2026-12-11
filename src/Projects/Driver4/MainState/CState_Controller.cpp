// STATUS: PORTED untested: 0x1d8f88(Step: PS2 crashes on every input - g_aSingletons[0x9c] null/garbage; reviewed twice against asm: controllerStateTree->Step() via vtable[0x20/0x24]) 0x1d8fb8(CheckForStateChange: same PS2 crashes; reviewed twice: return controllerStateTree->CheckForStateChange() via vtable[0x38/0x3c])
// bucket: auto   PS2 file: Projects/Driver4/MainState/CState_Controller.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/MainState/CState_Controller.cpp
#include "dpl.h"

// 0x1d8f88 CState_Controller::Step
void CState_Controller::Step() {
	struct CControllerStateTree *controllerStateTree = (struct CControllerStateTree *)_7hamster_g_aSingletons[0x9c];
	controllerStateTree->Step();
}

// 0x1d8fb8 CState_Controller::CheckForStateChange
bool CState_Controller::CheckForStateChange() {
	struct CControllerStateTree *controllerStateTree = (struct CControllerStateTree *)_7hamster_g_aSingletons[0x9c];
	return controllerStateTree->CheckForStateChange();
}

// 0x3a9510 CState_Controller::~CState_Controller
CState_Controller::~CState_Controller() {
	// empty in original: the compiler resets the vptrs and deletes `this` when (__in_chrg & 1).
}
