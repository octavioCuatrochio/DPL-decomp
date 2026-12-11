// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/MainState/CState_GameAssets.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/MainState/CState_GameAssets.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1d9bd8 CState_GameAssets::OnEnterState
void CState_GameAssets::OnEnterState() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CState_GameAssets *pToCopy;
	// struct CState_GameAssets *from;
	// struct CState_GameAssets *p;
		CState_Movie *pMovie = (CState_Movie *)_7hamster_g_aSingletons[EStateType_Movie];
	if (this->m_asset == EGameAsset_Legal) {
		pMovie->SetMovieFile((char *)"TERR:FMV\\LEGAL.XMV", false, false, 5, -1.0f);
	} else if (this->m_asset == EGameAsset_Filename) {
		pMovie->SetMovieFile(this->m_szFilename, false, false, 0, -1.0f);
	} else {
		this->MovieCompleted();
		return;
	}
	CAutoPtr_IMovieCompletion_int_ completion;
	completion.m_pPointer = this ? (IMovieCompletion *)this : nullptr;
	pMovie->SetMovieCompletionInterface(completion);
	((CState_Main *)_7hamster_g_aSingletons[EStateType_Main])->SetNextState(EStateType_Movie);
}

// 0x1d9d20 CState_GameAssets::OnLeaveState
void CState_GameAssets::OnLeaveState() {
		CAutoPtr_IMovieCompletion_int_ completion;
	completion.m_pPointer = nullptr;
	((CState_Movie *)_7hamster_g_aSingletons[EStateType_Movie])->SetMovieCompletionInterface(completion);
}

// 0x1d9d58 CState_GameAssets::MovieCompleted
void CState_GameAssets::MovieCompleted() {
		IStateHandler *pHandler = this->GetParentStateHandler();
	pHandler->GoToPreviouslySetState();
}

// 0x3a9740 CState_GameAssets::~CState_GameAssets
CState_GameAssets::~CState_GameAssets() {


  return;
}

// 0x3a9778 CState_GameAssets::SetAssetToShow
void CState_GameAssets::SetAssetToShow(EGameAsset asset) {
  this->m_asset = asset;
  return;
}

// 0x3a9780 CState_GameAssets::SetAssetFilename
void CState_GameAssets::SetAssetFilename(char *szFilename) {
  strcpy(this->m_szFilename,szFilename);
  return;
}

