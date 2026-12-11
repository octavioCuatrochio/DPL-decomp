// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Life/Nodes/Progression/PlayerProfileControl/LifeNode_PlayerProfileControl.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Progression/PlayerProfileControl/LifeNode_PlayerProfileControl.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <stdio.h>
#include <string.h>

// PS2 cvt.w.s: truncate toward zero, saturating.
static inline int nodeprofile_f2i(float f) {
	if (f >= 2147483648.0f) return 0x7fffffff;
	if (f <= -2147483648.0f) return (int)0x80000000;
	return (int)f;
}

// 0x1c4a60 CLifeNode_PlayerProfileControl::OnEnable
void CLifeNode_PlayerProfileControl::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// int32 money;
	// char movecommand[100];
	// uint32 level;
	// struct STime sNewTime;
	// struct STime sOldTime;
	// int nPosition;
	// int nTempPosition;
	// int32 nMinutes;
	// int32 nSeconds;
	// int32 nMiliseconds;
	// int32 nBlank;
	// float fValue;
	if (this->IsEnabled()) {
		return;
	}
	CProfileSettings *pProfile = (CProfileSettings *)_7hamster_g_aSingletons[ESingletonType_ProfileSettings];
	CAutoSaveHandler *pAutoSave = (CAutoSaveHandler *)_7hamster_g_aSingletons[ESingletonType_AutoSaveHandler];
	int32 money = pProfile->m_current.sGameSettings.iMoney;
	int action = this->m_action;
	if (action == 1) {
		pProfile->SetMoney(money + this->m_value);
		this->m_cSound.Trigger(0, 4, 1.0f, 1.0f);
		action = this->m_action;
	}
	if (action == 2) {
		pProfile->SetMoney(money - this->m_value);
		this->m_cSound.Trigger(0, 5, 1.0f, 1.0f);
		action = this->m_action;
	}
	if (action == 3) {
		int value = this->m_value;
		if (value == 0) {
			pProfile->SetMoney(0);
			value = this->m_value;
		}
		pProfile->m_current.sGameSettings.uLevel = value;
		pAutoSave->RequestAutoSave(EAutoSaveType_All);
		char movecommand[100];
		sprintf(movecommand, "levelswitch_%d", this->m_value);
		CAutoPtr_IUserCommand_int_ noObserver = {};
		((IUserCommandProxy *)_7hamster_g_aSingletons[EObjectType_UserCommandProxy])->IssueCommand(movecommand, noObserver);
		action = this->m_action;
	}
	if (action == 0xb) {
		pAutoSave->RequestAutoSave(EAutoSaveType_All);
		action = this->m_action;
	}
	if (action != 8) {
		if (action < 9) {
			if (action == 6) {
				pProfile->SetState((EMiniGame)this->m_pOwner.m_pPointer->GetLifeEventID(), eMiniGameState_Perfect);
				pAutoSave->RequestAutoSave(EAutoSaveType_All);
			}
		} else if (action == 9) {
			EMiniGameState state = pProfile->GetState((EMiniGame)this->m_pOwner.m_pPointer->GetLifeEventID());
			if (state == eMiniGameState_NotFound) {
				pProfile->SetState((EMiniGame)this->m_pOwner.m_pPointer->GetLifeEventID(), eMiniGameState_Failed);
				pAutoSave->RequestAutoSave(EAutoSaveType_All);
			}
		} else if (action == 10) {
			pProfile->m_current.sGameSettings.bGameCompleted = true;
			pAutoSave->RequestAutoSave(EAutoSaveType_All);
		}
		enabled = false;
		wireToFire = eWire_Success;
		return;
	}
	STime sOldTime;
	STime sNewTime;
	memset(&sOldTime, 0, sizeof(sOldTime));
	memset(&sNewTime, 0, sizeof(sNewTime));
	pProfile->GetLapTime((EMiniGame)this->m_pOwner.m_pPointer->GetLifeEventID(), sOldTime);
	int missionID = (int)this->m_pOwner.m_pPointer->GetLifeEventID();
	enum { PATH_POS, PATH_BEST, PATH_ALT } path;
	if (missionID < 0xb4) {
		if (missionID >= 0xb1) {
			path = PATH_POS;
		} else if (missionID < 0x88) {
			path = (missionID >= 0x85 || missionID == 0x56 || missionID == 0x5c) ? PATH_BEST : PATH_ALT;
		} else if (missionID < 0x8b) {
			path = PATH_POS;
		} else if (missionID < 0xae) {
			path = (missionID < 0xab) ? PATH_ALT : PATH_BEST;
		} else {
			path = PATH_ALT;
		}
	} else if (missionID < 0x10a) {
		if (missionID >= 0x104) {
			path = PATH_BEST;
		} else if (missionID >= 0xd3 || missionID < 0xd1) {
			path = PATH_ALT;
		} else {
			path = PATH_BEST;
		}
	} else if (missionID < 0x10d) {
		path = PATH_ALT;
	} else if (missionID < 0x113) {
		path = PATH_BEST;
	} else if (missionID >= 0x15b || missionID < 0x159) {
		path = PATH_ALT;
	} else {
		path = PATH_BEST;
	}
	if (path == PATH_POS) {
		CGameOverlay *pOverlay = ((CGameOverlayManager *)_7hamster_g_aSingletons[ESingletonType_GameOverlayManager])->m_piGameOverlay.m_pPointer;
		int32 nPosition = 0;
		int32 nTempPosition = 0;
		pOverlay->GetValuesFromOverlayElement(OVERLAYID_RACEPOSITION, nPosition, nTempPosition, nTempPosition, nTempPosition);
		nTempPosition = pProfile->GetPosition((EMiniGame)this->m_pOwner.m_pPointer->GetLifeEventID());
		if (nTempPosition == 0) {
			pProfile->SetPosition((EMiniGame)this->m_pOwner.m_pPointer->GetLifeEventID(), nPosition);
		} else if (nPosition < nTempPosition && nPosition != 0) {
			pProfile->SetPosition((EMiniGame)this->m_pOwner.m_pPointer->GetLifeEventID(), nPosition);
		}
		path = PATH_BEST;
	}
	bool bSetLapTime;
	if (path == PATH_BEST) {
		CGameOverlay *pOverlay = ((CGameOverlayManager *)_7hamster_g_aSingletons[ESingletonType_GameOverlayManager])->m_piGameOverlay.m_pPointer;  // re-read: the POS path falls through to here
		int32 nMinutes = 0, nSeconds = 0, nMiliseconds = 0, nBlank = 0;
		pOverlay->GetValuesFromOverlayElement(OVERLAYID_BESTLAP, nMinutes, nSeconds, nMiliseconds, nBlank);
		sNewTime.minute = (int16)nMinutes;
		sNewTime.second = (int8)nSeconds;
		sNewTime.millisecond = (int8)nMiliseconds;
		if (sOldTime.minute == 0 && sOldTime.second == 0 && sOldTime.millisecond == 0) {
			bSetLapTime = true;
		} else if (sNewTime.minute < sOldTime.minute) {
			bSetLapTime = true;
		} else if (sNewTime.minute != sOldTime.minute) {
			bSetLapTime = false;
		} else if (sNewTime.second < sOldTime.second) {
			bSetLapTime = true;
		} else if (sNewTime.second != sOldTime.second) {
			bSetLapTime = false;
		} else {
			bSetLapTime = sNewTime.millisecond < sOldTime.millisecond;
		}
	} else {
		CCountdownClock *pClock = (CCountdownClock *)_7hamster_g_aSingletons[ESingletonType_CountdownClock];
		if (pClock == nullptr) {
			return;
		}
		float fTime = pClock->GetTime();
		int iSeconds = nodeprofile_f2i(fTime);
		int iMinutes = nodeprofile_f2i(fTime * 0.016666668f);
		int iMs = nodeprofile_f2i((fTime - (float)iSeconds) * 100.0f);
		sNewTime.second = (int8)(iSeconds % 60);
		sNewTime.millisecond = (int8)iMs;
		sNewTime.minute = (int16)(iMinutes % 60);
		pProfile->GetLapTime((EMiniGame)this->m_pOwner.m_pPointer->GetLifeEventID(), sOldTime);
		// here the new time is stored when it is LONGER than the old one
		if (sOldTime.minute == 0 && sOldTime.second == 0 && sOldTime.millisecond == 0) {
			bSetLapTime = true;
		} else if (sOldTime.minute < sNewTime.minute) {
			bSetLapTime = true;
		} else if (sNewTime.minute != sOldTime.minute) {
			bSetLapTime = false;
		} else if (sOldTime.second < sNewTime.second) {
			bSetLapTime = true;
		} else if (sNewTime.second != sOldTime.second) {
			bSetLapTime = false;
		} else {
			bSetLapTime = sOldTime.millisecond < sNewTime.millisecond;
		}
	}
	if (bSetLapTime) {
		pProfile->SetLapTime((EMiniGame)this->m_pOwner.m_pPointer->GetLifeEventID(), sNewTime);
	}
	EMiniGameState state = pProfile->GetState((EMiniGame)this->m_pOwner.m_pPointer->GetLifeEventID());
	if (state != eMiniGameState_Perfect) {
		pProfile->SetState((EMiniGame)this->m_pOwner.m_pPointer->GetLifeEventID(), eMiniGameState_Cleared);
	}
	enabled = false;
	wireToFire = eWire_Success;
}

// 0x1c50f8 CLifeNode_PlayerProfileControl::OnInitialise
void CLifeNode_PlayerProfileControl::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetEnum((char *)"Activity", *(((int *)&this->m_action)));
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetInteger((char *)"Value", *(((int *)&this->m_value)));
  return;
}

// 0x1c5150 CLifeNode_PlayerProfileControl::OnDisable
void CLifeNode_PlayerProfileControl::OnDisable() {
  (this)->IsEnabled();
  return;
}

// 0x1c5178 CLifeNode_PlayerProfileControl::OnUpdate
int CLifeNode_PlayerProfileControl::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
  enabled = false;
  wireToFire = eWire_Success;
  return 1;
}

