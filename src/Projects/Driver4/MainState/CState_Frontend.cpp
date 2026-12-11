// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/MainState/CState_Frontend.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/MainState/CState_Frontend.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "ps2_libc.h"
#include "vu0_math.h"
#include <string.h>
#include <strings.h>

// 0x1d9008 CState_Frontend::OnEnterState
void CState_Frontend::OnEnterState() {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 t;
	// creator_function_return_type p;
	// struct CState_Frontend *pToCopy;
	// struct CState_Frontend *from;
	// struct CState_Frontend *p;
	memorylogging_marker((char *)"FRONTEND - ENTER");
	VEHICLE_SELECTION_HACK__AllocateVehicleSelectionHackTable();
	gs_LevelList.Initialise();
	AddState(EStateType_FrontendLoader);
	AddState(EStateType_ChooseCity);
	AddState(EStateType_MULoadSaveProfile);
	m_timeOnEntry.time_ = (int32)AP_COP0_COUNT();
	m_bNoController = false;
	((CLoadingScreen *)_7hamster_g_aSingletons[ESingletonType_LoadingScreen])->Activate(false);
	((CSound *)_7hamster_g_aSingletons[ESingletonType_Sound])->SetTimeFactor(1.0f);
	((CSound *)_7hamster_g_aSingletons[ESingletonType_Sound])->SetVolume(SoundSource_MASTER, 1.0f);
	((IMenuManager *)_7hamster_g_aSingletons[ESingletonType_MenuManager])->LoadMenu((char *)"GUI\\DEV", (EMenu)1, false);
	_7hamster_g_aSingletons[ESingletonType_FrontendMusic] = hamster__CreateObject(ESingletonType_FrontendMusic);
	((CFrontendMusic *)_7hamster_g_aSingletons[ESingletonType_FrontendMusic])->Initialise((char *)"SOUNDS\\FEMUSIC.DAT");
	static_cast<CUserCommandProxy *>(_7hamster_g_aSingletons[0x10])->RegisterCommand(CAutoPtr_IUserCommand_int_{static_cast<IUserCommand *>(this)});
	m_impl.OnEnterState();
}

// 0x1d9150 CState_Frontend::OnLeaveState
void CState_Frontend::OnLeaveState() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CState_Frontend *pToCopy;
	// struct CState_Frontend *from;
	// struct CState_Frontend *p;
	// uint32 t;
	unsigned char moodByte = 0;
	int moodInt = 2;
	IRenderer *renderer = (IRenderer *)_7hamster_g_aSingletons[4];
	renderer->SetMoodPrivate((ERendererMood)4, &moodByte);
	renderer->SetMoodPrivate((ERendererMood)5, &moodInt);
	m_impl.OnLeaveState();
	void_hamster__DeleteSingletonObjectVar_CFrontendMusic_(ESingletonType_FrontendMusic);
	IMenuManager *menu = (IMenuManager *)_7hamster_g_aSingletons[ESingletonType_MenuManager];
	menu->UnLoadMenu((EMenu)1);
	if (menu->IsLoaded((EMenu)2)) {
		menu->UnLoadMenu((EMenu)2);
	}
	static_cast<CUserCommandProxy *>(_7hamster_g_aSingletons[0x10])->UnregisterCommand(CAutoPtr_IUserCommand_int_{static_cast<IUserCommand *>(this)});
	int32 elapsed = (int32)((uint32)AP_COP0_COUNT() - (uint32)m_timeOnEntry.time_);
	float seed = (float)elapsed * vu0_from_bits(0x31690453) * vu0_from_bits(0x4640e400);
	ps2_srand((unsigned int)(int)seed);
	RemoveState(EStateType_MULoadSaveProfile);
	RemoveState(EStateType_ChooseCity);
	RemoveState(EStateType_FrontendLoader);
	gs_LevelList.Shutdown();
	renderer = (IRenderer *)_7hamster_g_aSingletons[4];
	renderer->SetRendererMode((ERendererMode)3);
	CTaskManager *tasks = (CTaskManager *)_7hamster_g_aSingletons[ESingletonType_TaskManager];
	while (!tasks->AreYouDoneYet()) {
		tasks->Step();
	}
	renderer->SetRendererMode((ERendererMode)0);
	VEHICLE_SELECTION_HACK__FreeVehicleSelectionHackTable();
	memorylogging_marker((char *)"FRONTEND - EXIT");
}

// 0x1d9388 CState_Frontend::ProcessCommand
void CState_Frontend::ProcessCommand(char *szCommand, char *szParameters) {
	// locals in the PS2 build (incl. inlined callees):
	// char *str;
  long lVar1;
  uint64_t uVar2;
  
  lVar1 = strncasecmp((char *)"Movie=",szCommand,6);
  if (lVar1 == 0) {
    ((CMenuMovie *)(_7hamster_g_aSingletons[0x53]))->SetActiveMovie(szCommand + 6);
  }
  else {
    lVar1 = strcmp(szCommand,(char *)"settings_accept");
    if (lVar1 == 0) {
      ((CMenuManager *)(_7hamster_g_aSingletons[0x4f]))->DropBack((EMenu)(1), 0);
    }
    else {
      lVar1 = strcasecmp((char *)"game_now",szCommand);
      if (lVar1 == 0) {
        this->EnterGame(0);
      }
      else {
        lVar1 = strcasecmp((char *)"game_then",szCommand);
        if (lVar1 == 0) {
          this->EnterGame(1);
        }
        else {
          lVar1 = strcasecmp((char *)"continuegame",szCommand);
          if (lVar1 == 0) {
            this->ContinueGame();
          }
          else {
            lVar1 = strncasecmp(szCommand,(char *)"network_launch_",0xf);
            if (lVar1 == 0) {
              lVar1 = strcasecmp((char *)"then",szCommand + 0xf);
              if (lVar1 == 0) {
                this->EnterGame(0x35);
              }
              lVar1 = strcasecmp((char *)"now",szCommand + 0xf);
              if (lVar1 == 0) {
                this->EnterGame(0x36);
              }
            }
            else {
              lVar1 = strcasecmp(szCommand,(char *)"loadsave");
              if (lVar1 == 0) {
                (this)->SetNextState(EStateType_MULoadSaveProfile);
              }
              else {
                uVar2 = strlen((char *)"dev_");
                lVar1 = strncmp(szCommand,(char *)"dev_",uVar2);
                if (lVar1 == 0) {
                  this->ProcessDevelopmentCommand(szCommand, szParameters);
                }
              }
            }
          }
        }
      }
    }
  }
  return;
}

// 0x1d9590 CState_Frontend::ProcessDevelopmentCommand
void CState_Frontend::ProcessDevelopmentCommand(char *szCommand, char *szParameters) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned short utfName[128];
	// UTF16 *dest;
	// char *ascii;
	// uint32 nTemp;
	CGameMenuLink *link = (CGameMenuLink *)_7hamster_g_aSingletons[ESingletonType_GameMenuLink];
	unsigned short *utf = CState_Frontend__ProcessDevelopmentCommand__utfName;
	const char *ascii;
	if (strcasecmp("dev_txt_level_name", szCommand) == 0) {
		ascii = gs_LevelList.GetLevelName(-1);
	} else if (strcasecmp("dev_prev_level", szCommand) == 0) {
		gs_LevelList.PreviousLevel();
		return;
	} else if (strcasecmp("dev_next_level", szCommand) == 0) {
		gs_LevelList.NextLevel();
		return;
	} else if (strcasecmp("dev_enter_game", szCommand) == 0) {
		EnterGame((uint32)gs_LevelList.GetLevelIndex());
		return;
	} else if (strcasecmp("dev_val_level_number", szCommand) == 0) {
		link->SetValue((int32)gs_LevelList.GetLevelIndex());
		return;
	} else if (strcasecmp("dev_val_total_level", szCommand) == 0) {
		link->SetValue((int32)gs_LevelList.GetNumLevels());
		return;
	} else if (strcasecmp("dev_prev_startpoint", szCommand) == 0) {
		gs_LevelList.PreviousStartPoint();
		return;
	} else if (strcasecmp("dev_next_startpoint", szCommand) == 0) {
		gs_LevelList.NextStartPoint();
		return;
	} else if (strcasecmp("dev_txt_startpoint", szCommand) == 0) {
		ascii = gs_LevelList.GetCurrentStartPointName();
	} else if (strcasecmp("dev_prev_vehicle", szCommand) == 0) {
		VEHICLE_SELECTION_HACK__PrevVehicle();
		return;
	} else if (strcasecmp("dev_next_vehicle", szCommand) == 0) {
		VEHICLE_SELECTION_HACK__NextVehicle();
		return;
	} else if (strcasecmp("dev_txt_vehicle", szCommand) == 0) {
		ascii = VEHICLE_SELECTION_HACK__GetCurrentVehicleName();
	} else if (strcasecmp("dev_prev_char", szCommand) == 0) {
		uint32 ch = gs_LevelList.GetCurrentCharacter();
		if (ch != 0) {
			gs_LevelList.SetCurrentCharacter(ch - 1);
		}
		return;
	} else if (strcasecmp("dev_next_char", szCommand) == 0) {
		uint32 ch = gs_LevelList.GetCurrentCharacter();
		if (ch < 0xcd) {
			gs_LevelList.SetCurrentCharacter(ch + 1);
		}
		return;
	} else if (strcasecmp("dev_val_char", szCommand) == 0) {
		link->SetValue((int32)gs_LevelList.GetCurrentCharacter());
		return;
	} else {
		return;
	}
	// widen the ascii name (signed chars) into utfName
	while (*ascii != '\0') {
		*utf++ = (unsigned short)(short)*ascii++;
	}
	*utf = 0;
	link->SetText((UTF16 *)CState_Frontend__ProcessDevelopmentCommand__utfName);
}

// 0x1d9988 CState_Frontend::EnterGame
void CState_Frontend::EnterGame(uint32 nLevel) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 level;
	((IInitialisationData *)_7hamster_g_aSingletons[ESingletonType_InitialisationData])->Initialise();
	CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[ESingletonType_ProfileSettings];
	profile->SetGameDefaults();
	profile->m_current.sGameSettings.uLevel = nLevel;
	gReloadLevel = 0xffffffff;
	GetParentStateHandler()->SetNextState(EStateType_Reload);
}

// 0x1d9a30 CState_Frontend::ContinueGame
void CState_Frontend::ContinueGame() {
	((IInitialisationData *)_7hamster_g_aSingletons[ESingletonType_InitialisationData])->Initialise();
	CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[ESingletonType_ProfileSettings];
	if ((int)profile->m_current.sGameSettings.uGarage == -1) {
		EnterGame(1);
	} else {
		gReloadLevel = 0xffffffff;
		GetParentStateHandler()->SetNextState(EStateType_Reload);
	}
}

// 0x1d9b08 CState_Frontend::Step
void CState_Frontend::Step() {
  ((CStateHandlerImpl_detail__impl *)(&this->m_impl))->Step();
  return;
}

// 0x3a9580 CState_Frontend::CState_Frontend
CState_Frontend::CState_Frontend() {
  fixed_list_node_pointers *pfVar1;
  
  pfVar1 = &(this->m_impl).m_contStates.m_end;
  (this->m_impl).m_contStates.m_allocator.m_next_free =
       (fixed_list_node_pointers *)&(this->m_impl).m_contStates;
  (this->m_impl).m_contStates.m_end.prev = pfVar1;

  (this->m_impl).m_contStates.m_allocator.m_num_freed = 0;
  (this->m_impl).m_contStates.m_allocator.m_size = 0;
  (this->m_impl).m_contStates.m_end.next = pfVar1;
}

// 0x3a95c0 CState_Frontend::~CState_Frontend
CState_Frontend::~CState_Frontend() {


  return;
}

