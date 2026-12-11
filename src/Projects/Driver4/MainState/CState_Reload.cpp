// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/MainState/CState_Reload.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/MainState/CState_Reload.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3aa9f0 CState_Reload::~CState_Reload
CState_Reload::~CState_Reload() {

  return;
}

// 0x3aaa20 CState_Reload::OnEnterState
void CState_Reload::OnEnterState() {
	// locals in the PS2 build (incl. inlined callees):
	// char szFont[256];
	// ERendererMode old;
	CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[ESingletonType_ProfileSettings];
	IInitialisationData *initData = (IInitialisationData *)_7hamster_g_aSingletons[ESingletonType_InitialisationData];
	if ((int)profile->m_current.sGameSettings.uGarage != (int)eGarageNone) {
		MAv4 garagePosition = veditGarage__GetGarageDisplayPosition((eGarages)profile->m_current.sGameSettings.uGarage);
		initData->SetStartLocation(garagePosition);
	}
	gs_LevelList.Initialise();
	if (gReloadLevel == 0xffffffff) {
		initData->SetLevel(profile->m_current.sGameSettings.uLevel);
	} else {
		initData->SetLevel(gReloadLevel);
	}
	char szFont[256];
	sprintf(szFont, "LANG:FONTS\\%sFONT.BNK", gs_LevelList.GetFont());
	IFontManager *fontManager = (IFontManager *)_7hamster_g_aSingletons[ESingletonType_FontManager];
	if (strcasecmp(szFont, fontManager->GetFontFileName((RI_HFONT)0)) != 0) {
		((CLoadingScreen *)_7hamster_g_aSingletons[ESingletonType_LoadingScreen])->Deactivate();
		IRenderer *renderer = (IRenderer *)_7hamster_g_aSingletons[EObjectType_MainRenderer];
		ERendererMode old = renderer->GetRendererMode();
		renderer->SetRendererMode(RM_QUIT);
		fontManager->UnloadFont((RI_HFONT)0);
		while (!fontManager->AreYouDoneYet()) {
		}
		fontManager->LoadFont(szFont);
		while (!fontManager->AreYouDoneYet()) {
		}
		renderer->SetRendererMode(old);
	}
	gs_LevelList.Shutdown();
	((CLoadingScreen *)_7hamster_g_aSingletons[ESingletonType_LoadingScreen])->Activate(false);
	IStateHandler *parent = GetParentStateHandler();
	parent->SetNextState(EStateType_Game);
	g_bGamePaused = false;
}

