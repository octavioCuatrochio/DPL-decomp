// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Life/Nodes/ScriptLimits/LifeNode_MissionFailed.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/ScriptLimits/LifeNode_MissionFailed.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <string.h>
#include <new>

// shared PS2-inlined fade wipe: a grey additive fade_from_colour handed to the wipe manager.
// The PS2 builds the wipe by hand (no constructor call) and inlines its empty destructor, so build it in raw storage.
static void MissionFailedAddFadeWipe() {
	alignas(wipe__fade_from_colour) unsigned char wipeStorage[sizeof(wipe__fade_from_colour)];
	memset(wipeStorage, 0, sizeof(wipeStorage));
	wipe__fade_from_colour &wipe = *new (wipeStorage) wipe__fade_from_colour();
	AP_SET4(wipe.m_colour.m_Vector, 0.2f, 0.2f, 0.2f, 1.0f);
	wipe.m_duration = 0.7f;
	wipe.m_bAdditive = true;
	((CWipeManager *)_7hamster_g_aSingletons[ESingletonType_WipeManager])->AddWipe(wipe, EAddWipe_Add, true);
}

static CGameOverlay *MissionFailedOverlay() {
	return ((CGameOverlayManager *)_7hamster_g_aSingletons[ESingletonType_GameOverlayManager])->m_piGameOverlay.m_pPointer;
}

// 0x1b35d0 CLifeNode_MissionFailed::OnInitialise
void CLifeNode_MissionFailed::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ piStream, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// int flags;
	int flags = 0;
	piStream.m_pPointer->GetFlags((char *)"Flags", flags);
	this->m_text = nullptr;
	this->m_bStopLogic = ((flags >> 1) & 1) != 0;
	if (!piStream.m_pPointer->GetLocalisedString((char *)"Message", this->localisedReason)) {
		piStream.m_pPointer->GetString((char *)"Temp Text", this->m_text);
	}
	this->m_dead = false;
	this->m_lastCounter = 5;
	this->m_retry = false;
	this->m_counter = 5;
	IInputManager_detail *inputManager = (IInputManager_detail *)_7hamster_g_aSingletons[ESingletonType_InputManager_Simulation];
	this->m_input.input_ = inputManager->get_input(EInputAction_RestartMission);
	this->m_input.was_pressed_ = false;
}

// 0x1b36b0 CLifeNode_MissionFailed::OnEnable
void CLifeNode_MissionFailed::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
	if (this->m_pOwner.m_pPointer->HasFailed()) {
		enabled = false;
		return;
	}
	this->m_allowRetry = true;
	CLifeProgression &progression = GetLifeProgression();
	int status = progression.GetLifeEventStatus(this->m_pOwner.m_pPointer->GetLifeEventID());
	if (!((unsigned int)(status - 5) < 2u)) {
		this->m_allowRetry = false;
	}
	IPlayer *player = ((CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem])->GetPlayer(EPlayer1);
	if (player != nullptr) {
		CAutoPtr_CCharacter_int_ character = player->GetCharacter();
		if (character.m_pPointer->IsDead()) {
			this->m_dead = true;
			this->m_allowRetry = false;
		}
	}
	this->m_timer = 600.0f;
	CGameOverlay *overlay = MissionFailedOverlay();
	if (this->m_allowRetry && overlay != nullptr) {
		overlay->EnableOverlayElement(OVERLAYID_MISSION_COUNTDOWN);
		overlay->AssignValuesToOverlayElement(OVERLAYID_MISSION_COUNTDOWN, this->m_counter, 0, 0, 0);
		MissionFailedAddFadeWipe();
	}
	this->m_sound.Trigger(6, 0, 1.0f, 1.0f);
	this->m_pOwner.m_pPointer->m_piMissionLogic.m_pPointer->SetTerminationReason(kMissionFailed);
	((VisualsInputManager *)_7hamster_g_aSingletons[ESingletonType_InputManager_Visuals])->DisableAction(EInputAction_Camera_Change);
}

// 0x1b3888 CLifeNode_MissionFailed::OnUpdate
int CLifeNode_MissionFailed::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// bool done;
	// uint128_t t1;
	// uint128_t t2;
	if (this->m_dead) {
		return 0x78;
	}
	bool done = false;
	if (!this->m_allowRetry) {
		this->m_retry = false;
		done = true;
	} else {
		float timer = this->m_timer - 1.0f;
		this->m_timer = timer;
		// cvt.w.s: truncate toward zero, saturating
		float scaled = timer * 0.008333334f + 1.0f;
		int counter = !(scaled < 2147483648.0f) ? 0x7fffffff : (scaled <= -2147483648.0f ? (int)0x80000000 : (int)scaled);
		this->m_counter = counter;
		bool checkInput = true;
		if (!this->m_retry) {
			if (counter >= 0) {
				if (counter != this->m_lastCounter) {
					if (counter == 0) {
						g_softSaveData.m_bRestartPointSet = false;
						g_softSaveData.bActive = false;
					} else {
						CGameOverlay *overlay = MissionFailedOverlay();
						if (overlay != nullptr) {
							overlay->AssignValuesToOverlayElement(OVERLAYID_MISSION_COUNTDOWN, counter, 0, 0, 0);
							this->m_sound.Trigger(6, 0, 1.0f, 1.0f);
							MissionFailedAddFadeWipe();
						}
					}
					this->m_lastCounter = this->m_counter;
				}
			} else {
				// negative counter: straight to the input check
				goto input_check;
			}
		}
		if (this->m_counter == 0) {
			CGameOverlay *overlay = MissionFailedOverlay();
			if (overlay != nullptr) {
				overlay->DisableOverlayElement(OVERLAYID_MISSION_COUNTDOWN);
			}
			MissionFailedAddFadeWipe();
			done = true;
			checkInput = false;
		}
		if (checkInput) {
input_check:
			bool pressed = this->m_input.input_.m_pPointer->IsPressed();
			if (pressed && !this->m_input.was_pressed_) {
				CGameOverlay *overlay = MissionFailedOverlay();
				if (overlay != nullptr) {
					overlay->DisableOverlayElement(OVERLAYID_MISSION_COUNTDOWN);
				}
				done = true;
				this->m_retry = true;
			}
		}
	}
	IPlayer *player = ((CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem])->GetPlayer(EPlayer1);
	if (player != nullptr) {
		CAutoPtr_CCharacter_int_ character = player->GetCharacter();
		if (character.m_pPointer->IsDead()) {
			this->m_retry = false;
			this->m_dead = true;
			done = true;
			CGameOverlay *overlay = MissionFailedOverlay();
			if (overlay != nullptr) {
				overlay->DisableOverlayElement(OVERLAYID_MISSION_COUNTDOWN);
			}
		}
	}
	if (done && !this->m_dead) {
		if (!this->m_retry) {
			CLifeProgression &progression = GetLifeProgression();
			progression.SetLifeEventStatus(this->m_pOwner.m_pPointer->GetLifeEventID(), 4, false);
			if (this->m_bStopLogic) {
				CLifeLogic *logic = this->m_pOwner.m_pPointer->m_piMissionLogic.m_pPointer;
				LocalisedString message;
				logic->End(message);
			}
			enabled = false;
			wireToFire = eWire_Success;
		} else {
			CAutoPtr_IUserCommand_int_ noSender;
			noSender.m_pPointer = nullptr;
			((CUserCommandProxy *)_7hamster_g_aSingletons[0x10])->IssueCommand((char *)"restart", noSender);
			enabled = false;
			wireToFire = eWire_Fail;
		}
	}
	this->m_input.was_pressed_ = this->m_input.input_.m_pPointer->IsPressed();
	return 1;
}

// 0x1b3d68 CLifeNode_MissionFailed::~CLifeNode_MissionFailed
CLifeNode_MissionFailed::~CLifeNode_MissionFailed() {
                    /* end of inlined section */

  if ((*(CGameOverlay **)&((CGameOverlayManager *)(_7hamster_g_aSingletons[ESingletonType_GameOverlayManager]))->m_piGameOverlay.m_pPointer) != nullptr) {
    ((CGameOverlay *)((*(CGameOverlay **)&((CGameOverlayManager *)(_7hamster_g_aSingletons[ESingletonType_GameOverlayManager]))->m_piGameOverlay.m_pPointer)))->CGameOverlay::DisableOverlayElement(OVERLAYID_MISSION_COUNTDOWN);
  }

  return;
}

// 0x1b3de0 CLifeNode_MissionFailed::OnDisable
void CLifeNode_MissionFailed::OnDisable() {
  bool isEnabled;
  
  isEnabled = (this)->IsEnabled();
  if (isEnabled) {
    ((VisualsInputManager *)(_7hamster_g_aSingletons[ESingletonType_InputManager_Visuals]))->EnableAction(EInputAction_Camera_Change);
    this->m_lastCounter = 5;
    this->m_timer = 600.0f;
    this->m_dead = false;
    this->m_retry = false;
    this->m_counter = 5;
  }
  return;
}

