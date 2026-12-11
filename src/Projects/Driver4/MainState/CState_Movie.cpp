// STATUS: PORTED untested: 0x1da868(PS2 crashed every trial; reviewed twice); string at 0x43b4e8 in SetMovieFile = "FMV\\OBJECTIVES_2006.XMV" (checked against the ELF)
// bucket: auto   PS2 file: Projects/Driver4/MainState/CState_Movie.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/MainState/CState_Movie.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1da868 CState_Movie::OnEnterState
void CState_Movie::OnEnterState() {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
	IInputManager_detail *inputManager = (IInputManager_detail *)_7hamster_g_aSingletons[0x76];
	this->m_skip[0].input_ = inputManager->get_input((EInputAction)0x1d);
	this->m_skip[0].was_pressed_ = false;
	inputManager = (IInputManager_detail *)_7hamster_g_aSingletons[0x76];
	this->m_skip[1].input_ = inputManager->get_input((EInputAction)0xb);
	this->m_skip[1].was_pressed_ = false;
	IMoviePlayer *moviePlayer = (IMoviePlayer *)hamster__CreateObject(EFactoryType_MoviePlayer);
	hamster__GetFactoryName(EFactoryType_MoviePlayer);
	this->m_piMoviePlayer.m_pPointer = moviePlayer;
	moviePlayer->Initialise(this->m_movieFilename, this->m_subtitleFilename, this->m_bLooping, this->m_bHoldLastFrame, this->m_fTimeToPlay, this->m_bShowTextBox);
	uint32 moodData = 1;
	((IRenderer *)_7hamster_g_aSingletons[4])->SetMoodPrivate((ERendererMood)5, &moodData);
	struct CAutoPtr_IDrawToViewport_int_ drawTo;
	drawTo.m_pPointer = static_cast<IDrawToViewport *>(this->m_piMoviePlayer.m_pPointer);
	((IGenericViewport *)_7hamster_g_aSingletons[0x7f])->RegisterViewport(drawTo);
}

// 0x1da990 CState_Movie::OnLeaveState
void CState_Movie::OnLeaveState() {
	// locals in the PS2 build (incl. inlined callees):
	// struct void_hamster__SHamsterDelete d;
	struct CAutoPtr_IDrawToViewport_int_ drawTo;
	drawTo.m_pPointer = static_cast<IDrawToViewport *>(this->m_piMoviePlayer.m_pPointer);
	((IGenericViewport *)_7hamster_g_aSingletons[0x7f])->UnregisterViewport(drawTo);
	uint32 moodData = 2;
	((IRenderer *)_7hamster_g_aSingletons[4])->SetMoodPrivate((ERendererMood)5, &moodData);
	void_hamster__SHamsterDelete d;
	d(this->m_piMoviePlayer.m_pPointer);
	this->m_piCompletion.m_pPointer = nullptr;
	this->m_piMoviePlayer.m_pPointer = nullptr;
}

// 0x1daa20 CState_Movie::Step
void CState_Movie::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// char movieFilename[64];
	char movieFilename[64];
	this->m_iTimeToSkipable = this->m_iTimeToSkipable - 1;
	if (this->m_iTimeToSkipable < 0) {
		bool skipped = false;
		if (this->m_skip[0].input_.m_pPointer->IsPressed()) {
			skipped = (this->m_skip[0].was_pressed_ == false);
		}
		if (!skipped) {
			if (this->m_skip[1].input_.m_pPointer->IsPressed()) {
				skipped = (this->m_skip[1].was_pressed_ == false);
			}
		}
		if (skipped) {
			this->m_piMoviePlayer.m_pPointer->SkipMovie();
			IInputManager_detail *simulationInput = (IInputManager_detail *)_7hamster_g_aSingletons[0x74];
			if (simulationInput != nullptr) {
				simulationInput->Reconnect();
			}
			IInputManager_detail *visualsInput = (IInputManager_detail *)_7hamster_g_aSingletons[0x75];
			if (visualsInput != nullptr) {
				visualsInput->Reconnect();
			}
		}
	}
	this->m_skip[0].was_pressed_ = this->m_skip[0].input_.m_pPointer->IsPressed();
	this->m_skip[1].was_pressed_ = this->m_skip[1].input_.m_pPointer->IsPressed();
	this->m_piMoviePlayer.m_pPointer->Step();
	if (this->m_piMoviePlayer.m_pPointer->AreYouDoneYet()) {
		if (strncasecmp(this->m_movieFilename, "FMV\\mission_", 0xc) == 0) {
			struct CAutoPtr_IMovieCompletion_int_ completion = this->m_piCompletion;
			this->OnLeaveState();
			sprintf(movieFilename, "FMV\\OBJECTIVES_%s", this->m_movieFilename + 0xc);
			this->SetMovieFile(movieFilename, false, true, 1, -1.0f);
			this->OnEnterState();
			this->m_piCompletion = completion;
		} else {
			if (this->m_piCompletion.m_pPointer != nullptr) {
				this->m_piCompletion.m_pPointer->MovieCompleted();
			}
			IStateHandler *parent = this->GetParentStateHandler();
			parent->SetNextState((EStateType)0x84);
		}
	}
}

// 0x1dac70 CState_Movie::SetMovieFile
void CState_Movie::SetMovieFile(char *szFilename, bool bLoop, bool bHoldLastFrame, int secondsToSkipable, float fTimeToPlay) {
	if (strncasecmp(szFilename, "FMV\\MISSION_", 0xc) == 0) {
		bHoldLastFrame = false;
	}
	strcpy(this->m_subtitleFilename, szFilename);
	int len = strlen(this->m_subtitleFilename);
	sprintf(this->m_subtitleFilename + len - 3, "SBN");
	if (strncasecmp(szFilename, "FMV\\OBJECTIVES_", 0xf) == 0) {
		if (((IInitialisationData *)_7hamster_g_aSingletons[0x4e])->GetEra() == 0) {
			sprintf(this->m_movieFilename, "FMV\\OBJECTIVES_1978.XMV");
		} else {
			sprintf(this->m_movieFilename, "FMV\\OBJECTIVES_2006.XMV");
		}
		this->m_bShowTextBox = false;
	} else {
		strcpy(this->m_movieFilename, szFilename);
		this->m_bShowTextBox = true;
	}
	this->m_fTimeToPlay = fTimeToPlay;
	this->m_bLooping = bLoop;
	this->m_bHoldLastFrame = bHoldLastFrame;
	this->m_iTimeToSkipable = secondsToSkipable * 0x78;
}

