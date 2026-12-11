// STATUS: PORTED untested: 0x16dc30(PS2 hangs/crashes on null singletons; reviewed by hand twice)
// bucket: auto   PS2 file: Projects/Driver4/GameState/CState_Game.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/GameState/CState_Game.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "ps2_libc.h"
#include <string.h>
#include <strings.h>
#include <stdlib.h>

// 0x16dc30 CState_Game::OnEnterState
void CState_Game::OnEnterState() {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
	// struct CState_Game *pToCopy;
	// struct CState_Game *from;
	// struct CState_Game *p;
	memorylogging_marker((char *)"GAME - ENTER");
	this->AddState(EStateType_Loading);
	this->AddState(EStateType_LoadMission);
	this->AddState(EStateType_Spooling);
	this->AddState(EStateType_Release);
	_7hamster_g_aSingletons[0x70] = hamster__CreateObject(ESingletonType_Rumble);
	((CRumble *)_7hamster_g_aSingletons[0x70])->Initialise();
	_7hamster_g_aSingletons[0xa0] = hamster__CreateObject(ESingletonType_WipeManager);
	((CWipeManager *)_7hamster_g_aSingletons[0xa0])->Initialise();
	this->m_bChangeMode = false;
	_7hamster_g_aSingletons[0x82] = hamster__CreateObject(ESingletonType_InGameSubtitles);
	_7hamster_g_aSingletons[0x9d] = hamster__CreateObject(ESingletonType_InGameMovie);
	_7hamster_g_aSingletons[1] = hamster__CreateObject(ESingletonType_GameRepository);
	((IGameRepository *)_7hamster_g_aSingletons[1])->Initialise();
	static_cast<CUserCommandProxy *>(_7hamster_g_aSingletons[0x10])->RegisterCommand(CAutoPtr_IUserCommand_int_{static_cast<IUserCommand *>(this)});
	this->m_impl.OnEnterState();
}

// 0x16dd58 CState_Game::OnLeaveState
void CState_Game::OnLeaveState() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CState_Game *pToCopy;
	// struct CState_Game *from;
	// struct CState_Game *p;
	// struct CAutoPtr_IRelease_int_ piRelease;
	this->m_impl.OnLeaveState();
	static_cast<CUserCommandProxy *>(_7hamster_g_aSingletons[0x10])->UnregisterCommand(CAutoPtr_IUserCommand_int_{static_cast<IUserCommand *>(this)});
	IRelease *release = (IRelease *)_7hamster_g_aSingletons[0x98];
	active &shutdownActive = ri__singleton_shutdown_detail__active___get();
	if (shutdownActive.b != false) {
		while (!release->HasFinishedLoading()) {
		}
		release->Unload();
		while (!release->HasFinishedUnloading()) {
		}
	}
	void_hamster__DeleteSingletonObjectVar_IGameRepository_(ESingletonType_GameRepository);
	void_hamster__DeleteSingletonObjectVar_CInGameMovie_(ESingletonType_InGameMovie);
	void_hamster__DeleteSingletonObjectVar_CInGameSubtitles_(ESingletonType_InGameSubtitles);
	void_hamster__DeleteSingletonObjectVar_CWipeManager_(ESingletonType_WipeManager);
	void_hamster__DeleteSingletonObjectVar_CRumble_(ESingletonType_Rumble);
	this->RemoveState(EStateType_Release);
	this->RemoveState(EStateType_Spooling);
	this->RemoveState(EStateType_LoadMission);
	this->RemoveState(EStateType_Loading);
	((IRenderer *)_7hamster_g_aSingletons[4])->SetRendererMode((ERendererMode)3);
	CTaskManager *tasks = (CTaskManager *)_7hamster_g_aSingletons[9];
	while (!tasks->AreYouDoneYet()) {
		tasks->Step();
	}
	((IRenderer *)_7hamster_g_aSingletons[4])->SetRendererMode((ERendererMode)0);
	memorylogging_marker((char *)"GAME - EXIT");
}

// 0x16df48 CState_Game::ProcessCommand
void CState_Game::ProcessCommand(char *unused0, char *szCommand) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SReleaseStateEvent event;
	// PS2 asm: the command string is the first argument ($5); the second one is unused.
	bool stopSounds = true;
	if (strcmp(unused0, "restart") != 0) {
		if (strcmp(unused0, "reload") == 0) {
			SReleaseStateEvent event;
			event.m_state = (ESingletonType)EStateType_Reload;
			_Q310fuz_detail5eventt10list_entry1Z18SReleaseStateEvent_end.next->fuz_event_receiver_call(event);
			gReloadLevel = 0xffffffff;
			this->SetNextState(EStateType_Release);
		} else if (strncasecmp(unused0, "levelswitch_", 0xc) == 0) {
			SReleaseStateEvent event;
			gReloadLevel = (uint32)atoi(unused0 + 0xc);
			event.m_state = (ESingletonType)EStateType_Reload;
			_Q310fuz_detail5eventt10list_entry1Z18SReleaseStateEvent_end.next->fuz_event_receiver_call(event);
			this->SetNextState(EStateType_Release);
		} else if (strcmp(unused0, "frontend") == 0) {
			SReleaseStateEvent event;
			event.m_state = (ESingletonType)EStateType_Frontend;
			_Q310fuz_detail5eventt10list_entry1Z18SReleaseStateEvent_end.next->fuz_event_receiver_call(event);
			this->SetNextState(EStateType_Release);
		} else {
			stopSounds = false;
		}
	}
	if (stopSounds) {
		((CGameSoundManager *)_7hamster_g_aSingletons[0x5e])->StopAllSounds();
		((CInGameSubtitles *)_7hamster_g_aSingletons[0x82])->Deactivate();
	}
}

// 0x16e110 CState_Game::CheckForStateChange
bool CState_Game::CheckForStateChange() {
  bool bVar1;
  
                    /* end of inlined section */
  if (this->m_bChangeMode == false) {
    bVar1 = ((CStateHandlerImpl_detail__impl *)(&this->m_impl))->CheckForStateChange();
  }
  else {
    this->m_bChangeMode = false;
    (this)->SetNextState(EStateType_Loading);
    ((CStateHandlerImpl_detail__impl *)(&this->m_impl))->CheckForStateChange();
    bVar1 = true;
  }
  return bVar1;
}

// 0x39c730 CState_Game::CState_Game
CState_Game::CState_Game() {
  fixed_list_node_pointers *pfVar1;
  
  pfVar1 = &(this->m_impl).m_contStates.m_end;
  (this->m_impl).m_contStates.m_allocator.m_next_free =
       (fixed_list_node_pointers *)&(this->m_impl).m_contStates;
  (this->m_impl).m_contStates.m_end.prev = pfVar1;

  (this->m_impl).m_contStates.m_allocator.m_num_freed = 0;
  (this->m_impl).m_contStates.m_allocator.m_size = 0;
  (this->m_impl).m_contStates.m_end.next = pfVar1;
}

// 0x39c7c0 CState_Game::~CState_Game
CState_Game::~CState_Game() {


  return;
}

