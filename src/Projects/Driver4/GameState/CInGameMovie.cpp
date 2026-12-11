// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/GameState/CInGameMovie.cpp

#include "dpl.h"

// 0x16d988 CInGameMovie::PlayMovie
void CInGameMovie::PlayMovie(char *szFilename, bool bLoop, bool bPauseAtEnd, int iTimeToSkippable) {
	((IUserCommandProxy *)_7hamster_g_aSingletons[0x10])->IssueCommand((char *)"suspendviewports true", CAutoPtr_IUserCommand_int_{nullptr});
	((struct CLoadingScreen *)_7hamster_g_aSingletons[0x9f])->Deactivate();
	struct CGameSoundManager *sound = (struct CGameSoundManager *)_7hamster_g_aSingletons[0x5e];
	this->m_bSound = !sound->m_bPaused;
	if (this->m_bSound) {
		((struct CGameSoundManager *)_7hamster_g_aSingletons[0x5e])->Pause();
	}
	struct CGameMusicManager *music = (struct CGameMusicManager *)_7hamster_g_aSingletons[0x68];
	this->m_bMusic = !music->m_bPaused;
	if (this->m_bMusic) {
		((struct CGameMusicManager *)_7hamster_g_aSingletons[0x68])->Pause();
	}
	struct CGameOverlayManager *overlays = (struct CGameOverlayManager *)_7hamster_g_aSingletons[0x80];
	overlays->EnableOverlays(false);
	overlays->EnableOverheadMap(false);
	((IMovieState *)_7hamster_g_aSingletons[0x9b])->SetMovieFile(szFilename, bLoop, bPauseAtEnd, iTimeToSkippable, -1.0f);
	((IMovieState *)_7hamster_g_aSingletons[0x9b])->SetMovieCompletionInterface(CAutoPtr_IMovieCompletion_int_{this});
	((IStateHandler *)_7hamster_g_aSingletons[0x83])->SetNextState((EStateType)0x9b);
}

// 0x16dad0 CInGameMovie::MovieCompleted
void CInGameMovie::MovieCompleted() {
	((IMovieState *)_7hamster_g_aSingletons[0x9b])->SetMovieCompletionInterface(CAutoPtr_IMovieCompletion_int_{nullptr});
	((IInputManager_detail *)_7hamster_g_aSingletons[0x76])->Reconnect();
	((IInputManager_detail *)_7hamster_g_aSingletons[0x74])->Reconnect();
	((IInputManager_detail *)_7hamster_g_aSingletons[0x75])->Reconnect();
	struct CGameOverlayManager *overlays = (struct CGameOverlayManager *)_7hamster_g_aSingletons[0x80];
	overlays->EnableOverlays(true);
	overlays->EnableOverheadMap(true);
	if (this->m_bMusic) {
		((struct CGameMusicManager *)_7hamster_g_aSingletons[0x68])->UnPause();
	}
	if (this->m_bSound) {
		((struct CGameSoundManager *)_7hamster_g_aSingletons[0x5e])->UnPause();
	}
	((IUserCommandProxy *)_7hamster_g_aSingletons[0x10])->IssueCommand((char *)"suspendviewports false", CAutoPtr_IUserCommand_int_{nullptr});
	((IStateHandler *)_7hamster_g_aSingletons[0x83])->GoToPreviouslySetState();
}
