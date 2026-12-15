// STATUS: PORTED untested: 0x1d83b0(PS2 null singleton) 0x1d84a0(PS2 null singleton) 0x1d8500(PS2 null singleton) | all untested asm-reviewed line by line 2026-12-12
// bucket: auto   PS2 file: Projects/Driver4/MainState/CLoadState.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/MainState/CLoadState.cpp
#include "dpl.h"

// 0x1d83b0 CLoadState::Step
void CLoadState::Step() {
	IDataManager *dataManager = (IDataManager *)_7hamster_g_aSingletons[ESingletonType_DataManager];
	if (m_bCallLoad) {
		dataManager->Load();
		m_bCallLoad = false;
	}
	if (dataManager->AreYouDoneYet()) {
		((SpoolableResourceManager *)_7hamster_g_aSingletons[0x4c])->Step(false);
		if (((SpoolableResourceManager *)_7hamster_g_aSingletons[0x4c])->GetStatus() == SpoolStatus_Idle) {
			GetParentStateHandler()->AdvanceToNextState();
		}
	}
}

// 0x1d84a0 CLoadState::OnEnterState
void CLoadState::OnEnterState() {
	m_bCallLoad = true;
	((IRenderer *)_7hamster_g_aSingletons[4])->SetRendererMode(RM_FASTLOAD);
	((IFramework *)_7hamster_g_aSingletons[0xc])->DisableLoopPause();
	((CLoadingScreen *)_7hamster_g_aSingletons[0x9f])->Activate(false);
}

// 0x1d8500 CLoadState::OnLeaveState
void CLoadState::OnLeaveState() {
	((IFramework *)_7hamster_g_aSingletons[0xc])->EnableLoopPause();
	((IRenderer *)_7hamster_g_aSingletons[4])->SetRendererMode(RM_NORMAL);
}

// 0x3a9178 CLoadState::~CLoadState
CLoadState::~CLoadState() {
	// empty in original: only resets the vtable pointer; delete is done by C++.
}
