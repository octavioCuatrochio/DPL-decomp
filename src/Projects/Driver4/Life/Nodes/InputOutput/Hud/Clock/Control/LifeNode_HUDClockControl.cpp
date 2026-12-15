// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/InputOutput/Hud/Clock/Control/LifeNode_HUDClockControl.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/InputOutput/Hud/Clock/Control/LifeNode_HUDClockControl.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1be450 CLifeNode_HUDClockControl::~CLifeNode_HUDClockControl
CLifeNode_HUDClockControl::~CLifeNode_HUDClockControl() {
  CGameOverlay *this_00;

  if ((this->m_bHasBeenEnabled != false) && (this_00 = (*(CGameOverlay **)&((CGameOverlayManager *)(_7hamster_g_aSingletons[ESingletonType_GameOverlayManager]))->m_piGameOverlay.m_pPointer), this_00 != nullptr)) {
    this_00->DisableOverlayGroup(this->m_eGroupID);
    this_00->DisableOverlayElement(OVERLAYID_CLOCK_TEXT);
    if (_7hamster_g_aSingletons[ESingletonType_CountdownClock] != 0) {
      ((CCountdownClock *)(_7hamster_g_aSingletons[ESingletonType_CountdownClock]))->Enable(false);
    }
  }

  return;
}

// 0x1be500 CLifeNode_HUDClockControl::OnEnable
void CLifeNode_HUDClockControl::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// RI_HTEXT hText;
	struct CGameOverlayManager *overlayManager = (struct CGameOverlayManager *)_7hamster_g_aSingletons[0x80];
	struct CGameOverlay *overlay = (struct CGameOverlay *)overlayManager->m_piGameOverlay.m_pPointer;
	CCountdownClock *clock = (CCountdownClock *)_7hamster_g_aSingletons[ESingletonType_CountdownClock];
	if (overlay == nullptr || clock == nullptr) {
		return;
	}
	overlay->EnableOverlayGroup(this->m_eGroupID);
	clock->Enable(true);
	clock->Pause(this->m_bPaused);
	overlay->DisableOverlayElement(OVERLAYID_CLOCK_TEXT);
	if (this->m_text.IsValid()) {
		struct ISpoolingTextManager *spoolingTextManager = (struct ISpoolingTextManager *)_7hamster_g_aSingletons[0x49];
		RI_HTEXT hText = spoolingTextManager->GetTextHandle((uint16)this->m_text.GetMissionID());
		if (hText != (RI_HTEXT)-1) {
			struct CTextManager *textManager = (struct CTextManager *)_7hamster_g_aSingletons[0xb];
			UTF16 *text = textManager->GetString(hText, this->m_text.GetTextID());
			this->m_pUTFText = text;
			if (text != nullptr) {
				overlay->AssignStringToOverlayElement(OVERLAYID_CLOCK_TEXT, text);
				overlay->EnableOverlayElement(OVERLAYID_CLOCK_TEXT);
			}
		}
	}
	bool fireAtEnd = true;
	switch (this->m_iActivity) {
	case 1:
		clock->SetTime((float)this->m_iValue);
		wireToFire = eWire_Success;
		fireAtEnd = false;
		break;
	case 2: {
		float t = clock->GetTime();
		clock->SetTime(t + (float)this->m_iValue);
		wireToFire = eWire_Success;
		fireAtEnd = false;
		break;
	}
	case 3: {
		float t = clock->GetTime();
		clock->SetTime(t - (float)this->m_iValue);
		wireToFire = eWire_Success;
		fireAtEnd = false;
		break;
	}
	case 4:
		clock->CountUp(false);
		clock->Pause(false);
		this->m_bPaused = false;
		break;
	case 5:
		clock->CountUp(true);
		clock->Pause(false);
		this->m_bPaused = false;
		break;
	case 6:
		clock->Pause(true);
		this->m_bPaused = true;
		break;
	case 7:
		overlay->DisableOverlayGroup(this->m_eGroupID);
		overlay->DisableOverlayElement(OVERLAYID_CLOCK_TEXT);
		clock->Enable(false);
		break;
	default:
		break;
	}
	if (fireAtEnd) {
		wireToFire = eWire_Success;
	}
	enabled = false;
	this->m_bHasBeenEnabled = true;
}

// 0x1be798 CLifeNode_HUDClockControl::OnInitialise
void CLifeNode_HUDClockControl::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// EType__10_7258 eEra;
  EOverlayGroup EVar1;
  long lVar2;
  
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetLocalisedString((char *)"Message", this->m_text);
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetEnum((char *)"Activity", this->m_iActivity);
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetInteger((char *)"Value", this->m_iValue);
  this->m_bPaused = true;
  lVar2 = ((CInitialisationData *)(_7hamster_g_aSingletons[0x4e]))->GetEra();
  if (lVar2 == 0) {
    EVar1 = GROUPID_TIMER;
  }
  else {
    EVar1 = GROUPID_TIMER;
    if (lVar2 == 1) {
      EVar1 = GROUPID_06TIMER;
    }
  }
  this->m_eGroupID = EVar1;
  this->m_bHasBeenEnabled = false;
  return;
}

// 0x1be850 CLifeNode_HUDClockControl::OnUpdate
int CLifeNode_HUDClockControl::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
  void *this_00;
  CAutoPtr_ILifeActor_int_ playerActor = {};   // null: GetActor-style out-params leave it unwritten on a miss
  ICharacter *playerCharacter;
  MAreal health;
  
  this_00 = _7hamster_g_aSingletons[ESingletonType_LifeSystem];
  playerActor = ((CLifeSystem *)(_7hamster_g_aSingletons[ESingletonType_LifeSystem]))->GetPlayerActor();
  if (playerActor.m_pPointer != nullptr) {
    playerCharacter = ((CLifeSystem *)(this_00))->GetPlayerCharacter();
    health = (playerCharacter)->GetHealth();
    if (health <= 0.0f) {
      enabled = false;
      wireToFire = eWire_Fail;
    }
    else {
      enabled = true;
      wireToFire = eWire_None;
    }
  }
  return 0x78;
}

// 0x1be8f0 CLifeNode_HUDClockControl::OnDisable
void CLifeNode_HUDClockControl::OnDisable() {
  return;
}

