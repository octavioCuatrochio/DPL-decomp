// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/MainState/CState_Intro.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/MainState/CState_Intro.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1d9db8 CState_Intro::Step
void CState_Intro::Step() {
	int state = this->m_state;
	this->m_state = state + 1;
	EStateType nextState;
	switch (state) {
	case 0: {
		CSystemConfig *pConfig = (CSystemConfig *)(_7hamster_g_aSingletons[8]);
		if (pConfig->GetPlayMode() == ePlayMode_Launched) {
			((CSoundSystem *)(_7hamster_g_aSingletons[0x1b]))->FlushCache();
			this->m_state = 4;
		} else {
			if (pConfig->GetPlayMode() != ePlayMode_Launched_Alt) {
				return;
			}
			((CSoundSystem *)(_7hamster_g_aSingletons[0x1b]))->FlushCache();
			this->m_state = 6;
		}
		return;
	}
	case 1:
		((IGameAssets *)(_7hamster_g_aSingletons[0x86]))->SetAssetToShow(EGameAsset_Legal);
		nextState = EStateType_GameAssets;
		break;
	case 2:
		nextState = EStateType_LoadEssentials;
		break;
	case 3:
		((IGameAssets *)(_7hamster_g_aSingletons[0x86]))->SetAssetFilename((char *)"FMV\\ATARI.XMV");
		((IGameAssets *)(_7hamster_g_aSingletons[0x86]))->SetAssetToShow(EGameAsset_Filename);
		nextState = EStateType_GameAssets;
		break;
	case 5:
		nextState = EStateType_MUBootUp;
		break;
	case 6: {
		CAutoPtr_IUserCommand_int_ noSender;
		noSender.m_pPointer = nullptr;
		((CUserCommandProxy *)(_7hamster_g_aSingletons[0x10]))->IssueCommand((char *)"bootup_over", noSender);
		((CMenuManager *)(_7hamster_g_aSingletons[0x4f]))->UnLoadMenu((EMenu)2);
		CProfileSettings *pProfile = (CProfileSettings *)(_7hamster_g_aSingletons[0xa1]);
		if ((eGarages)pProfile->m_current.sGameSettings.uGarage == eGarageNone) {
			pProfile->SetGameDefaults();
			pProfile->m_current.sGameSettings.uLevel = 1;
		} else {
			MAv4 garagePosition = veditGarage__GetGarageDisplayPosition((eGarages)pProfile->m_current.sGameSettings.uGarage);
			((IInitialisationData *)(_7hamster_g_aSingletons[0x4e]))->SetStartLocation(garagePosition);
			gReloadLevel = 0xffffffffu;
		}
		nextState = EStateType_Reload;
		break;
	}
	case 7:
		this->m_state = 7;
		return;
	default:
		return;
	}
	this->GetParentStateHandler()->SetNextState(nextState);
}

// 0x3a97e0 CState_Intro::~CState_Intro
CState_Intro::~CState_Intro() {

  return;
}

