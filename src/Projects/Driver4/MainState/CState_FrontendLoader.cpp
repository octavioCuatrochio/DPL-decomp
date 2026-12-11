// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/MainState/CState_FrontendLoader.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/MainState/CState_FrontendLoader.cpp
#include "dpl.h"

// 0x1d9b78 CState_FrontendLoader::Step
void CState_FrontendLoader::Step() {
	GetParentStateHandler()->AdvanceToNextState();
}

// 0x3a96e0 CState_FrontendLoader::~CState_FrontendLoader
CState_FrontendLoader::~CState_FrontendLoader() {
	// empty in original: only resets the vtable pointer; delete is done by C++.
}
