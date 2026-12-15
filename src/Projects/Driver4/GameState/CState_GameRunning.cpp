// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/GameState/CState_GameRunning.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/GameState/CState_GameRunning.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <string.h>
#include <strings.h>
#include <stdlib.h>

// PS2 cvt.w.s: truncate toward zero, saturating.
static inline int gr_f2i(float f) {
	if (f >= 2147483648.0f) return 0x7fffffff;
	if (f <= -2147483648.0f) return (int)0x80000000;
	return (int)f;
}

// 0x16e190 SetGameSpeedMultiplier
void SetGameSpeedMultiplier(float speed) {
	CState_GameRunning *state = (CState_GameRunning *)_7hamster_g_aSingletons[0x93];
	float scaled = speed * 120.0f;
	state->m_simulation_stepper.m_paused = (scaled == 0.0f);
	if (scaled != 0.0f) {
		const float kTick = vu0_from_bits(0x31690453u);
		const float kScale = vu0_from_bits(0x4d8ca000u);
		int oldStepTime = *(int *)&state->m_simulation_stepper.m_step_time.difference_;
		int oldRemain = *(int *)&state->m_simulation_stepper.m_step_remain.difference_;
		float ratio = ((float)oldRemain * kTick) / ((float)oldStepTime * kTick);
		int newStepTime = gr_f2i((1.0f / scaled) * kScale);
		*(int *)&state->m_simulation_stepper.m_step_time.difference_ = newStepTime;
		*(int *)&state->m_simulation_stepper.m_step_remain.difference_ = gr_f2i(ratio * ((float)newStepTime * kTick) * kScale);
	}
}

// 0x16e240 CState_GameRunning::CState_GameRunning
CState_GameRunning::CState_GameRunning() {
	// PS2: vtable stores; members (LocalisedString, CInGameMenuHandler) are constructed by the C++ ctor
	this->m_simulation_stepper.m_speed_multiplier = 1.0f;
	this->m_simulation_stepper.m_next = &this->m_simulation_stepper;
	this->m_simulation_stepper.m_prev = &this->m_simulation_stepper;
	this->m_simulation_stepper.m_game_state = this;
	this->m_simulation_stepper.m_StallCount = 0;
	g_bMissionFailed = false;
	this->m_bControllerEnabled = true;
	this->m_bDeadMenuQueuing = false;
	this->m_StepWatch = 10;
	_7hamster_g_aSingletons[0xa8] = hamster__CreateObject(ESingletonType_LifeSystem);
	((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->Initialise();
	((CGameOverlayManager *)_7hamster_g_aSingletons[0x80])->EnableOverlays(true);
	((CGameOverlayManager *)_7hamster_g_aSingletons[0x80])->EnableOverheadMap(true);
	((IRenderer *)_7hamster_g_aSingletons[4])->SetRendererMode((ERendererMode)5);
	g_bGamePaused = false;
	this->m_bVisualsManagerCreated = true;
	this->m_bMenuActive = false;
	this->m_bInMenu = false;
	this->m_fStringTime = 0.0f;
	this->m_nSuspendViewportCalls = 0;
	this->m_nHideOverlaysCalls = 0;
	CAutoPtr_IUserCommand_int_ command;
	command.m_pPointer = static_cast<IUserCommand *>(this);
	((IUserCommandProxy *)_7hamster_g_aSingletons[0x10])->RegisterCommand(command);
	CLoop *loop = (CLoop *)hamster__CreateObject(EFactoryType_BackupLoop);
	hamster__GetFactoryName(EFactoryType_BackupLoop);
	this->m_piLoop.m_pPointer = loop;
}

// 0x16e390 CState_GameRunning::~CState_GameRunning
CState_GameRunning::~CState_GameRunning() {
	((CWipeManager *)_7hamster_g_aSingletons[0xa0])->ResetWipes();
	void_hamster__SHamsterDelete d;
	d(this->m_piLoop.m_pPointer);
	CAutoPtr_IUserCommand_int_ command;
	command.m_pPointer = static_cast<IUserCommand *>(this);
	((IUserCommandProxy *)_7hamster_g_aSingletons[0x10])->UnregisterCommand(command);
	((CGameOverlayManager *)_7hamster_g_aSingletons[0x80])->EnableOverlays(false);
	((CGameOverlayManager *)_7hamster_g_aSingletons[0x80])->EnableOverheadMap(false);
	bool era = (int)((IInitialisationData *)_7hamster_g_aSingletons[0x4e])->GetEra() != 0;
	SpooledEntryID vehicleEntry = (SpooledEntryID)(era ? 0xb : 0x2d);
	((SpoolableResourceManager *)_7hamster_g_aSingletons[0x4c])->ReleaseEntity(SpooledPackageType_Vehicles, vehicleEntry, nullptr, ESpoolPriority_Required);
	SpooledEntryID skinEntry = (SpooledEntryID)(era ? 0x58 : 0x38);
	((SpoolableResourceManager *)_7hamster_g_aSingletons[0x4c])->ReleaseEntity(SpooledPackageType_CharacterSkins, skinEntry, nullptr, ESpoolPriority_Required);
	uint32 currentCharacter = gs_LevelList.GetCurrentCharacter();
	SpooledEntryID characterEntry = (SpooledEntryID)currentCharacter;
	if ((currentCharacter & 0xffff) == 0) {
		characterEntry = (SpooledEntryID)4;
		if (!era) {
			characterEntry = (SpooledEntryID)0x1d;
		}
	}
	((SpoolableResourceManager *)_7hamster_g_aSingletons[0x4c])->ReleaseEntity(SpooledPackageType_CharacterSkins, characterEntry, nullptr, ESpoolPriority_Required);
	void_hamster__DeleteSingletonObjectVar_CLifeSystem_(ESingletonType_LifeSystem);
	// PS2: m_simulation_stepper / m_MenuHandler / m_MileometerCheatString destructors run (inlined unlink + member dtors)
}

// 0x16e538 CState_GameRunning::Step
void CState_GameRunning::Step() {
	if (g_bFinishJumpToGarage) {
		this->GetParentStateHandler()->SetNextState(EStateType_VEdit);
		g_bFinishJumpToGarage = false;
	}
	this->HandleMileometerCheats();
	this->HandleAutoSaveAfterEraChange();
	this->HandleVeditTeleport();
	this->HandleAutoUnlockZeroCost();
	if (((SpoolableResourceManager *)_7hamster_g_aSingletons[0x4c])->GetStatus() != SpoolStatus_RequiredDataNotPresent) {
		if (this->m_bControllerEnabled != false) {
			this->HandleStartAndNoControllButtons();
		}
		bool menuActive = this->m_MenuHandler.MenuActive();
		this->m_bInMenu = menuActive;
		if (menuActive) {
			this->m_MenuHandler.Step();
		} else if (g_bGamePaused != false) {
			g_bGamePaused = false;
		}
	}
	this->HandleAutoSaveFinish();
	int stepWatch = this->m_StepWatch - 1;
	if (this->m_StepWatch < 1) {
		memorylogging_marker((char *)"GAME - RUNNING");
		stepWatch = 0xe10;
	}
	this->m_StepWatch = stepWatch;
}

// 0x16e640 CState_GameRunning::ProcessCommand
void CState_GameRunning::ProcessCommand(char *szCommand, char *szParameters) {
	char *movie = nullptr;
	if (strcmp(szCommand, "ingamemenu_enter") == 0) {
		speed__SetCameraSpeedMultiplier(1.0f);
		((CSound *)_7hamster_g_aSingletons[0x1c])->SetTimeFactor(1.0f);
		((CGameSoundManager *)_7hamster_g_aSingletons[0x5e])->Pause();
		((CGameMusicManager *)_7hamster_g_aSingletons[0x68])->Pause();
		return;
	}
	if (strcmp(szCommand, "ingamemenu_leave") == 0) {
		((CGameMusicManager *)_7hamster_g_aSingletons[0x68])->UnPause();
		((CGameSoundManager *)_7hamster_g_aSingletons[0x5e])->UnPause();
		((IInputManager_detail *)_7hamster_g_aSingletons[0x74])->Reconnect();
		((IInputManager_detail *)_7hamster_g_aSingletons[0x75])->Reconnect();
		return;
	}
	IUserCommandProxy *proxy = (IUserCommandProxy *)_7hamster_g_aSingletons[0x10];
	CAutoPtr_IUserCommand_int_ noCommand;
	noCommand.m_pPointer = nullptr;
	if (strcasecmp(szCommand, "Play") == 0) {
		if (this->m_bDeadMenuQueuing != false) {
			this->TriggerDeadMenu();
			this->m_bDeadMenuQueuing = false;
			return;
		}
		this->m_MenuHandler.DeactivateMenu();
		return;
	}
	if (strcmp(szCommand, "suspendviewports") == 0) {
		int different = strcmp(szParameters, "true");
		if (g_bGamePaused == false) {
			((CLifeVisuals *)_7hamster_g_aSingletons[0xad])->Enable(different != 0);
		}
		return;
	}
	if (strcmp(szCommand, "pm_credits") == 0) {
		movie = (char *)"FMV\\CREDITS.XMV";
	} else if (strcmp(szCommand, "pm_extras") == 0) {
		long which = atoi(szParameters);
		if (which == 2) {
			movie = (char *)"FMV\\EXTRAS\\BOCRASHES.XMV";
		} else if (which < 3) {
			if (which != 1) {
				return;
			}
			movie = (char *)"FMV\\EXTRAS\\GPTRAILER.XMV";
		} else if (which == 3) {
			movie = (char *)"FMV\\EXTRAS\\BOCHASES.XMV";
		} else {
			if (which != 4) {
				return;
			}
			movie = (char *)"FMV\\EXTRAS\\INTERVIEW.XMV";
		}
	}
	if (movie != nullptr) {
		((CInGameMovie *)_7hamster_g_aSingletons[0x9d])->PlayMovie(movie, false, false, 0);
		return;
	}
	if (strcmp(szCommand, "pm_new_game") == 0) {
		this->m_MenuHandler.DeactivateMenu();
		((IInitialisationData *)_7hamster_g_aSingletons[0x4e])->Initialise();
		CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
		profile->SetCheatDefaults();
		profile->SetGameDefaults();
		profile->m_current.sGameSettings.uLevel = 1;
		gReloadLevel = 0xffffffff;
		proxy->IssueCommand((char *)"reload", noCommand);
		return;
	}
	if (strcmp(szCommand, "playerdead") == 0) {
		if (g_bMissionFailed == false) {
			this->TriggerDeadMenu();
		}
		return;
	}
	if (strcmp(szCommand, "restart") == 0) {
		g_bDisallowPauseMenuOnly = false;
		g_bNoContScrFromDeathCam = false;
		this->m_MenuHandler.DeactivateMenu();
		garage_store__SeverModVehicleConnectionToProfile();
		((CProfileSettings *)_7hamster_g_aSingletons[0xa1])->RestoreBackupVEdit();
		if (g_softSaveData.bActive == false) {
			proxy->IssueCommand((char *)"reload", noCommand);
		} else {
			this->GetParentStateHandler()->SetNextState(EStateType_GameRetry);
		}
		proxy->IssueCommand((char *)"ingamemenu_leave", noCommand);
		return;
	}
	if (strcmp(szCommand, "pm_respawn") == 0) {
		((CWipeManager *)_7hamster_g_aSingletons[0xa0])->ResetWipes();
		if (this->InTestTrackMode()) {
			this->SetTestTrackActive(false);
		}
		((CGameOverlayManager *)_7hamster_g_aSingletons[0x80])->EnableOverlays(true);
		((CGameOverlayManager *)_7hamster_g_aSingletons[0x80])->EnableOverheadMap(true);
		proxy->IssueCommand((char *)"restart", noCommand);
		g_bGamePaused = false;
		return;
	}
	if (strcmp(szCommand, "reload") == 0 || strcmp(szCommand, "frontend") == 0) {
		this->m_MenuHandler.DeactivateMenu();
		return;
	}
	if (strcmp(szCommand, "vedit_enter") == 0) {
		this->m_MenuHandler.DeactivateMenu();
		if (garage_store__TestTrackActive()) {
			IPlayer *player = ((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->GetPlayer(EPlayer1);
			CAutoPtr_CCharacter_int_ character = player->GetCharacter();
			character.m_pPointer->EnterVehicleImmediate(_12garage_store_piModVehicle, EVehicleDoor_FrontLeft, true);
		}
		g_bFinishJumpToGarage = SetupJumpToGarage();
		if (g_bFinishJumpToGarage) {
			((IStateHandler *)_7hamster_g_aSingletons[0x91])->SetNextState(EStateType_Teleport);
			return;
		}
		this->GetParentStateHandler()->SetNextState(EStateType_VEdit);
		return;
	}
	if (strcasecmp(szCommand, "launch_vedit_teleport_scr") == 0) {
		g_bGamePaused = true;
		this->m_MenuHandler.ActivateMenu(EMenuPause, false);
		((IMenuManager *)_7hamster_g_aSingletons[0x4f])->SetScreen((EMenu)2, (char *)"Tport", 0);
		return;
	}
	if (strcmp(szCommand, "mu_saveprofile") == 0) {
		g_bNewGameRequestCreate = false;
	} else {
		if (strcmp(szCommand, "mu_newgame") != 0) {
			if (strcmp(szCommand, "disablepausecontrol") == 0) {
				this->m_bControllerEnabled = false;
				return;
			}
			if (strcmp(szCommand, "enablepausecontrol") == 0) {
				this->m_bControllerEnabled = true;
				return;
			}
			if (strcmp(szCommand, "pm_dev_enter") == 0) {
				((CGameOverlayManager *)_7hamster_g_aSingletons[0x80])->EnableOverheadMap(false);
				((CLifeVisuals *)_7hamster_g_aSingletons[0xad])->Enable(true);
				return;
			}
			if (strcmp(szCommand, "pm_dev_leave") == 0) {
				((CGameOverlayManager *)_7hamster_g_aSingletons[0x80])->EnableOverheadMap(true);
				((CLifeVisuals *)_7hamster_g_aSingletons[0xad])->Enable(false);
			}
			return;
		}
		g_bNewGameRequestCreate = true;
	}
	this->GetParentStateHandler()->SetNextState(EStateType_MULoadSaveProfile);
}

// 0x16ed20 CState_GameRunning::HandleAutoSaveAfterEraChange
void CState_GameRunning::HandleAutoSaveAfterEraChange() {
  if ((g_bEraChanged) && ((*(char *)&((CLoadingScreen *)(_7hamster_g_aSingletons[ESingletonType_LoadingScreen]))->m_bActive) == '\0')) {
    (*(uint *)&((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->m_current.sGameSettings.uLevel) =
         (uint)((*(int *)&((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->m_current.sGameSettings.uLevel) == 0);
    ((CAutoSaveHandler *)(_7hamster_g_aSingletons[ESingletonType_AutoSaveHandler]))->RequestAutoSave(EAutoSaveType_All);
    g_bEraChanged = false;
  }
  return;
}

// 0x16ed80 CState_GameRunning::HandleVeditTeleport
void CState_GameRunning::HandleVeditTeleport() {
	if (_11veditGarage_g_TeleportRequest == eGarageNone) {
		return;
	}
	MAm4 matrix;
	// inlined MAm4 default constructor: identity
	memset(&matrix, 0, sizeof(matrix));
	AP_F4(matrix.m_Matrix.col[0])[0] = 1.0f;
	AP_F4(matrix.m_Matrix.col[1])[1] = 1.0f;
	AP_F4(matrix.m_Matrix.col[2])[2] = 1.0f;
	AP_F4(matrix.m_Matrix.col[3])[3] = 1.0f;
	eGarages garage;
	bool havePosition = true;
	if (_11veditGarage_g_TeleportRequest == eGarageJersey) {
		matrix.setYRotation(vu0_from_bits(0x4096cbe5u));
		garage = eGarageJersey;
	} else if (_11veditGarage_g_TeleportRequest < eGarageLaGuardia) {
		if (_11veditGarage_g_TeleportRequest != eGarageHuntsPoint) {
			havePosition = false;
			garage = eGarageNone;
		} else {
			matrix.setYRotation(vu0_from_bits(0x40490fdcu));
			garage = eGarageHuntsPoint;
		}
	} else if (_11veditGarage_g_TeleportRequest == eGarageLaGuardia) {
		matrix.setYRotation(vu0_from_bits(0x3fc90fdcu));
		garage = eGarageLaGuardia;
	} else {
		if (_11veditGarage_g_TeleportRequest != eGarageSafehouse) {
			havePosition = false;
			garage = eGarageNone;
		} else {
			matrix.setYRotation(0.0f);
			garage = eGarageSafehouse;
		}
	}
	if (havePosition) {
		MAv4 exitPosition = veditGarage__GetGarageExitPosition(garage);
		AP_F4(matrix.m_Matrix.col[3])[0] = AP_F4(exitPosition.m_Vector)[0];
		AP_F4(matrix.m_Matrix.col[3])[1] = AP_F4(exitPosition.m_Vector)[1];
		AP_F4(matrix.m_Matrix.col[3])[2] = AP_F4(exitPosition.m_Vector)[2];
		AP_F4(matrix.m_Matrix.col[3])[3] = AP_F4(exitPosition.m_Vector)[3];
	}
	((ITeleport *)_7hamster_g_aSingletons[0x96])->RequestTeleport(matrix, true);
	((IStateHandler *)_7hamster_g_aSingletons[0x91])->SetNextState(EStateType_Teleport);
	_11veditGarage_g_TeleportRequest = eGarageNone;
}

// 0x16eee0 CState_GameRunning::HandleDeadMoneyDeduction
void CState_GameRunning::HandleDeadMoneyDeduction() {
	// locals in the PS2 build (incl. inlined callees):
	// int32 nCur;
  bool bVar1;
  CLifeProgression *this_00;
  IPlayer *pIVar2;
  CAutoPtr_CCharacter_int_ CVar3;
  EType__10_7258 EVar4;
  int32 money;
  int nCur;
  
  nCur = (*(int *)&((CProfileSettings *)(_7hamster_g_aSingletons[0xa1]))->m_current.sGameSettings.iMoney);
  g_nDeadMoneyCount = nCur;
  CLifeProgression &__rv613182 = GetLifeProgression();
  this_00 = &__rv613182;
  bVar1 = ((CLifeProgression *)(this_00))->CLifeProgression::PlayingPlotOrMiniLifeEvent();
  if (!bVar1) {
    pIVar2 = ((CLifeSystem *)(_7hamster_g_aSingletons[0xa8]))->CLifeSystem::GetPlayer(EPlayer1);
    CVar3 = (pIVar2)->GetCharacter();
    bVar1 = ((CVar3.m_pPointer))->IsDead();
    if ((bVar1) && (bVar1 = ((CProfileSettings *)(_7hamster_g_aSingletons[0xa1]))->CProfileSettings::IsCheatActive(eCheat_ZeroCost), !bVar1)) {
      EVar4 = ((CLevelList *)(&gs_LevelList))->CLevelList::GetEra();
      if (EVar4 == Now) {
        nCur = nCur + -5000;
      }
      else {
        nCur = nCur + -500;
      }
      money = 0;
      if (-1 < nCur) {
        money = nCur;
      }
      ((CProfileSettings *)(_7hamster_g_aSingletons[0xa1]))->CProfileSettings::SetMoney(money);
    }
  }
  return;
}

// 0x16efc8 CState_GameRunning::HandleMileometerCheats
void CState_GameRunning::HandleMileometerCheats() {
	CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
	float miles = profile->m_current.sGameSettings.fOdometer * vu0_from_bits(0x3a22e384u);
	int cheat = -1;
	int index = 0;
	if ((miles < 666.0f) || (676.0f <= miles)) {
		if ((700.0f <= miles) && (miles < 710.0f)) {
			cheat = eCheat_NUM_CHEATCODE_UNLOCKABLE;
			index = 0x11;
		} else if ((800.0f <= miles) && (miles < 810.0f)) {
			cheat = eCheat_ShortestDay;
			index = 0x10;
		} else if (!(miles < 900.0f) && miles < 910.0f) {
			cheat = eCheat_FarOut;
			index = 0x12;
		}
	} else {
		cheat = eCheat_BodySnatchers;
		index = 0xf;
	}
	if (cheat != -1) {
		if (!profile->IsCheatUnlocked((ECheat)cheat)) {
			profile->UnlockCheat((ECheat)cheat);
			UTF16 *utfString = ((CGenericStringManager *)_7hamster_g_aSingletons[0xa3])->GetString(EGenericTextID_MU, index);
			this->m_MileometerCheatString.SetUTFString(utfString);
			// PS2 builds the by-value argument with an explicit copy ctor
			((CLifeSystemCommentLog *)_7hamster_g_aSingletons[0xb5])->AddMissionComment(this->m_MileometerCheatString, 7.0f, true);
			this->m_fStringTime = 8.0f;
		}
	}
	float stringTime = this->m_fStringTime;
	if (0.0f < stringTime) {
		float remaining = stringTime - 0.008333334f;
		this->m_fStringTime = remaining;
		if (remaining <= 0.0f) {
			((CLifeSystemCommentLog *)_7hamster_g_aSingletons[0xb5])->RemoveMissionComment(this->m_MileometerCheatString);
		}
	}
}

// 0x16f268 CState_GameRunning::TriggerDeadMenu
void CState_GameRunning::TriggerDeadMenu() {
  bool bVar1;
  
  if ((this->m_bDeadMenuQueuing == false) && (bVar1 = ((CInGameMenuHandler *)(&this->m_MenuHandler))->CInGameMenuHandler::MenuActive(), bVar1)) {
    this->m_bDeadMenuQueuing = true;
  }
  else {
    g_bNoContScrFromDeathCam = false;
    g_bMissionFailed = true;
    ((CInGameMenuHandler *)(&this->m_MenuHandler))->CInGameMenuHandler::DeactivateMenu();
    ((CInGameMenuHandler *)(&this->m_MenuHandler))->CInGameMenuHandler::ActivateMenu(EMenuPause, false);
    ((CGameOverlayManager *)(_7hamster_g_aSingletons[0x80]))->CGameOverlayManager::DisableFullscreenMap();
    ((CGameOverlayManager *)(_7hamster_g_aSingletons[0x80]))->CGameOverlayManager::EnableOverlays(false);
    ((CGameOverlayManager *)(_7hamster_g_aSingletons[0x80]))->CGameOverlayManager::EnableOverheadMap(false);
    ((CMenuManager *)(_7hamster_g_aSingletons[0x4f]))->SetScreen((EMenu)(2), (char *)"MisFailed", 0);
    ((IUserCommandProxy *)_7hamster_g_aSingletons[EObjectType_UserCommandProxy])->IssueCommand((char *)"ingamemenu_enter", CAutoPtr_IUserCommand_int_{nullptr});
    speed__SetMasterSpeedMultiplier(1.0f);
    g_bGamePaused = true;
    this->HandleDeadMoneyDeduction();
  }
  return;
}

// 0x16f378 CState_GameRunning::HandleAutoUnlockZeroCost
void CState_GameRunning::HandleAutoUnlockZeroCost() {
  bool isCheatActive;
  
  if (g_bOverRideAutoZeroCost) {
    if ((*(int *)&((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->m_current.sGameSettings.iMoney) < 999999) {
      g_bOverRideAutoZeroCost = false;
    }
  }
  else {
    isCheatActive = ((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->IsCheatActive(eCheat_ZeroCost);
    if ((!isCheatActive) && (0xf423e < (*(int *)&((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->m_current.sGameSettings.iMoney))) {
      ((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->UnlockCheat(eCheat_ZeroCost);
      ((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->EnableCheat(eCheat_ZeroCost);
    }
  }
  return;
}

// 0x16f410 CState_GameRunning::HandleStartAndNoControllButtons
void CState_GameRunning::HandleStartAndNoControllButtons() {
	CGamepad *gamepad = (CGamepad *)_7hamster_g_aSingletons[0x20];
	if (this->m_MenuHandler.m_NoController != false) {
		return;
	}
	CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
	IMenuManager *menuManager = (IMenuManager *)_7hamster_g_aSingletons[0x4f];
	CAutoSaveHandler *autoSave = (CAutoSaveHandler *)_7hamster_g_aSingletons[0xbe];
	if (gamepad->IsPressed(GAMEPAD1, BUTTON_NOCONTROLLER) && profile->m_iProgressiveCount < 1 &&
	    ((CLoadingScreen *)_7hamster_g_aSingletons[0x9f])->m_bActive == false) {
		if (autoSave->GetAutoSaveStatus() != EAutoSaveHandlerStatus_Busy) {
			EMenu activeMenu = menuManager->GetActiveMenuID();
			bool notMainMenu = (int)activeMenu != 2;
			if (notMainMenu) {
				EMenuSelect menu = garage_store__TestTrackActive() ? EMenuTRPause : EMenuPause;
				this->m_MenuHandler.ActivateMenu(menu, true);
			}
			this->m_MenuHandler.SetNoController(true, notMainMenu);
			this->m_bInMenu = true;
			this->m_MenuHandler.m_NoController = true;
			g_bNoController = true;
			g_bGamePaused = true;
		}
	} else {
		if (gamepad->IsPressed(GAMEPAD1, BUTTON_START) && !gamepad->WasPressed(GAMEPAD1, BUTTON_START) &&
		    g_bDisallowPauseMenuOnly == false && !(g_TutSimSpeed < 1.0f)) {
			EAutoSaveHandlerStatus autoSaveStatus = autoSave->GetAutoSaveStatus();
			if (this->m_MenuHandler.MenuActive()) {
				if (profile->m_iProgressiveCount < 1) {
					char *screenTag = menuManager->GetScreenTag((EMenu)2);
					bool deadMenuQueuing;
					if (strcmp(screenTag, "Setting") == 0) {
						if (this->m_MenuHandler.m_bSettingsChanged != false) {
							autoSave->RequestAutoSave(EAutoSaveType_Settings);
						}
					}
					deadMenuQueuing = this->m_bDeadMenuQueuing;
					if (deadMenuQueuing == false) {
						if (g_bMissionFailed == false) {
							this->m_MenuHandler.DeactivateMenu();
						}
					} else {
						this->TriggerDeadMenu();
						this->m_bDeadMenuQueuing = false;
					}
				}
			} else {
				if (autoSaveStatus == EAutoSaveHandlerStatus_Busy) {
					this->m_MenuHandler.m_bAutoSaving = true;
				}
				EMenuSelect menu = garage_store__TestTrackActive() ? EMenuTRPause : EMenuPause;
				this->m_MenuHandler.ActivateMenu(menu, false);
				g_bGamePaused = true;
			}
		}
	}
}

// 0x16f670 SpeedDependentTimeFrame::Step
void SpeedDependentTimeFrame::Step() {
	((SpoolableResourceManager *)_7hamster_g_aSingletons[0x4c])->Step(true);
	if (((SpoolableResourceManager *)_7hamster_g_aSingletons[0x4c])->GetStatus() == SpoolStatus_RequiredDataNotPresent) {
		this->m_game_state->GetParentStateHandler()->AdvanceToNextState();
	} else {
		if (g_bGamePaused == false) {
			((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->Step();
			((CWipeManager *)_7hamster_g_aSingletons[0xa0])->SpeedDependentStep();
			((CInGameSubtitles *)_7hamster_g_aSingletons[0x82])->Step();
			if (_13fromveditwipe_bPendingGameRunning != false) {
				_13fromveditwipe_bPendingGameRunning = false;
			}
		}
		*(float *)_7hamster_g_aSingletons[ESingletonType_Time] = 0.0f;
	}
}

// 0x16f860 CState_GameRunning::OnEnterState
void CState_GameRunning::OnEnterState() {
  CLoop *this_00;
  
  this_00 = (this->m_piLoop).m_pPointer;
  (this->m_simulation_stepper).m_StallCount = 0;
  this_00->AddTimeFrame((ITimeFrame *)&this->m_simulation_stepper, 120.0f);
  return;
}

// 0x16f890 CState_GameRunning::OnLeaveState
void CState_GameRunning::OnLeaveState() {
  speed__SetMasterSpeedMultiplier(1.0f);
  speed__SetCameraSpeedMultiplier(1.0f);
  ((CLoop *)((this->m_piLoop).m_pPointer))->RemoveTimeFrame((ITimeFrame *)&this->m_simulation_stepper);
  return;
}

// 0x16f8e0 CState_GameRunning::InTestTrackMode
bool CState_GameRunning::InTestTrackMode() {
  bool garage_store__TestTrackActive2;
  
                    /* end of inlined section */
  garage_store__TestTrackActive2 = garage_store__TestTrackActive();
  return garage_store__TestTrackActive2;
}

// 0x16f900 CState_GameRunning::SetTestTrackActive
void CState_GameRunning::SetTestTrackActive(bool b) {
  garage_store__SetTestTrackActive(b);
  return;
}

// 0x16f920 CState_GameRunning::HandleAutoSaveFinish
void CState_GameRunning::HandleAutoSaveFinish() {
	if (this->m_MenuHandler.m_bAutoSaving != false &&
	    ((CAutoSaveHandler *)_7hamster_g_aSingletons[0xbe])->GetAutoSaveStatus() == EAutoSaveHandlerStatus_Idle) {
		IMenuManager *menuManager = (IMenuManager *)_7hamster_g_aSingletons[0x4f];
		char *screen = garage_store__TestTrackActive() ? (char *)"TRMain" : (char *)"Main";
		menuManager->SetScreen((EMenu)2, screen, 0);
		this->m_MenuHandler.m_bAutoSaving = false;
	}
}

// 0x16f9c0 SpeedDependentTimeFrame::TimeUpdate
void SpeedDependentTimeFrame::TimeUpdate(struct difference unused0) {
  if (!g_bGamePaused) {
    *(float *)_7hamster_g_aSingletons[ESingletonType_Time] =
         1.0f - ((float)(*(int *)&this->m_step_remain.difference_) * 3.390842e-09f) /
               ((float)(*(int *)&this->m_step_time.difference_) * 3.390842e-09f);
  }
  return;
}

// 0x16fa10 HackyTimeframeUpdater
void HackyTimeframeUpdater(struct difference diff) {
  ((CLoop *)((*(CLoop **)&((CState_GameRunning *)(_7hamster_g_aSingletons[EStateType_GameRunning]))->m_piLoop.m_pPointer)))->CLoop::DoLoopIteration(diff);
  return;
}

// 0x39cd48 SpeedDependentTimeFrame::~SpeedDependentTimeFrame
SpeedDependentTimeFrame::~SpeedDependentTimeFrame() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;

  // inlined ~ITimeFrame (chain unlink) at the end of the PS2 body: the ported base destructor does it after this body

  return;
}

