// STATUS: PORTED untested: 0x1da0b0(PS2 emulation timeout; reviewed twice vs asm)
// bucket: manual   PS2 file: Projects/Driver4/MainState/CState_LoadEssentials.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/MainState/CState_LoadEssentials.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1da0b0 CState_LoadEssentials::OnEnterState
void CState_LoadEssentials::OnEnterState() {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
	((CFontManager *)_7hamster_g_aSingletons[ESingletonType_FontManager])->Initialise((char *)"LANG:FONTS\\FONT.BNK");
	CGenericStringManager *strings = (CGenericStringManager *)hamster__CreateObject(ESingletonType_GenericStringManager);
	_7hamster_g_aSingletons[0xa3] = strings;
	strings->CGenericStringManager::LoadText(EGenericTextID_MU, (char *)"LANG:TEXT\\GENERIC.TXT");
	strings->CGenericStringManager::LoadText(EGenericTextID_VehicleNames, (char *)"LANG:TEXT\\VEHNAMES.TXT");
	while (!((CTaskManager *)_7hamster_g_aSingletons[ESingletonType_TaskManager])->AreYouDoneYet()) {
		((CTaskManager *)_7hamster_g_aSingletons[ESingletonType_TaskManager])->Step();
	}
	_7hamster_g_aSingletons[0xa5] = hamster__CreateObject(ESingletonType_RendererTextures);
	_7hamster_g_aSingletons[0xa4] = hamster__CreateObject(ESingletonType_GlobalTextures);
	CLoadingScreen *loading = (CLoadingScreen *)hamster__CreateObject(ESingletonType_LoadingScreen);
	_7hamster_g_aSingletons[0x9f] = loading;
	loading->CLoadingScreen::Initialise((char *)"OVERLAYS\\LOADING.GFX");
	if (gs_LevelList.CLevelList::GetForcedLevel() == -1) {
		((CMenuManager *)_7hamster_g_aSingletons[ESingletonType_MenuManager])->LoadMenu((char *)"GUI\\FRONTEND", (EMenu)2, false);
	}
	ReadVVars();
	((CSoundSystem *)_7hamster_g_aSingletons[0x1b])->CSoundSystem::Initialise((char *)"AUDIO:SOUNDS\\SOUND.GSD");
	((CMenuSound *)_7hamster_g_aSingletons[ESingletonType_MenuSound])->Initialise((char *)"SOUNDS\\MENU.DAT");
	while (!((CTaskManager *)_7hamster_g_aSingletons[ESingletonType_TaskManager])->AreYouDoneYet()) {
		((CTaskManager *)_7hamster_g_aSingletons[ESingletonType_TaskManager])->Step();
	}
	((CSoundSystem *)_7hamster_g_aSingletons[0x1b])->CSoundSystem::FlushCache();
}

// 0x1da2c0 CState_LoadEssentials::Step
void CState_LoadEssentials::Step() {
  IStateHandler *pIVar1;
  
                    /* end of inlined section */
  pIVar1 = (this)->GetParentStateHandler()
  ;
  (pIVar1)->GoToPreviouslySetState();
  return;
}

// 0x1da300 CState_LoadEssentials::OnLeaveState
void CState_LoadEssentials::OnLeaveState() {
  return;
}

// 0x3a9840 CState_LoadEssentials::~CState_LoadEssentials
CState_LoadEssentials::~CState_LoadEssentials() {

  return;
}

