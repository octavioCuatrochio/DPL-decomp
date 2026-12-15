// STATUS: PORTED untested: 0x169c08(SetNoController: PS2 crashes on null singleton/input) | 0x169c08 asm-reviewed line by line 2026-12-12
// bucket: manual   PS2 file: Projects/Driver4/GameState/CInGameMenuHandler.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/GameState/CInGameMenuHandler.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x167fa8 GetPlayerCarMods
struct sCustomCar *GetPlayerCarMods() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_CCharacter_int_ playerCharacterPtr;
	// struct CAutoPtr_IVehicle_int_ piVehicle;
  bool bVar1;
  IPlayer *player;
  CAutoPtr_CCharacter_int_ CVar3;
  CAutoPtr_IVehicle_int_ CVar4;
  sCustomCar *customCarData;
  
  player = ((CLifeSystem *)(_7hamster_g_aSingletons[ESingletonType_LifeSystem]))->GetPlayer(EPlayer1);
  if ((((player != nullptr) && (CVar3 = (player)->GetCharacter(), CVar3.m_pPointer != nullptr)) && (bVar1 = ((CVar3.m_pPointer))->IsDriving(), bVar1)) && (CVar4 = ((CVar3.m_pPointer))->GetVehicle(), CVar4.m_pPointer != nullptr)) {
    customCarData = ((CVar4.m_pPointer))->GetCustomCarData();
    return customCarData;
  }
  return nullptr;
}

// 0x168058 CInGameMenuHandler::CInGameMenuHandler
CInGameMenuHandler::CInGameMenuHandler() {
	// vtable and m_cCheatsKeyPadCode (CCheats_KeyPadCode ctor) are set up by the compiler, as on the PS2
	this->m_bMenuActive = false;
	this->m_bSpecialEdition = true;
	this->m_NoController = false;
	this->m_PMenuState = (EPMenuState)0;
	this->m_ActiveMenu = (EMenuSelect)0;
	this->m_eControlMode = (EControlMode)0;
	this->m_bNoContTriggeredFromGame = false;
	this->m_bAutoSaving = false;
	this->m_bSettingsChanged = false;
	this->m_bEnterCheatMode = false;
	this->m_bUpArrow = false;
	this->m_bDownArrow = false;
	this->m_nStatsArrowCount = 0;
	this->m_PerformanceBackup.fFDownforce = 0.0f;
	this->m_PerformanceBackup.fBrake = 0.0f;
	this->m_PerformanceBackup.fDampers = 0.0f;
	this->m_PerformanceBackup.fRDownforce = 0.0f;
	this->m_PerformanceBackup.fRideHeight = 0.0f;
	this->m_PerformanceBackup.fSprings = 0.0f;
	char *code = ((CSystemConfig *)_7hamster_g_aSingletons[8])->GetProductCode();   // vtable[16]
	if (strcasecmp(code, "BASLUS-21271") == 0) {
		this->m_bSpecialEdition = false;
	}
}

// 0x168118 CInGameMenuHandler::Step
void CInGameMenuHandler::Step() {
  bool bVar1;
  EMenuSelect EVar2;
  
  if (this->m_bMenuActive != false) {
    bVar1 = garage_store__IsTutorial();
    if (bVar1) {
      EVar2 = this->m_ActiveMenu;
    }
    else if ((*(char *)&((CGameSoundManager *)(_7hamster_g_aSingletons[0x5e]))->m_bPaused) == '\0') {
      ((CGameSoundManager *)(_7hamster_g_aSingletons[0x5e]))->CGameSoundManager::Pause();
      EVar2 = this->m_ActiveMenu;
    }
    else {
      EVar2 = this->m_ActiveMenu;
    }
    if (EVar2 == EMenuPause) {
      ((CMenuManager *)(_7hamster_g_aSingletons[0x4f]))->Step((EMenu)(2));
      this->HandleSettingsAutoSave();
      this->HandleFullScreenMap();
      this->HandleDeadMoney();
    }
    else if (EVar2 == EMenuTRPause) {
      ((CMenuManager *)(_7hamster_g_aSingletons[0x4f]))->Step((EMenu)(2));
    }
  }
  return;
}

// Inlined in ActivateMenu (0x1681e8): the pause-screen setup shared by EMenuPause / EMenuTRPause
static void IGMShowPauseScreen(CInGameMenuHandler *self, bool bWithNoContScreen, char *mainScreen) {
	IMenuManager *menus = (IMenuManager *)_7hamster_g_aSingletons[0x4f];
	if ((int)menus->GetActiveMenuID() == 2) {   // vtable[14]
		return;
	}
	((IMenuManager *)_7hamster_g_aSingletons[0x4f])->ActivateMenu((EMenu)2);   // vtable[10]
	if (bWithNoContScreen) {
		((IMenuManager *)_7hamster_g_aSingletons[0x4f])->SetScreen((EMenu)2, (char *)"NoContr", 0);   // vtable[24]
		self->m_bNoContTriggeredFromGame = true;
	} else if (self->m_bAutoSaving) {
		((IMenuManager *)_7hamster_g_aSingletons[0x4f])->SetScreen((EMenu)2, (char *)"ASaving", 0);
	} else {
		((IMenuManager *)_7hamster_g_aSingletons[0x4f])->SetScreen((EMenu)2, mainScreen, 0);
	}
}

// Inlined in DeactivateMenu (0x1684a0)
static void IGMReconnectInputs() {
	((IInputManager_detail *)_7hamster_g_aSingletons[0x74])->Reconnect();   // vtable[3]
	((IInputManager_detail *)_7hamster_g_aSingletons[0x75])->Reconnect();
}

// 0x1681e8 CInGameMenuHandler::ActivateMenu
void CInGameMenuHandler::ActivateMenu(EMenuSelect menu, bool bWithNoContScreen) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CInGameMenuHandler *pToCopy;
	// struct CInGameMenuHandler *from;
	// struct CInGameMenuHandler *p;
	// struct IUserCommand *from;
	if (menu == this->m_ActiveMenu) {
		return;
	}
	this->DeactivateMenu();
	this->m_bSettingsAutoSaving = false;
	this->m_bMenuActive = true;
	if (menu == EMenuPause) {
		this->m_ActiveMenu = EMenuPause;
		IGMShowPauseScreen(this, bWithNoContScreen, (char *)"MAIN");
		((CGameOverlayManager *)_7hamster_g_aSingletons[0x80])->EnableFullscreenMap();
	} else if (menu == EMenuTRPause) {
		this->m_ActiveMenu = EMenuTRPause;
		IGMShowPauseScreen(this, bWithNoContScreen, (char *)"TRMAIN");
		((CGameOverlayManager *)_7hamster_g_aSingletons[0x80])->EnableOverlays(false);
		((CGameOverlayManager *)_7hamster_g_aSingletons[0x80])->EnableOverheadMap(false);
	}
	struct CAutoPtr_IUserCommand_int_ me;
	me.m_pPointer = this;
	((IUserCommandProxy *)_7hamster_g_aSingletons[0x10])->RegisterCommand(me);   // vtable[3]
	struct CAutoPtr_IUserCommand_int_ none;
	none.m_pPointer = nullptr;
	((IUserCommandProxy *)_7hamster_g_aSingletons[0x10])->IssueCommand((char *)"ingamemenu_enter", none);   // vtable[5]
}

// 0x1684a0 CInGameMenuHandler::DeactivateMenu
void CInGameMenuHandler::DeactivateMenu() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CInGameMenuHandler *pToCopy;
	// struct CInGameMenuHandler *from;
	// struct CInGameMenuHandler *p;
	// struct IUserCommand *from;
	if (!this->m_bMenuActive) {
		return;
	}
	this->m_bMenuActive = false;
	struct CAutoPtr_IUserCommand_int_ none;
	none.m_pPointer = nullptr;
	((IUserCommandProxy *)_7hamster_g_aSingletons[0x10])->IssueCommand((char *)"ingamemenu_leave", none);
	if (this->m_ActiveMenu == EMenuPause) {
		((IMenuManager *)_7hamster_g_aSingletons[0x4f])->DeActivateMenu((EMenu)2);   // vtable[11]
		((CGameOverlayManager *)_7hamster_g_aSingletons[0x80])->DisableFullscreenMap();
		IGMReconnectInputs();
	} else if (this->m_ActiveMenu == EMenuTRPause) {
		((IMenuManager *)_7hamster_g_aSingletons[0x4f])->DeActivateMenu((EMenu)2);
		((CGameOverlayManager *)_7hamster_g_aSingletons[0x80])->EnableOverlays(true);
		((CGameOverlayManager *)_7hamster_g_aSingletons[0x80])->EnableOverheadMap(true);
		IGMReconnectInputs();
		garage_store__RefreshModVehicle();
	}
	struct CAutoPtr_IUserCommand_int_ me;
	me.m_pPointer = this;
	((IUserCommandProxy *)_7hamster_g_aSingletons[0x10])->UnregisterCommand(me);   // vtable[4]
	this->m_ActiveMenu = EMenuNONE;
}

// Inlined in ProcessCommand (0x168618)
static IMenuManager *IGMMenus() { return (IMenuManager *)_7hamster_g_aSingletons[0x4f]; }
static void IGMIssue(const char *cmd) {
	struct CAutoPtr_IUserCommand_int_ none;
	none.m_pPointer = nullptr;
	((IUserCommandProxy *)_7hamster_g_aSingletons[0x10])->IssueCommand((char *)cmd, none);   // vtable[5]
}

// 0x168618 CInGameMenuHandler::ProcessCommand
void CInGameMenuHandler::ProcessCommand(char *szCommand, char *szParams) {
	IGameMenuLink_Actions *link = (IGameMenuLink_Actions *)_7hamster_g_aSingletons[0x51];
	CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
	if (strcasecmp(szCommand, "exitMenu") == 0) {
		this->DeactivateMenu();
		return;
	}
	if (strcasecmp(szCommand, "stat_quit_game") == 0) {
		return;
	}
	if (strcmp(szCommand, "suspendviewports") == 0) {
		if (strcmp(szParams, "false") == 0) {
			IGMMenus()->ActivateMenu((EMenu)2);     // vtable[10]
		} else {
			IGMMenus()->DeActivateMenu((EMenu)2);   // vtable[11]
		}
		return;
	}
	if (strcmp(szCommand, "settings_accept") == 0) {
		this->m_bSettingsChanged = true;
		IGMMenus()->DropBack((EMenu)2, false);   // vtable[23]
		return;
	}
	if (strcmp(szCommand, "settings_changed") == 0) {
		this->m_bSettingsChanged = true;
		return;
	}
	if (strcmp(szCommand, "pm_do_autosave") == 0) {
		if (this->m_bSettingsChanged && ((CAutoSaveHandler *)_7hamster_g_aSingletons[0xbe])->RequestAutoSave((EAutoSaveType)0)) {
			this->m_bSettingsAutoSaving = true;
			IGMMenus()->AddScreen((EMenu)2, (char *)"ASaving", false);   // vtable[25]
		} else {
			this->m_bSettingsAutoSaving = false;
			IGMMenus()->SetScreen((EMenu)2, (char *)"Main", 0);   // vtable[24]
		}
		return;
	}
	if (strcmp(szCommand, "pm_asfailed_cont") == 0) {
		IGMMenus()->SetScreen((EMenu)2, (char *)"Main", 0);
		return;
	}
	if (strcmp(szCommand, "pm_enter_settings") == 0) {
		this->m_bSettingsChanged = false;
		profile->BackupCurrentSettings();
		return;
	}
	if (strcasecmp(szCommand, "ctrl_insert") == 0 && this->m_NoController) {
		if (g_bNoContScrFromDeathCam) {
			this->DeactivateMenu();
		} else if (!this->m_bNoContTriggeredFromGame && IGMMenus()->GetScreenStackDepth((EMenu)2) != 0) {   // vtable[18]
			IGMMenus()->DropBack((EMenu)2, false);
		} else if (garage_store__TestTrackActive()) {
			IGMMenus()->SetScreen((EMenu)2, (char *)"TRMain", 0);
		} else {
			IGMMenus()->SetScreen((EMenu)2, (char *)"main", 0);
		}
		this->m_NoController = false;
		g_bNoController = false;
		((IInputManager_detail *)_7hamster_g_aSingletons[0x74])->Reconnect();   // vtable[3]
		((IInputManager_detail *)_7hamster_g_aSingletons[0x75])->Reconnect();
		return;
	}
	if (strcasecmp(szCommand, "stat_territory") == 0) {
		int t = (int)((CSystemConfig *)_7hamster_g_aSingletons[8])->GetTerritory();   // vtable[19]
		int st;
		if (t == 1) {
			st = 1;
		} else if (t < 2) {
			st = 0;
		} else if (t < 4) {
			st = 2;
		} else {
			st = 0;
		}
		link->SetState((EMenuState)st);   // vtable[8]
		return;
	}
	if (strcasecmp(szCommand, "control_incar") == 0) {
		this->m_eControlMode = (EControlMode)0;
		return;
	}
	if (strcasecmp(szCommand, "control_onfoot") == 0) {
		this->m_eControlMode = (EControlMode)1;
		return;
	}
	if (strcasecmp(szCommand, "control_crane") == 0) {
		this->m_eControlMode = (EControlMode)2;
		return;
	}
	if (strcasecmp(szCommand, "control_innegotiator") == 0) {
		this->m_eControlMode = (EControlMode)3;
		return;
	}
	if (strcasecmp(szCommand, "val_controlmap") == 0) {
		link->SetValue((int32)this->m_eControlMode);   // vtable[11]
		return;
	}
	if (strcasecmp(szCommand, "stat_negotiator") == 0) {
		if (profile->m_current.sGameSettings.bGameCompleted) {
			return;
		}
		if (((CProfileSettings *)_7hamster_g_aSingletons[0xa1])->IsCheatUnlocked((ECheat)0xb)) {
			return;
		}
		link->SetState((EMenuState)2);
		return;
	}
	if (strcasecmp(szCommand, "stat_pmq_restart_quit") == 0) {
		link->SetValue((int32)this->m_PMenuState);
		return;
	}
	if (strcasecmp(szCommand, "pm_enter_quit") == 0) {
		this->m_PMenuState = (EPMenuState)3;
		return;
	}
	if (strcasecmp(szCommand, "pm_enter_restart") == 0) {
		this->m_PMenuState = (EPMenuState)0;
		return;
	}
	if (strcasecmp(szCommand, "pm_enter_era_now") == 0) {
		this->m_PMenuState = (EPMenuState)1;
		return;
	}
	if (strcasecmp(szCommand, "pm_enter_era_then") == 0) {
		this->m_PMenuState = (EPMenuState)2;
		return;
	}
	if (strcasecmp(szCommand, "pm_dropback") == 0) {
		IGMMenus()->DropBack((EMenu)2, false);
		return;
	}
	if (strcasecmp(szCommand, "pm_yes") == 0) {
		int st = (int)this->m_PMenuState;
		if (st == 1) {
			this->DeactivateMenu();
			IGMIssue("levelswitch_0");
			g_bEraChanged = true;
		} else if (st == 2) {
			this->DeactivateMenu();
			IGMIssue("levelswitch_1");
			g_bEraChanged = true;
		} else if (st == 0) {
			IGMIssue("restart");
		} else if (st == 3) {
			IGMIssue("Frontend");
		}
		return;
	}
	if (strcasecmp(szCommand, "pm_help") == 0) {
		IGMMenus()->AddScreen((EMenu)2, (char *)"Help", false);
		return;
	}
	if (strcasecmp(szCommand, "pm_val_credit") == 0) {
		link->SetValue(profile->m_current.sGameSettings.iMoney);
		return;
	}
	if (strcasecmp(szCommand, "pm_val_dead_credit") == 0) {
		link->SetValue(g_nDeadMoneyCount);
		return;
	}
	if (strcasecmp(szCommand, "pm_stat_era_no_extras") == 0) {
		if (this->m_bSpecialEdition) {
			link->SetState((EMenuState)2);
		}
		return;
	}
	if (strcasecmp(szCommand, "pm_stat_era_with_extras") == 0) {
		if (!this->m_bSpecialEdition) {
			link->SetState((EMenuState)2);
		}
		return;
	}
	if (strcasecmp(szCommand, "pm_stat_extras") == 0) {
		if (!this->m_bSpecialEdition) {
			link->SetState((EMenuState)2);
		}
		return;
	}
	if (strcasecmp(szCommand, "pm_val_num_car_collected") == 0) {
		int32 n = garage_store__HowManyVehiclesPlayerCollected();
		link->SetValue(n);
		return;
	}
	if (strcasecmp(szCommand, "pm_val_num_car_total") == 0) {
		link->SetValue(0x4c);
		return;
	}
	if (strcasecmp(szCommand, "pm_stat_uparrow") == 0) {
		link->SetState((EMenuState)(this->m_bUpArrow ? 0 : 1));
		return;
	}
	if (strcasecmp(szCommand, "pm_stat_downarrow") == 0) {
		link->SetState((EMenuState)(this->m_bDownArrow ? 0 : 1));
		return;
	}
	if (this->ProcessCommand_TR(szCommand, szParams)) {
		return;
	}
	if (this->ProcessCommand4CheatKeypadCodeScreen(szCommand, szParams)) {
		return;
	}
	if (this->ProcessCommand_Progress(szCommand, szParams)) {
		return;
	}
	this->ProcessCommand_Teleport(szCommand, szParams);
}

// 0x168f30 CInGameMenuHandler::ProcessCommand_Teleport
bool CInGameMenuHandler::ProcessCommand_Teleport(char *szCommand, char *szParams) {
  long lVar1;
  char *pcVar2;
  
  lVar1 = strncmp(szCommand,(char *)"pm_tel_",7);
  if (lVar1 == 0) {
    pcVar2 = szCommand + 7;
    lVar1 = strcmp(pcVar2,(char *)"hunts");
    if (lVar1 == 0) {
      this->DeactivateMenu();
      ((CLoadingScreen *)(_7hamster_g_aSingletons[ESingletonType_LoadingScreen]))->Activate(true);
      _11veditGarage_g_TeleportRequest = eGarageHuntsPoint;
    }
    else {
      lVar1 = strcmp(pcVar2,(char *)"jersey");
      if (lVar1 == 0) {
        this->DeactivateMenu();
        ((CLoadingScreen *)(_7hamster_g_aSingletons[ESingletonType_LoadingScreen]))->Activate(true);
        _11veditGarage_g_TeleportRequest = eGarageJersey;
      }
      else {
        lVar1 = strcmp(pcVar2,(char *)"laguardia");
        if (lVar1 == 0) {
          this->DeactivateMenu();
          ((CLoadingScreen *)(_7hamster_g_aSingletons[ESingletonType_LoadingScreen]))->Activate(true);
          _11veditGarage_g_TeleportRequest = eGarageLaGuardia;
        }
      }
    }
  }
  return true;
}

// 0x169030 CInGameMenuHandler::ProcessCommand4CheatKeypadCodeScreen
bool CInGameMenuHandler::ProcessCommand4CheatKeypadCodeScreen(char *szCommand, char *szParams) {
	// locals in the PS2 build (incl. inlined callees):
	// ECheat eTemp;
	IGameMenuLink_Actions *link = (IGameMenuLink_Actions *)_7hamster_g_aSingletons[0x51];
	IMenuManager *menus = nullptr;
	struct CCheats_KeyPadCode &kp = this->m_cCheatsKeyPadCode;
	if (strcmp(szCommand, "val_nameentry_title") == 0) {
		link->SetValue(1);   // vtable[11]
		return false;
	}
	if (strcmp(szCommand, "pm_enter_cheatcode") == 0) {
		this->m_bEnterCheatMode = true;
		((IMenuManager *)_7hamster_g_aSingletons[0x4f])->AddScreen((EMenu)2, (char *)"NameEnt", false);   // vtable[25]
		this->m_bEnterCodeButtonOn = true;
		kp.m_utfCheat[0] = 0;
		kp.m_cNameEntry.Initialise(kp.m_utfCheat, 8);
		return false;
	}
	if (strcmp(szCommand, "stat_cheats_button_descr") == 0) {
		link->SetState((EMenuState)(this->m_bEnterCodeButtonOn ? 0 : 1));   // vtable[8]
		return false;
	}
	if (strcmp(szCommand, "val_entercheat_button_on") == 0) {
		this->m_bEnterCodeButtonOn = true;
		return false;
	}
	if (strcmp(szCommand, "val_entercheat_button_off") == 0) {
		this->m_bEnterCodeButtonOn = false;
		return false;
	}
	if (strcmp(szCommand, "cheats_activated") == 0) {
		kp.m_utfCheat[0] = 0;
		this->m_bSettingsChanged = true;
		kp.m_cNameEntry.Initialise(kp.m_utfCheat, 8);
		menus = (IMenuManager *)_7hamster_g_aSingletons[0x4f];
		menus->DropBack((EMenu)2, false);   // vtable[23]
		return false;
	}
	if (strcmp(szCommand, "cheats_drop_once") == 0) {
		kp.m_utfCheat[0] = 0;
		this->m_bSettingsChanged = true;
		kp.m_cNameEntry.Initialise(kp.m_utfCheat, 8);
		return false;
	}
	if (strcmp(szCommand, "cheats_val_active_txt") == 0) {
		int v = 0;
		if ((int)kp.m_eUnlockedCheat == 10) {
			v = 1;
		} else if ((int)kp.m_eUnlockedCheat == 11) {
			v = 2;
		}
		link->SetValue(v);
		return false;
	}
	if (strcmp(szCommand, "char_space") == 0) {
		if (this->m_bEnterCheatMode) {
			kp.m_cNameEntry.AddCharacter(0x20);
		}
		return false;
	}
	if (strcmp(szCommand, "char_del") == 0) {
		if (this->m_bEnterCheatMode) {
			kp.m_cNameEntry.DeleteCharacter();
		}
		return false;
	}
	if (strcmp(szCommand, "char_accept") == 0) {
		if (!this->m_bEnterCheatMode) {
			return false;
		}
		if (kp.m_cNameEntry.Accept()) {
			int cheat = (int)kp.IsAnyCheatDetected(kp.m_utfCheat);
			if (-1 < cheat && cheat < 0xc) {
				((IMenuManager *)_7hamster_g_aSingletons[0x4f])->AddScreen((EMenu)2, (char *)"CheatAc", false);
				return false;
			}
			kp.m_utfCheat[0] = 0;
		} else {
			this->m_bEnterCheatMode = false;
			kp.m_utfCheat[0] = 0;
		}
		((IMenuManager *)_7hamster_g_aSingletons[0x4f])->DropBack((EMenu)2, false);
		return false;
	}
	if (strncmp(szCommand, "char_", 5) == 0) {
		if (this->m_bEnterCheatMode) {
			kp.m_cNameEntry.AddCharacter((UTF16)(int)(signed char)szCommand[5]);
		}
		return false;
	}
	if (strcmp(szCommand, "txt_entryname") == 0) {
		if (this->m_bEnterCheatMode) {
			link->SetText(kp.m_utfCheat);   // vtable[9]
		}
	}
	return false;
}

// Inlined in ProcessCommand_TR: 1 when the kit part `bit` is not fitted (or there is no player car)
static int IGMKitMissing(int bit) {
	struct sCustomCar *mods = GetPlayerCarMods();
	if (mods == nullptr) {
		return 1;
	}
	return ((mods->KitParts >> bit) & 1u) ^ 1u;
}

// Inlined in ProcessCommand_TR: tr_dec_generic / tr_inc_generic
static void IGMStepTunable(CInGameMenuHandler *self, bool inc) {
	int mode = (int)self->m_eTRMode;
	struct sCustomCar *mods = GetPlayerCarMods();
	if (mods == nullptr) {
		return;
	}
	float *lim = tunable_limits[mode];
	float step = (lim[1] - lim[0]) * BITCAST(float, 0x3ca3d70au);   // 0.02
	float v = inc ? mods->tunables[mode] + step : mods->tunables[mode] - step;
	mods->tunables[mode] = v;
	float hi = lim[1], lo = lim[0];
	v = v < hi ? v : hi;   // min.s
	v = v < lo ? lo : v;   // max.s
	mods->tunables[mode] = v;
}

// 0x1693e8 CInGameMenuHandler::ProcessCommand_TR
bool CInGameMenuHandler::ProcessCommand_TR(char *szCommand, char *szParams) {
	// locals in the PS2 build (incl. inlined callees):
	// struct sCustomCar *pChav;
	// eTunableModifier val;
	// MAreal x;
	IGameMenuLink_Actions *link = (IGameMenuLink_Actions *)_7hamster_g_aSingletons[0x51];
	if (strncasecmp(szCommand, "tr_", 3) != 0) {
		return false;
	}
	if (strcasecmp(szCommand, "tr_resume") == 0) {
		this->DeactivateMenu();
		return true;
	}
	if (strcasecmp(szCommand, "tr_return_garge") == 0) {
		struct CAutoPtr_IUserCommand_int_ none;
		none.m_pPointer = nullptr;
		((IUserCommandProxy *)_7hamster_g_aSingletons[0x10])->IssueCommand((char *)"vedit_enter", none);   // vtable[5]
		return true;
	}
	if (strcasecmp(szCommand, "tr_backup") == 0) {
		struct sCustomCar *mods = GetPlayerCarMods();
		if (mods != nullptr) {
			this->m_PerformanceBackup.fBrake = mods->tunables[5];
			this->m_PerformanceBackup.fDampers = mods->tunables[3];
			this->m_PerformanceBackup.fFDownforce = mods->tunables[1];
			this->m_PerformanceBackup.fRDownforce = mods->tunables[2];
			this->m_PerformanceBackup.fRideHeight = mods->tunables[4];
			this->m_PerformanceBackup.fSprings = mods->tunables[0];
		}
		return true;
	}
	if (strcasecmp(szCommand, "tr_accept") == 0) {
		((IMenuManager *)_7hamster_g_aSingletons[0x4f])->DropBack((EMenu)2, false);   // vtable[23]
		return true;
	}
	if (strcasecmp(szCommand, "tr_restore") == 0) {
		struct sCustomCar *mods = GetPlayerCarMods();
		if (mods != nullptr) {
			mods->tunables[5] = this->m_PerformanceBackup.fBrake;
			mods->tunables[3] = this->m_PerformanceBackup.fDampers;
			mods->tunables[1] = this->m_PerformanceBackup.fFDownforce;
			mods->tunables[2] = this->m_PerformanceBackup.fRDownforce;
			mods->tunables[4] = this->m_PerformanceBackup.fRideHeight;
			mods->tunables[0] = this->m_PerformanceBackup.fSprings;
		}
		return true;
	}
	if (strcasecmp(szCommand, "tr_dec_generic") == 0) {
		IGMStepTunable(this, false);
		return true;
	}
	if (strcasecmp(szCommand, "tr_inc_generic") == 0) {
		IGMStepTunable(this, true);
		return true;
	}
	if (strcasecmp(szCommand, "tr_val_generic") == 0) {
		int mode = (int)this->m_eTRMode;
		struct sCustomCar *mods = GetPlayerCarMods();
		if (mods != nullptr) {
			float *lim = tunable_limits[mode];
			float range = lim[1] - lim[0];
			float v = mods->tunables[mode] - lim[0];
			float scale = 100.0f / range;   // PS2 FPU: x/0 gives +-max, not Inf
			link->SetFloatValue(v * scale);   // vtable[15]: SetFloatValue(MAreal)
		}
		return true;
	}
	if (strcasecmp(szCommand, "tr_advtext") == 0) {
		link->SetValue((int32)this->m_eTRMode);   // vtable[11]
		return true;
	}
	static const struct { const char *name; int bit; int mode; } kTune[] = {
		{"tr_tune_springs", 6, 0}, {"tr_tune_dampers", 9, 1}, {"tr_tune_fdownforce", 7, 4},
		{"tr_tune_rdownforce", 8, 5}, {"tr_tune_rideh", 10, 2}, {"tr_tune_brake", 11, 3},
	};
	for (const auto &t : kTune) {
		if (strcasecmp(szCommand, t.name) == 0) {
			if (IGMKitMissing(t.bit) != 0) {
				return true;
			}
			this->m_eTRMode = (eTunableModifier)t.mode;
			((IMenuManager *)_7hamster_g_aSingletons[0x4f])->AddScreen((EMenu)2, (char *)"TRTuneA", false);   // vtable[25]
			return true;
		}
	}
	static const struct { const char *name; int bit; } kAdv[] = {
		{"tr_val_adv_springs", 6}, {"tr_val_adv_dampers", 9}, {"tr_val_adv_rideh", 10},
		{"tr_val_adv_fdownforce", 7}, {"tr_val_adv_rdownforce", 8}, {"tr_val_adv_brake", 11},
	};
	for (const auto &t : kAdv) {
		if (strcasecmp(szCommand, t.name) == 0) {
			int missing = IGMKitMissing(t.bit);
			link->SetValue(missing);
			return true;
		}
	}
	static const struct { const char *name; int mode; } kStat[] = {
		{"tr_stat_np_springs", 0}, {"tr_stat_np_dampers", 1}, {"tr_stat_np_brake", 3},
		{"tr_stat_np_rideh", 2}, {"tr_stat_np_fdownforce", 4}, {"tr_stat_np_rdownforce", 5},
	};
	for (const auto &t : kStat) {
		if (strcasecmp(szCommand, t.name) == 0) {
			link->SetState((EMenuState)((int)this->m_eTRMode == t.mode ? 0 : 2));   // vtable[8]
			return true;
		}
	}
	return true;
}

// 0x169c08 CInGameMenuHandler::SetNoController
void CInGameMenuHandler::SetNoController(bool _nocontroller, bool bNoContTriggeredFromGame) {
  this->m_NoController = true;
  if (!bNoContTriggeredFromGame) {
    if (this->m_ActiveMenu == EMenuPause) {
      this->m_bNoContTriggeredFromGame = false;
      ((CMenuManager *)(_7hamster_g_aSingletons[0x4f]))->AddScreen((EMenu)(2), (char *)"NoContr", 0);
    }
    else if (this->m_ActiveMenu == EMenuTRPause) {
      this->m_bNoContTriggeredFromGame = false;
      ((CMenuManager *)(_7hamster_g_aSingletons[0x4f]))->AddScreen((EMenu)(2), (char *)"NoContr", 0);
    }
  }
  ((IUserCommandProxy *)_7hamster_g_aSingletons[EObjectType_UserCommandProxy])->IssueCommand((char *)"ingamemenu_enter", CAutoPtr_IUserCommand_int_{nullptr});
  return;
}

// 0x169ce0 CInGameMenuHandler::HandleSettingsAutoSave
void CInGameMenuHandler::HandleSettingsAutoSave() {
	if (this->m_NoController) {
		this->m_bSettingsAutoSaving = false;
		return;
	}
	if (!this->m_bSettingsAutoSaving) {
		return;
	}
	int status = (int)((CAutoSaveHandler *)_7hamster_g_aSingletons[0xbe])->GetAutoSaveStatus();
	if (status == 1) {
		((IMenuManager *)_7hamster_g_aSingletons[0x4f])->AddScreen((EMenu)2, (char *)"ASFaile", false);   // vtable[25]
	} else if (status == 0) {
		((IMenuManager *)_7hamster_g_aSingletons[0x4f])->SetScreen((EMenu)2, (char *)"Main", 0);   // vtable[24]
	} else {
		return;
	}
	this->m_bSettingsAutoSaving = false;
}

// 0x169da0 CInGameMenuHandler::HandleFullScreenMap
void CInGameMenuHandler::HandleFullScreenMap() {
	char *tag = ((IMenuManager *)_7hamster_g_aSingletons[0x4f])->GetScreenTag((EMenu)2);   // vtable[16]
	CGameOverlayManager *overlay = (CGameOverlayManager *)_7hamster_g_aSingletons[0x80];
	overlay->m_bPauseMapInputEnabled = strcmp(tag, "Main") == 0;
	((CGameOverlayManager *)_7hamster_g_aSingletons[0x80])->UpdateFullscreenMap();
}

// 0x169e20 CInGameMenuHandler::HandleDeadMoney
void CInGameMenuHandler::HandleDeadMoney() {
	// locals in the PS2 build (incl. inlined callees):
	// int32 nCur;
  int iVar1;
  int iVar2;
  EType__10_7258 era;
  
  if (g_bMissionFailed) {
    iVar1 = (*(int *)&((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->m_current.sGameSettings.iMoney);
    if (((!g_bDoDeadMoneyCountDown) && (g_nDelayB4DecrementDeadMoney == 0)) && (iVar1 < g_nDeadMoneyCount)) {
      g_nDelayB4DecrementDeadMoney = 0x78;
    }
    iVar2 = g_nDelayB4DecrementDeadMoney + -1;
    if ((0 < g_nDelayB4DecrementDeadMoney) && (g_nDelayB4DecrementDeadMoney = iVar2, iVar2 == 0)) {
      g_bDoDeadMoneyCountDown = true;
    }
    if ((g_bDoDeadMoneyCountDown != false) && (iVar1 < g_nDeadMoneyCount)) {
      era = ((CLevelList *)(&gs_LevelList))->GetEra();
      if (era == Now) {
        g_nDeadMoneyCount = g_nDeadMoneyCount + -0x32;
      }
      else {
        g_nDeadMoneyCount = g_nDeadMoneyCount + -5;
      }
      if (g_nDeadMoneyCount < 0) {
        g_nDeadMoneyCount = 0;
      }
      if (g_nDeadMoneyCount <= iVar1) {
        g_bDoDeadMoneyCountDown = false;
      }
    }
  }
  return;
}

// Jump table at 0x42e620 (index m_CurrentGameScreen - 3): value sent for pm_progress_title / display_
static const int32 kIGMProgressDisplay[26] = {
	2, 1, 3, 0, 0, 5, 4, 9, 6, 8, 7, 0, 11,
	2, 1, 0, 3, 0, 5, 4, 9, 6, 8, 7, 10, 11,
};

// 0x169f10 CInGameMenuHandler::ProcessCommand_Progress
bool CInGameMenuHandler::ProcessCommand_Progress(char *szCommand, char *szParams) {
	IGameMenuLink_Actions *link = (IGameMenuLink_Actions *)_7hamster_g_aSingletons[0x51];
	if (strncasecmp(szCommand, "pm_progress_", 0xc) != 0) {
		return false;
	}
	char *rest = szCommand + 0xc;
	if (strncasecmp(rest, "title", 6) == 0 || strncasecmp(rest, "display_", 8) == 0) {
		uint32 idx = (uint32)this->m_CurrentGameScreen - 3u;   // sltiu: unsigned range check
		link->SetValue(idx < 26u ? kIGMProgressDisplay[idx] : 0);   // vtable[11]
		return false;
	}
	if (strncasecmp(rest, "reset", 5) == 0) {
		this->m_CurrentGameScreen = EProgressScreen_None;
		this->m_bDownArrow = true;
		this->m_nStatsArrowCount = 0;
		this->m_bUpArrow = false;
		return false;
	}
	if (strncasecmp(rest, "down", 4) == 0) {
		if (this->m_eCurrentEra == EProgressScreen_Now) {
			if (this->m_nStatsArrowCount < 9) {
				this->m_nStatsArrowCount = this->m_nStatsArrowCount + 1;
			}
		} else {
			this->m_nStatsArrowCount = this->m_nStatsArrowCount + 1;
		}
		if (!(this->m_nStatsArrowCount < 6)) {
			this->m_bUpArrow = true;
		}
		int last = (this->m_eCurrentEra == EProgressScreen_Now) ? 9 : 10;
		if (this->m_nStatsArrowCount == last) {
			this->m_bDownArrow = false;
		}
		return false;
	}
	if (strncasecmp(rest, "up", 2) == 0) {
		int count = this->m_nStatsArrowCount - 1;
		this->m_nStatsArrowCount = count;
		bool show = (this->m_eCurrentEra == EProgressScreen_Then) ? (count < 5) : (count < 4);
		if (show) {
			this->m_bDownArrow = true;
		}
		if (this->m_nStatsArrowCount == 0) {
			this->m_bUpArrow = false;
		}
		return false;
	}
	if (strncasecmp(rest, "then", 4) == 0) {
		this->m_eCurrentEra = EProgressScreen_Then;
		return false;
	}
	if (strncasecmp(rest, "now", 3) == 0) {
		this->m_eCurrentEra = EProgressScreen_Now;
		return false;
	}
	if (strncasecmp(rest, "tokens", 10) == 0) {
		CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
		uint n = (this->m_eCurrentEra == EProgressScreen_Now) ? profile->GetNumOfCheatTokensCollectedNow()
		                                                     : profile->GetNumOfCheatTokensCollectedThen();
		link->SetValue((int32)n);
		return false;
	}
	if (strncasecmp(rest, "circuit_", 8) == 0) {
		link->SetValue(1);
		char *action = szCommand + 20;
		if (this->m_eCurrentEra == EProgressScreen_Then) {
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_CircuitRace_01, action);
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_CircuitRace_02, action);
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_CircuitRace_03, action);
			return false;
		}
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_CircuitRace_01, action);
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_CircuitRace_02, action);
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_CircuitRace_03, action);
		return false;
	}
	if (strncasecmp(rest, "street_", 7) == 0) {
		link->SetValue(1);
		char *action = szCommand + 19;
		if (this->m_eCurrentEra == EProgressScreen_Then) {
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_Diner_01_StreetRace_01, action);
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_Diner_01_StreetRace_02, action);
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_Diner_01_StreetRace_03, action);
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_Diner_02_StreetRace_01, action);
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_Diner_02_StreetRace_02, action);
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_Diner_02_StreetRace_03, action);
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_Diner_03_StreetRace_01, action);
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_Diner_03_StreetRace_02, action);
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_Diner_03_StreetRace_03, action);
			return false;
		}
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_Diner_01_StreetRace_01, action);
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_Diner_01_StreetRace_02, action);
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_Diner_01_StreetRace_03, action);
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_Diner_02_StreetRace_01, action);
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_Diner_02_StreetRace_02, action);
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_Diner_02_StreetRace_03, action);
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_Diner_03_StreetRace_01, action);
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_Diner_03_StreetRace_02, action);
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_Diner_03_StreetRace_03, action);
		return false;
	}
	if (strncasecmp(rest, "loanhitman_", 11) == 0) {
		link->SetValue(2);
		char *action = szCommand + 23;
		if (this->m_eCurrentEra == EProgressScreen_Then) {
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_LoanShark_01, action);
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_LoanShark_02, action);
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_LoanShark_03, action);
			return false;
		}
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_Hitman_01, action);
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_Hitman_02, action);
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_Hitman_03, action);
		return false;
	}
	if (strncasecmp(rest, "motox_", 6) == 0) {
		link->SetValue(1);
		char *action = szCommand + 18;
		if (this->m_eCurrentEra == EProgressScreen_Then) {
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_Motocross_01, action);
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_Motocross_02, action);
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_Motocross_03, action);
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_Motocross_04, action);
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_Motocross_05, action);
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_Motocross_06, action);
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_Motocross_08, action);
			return false;
		}
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_Motocross_01, action);
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_Motocross_02, action);
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_Motocross_03, action);
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_Motocross_04, action);
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_Motocross_05, action);
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_Motocross_06, action);
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_Motocross_08, action);
		return false;
	}
	if (strncasecmp(rest, "prfctdelivery_", 14) == 0) {
		link->SetValue(1);
		char *action = szCommand + 26;
		if (this->m_eCurrentEra == EProgressScreen_Then) {
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_PerfectDelivery_01, action);
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_PerfectDelivery_02, action);
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_PerfectDelivery_03, action);
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_PerfectDelivery_04, action);
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_PerfectDelivery_05, action);
			return false;
		}
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_PerfectDelivery_01, action);
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_PerfectDelivery_02, action);
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_PerfectDelivery_03, action);
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_PerfectDelivery_04, action);
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_PerfectDelivery_05, action);
		return false;
	}
	if (strncasecmp(rest, "taxi_", 5) == 0) {
		link->SetValue(1);
		char *action = szCommand + 17;
		if (this->m_eCurrentEra == EProgressScreen_Then) {
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_TaxiDriver_01, action);
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_TaxiDriver_02, action);
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_TaxiDriver_03, action);
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_TaxiDriver_04, action);
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_TaxiDriver_05, action);
			return false;
		}
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_TaxiDriver_01, action);
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_TaxiDriver_02, action);
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_TaxiDriver_03, action);
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_TaxiDriver_04, action);
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_TaxiDriver_05, action);
		return false;
	}
	if (strncasecmp(rest, "drivergp_", 9) == 0) {
		link->SetValue(1);
		char *action = szCommand + 21;
		if (this->m_eCurrentEra == EProgressScreen_Then) {
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_DriverGP_02, action);
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_DriverGP_03, action);
			return false;
		}
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_DriverGP_02, action);
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_DriverGP_03, action);
		return false;
	}
	if (strncasecmp(rest, "stickup_", 8) == 0) {
		link->SetValue(1);
		char *action = szCommand + 20;
		if (this->m_eCurrentEra == EProgressScreen_Then) {
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_StickUp_01, action);
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_StickUp_02, action);
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_StickUp_03, action);
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_StickUp_04, action);
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_StickUp_05, action);
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_StickUp_06, action);
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_StickUp_07, action);
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_StickUp_08, action);
			return false;
		}
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_StickUp_01, action);
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_StickUp_02, action);
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_StickUp_03, action);
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_StickUp_04, action);
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_StickUp_05, action);
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_StickUp_06, action);
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_StickUp_07, action);
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_StickUp_08, action);
		return false;
	}
	if (strncasecmp(rest, "sto_", 4) == 0) {
		link->SetValue(1);
		char *action = szCommand + 16;
		if (this->m_eCurrentEra == EProgressScreen_Then) {
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_StealToOrder_01, action);
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_StealToOrder_02, action);
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_StealToOrder_03, action);
			return false;
		}
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_StealToOrder_01, action);
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_StealToOrder_02, action);
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_StealToOrder_03, action);
		return false;
	}
	if (strncasecmp(rest, "survival_", 9) == 0) {
		link->SetValue(1);
		char *action = szCommand + 21;
		if (this->m_eCurrentEra == EProgressScreen_Then) {
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_GetawaySurvival_01, action);
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_GetawaySurvival_02, action);
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_GetawaySurvival_03, action);
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_GetawaySurvival_04, action);
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_GetawaySurvival_05, action);
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_GetawaySurvival_06, action);
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_GetawaySurvival_07, action);
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_GetawaySurvival_08, action);
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_GetawaySurvival_09, action);
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_GetawaySurvival_10, action);
			return false;
		}
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_GetawaySurvival_01, action);
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_GetawaySurvival_02, action);
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_GetawaySurvival_03, action);
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_GetawaySurvival_04, action);
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_GetawaySurvival_05, action);
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_GetawaySurvival_06, action);
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_GetawaySurvival_07, action);
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_GetawaySurvival_08, action);
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_GetawaySurvival_09, action);
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_GetawaySurvival_10, action);
		return false;
	}
	if (strncasecmp(rest, "dsurvival_", 10) == 0) {
		link->SetValue(1);
		char *action = szCommand + 0x16;
		if (strncasecmp(action, "state", 5) == 0) {
			if (this->m_eCurrentEra == EProgressScreen_Now) {
				link->SetState((EMenuState)2);   // vtable[8]
			}
			return false;
		}
		if (this->m_eCurrentEra == EProgressScreen_Then) {
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_DemolitionSurvival_01, action);
		}
		return false;
	}
	if (strncasecmp(rest, "prison_", 7) == 0) {
		link->SetValue(1);
		if (this->m_eCurrentEra == EProgressScreen_Then) {
			this->ProcessCommand_ProgressCheck(eMiniGame_Then_PrisonerTransport_01, szCommand + 0x13);
			return false;
		}
		this->ProcessCommand_ProgressCheck(eMiniGame_Now_ArmouredCar_01, szCommand + 0x13);
		return false;
	}
	if (strncasecmp(rest, "button_", 7) == 0) {
		this->ProcessCommand_ProgressButton(szCommand, szParams);
		return false;
	}
	if (strncasecmp(rest, "time_", 5) == 0) {
		this->ProcessCommand_ProgressTime(szCommand, szParams);
		return false;
	}
	if (strncasecmp(rest, "pos_", 4) == 0) {
		this->ProcessCommand_ProgressPosition(szCommand, szParams);
		return false;
	}
	if (strncasecmp(rest, "perfect_", 8) == 0) {
		this->ProcessCommand_ProgressPerfect(szCommand, szParams);
		return false;
	}
	if (strncasecmp(rest, "imperfect", 9) == 0) {
		this->ProcessCommand_ProgressImperfect();
		return false;
	}
	return false;
}

// Inlined: show `screen` on the pause menu unless it is already the current one
static void IGMAddScreenIfNotCurrent(char *screen) {
	char *tag = ((IMenuManager *)_7hamster_g_aSingletons[0x4f])->GetScreenTag((EMenu)2);   // vtable[16]
	if (strcmp(tag, screen) != 0) {
		((IMenuManager *)_7hamster_g_aSingletons[0x4f])->AddScreen((EMenu)2, screen, false);   // vtable[25]
	}
}

// 0x16aea8 CInGameMenuHandler::ProcessCommand_ProgressCheck
bool CInGameMenuHandler::ProcessCommand_ProgressCheck(EMiniGame _eGame, char *_action) {
	IGameMenuLink_Actions *link = (IGameMenuLink_Actions *)_7hamster_g_aSingletons[0x51];
	if ((int)((CProfileSettings *)_7hamster_g_aSingletons[0xa1])->GetState(_eGame) == 0) {
		return false;
	}
	if (strncasecmp(_action, "stat", 4) == 0) {
		bool hitman = (uint32)((int)_eGame - 0xae) < 3u;
		link->SetValue(hitman ? 1 : 0);   // vtable[11]: SetValue(int32)
		return true;
	}
	if (this->m_CurrentGameScreen != (EProgressScreen)0) {
		return true;
	}
	this->SetMinigameScreen(_eGame);
	if ((int)this->m_eCurrentEra == 2) {
		IGMAddScreenIfNotCurrent((char *)"ScoresT");
	} else if ((int)this->m_eCurrentEra == 1) {
		IGMAddScreenIfNotCurrent((char *)"ScoresN");
	}
	return true;
}

// Mini-game per progress button, by screen (switch at 0x42e6a0 and the per-screen switches)
static const EMiniGame kIGMBtn_Circuit_Now[3] = { eMiniGame_Now_CircuitRace_01, eMiniGame_Now_CircuitRace_02, eMiniGame_Now_CircuitRace_03 };
static const EMiniGame kIGMBtn_Street_Now[9] = { eMiniGame_Now_Diner_01_StreetRace_01, eMiniGame_Now_Diner_01_StreetRace_02, eMiniGame_Now_Diner_01_StreetRace_03, eMiniGame_Now_Diner_02_StreetRace_01, eMiniGame_Now_Diner_02_StreetRace_02, eMiniGame_Now_Diner_02_StreetRace_03, eMiniGame_Now_Diner_03_StreetRace_01, eMiniGame_Now_Diner_03_StreetRace_02, eMiniGame_Now_Diner_03_StreetRace_03 };
static const EMiniGame kIGMBtn_Hitman_Now[3] = { eMiniGame_Now_Hitman_01, eMiniGame_Now_Hitman_02, eMiniGame_Now_Hitman_03 };
static const EMiniGame kIGMBtn_MotoX_Now[7] = { eMiniGame_Now_Motocross_01, eMiniGame_Now_Motocross_02, eMiniGame_Now_Motocross_03, eMiniGame_Now_Motocross_04, eMiniGame_Now_Motocross_05, eMiniGame_Now_Motocross_06, eMiniGame_Now_Motocross_08 };
static const EMiniGame kIGMBtn_PerfectDelivery_Now[5] = { eMiniGame_Now_PerfectDelivery_01, eMiniGame_Now_PerfectDelivery_02, eMiniGame_Now_PerfectDelivery_03, eMiniGame_Now_PerfectDelivery_04, eMiniGame_Now_PerfectDelivery_05 };
static const EMiniGame kIGMBtn_Taxi_Now[5] = { eMiniGame_Now_TaxiDriver_01, eMiniGame_Now_TaxiDriver_02, eMiniGame_Now_TaxiDriver_03, eMiniGame_Now_TaxiDriver_04, eMiniGame_Now_TaxiDriver_05 };
static const EMiniGame kIGMBtn_DriverGP_Now[2] = { eMiniGame_Now_DriverGP_03, eMiniGame_Now_DriverGP_02 };
static const EMiniGame kIGMBtn_StickUp_Now[8] = { eMiniGame_Now_StickUp_01, eMiniGame_Now_StickUp_02, eMiniGame_Now_StickUp_03, eMiniGame_Now_StickUp_04, eMiniGame_Now_StickUp_05, eMiniGame_Now_StickUp_06, eMiniGame_Now_StickUp_07, eMiniGame_Now_StickUp_08 };
static const EMiniGame kIGMBtn_STO_Now[3] = { eMiniGame_Now_StealToOrder_01, eMiniGame_Now_StealToOrder_02, eMiniGame_Now_StealToOrder_03 };
static const EMiniGame kIGMBtn_Survival_Now[10] = { eMiniGame_Now_GetawaySurvival_01, eMiniGame_Now_GetawaySurvival_02, eMiniGame_Now_GetawaySurvival_03, eMiniGame_Now_GetawaySurvival_04, eMiniGame_Now_GetawaySurvival_05, eMiniGame_Now_GetawaySurvival_06, eMiniGame_Now_GetawaySurvival_07, eMiniGame_Now_GetawaySurvival_08, eMiniGame_Now_GetawaySurvival_09, eMiniGame_Now_GetawaySurvival_10 };
static const EMiniGame kIGMBtn_Prison_Now[1] = { eMiniGame_Now_ArmouredCar_01 };
static const EMiniGame kIGMBtn_Circuit_Then[3] = { eMiniGame_Then_CircuitRace_01, eMiniGame_Then_CircuitRace_02, eMiniGame_Then_CircuitRace_03 };
static const EMiniGame kIGMBtn_Street_Then[9] = { eMiniGame_Then_Diner_01_StreetRace_01, eMiniGame_Then_Diner_01_StreetRace_02, eMiniGame_Then_Diner_01_StreetRace_03, eMiniGame_Then_Diner_02_StreetRace_01, eMiniGame_Then_Diner_02_StreetRace_02, eMiniGame_Then_Diner_02_StreetRace_03, eMiniGame_Then_Diner_03_StreetRace_01, eMiniGame_Then_Diner_03_StreetRace_02, eMiniGame_Then_Diner_03_StreetRace_03 };
static const EMiniGame kIGMBtn_LoanShark_Then[3] = { eMiniGame_Then_LoanShark_03, eMiniGame_Then_LoanShark_02, eMiniGame_Then_LoanShark_01 };
static const EMiniGame kIGMBtn_MotoX_Then[7] = { eMiniGame_Then_Motocross_01, eMiniGame_Then_Motocross_02, eMiniGame_Then_Motocross_03, eMiniGame_Then_Motocross_04, eMiniGame_Then_Motocross_05, eMiniGame_Then_Motocross_06, eMiniGame_Then_Motocross_08 };
static const EMiniGame kIGMBtn_PerfectDelivery_Then[5] = { eMiniGame_Then_PerfectDelivery_01, eMiniGame_Then_PerfectDelivery_02, eMiniGame_Then_PerfectDelivery_03, eMiniGame_Then_PerfectDelivery_04, eMiniGame_Then_PerfectDelivery_05 };
static const EMiniGame kIGMBtn_Taxi_Then[5] = { eMiniGame_Then_TaxiDriver_01, eMiniGame_Then_TaxiDriver_02, eMiniGame_Then_TaxiDriver_03, eMiniGame_Then_TaxiDriver_04, eMiniGame_Then_TaxiDriver_05 };
static const EMiniGame kIGMBtn_DriverGP_Then[2] = { eMiniGame_Then_DriverGP_03, eMiniGame_Then_DriverGP_02 };
static const EMiniGame kIGMBtn_StickUp_Then[8] = { eMiniGame_Then_StickUp_01, eMiniGame_Then_StickUp_02, eMiniGame_Then_StickUp_03, eMiniGame_Then_StickUp_04, eMiniGame_Then_StickUp_05, eMiniGame_Then_StickUp_06, eMiniGame_Then_StickUp_07, eMiniGame_Then_StickUp_08 };
static const EMiniGame kIGMBtn_STO_Then[3] = { eMiniGame_Then_StealToOrder_01, eMiniGame_Then_StealToOrder_02, eMiniGame_Then_StealToOrder_03 };
static const EMiniGame kIGMBtn_Survival_Then[10] = { eMiniGame_Then_GetawaySurvival_01, eMiniGame_Then_GetawaySurvival_02, eMiniGame_Then_GetawaySurvival_03, eMiniGame_Then_GetawaySurvival_04, eMiniGame_Then_GetawaySurvival_05, eMiniGame_Then_GetawaySurvival_06, eMiniGame_Then_GetawaySurvival_07, eMiniGame_Then_GetawaySurvival_08, eMiniGame_Then_GetawaySurvival_09, eMiniGame_Then_GetawaySurvival_10 };
static const EMiniGame kIGMBtn_DemolitionSurvival_Then[1] = { eMiniGame_Then_DemolitionSurvival_01 };

// 0x16b050 CInGameMenuHandler::ProcessCommand_ProgressButton
void CInGameMenuHandler::ProcessCommand_ProgressButton(char *szCommand, char *szParams) {
	// locals in the PS2 build (incl. inlined callees):
	// int nIndex;
	IGameMenuLink_Actions *link = (IGameMenuLink_Actions *)_7hamster_g_aSingletons[0x51];
	int button = atoi(szCommand + 0x13);
	const EMiniGame *list = nullptr;
	int count = 0;
	switch (this->m_CurrentGameScreen) {
	case EProgressScreen_Circuit_Now: list = kIGMBtn_Circuit_Now; count = 3; break;
	case EProgressScreen_Street_Now: list = kIGMBtn_Street_Now; count = 9; break;
	case EProgressScreen_Hitman_Now: list = kIGMBtn_Hitman_Now; count = 3; break;
	case EProgressScreen_MotoX_Now: list = kIGMBtn_MotoX_Now; count = 7; break;
	case EProgressScreen_PerfectDelivery_Now: list = kIGMBtn_PerfectDelivery_Now; count = 5; break;
	case EProgressScreen_Taxi_Now: list = kIGMBtn_Taxi_Now; count = 5; break;
	case EProgressScreen_DriverGP_Now: list = kIGMBtn_DriverGP_Now; count = 2; break;
	case EProgressScreen_StickUp_Now: list = kIGMBtn_StickUp_Now; count = 8; break;
	case EProgressScreen_STO_Now: list = kIGMBtn_STO_Now; count = 3; break;
	case EProgressScreen_Survival_Now: list = kIGMBtn_Survival_Now; count = 10; break;
	case EProgressScreen_Prison_Now: list = kIGMBtn_Prison_Now; count = 1; break;
	case EProgressScreen_Circuit_Then: list = kIGMBtn_Circuit_Then; count = 3; break;
	case EProgressScreen_Street_Then: list = kIGMBtn_Street_Then; count = 9; break;
	case EProgressScreen_LoanShark_Then: list = kIGMBtn_LoanShark_Then; count = 3; break;
	case EProgressScreen_MotoX_Then: list = kIGMBtn_MotoX_Then; count = 7; break;
	case EProgressScreen_PerfectDelivery_Then: list = kIGMBtn_PerfectDelivery_Then; count = 5; break;
	case EProgressScreen_Taxi_Then: list = kIGMBtn_Taxi_Then; count = 5; break;
	case EProgressScreen_DriverGP_Then: list = kIGMBtn_DriverGP_Then; count = 2; break;
	case EProgressScreen_StickUp_Then: list = kIGMBtn_StickUp_Then; count = 8; break;
	case EProgressScreen_STO_Then: list = kIGMBtn_STO_Then; count = 3; break;
	case EProgressScreen_Survival_Then: list = kIGMBtn_Survival_Then; count = 10; break;
	case EProgressScreen_DemolitionSurvival_Then: list = kIGMBtn_DemolitionSurvival_Then; count = 1; break;
	default: break;   // no buttons on this screen
	}
	if (list == nullptr) {
		link->SetState((EMenuState)2);   // vtable[8]
		return;
	}
	if (button < 0) {
		link->SetState((EMenuState)1);
		return;
	}
	if (button >= count) {
		link->SetState((EMenuState)2);
		return;
	}
	this->ProcessCommand_ProgressButtonState(list[button]);
}

// Mini-game per progress time row, by screen (switch at 0x42e8e0 and the per-screen switches).
// stateOnly screens show text 9 unless the game failed; the others show the lap time.
static const EMiniGame kIGMTime_Circuit_Now[3] = { eMiniGame_Now_CircuitRace_01, eMiniGame_Now_CircuitRace_02, eMiniGame_Now_CircuitRace_03 };
static const EMiniGame kIGMTime_Street_Now[9] = { eMiniGame_Now_Diner_01_StreetRace_01, eMiniGame_Now_Diner_01_StreetRace_02, eMiniGame_Now_Diner_01_StreetRace_03, eMiniGame_Now_Diner_02_StreetRace_01, eMiniGame_Now_Diner_02_StreetRace_02, eMiniGame_Now_Diner_02_StreetRace_03, eMiniGame_Now_Diner_03_StreetRace_01, eMiniGame_Now_Diner_03_StreetRace_02, eMiniGame_Now_Diner_03_StreetRace_03 };
static const EMiniGame kIGMTime_Hitman_Now[3] = { eMiniGame_Now_Hitman_01, eMiniGame_Now_Hitman_02, eMiniGame_Now_Hitman_03 };
static const EMiniGame kIGMTime_MotoX_Now[7] = { eMiniGame_Now_Motocross_01, eMiniGame_Now_Motocross_02, eMiniGame_Now_Motocross_03, eMiniGame_Now_Motocross_04, eMiniGame_Now_Motocross_05, eMiniGame_Now_Motocross_06, eMiniGame_Now_Motocross_08 };
static const EMiniGame kIGMTime_PerfectDelivery_Now[5] = { eMiniGame_Now_PerfectDelivery_01, eMiniGame_Now_PerfectDelivery_02, eMiniGame_Now_PerfectDelivery_03, eMiniGame_Now_PerfectDelivery_04, eMiniGame_Now_PerfectDelivery_05 };
static const EMiniGame kIGMTime_Taxi_Now[5] = { eMiniGame_Now_TaxiDriver_01, eMiniGame_Now_TaxiDriver_02, eMiniGame_Now_TaxiDriver_03, eMiniGame_Now_TaxiDriver_04, eMiniGame_Now_TaxiDriver_05 };
static const EMiniGame kIGMTime_DriverGP_Now[2] = { eMiniGame_Now_DriverGP_03, eMiniGame_Now_DriverGP_02 };
static const EMiniGame kIGMTime_StickUp_Now[8] = { eMiniGame_Now_StickUp_01, eMiniGame_Now_StickUp_02, eMiniGame_Now_StickUp_03, eMiniGame_Now_StickUp_04, eMiniGame_Now_StickUp_05, eMiniGame_Now_StickUp_06, eMiniGame_Now_StickUp_07, eMiniGame_Now_StickUp_08 };
static const EMiniGame kIGMTime_STO_Now[3] = { eMiniGame_Now_StealToOrder_01, eMiniGame_Now_StealToOrder_02, eMiniGame_Now_StealToOrder_03 };
static const EMiniGame kIGMTime_Survival_Now[10] = { eMiniGame_Now_GetawaySurvival_01, eMiniGame_Now_GetawaySurvival_02, eMiniGame_Now_GetawaySurvival_03, eMiniGame_Now_GetawaySurvival_04, eMiniGame_Now_GetawaySurvival_05, eMiniGame_Now_GetawaySurvival_06, eMiniGame_Now_GetawaySurvival_07, eMiniGame_Now_GetawaySurvival_08, eMiniGame_Now_GetawaySurvival_09, eMiniGame_Now_GetawaySurvival_10 };
static const EMiniGame kIGMTime_Prison_Now[1] = { eMiniGame_Now_ArmouredCar_01 };
static const EMiniGame kIGMTime_Circuit_Then[3] = { eMiniGame_Then_CircuitRace_01, eMiniGame_Then_CircuitRace_02, eMiniGame_Then_CircuitRace_03 };
static const EMiniGame kIGMTime_Street_Then[9] = { eMiniGame_Then_Diner_01_StreetRace_01, eMiniGame_Then_Diner_01_StreetRace_02, eMiniGame_Then_Diner_01_StreetRace_03, eMiniGame_Then_Diner_02_StreetRace_01, eMiniGame_Then_Diner_02_StreetRace_02, eMiniGame_Then_Diner_02_StreetRace_03, eMiniGame_Then_Diner_03_StreetRace_01, eMiniGame_Then_Diner_03_StreetRace_02, eMiniGame_Then_Diner_03_StreetRace_03 };
static const EMiniGame kIGMTime_LoanShark_Then[3] = { eMiniGame_Then_LoanShark_03, eMiniGame_Then_LoanShark_02, eMiniGame_Then_LoanShark_01 };
static const EMiniGame kIGMTime_MotoX_Then[7] = { eMiniGame_Then_Motocross_01, eMiniGame_Then_Motocross_02, eMiniGame_Then_Motocross_03, eMiniGame_Then_Motocross_04, eMiniGame_Then_Motocross_05, eMiniGame_Then_Motocross_06, eMiniGame_Then_Motocross_08 };
static const EMiniGame kIGMTime_PerfectDelivery_Then[5] = { eMiniGame_Then_PerfectDelivery_01, eMiniGame_Then_PerfectDelivery_02, eMiniGame_Then_PerfectDelivery_03, eMiniGame_Then_PerfectDelivery_04, eMiniGame_Then_PerfectDelivery_05 };
static const EMiniGame kIGMTime_Taxi_Then[5] = { eMiniGame_Then_TaxiDriver_01, eMiniGame_Then_TaxiDriver_02, eMiniGame_Then_TaxiDriver_03, eMiniGame_Then_TaxiDriver_04, eMiniGame_Then_TaxiDriver_05 };
static const EMiniGame kIGMTime_DriverGP_Then[2] = { eMiniGame_Then_DriverGP_03, eMiniGame_Then_DriverGP_02 };
static const EMiniGame kIGMTime_StickUp_Then[8] = { eMiniGame_Then_StickUp_01, eMiniGame_Then_StickUp_02, eMiniGame_Then_StickUp_03, eMiniGame_Then_StickUp_04, eMiniGame_Then_StickUp_05, eMiniGame_Then_StickUp_06, eMiniGame_Then_StickUp_07, eMiniGame_Then_StickUp_08 };
static const EMiniGame kIGMTime_STO_Then[3] = { eMiniGame_Then_StealToOrder_01, eMiniGame_Then_StealToOrder_02, eMiniGame_Then_StealToOrder_03 };
static const EMiniGame kIGMTime_Survival_Then[10] = { eMiniGame_Then_GetawaySurvival_01, eMiniGame_Then_GetawaySurvival_02, eMiniGame_Then_GetawaySurvival_03, eMiniGame_Then_GetawaySurvival_04, eMiniGame_Then_GetawaySurvival_05, eMiniGame_Then_GetawaySurvival_06, eMiniGame_Then_GetawaySurvival_07, eMiniGame_Then_GetawaySurvival_08, eMiniGame_Then_GetawaySurvival_09, eMiniGame_Then_GetawaySurvival_10 };
static const EMiniGame kIGMTime_DemolitionSurvival_Then[1] = { eMiniGame_Then_DemolitionSurvival_01 };

// 0x16be38 CInGameMenuHandler::ProcessCommand_ProgressTime
void CInGameMenuHandler::ProcessCommand_ProgressTime(char *szCommand, char *szParams) {
	// locals in the PS2 build (incl. inlined callees):
	// struct STime sTime;
	// int nIndex;
	// char cTimeText[64];
	// UTF16 *dest;
	CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
	IGameMenuLink_Actions *link = (IGameMenuLink_Actions *)_7hamster_g_aSingletons[0x51];
	int row = atoi(szCommand + 0x11);
	struct STime sTime;
	sTime.minute = 0;
	sTime.second = 0;
	sTime.millisecond = 0;
	const EMiniGame *list = nullptr;
	int count = 0;
	bool stateOnly = false;
	switch (this->m_CurrentGameScreen) {
	case EProgressScreen_Circuit_Now: list = kIGMTime_Circuit_Now; count = 3; stateOnly = false; break;
	case EProgressScreen_Street_Now: list = kIGMTime_Street_Now; count = 9; stateOnly = false; break;
	case EProgressScreen_Hitman_Now: list = kIGMTime_Hitman_Now; count = 3; stateOnly = true; break;
	case EProgressScreen_MotoX_Now: list = kIGMTime_MotoX_Now; count = 7; stateOnly = false; break;
	case EProgressScreen_PerfectDelivery_Now: list = kIGMTime_PerfectDelivery_Now; count = 5; stateOnly = false; break;
	case EProgressScreen_Taxi_Now: list = kIGMTime_Taxi_Now; count = 5; stateOnly = false; break;
	case EProgressScreen_DriverGP_Now: list = kIGMTime_DriverGP_Now; count = 2; stateOnly = false; break;
	case EProgressScreen_StickUp_Now: list = kIGMTime_StickUp_Now; count = 8; stateOnly = true; break;
	case EProgressScreen_STO_Now: list = kIGMTime_STO_Now; count = 3; stateOnly = true; break;
	case EProgressScreen_Survival_Now: list = kIGMTime_Survival_Now; count = 10; stateOnly = false; break;
	case EProgressScreen_Prison_Now: list = kIGMTime_Prison_Now; count = 1; stateOnly = false; break;
	case EProgressScreen_Circuit_Then: list = kIGMTime_Circuit_Then; count = 3; stateOnly = false; break;
	case EProgressScreen_Street_Then: list = kIGMTime_Street_Then; count = 9; stateOnly = false; break;
	case EProgressScreen_LoanShark_Then: list = kIGMTime_LoanShark_Then; count = 3; stateOnly = true; break;
	case EProgressScreen_MotoX_Then: list = kIGMTime_MotoX_Then; count = 7; stateOnly = false; break;
	case EProgressScreen_PerfectDelivery_Then: list = kIGMTime_PerfectDelivery_Then; count = 5; stateOnly = false; break;
	case EProgressScreen_Taxi_Then: list = kIGMTime_Taxi_Then; count = 5; stateOnly = false; break;
	case EProgressScreen_DriverGP_Then: list = kIGMTime_DriverGP_Then; count = 2; stateOnly = false; break;
	case EProgressScreen_StickUp_Then: list = kIGMTime_StickUp_Then; count = 8; stateOnly = true; break;
	case EProgressScreen_STO_Then: list = kIGMTime_STO_Then; count = 3; stateOnly = true; break;
	case EProgressScreen_Survival_Then: list = kIGMTime_Survival_Then; count = 10; stateOnly = false; break;
	case EProgressScreen_DemolitionSurvival_Then: list = kIGMTime_DemolitionSurvival_Then; count = 1; stateOnly = false; break;
	default: break;
	}
	if (list != nullptr && row >= 0 && row < count) {
		if (stateOnly) {
			if (profile->GetState(list[row]) != eMiniGameState_Failed) {
				link->SetText(((CGenericStringManager *)_7hamster_g_aSingletons[0xa3])->GetString((EGenericTextID)0, 9));   // vtable[9]
				return;
			}
		} else {
			profile->GetLapTime(list[row], sTime);
		}
	}
	if (sTime.second == 0 && sTime.millisecond == 0 && sTime.minute == 0) {
		link->SetText(((CGenericStringManager *)_7hamster_g_aSingletons[0xa3])->GetString((EGenericTextID)0, 8));
		return;
	}
	char cTimeText[64];
	sprintf(cTimeText, "%02d:%02d:%02d", (int)sTime.minute, (int)sTime.second, (int)sTime.millisecond);
	unsigned short *out = this->m_utfLapTime;
	for (const char *p = cTimeText; *p != '\0'; ++p) {
		*out++ = (unsigned short)(short)(signed char)*p;   // lb: sign-extended
	}
	*out = 0;
	link->SetText((UTF16 *)this->m_utfLapTime);
}

// 0x16cbd8 CInGameMenuHandler::ProcessCommand_ProgressImperfect
void CInGameMenuHandler::ProcessCommand_ProgressImperfect() {
  switch(this->m_CurrentGameScreen) {
  case EProgressScreen_Hitman_Now:
  case EProgressScreen_StickUp_Now:
  case EProgressScreen_STO_Now:
  case EProgressScreen_LoanShark_Then:
  case EProgressScreen_StickUp_Then:
  case EProgressScreen_STO_Then:
    ((CGameMenuLink *)(_7hamster_g_aSingletons[ESingletonType_GameMenuLink]))->SetValue(0);
    break;
  default:
    ((CGameMenuLink *)(_7hamster_g_aSingletons[ESingletonType_GameMenuLink]))->SetValue(1);
  }
  return;
}

// Mini-game per "perfect" row, by screen (per-screen switches in 0x16cc58)
static const EMiniGame kIGMPerfect_Circuit_Now[3] = { eMiniGame_Now_CircuitRace_01, eMiniGame_Now_CircuitRace_02, eMiniGame_Now_CircuitRace_03 };
static const EMiniGame kIGMPerfect_Street_Now[9] = { eMiniGame_Now_Diner_01_StreetRace_01, eMiniGame_Now_Diner_01_StreetRace_02, eMiniGame_Now_Diner_01_StreetRace_03, eMiniGame_Now_Diner_02_StreetRace_01, eMiniGame_Now_Diner_02_StreetRace_02, eMiniGame_Now_Diner_02_StreetRace_03, eMiniGame_Now_Diner_03_StreetRace_01, eMiniGame_Now_Diner_03_StreetRace_02, eMiniGame_Now_Diner_03_StreetRace_03 };
static const EMiniGame kIGMPerfect_MotoX_Now[7] = { eMiniGame_Now_Motocross_01, eMiniGame_Now_Motocross_02, eMiniGame_Now_Motocross_03, eMiniGame_Now_Motocross_04, eMiniGame_Now_Motocross_05, eMiniGame_Now_Motocross_06, eMiniGame_Now_Motocross_08 };
static const EMiniGame kIGMPerfect_PerfectDelivery_Now[5] = { eMiniGame_Now_PerfectDelivery_01, eMiniGame_Now_PerfectDelivery_02, eMiniGame_Now_PerfectDelivery_03, eMiniGame_Now_PerfectDelivery_04, eMiniGame_Now_PerfectDelivery_05 };
static const EMiniGame kIGMPerfect_Taxi_Now[5] = { eMiniGame_Now_TaxiDriver_01, eMiniGame_Now_TaxiDriver_02, eMiniGame_Now_TaxiDriver_03, eMiniGame_Now_TaxiDriver_04, eMiniGame_Now_TaxiDriver_05 };
static const EMiniGame kIGMPerfect_DriverGP_Now[2] = { eMiniGame_Now_DriverGP_03, eMiniGame_Now_DriverGP_02 };
static const EMiniGame kIGMPerfect_Survival_Now[10] = { eMiniGame_Now_GetawaySurvival_01, eMiniGame_Now_GetawaySurvival_02, eMiniGame_Now_GetawaySurvival_03, eMiniGame_Now_GetawaySurvival_04, eMiniGame_Now_GetawaySurvival_05, eMiniGame_Now_GetawaySurvival_06, eMiniGame_Now_GetawaySurvival_07, eMiniGame_Now_GetawaySurvival_08, eMiniGame_Now_GetawaySurvival_09, eMiniGame_Now_GetawaySurvival_10 };
static const EMiniGame kIGMPerfect_Prison_Now[1] = { eMiniGame_Now_ArmouredCar_01 };
static const EMiniGame kIGMPerfect_Circuit_Then[3] = { eMiniGame_Then_CircuitRace_01, eMiniGame_Then_CircuitRace_02, eMiniGame_Then_CircuitRace_03 };
static const EMiniGame kIGMPerfect_Street_Then[9] = { eMiniGame_Then_Diner_01_StreetRace_01, eMiniGame_Then_Diner_01_StreetRace_02, eMiniGame_Then_Diner_01_StreetRace_03, eMiniGame_Then_Diner_02_StreetRace_01, eMiniGame_Then_Diner_02_StreetRace_02, eMiniGame_Then_Diner_02_StreetRace_03, eMiniGame_Then_Diner_03_StreetRace_01, eMiniGame_Then_Diner_03_StreetRace_02, eMiniGame_Then_Diner_03_StreetRace_03 };
static const EMiniGame kIGMPerfect_MotoX_Then[7] = { eMiniGame_Then_Motocross_01, eMiniGame_Then_Motocross_02, eMiniGame_Then_Motocross_03, eMiniGame_Then_Motocross_04, eMiniGame_Then_Motocross_05, eMiniGame_Then_Motocross_06, eMiniGame_Then_Motocross_08 };
static const EMiniGame kIGMPerfect_PerfectDelivery_Then[5] = { eMiniGame_Then_PerfectDelivery_01, eMiniGame_Then_PerfectDelivery_02, eMiniGame_Then_PerfectDelivery_03, eMiniGame_Then_PerfectDelivery_04, eMiniGame_Then_PerfectDelivery_05 };
static const EMiniGame kIGMPerfect_Taxi_Then[5] = { eMiniGame_Then_TaxiDriver_01, eMiniGame_Then_TaxiDriver_02, eMiniGame_Then_TaxiDriver_03, eMiniGame_Then_TaxiDriver_04, eMiniGame_Then_TaxiDriver_05 };
static const EMiniGame kIGMPerfect_DriverGP_Then[2] = { eMiniGame_Then_DriverGP_03, eMiniGame_Then_DriverGP_02 };
static const EMiniGame kIGMPerfect_Survival_Then[10] = { eMiniGame_Then_GetawaySurvival_01, eMiniGame_Then_GetawaySurvival_02, eMiniGame_Then_GetawaySurvival_03, eMiniGame_Then_GetawaySurvival_04, eMiniGame_Then_GetawaySurvival_05, eMiniGame_Then_GetawaySurvival_06, eMiniGame_Then_GetawaySurvival_07, eMiniGame_Then_GetawaySurvival_08, eMiniGame_Then_GetawaySurvival_09, eMiniGame_Then_GetawaySurvival_10 };
static const EMiniGame kIGMPerfect_DemolitionSurvival_Then[1] = { eMiniGame_Then_DemolitionSurvival_01 };

// 0x16cc58 CInGameMenuHandler::ProcessCommand_ProgressPerfect
void CInGameMenuHandler::ProcessCommand_ProgressPerfect(char *szCommand, char *szParams) {
	// locals in the PS2 build (incl. inlined callees):
	// int nIndex;
	IGameMenuLink_Actions *link = (IGameMenuLink_Actions *)_7hamster_g_aSingletons[0x51];
	int row = atoi(szCommand + 0x14);
	const EMiniGame *list = nullptr;
	int count = 0;
	switch (this->m_CurrentGameScreen) {
	case EProgressScreen_Circuit_Now: list = kIGMPerfect_Circuit_Now; count = 3; break;
	case EProgressScreen_Street_Now: list = kIGMPerfect_Street_Now; count = 9; break;
	case EProgressScreen_MotoX_Now: list = kIGMPerfect_MotoX_Now; count = 7; break;
	case EProgressScreen_PerfectDelivery_Now: list = kIGMPerfect_PerfectDelivery_Now; count = 5; break;
	case EProgressScreen_Taxi_Now: list = kIGMPerfect_Taxi_Now; count = 5; break;
	case EProgressScreen_DriverGP_Now: list = kIGMPerfect_DriverGP_Now; count = 2; break;
	case EProgressScreen_Survival_Now: list = kIGMPerfect_Survival_Now; count = 10; break;
	case EProgressScreen_Prison_Now: list = kIGMPerfect_Prison_Now; count = 1; break;
	case EProgressScreen_Circuit_Then: list = kIGMPerfect_Circuit_Then; count = 3; break;
	case EProgressScreen_Street_Then: list = kIGMPerfect_Street_Then; count = 9; break;
	case EProgressScreen_MotoX_Then: list = kIGMPerfect_MotoX_Then; count = 7; break;
	case EProgressScreen_PerfectDelivery_Then: list = kIGMPerfect_PerfectDelivery_Then; count = 5; break;
	case EProgressScreen_Taxi_Then: list = kIGMPerfect_Taxi_Then; count = 5; break;
	case EProgressScreen_DriverGP_Then: list = kIGMPerfect_DriverGP_Then; count = 2; break;
	case EProgressScreen_Survival_Then: list = kIGMPerfect_Survival_Then; count = 10; break;
	case EProgressScreen_DemolitionSurvival_Then: list = kIGMPerfect_DemolitionSurvival_Then; count = 1; break;
	default: break;   // no perfect rows on this screen
	}
	if (list != nullptr && row >= 0 && row < count) {
		this->ProcessCommand_ProgressCalculatePerfect(list[row]);
		return;
	}
	link->SetValue(0);   // vtable[11]
}

// 0x16d580 CInGameMenuHandler::SetMinigameScreen
void CInGameMenuHandler::SetMinigameScreen(EMiniGame _eMinigame) {
  switch(_eMinigame) {
  case eMiniGame_Then_GetawaySurvival_06:
  case eMiniGame_Then_GetawaySurvival_07:
  case eMiniGame_Then_GetawaySurvival_08:
  case eMiniGame_Then_GetawaySurvival_01:
  case eMiniGame_Then_GetawaySurvival_09:
  case eMiniGame_Then_GetawaySurvival_10:
  case eMiniGame_Then_GetawaySurvival_02:
  case eMiniGame_Then_GetawaySurvival_03:
  case eMiniGame_Then_GetawaySurvival_04:
  case eMiniGame_Then_GetawaySurvival_05:
    this->m_CurrentGameScreen = EProgressScreen_Survival_Then;
    return;
  default:
    this->m_CurrentGameScreen = EProgressScreen_None;
    return;
  case eMiniGame_Then_LoanShark_01:
  case eMiniGame_Then_LoanShark_02:
  case eMiniGame_Then_LoanShark_03:
    this->m_CurrentGameScreen = EProgressScreen_LoanShark_Then;
    return;
  case eMiniGame_Now_GetawaySurvival_08:
  case eMiniGame_Now_GetawaySurvival_06:
  case eMiniGame_Now_GetawaySurvival_01:
  case eMiniGame_Now_GetawaySurvival_09:
  case eMiniGame_Now_GetawaySurvival_10:
  case eMiniGame_Now_GetawaySurvival_07:
  case eMiniGame_Now_GetawaySurvival_02:
  case eMiniGame_Now_GetawaySurvival_03:
  case eMiniGame_Now_GetawaySurvival_04:
  case eMiniGame_Now_GetawaySurvival_05:
    this->m_CurrentGameScreen = EProgressScreen_Survival_Now;
    return;
  case eMiniGame_Then_TaxiDriver_01:
  case eMiniGame_Then_TaxiDriver_02:
  case eMiniGame_Then_TaxiDriver_03:
  case eMiniGame_Then_TaxiDriver_04:
  case eMiniGame_Then_TaxiDriver_05:
    this->m_CurrentGameScreen = EProgressScreen_Taxi_Then;
    return;
  case eMiniGame_Now_TaxiDriver_01:
  case eMiniGame_Now_TaxiDriver_02:
  case eMiniGame_Now_TaxiDriver_03:
  case eMiniGame_Now_TaxiDriver_04:
  case eMiniGame_Now_TaxiDriver_05:
    this->m_CurrentGameScreen = EProgressScreen_Taxi_Now;
    return;
  case eMiniGame_Then_Motocross_01:
  case eMiniGame_Then_Motocross_02:
  case eMiniGame_Then_Motocross_03:
  case eMiniGame_Then_Motocross_04:
  case eMiniGame_Then_Motocross_05:
  case eMiniGame_Then_Motocross_06:
  case eMiniGame_Then_Motocross_08:
    this->m_CurrentGameScreen = EProgressScreen_MotoX_Then;
    return;
  case eMiniGame_Now_Motocross_01:
  case eMiniGame_Now_Motocross_02:
  case eMiniGame_Now_Motocross_03:
  case eMiniGame_Now_Motocross_04:
  case eMiniGame_Now_Motocross_05:
  case eMiniGame_Now_Motocross_06:
  case eMiniGame_Now_Motocross_08:
    this->m_CurrentGameScreen = EProgressScreen_MotoX_Now;
    return;
  case eMiniGame_Then_StickUp_06:
  case eMiniGame_Then_StickUp_01:
  case eMiniGame_Then_StickUp_02:
  case eMiniGame_Then_StickUp_03:
  case eMiniGame_Then_StickUp_07:
  case eMiniGame_Then_StickUp_08:
  case eMiniGame_Then_StickUp_04:
  case eMiniGame_Then_StickUp_05:
    this->m_CurrentGameScreen = EProgressScreen_StickUp_Then;
    return;
  case eMiniGame_Now_StickUp_06:
  case eMiniGame_Now_StickUp_01:
  case eMiniGame_Now_StickUp_02:
  case eMiniGame_Now_StickUp_03:
  case eMiniGame_Now_StickUp_08:
  case eMiniGame_Now_StickUp_07:
  case eMiniGame_Now_StickUp_04:
  case eMiniGame_Now_StickUp_05:
    this->m_CurrentGameScreen = EProgressScreen_StickUp_Now;
    return;
  case eMiniGame_Then_StealToOrder_01:
  case eMiniGame_Then_StealToOrder_02:
  case eMiniGame_Then_StealToOrder_03:
    this->m_CurrentGameScreen = EProgressScreen_STO_Then;
    return;
  case eMiniGame_Then_Diner_01_StreetRace_01:
  case eMiniGame_Then_Diner_01_StreetRace_02:
  case eMiniGame_Then_Diner_01_StreetRace_03:
  case eMiniGame_Then_Diner_02_StreetRace_01:
  case eMiniGame_Then_Diner_02_StreetRace_02:
  case eMiniGame_Then_Diner_02_StreetRace_03:
  case eMiniGame_Then_Diner_03_StreetRace_01:
  case eMiniGame_Then_Diner_03_StreetRace_02:
  case eMiniGame_Then_Diner_03_StreetRace_03:
    this->m_CurrentGameScreen = EProgressScreen_Street_Then;
    return;
  case eMiniGame_Then_CircuitRace_01:
  case eMiniGame_Then_CircuitRace_02:
  case eMiniGame_Then_CircuitRace_03:
    this->m_CurrentGameScreen = EProgressScreen_Circuit_Then;
    return;
  case eMiniGame_Then_PerfectDelivery_01:
  case eMiniGame_Then_PerfectDelivery_02:
  case eMiniGame_Then_PerfectDelivery_03:
  case eMiniGame_Then_PerfectDelivery_04:
  case eMiniGame_Then_PerfectDelivery_05:
    this->m_CurrentGameScreen = EProgressScreen_PerfectDelivery_Then;
    return;
  case eMiniGame_Then_PrisonerTransport_01:
    this->m_CurrentGameScreen = EProgressScreen_Prison_Then;
    return;
  case eMiniGame_Then_DemolitionSurvival_01:
    this->m_CurrentGameScreen = EProgressScreen_DemolitionSurvival_Then;
    return;
  case eMiniGame_Now_StealToOrder_01:
  case eMiniGame_Now_StealToOrder_02:
  case eMiniGame_Now_StealToOrder_03:
    this->m_CurrentGameScreen = EProgressScreen_STO_Now;
    return;
  case eMiniGame_Now_Diner_01_StreetRace_01:
  case eMiniGame_Now_Diner_01_StreetRace_02:
  case eMiniGame_Now_Diner_01_StreetRace_03:
  case eMiniGame_Now_Diner_02_StreetRace_01:
  case eMiniGame_Now_Diner_02_StreetRace_02:
  case eMiniGame_Now_Diner_02_StreetRace_03:
  case eMiniGame_Now_Diner_03_StreetRace_01:
  case eMiniGame_Now_Diner_03_StreetRace_02:
  case eMiniGame_Now_Diner_03_StreetRace_03:
    this->m_CurrentGameScreen = EProgressScreen_Street_Now;
    return;
  case eMiniGame_Now_Hitman_01:
  case eMiniGame_Now_Hitman_02:
  case eMiniGame_Now_Hitman_03:
    this->m_CurrentGameScreen = EProgressScreen_Hitman_Now;
    return;
  case eMiniGame_Now_CircuitRace_01:
  case eMiniGame_Now_CircuitRace_02:
  case eMiniGame_Now_CircuitRace_03:
    this->m_CurrentGameScreen = EProgressScreen_Circuit_Now;
    return;
  case eMiniGame_Now_ArmouredCar_01:
    this->m_CurrentGameScreen = EProgressScreen_Prison_Now;
    return;
  case eMiniGame_Now_PerfectDelivery_01:
  case eMiniGame_Now_PerfectDelivery_02:
  case eMiniGame_Now_PerfectDelivery_03:
  case eMiniGame_Now_PerfectDelivery_04:
  case eMiniGame_Now_PerfectDelivery_05:
    this->m_CurrentGameScreen = EProgressScreen_PerfectDelivery_Now;
    return;
  case eMiniGame_Then_DriverGP_02:
  case eMiniGame_Then_DriverGP_03:
    this->m_CurrentGameScreen = EProgressScreen_DriverGP_Then;
    return;
  case eMiniGame_Now_DriverGP_02:
  case eMiniGame_Now_DriverGP_03:
    this->m_CurrentGameScreen = EProgressScreen_DriverGP_Now;
    return;
  }
}

// 0x16d6c8 CInGameMenuHandler::ProcessCommand_ProgressCalculatePerfect
void CInGameMenuHandler::ProcessCommand_ProgressCalculatePerfect(EMiniGame _eMinigame) {
  int iVar1;
  void *pvVar2;
  EMiniGameState state;
  
  pvVar2 = _7hamster_g_aSingletons[ESingletonType_GameMenuLink];
  state = ((CProfileSettings *)(_7hamster_g_aSingletons[ESingletonType_ProfileSettings]))->GetState(_eMinigame);
  iVar1 = *(int *)pvVar2;
  if (state == eMiniGameState_Perfect) {
    ((CGameMenuLink *)(pvVar2))->SetValue(1);
  }
  else {
    ((CGameMenuLink *)(pvVar2))->SetValue(0);
  }
  return;
}

// 0x16d738 CInGameMenuHandler::ProcessCommand_ProgressButtonState
void CInGameMenuHandler::ProcessCommand_ProgressButtonState(EMiniGame _eMinigame) {
  void *pvVar1;
  EMiniGameState EVar2;
  
  pvVar1 = _7hamster_g_aSingletons[0x51];
  EVar2 = ((CProfileSettings *)(_7hamster_g_aSingletons[0xa1]))->CProfileSettings::GetState(_eMinigame);
  if (EVar2 == eMiniGameState_NotFound) {
    ((CGameMenuLink *)(pvVar1))->SetState((EMenuState)(1));
  }
  else {
    ((CGameMenuLink *)(pvVar1))->SetState((EMenuState)(0));
  }
  return;
}

// 0x16d8c8 CInGameMenuHandler::~CInGameMenuHandler
CInGameMenuHandler::~CInGameMenuHandler() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;

  return;
}

// 0x16d928 CInGameMenuHandler::MenuActive
bool CInGameMenuHandler::MenuActive() {
  return this->m_bMenuActive;
}

// 0x16d930 CInGameMenuHandler::ProcessCommand_ProgressPosition
void CInGameMenuHandler::ProcessCommand_ProgressPosition(char *szCommand, char *szParameters) {
  ((CGameMenuLink *)(_7hamster_g_aSingletons[ESingletonType_GameMenuLink]))->SetValue(0);
  return;
}

