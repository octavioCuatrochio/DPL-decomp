// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/CState_LifeEventLoading.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/CState_LifeEventLoading.cpp
#include "dpl.h"

// 0x16fbf8 CState_LifeEventLoading::OnEnterState
void CState_LifeEventLoading::OnEnterState() {
	((CGameOverlayManager *)_7hamster_g_aSingletons[ESingletonType_GameOverlayManager])->EnableOverlays(false);
	((CGameOverlayManager *)_7hamster_g_aSingletons[ESingletonType_GameOverlayManager])->EnableOverheadMap(false);
	((CLoadingScreen *)_7hamster_g_aSingletons[ESingletonType_LoadingScreen])->Activate(false);
}

// 0x16fc40 CState_LifeEventLoading::OnLeaveState
void CState_LifeEventLoading::OnLeaveState() {
	((CGameOverlayManager *)_7hamster_g_aSingletons[ESingletonType_GameOverlayManager])->EnableOverlays(true);
	((CGameOverlayManager *)_7hamster_g_aSingletons[ESingletonType_GameOverlayManager])->EnableOverheadMap(true);
}

// 0x16fc80 CState_LifeEventLoading::Step
void CState_LifeEventLoading::Step() {
	((SpoolableResourceManager *)_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager])->Step(false);
	if (((SpoolableResourceManager *)_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager])->GetStatus() != SpoolStatus_RequiredDataNotPresent) {
		GetParentStateHandler()->AdvanceToNextState();
	}
}

// 0x39cf98 CState_LifeEventLoading::~CState_LifeEventLoading
CState_LifeEventLoading::~CState_LifeEventLoading() {
	// empty in original (only the vtable reset and optional delete, done by C++)
}
