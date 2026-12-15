// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Life/Nodes/InputOutput/Hud/LapCounter/Control/LifeNode_LapCounterControl.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/InputOutput/Hud/LapCounter/Control/LifeNode_LapCounterControl.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <new>
#include <stdio.h>
#include <stddef.h>

// Inlined in each use: swap the overlay text for the localised mission string when there is one.
static void lc_alt_text(CLifeNode_HUDLapCounterControl *self, struct LocalisedString &text, EOverlayID textID, EOverlayID altID) {
	if (!text.IsValid())
		return;
	ISpoolingTextManager *spooling = (ISpoolingTextManager *)_7hamster_g_aSingletons[0x49];
	RI_HTEXT hText = spooling->GetTextHandle((uint16)(text.GetMissionID() & 0xffff));
	if (hText == (RI_HTEXT)-1)
		return;
	ITextManager *textManager = (ITextManager *)_7hamster_g_aSingletons[0xb];
	UTF16 *str = textManager->GetString(hText, text.GetTextID());
	if (str == nullptr)
		return;
	self->m_piOverlay.m_pPointer->AssignStringToOverlayElement(altID, str);
	self->m_piOverlay.m_pPointer->DisableOverlayElement(textID);
	self->m_piOverlay.m_pPointer->EnableOverlayElement(altID);
}

// 0x1bef38 CLifeNode_HUDLapCounterControl::~CLifeNode_HUDLapCounterControl
CLifeNode_HUDLapCounterControl::~CLifeNode_HUDLapCounterControl() {
  char cVar1;
  bool isEnabled;
  CGameOverlay *this_00;

  isEnabled = (((BaseLifeNode *)this))->BaseLifeNode::IsEnabled();
  if (isEnabled) {
    this_00 = (this->m_piOverlay).m_pPointer;
    if (this->m_bShowPosition != false) {
      this_00->DisableOverlayGroup(this->m_eRacePositionGroupID);
      ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->DisableOverlayElement(OVERLAYID_RACEPOSITION);
      ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->DisableOverlayElement(OVERLAYID_RACEPOS_TEXT);
      ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->DisableOverlayElement(OVERLAYID_RACEPOS_ALT_TEXT)
      ;
      this_00 = (this->m_piOverlay).m_pPointer;
    }
    this_00->DisableOverlayGroup(this->m_eLapTimesGroupID);
    if (this->m_bShowLap == false) {
      cVar1 = this->m_bShowTimes;
    }
    else {
      ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->DisableOverlayElement(OVERLAYID_LAPCOUNT);
      ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->DisableOverlayElement(OVERLAYID_LAP_TEXT);
      ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->DisableOverlayElement(OVERLAYID_LAP_ALT_TEXT);
      cVar1 = this->m_bShowTimes;
    }
    if (cVar1 != '\0') {
      ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->DisableOverlayElement(OVERLAYID_LAPTIME);
      ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->DisableOverlayElement(OVERLAYID_CURRLAP_TEXT);
      ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->DisableOverlayElement(OVERLAYID_CURRLAP_ALT_TEXT)
      ;
      ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->DisableOverlayElement(OVERLAYID_BESTLAP);
      ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->DisableOverlayElement(OVERLAYID_BESTLAP_TEXT);
      ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->DisableOverlayElement(OVERLAYID_BESTLAP_ALT_TEXT)
      ;
      ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->DisableOverlayElement(OVERLAYID_PREVLAP);
      ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->DisableOverlayElement(OVERLAYID_PREVLAP_TEXT);
      ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->DisableOverlayElement(OVERLAYID_PREVLAP_ALT_TEXT)
      ;
    }
    ((CRaceManager *)(&this->m_raceManager))->StopRace();
    ((COneTimeSound *)(&this->m_cSoundChannel))->Stop();
  }

  return;
}

// 0x1bf0d8 CLifeNode_HUDLapCounterControl::OnInitialise
void CLifeNode_HUDLapCounterControl::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ILifeActor_int_ m_pDriverActor;
	// struct CAutoPtr_ILifeActor_int_ piOpponentActor;
	// struct fixed_vector_hamster__CAutoPtr_ILifeActor_int__5_ri__fuz_container_failure_policy_ vecOpponentsActors;
	// int iCheckpointCount;
	// struct CAutoPtr_ILifeActor_int_ piCheckpointActor;
	// struct fixed_vector_hamster__CAutoPtr_ILifeActor_int__31_ri__fuz_container_failure_policy_ vecCheckpointActors;
	// int iFlags;
	// EType__10_7258 eEra;
	// int iOpponent;
	// char szBuffer[32];
	// int iCheckpoint;
	// size_t size;
	CLifePropertyStream *stream = propertiesStream.m_pPointer;
	struct CAutoPtr_ILifeActor_int_ m_pDriverActor = {};   // null: GetActor-style out-params leave it unwritten on a miss
	stream->GetActor((char *)"Driver", m_pDriverActor);
	stream->GetInteger((char *)"Lap Count", this->m_iLapCount);
	stream->GetLocalisedString((char *)"Race Position Text", this->m_racePositionText);
	stream->GetLocalisedString((char *)"Current Lap Text", this->m_currentLapText);
	stream->GetLocalisedString((char *)"Current Lap Time Text", this->m_currentLapTimeText);
	stream->GetLocalisedString((char *)"Best Lap Time Text", this->m_bestLapTimeText);
	stream->GetLocalisedString((char *)"Previous Lap Time Text", this->m_previousLapTimeText);
	stream->GetInteger((char *)"Opponent Count", this->m_iOpponentCount);
	struct fixed_vector_hamster__CAutoPtr_ILifeActor_int__5_ri__fuz_container_failure_policy_ vecOpponentsActors;
	vecOpponentsActors.m_size = 0;
	char szBuffer[32];
	struct CAutoPtr_ILifeActor_int_ piOpponentActor = {};   // null: GetActor-style out-params leave it unwritten on a miss
	for (int iOpponent = 1; iOpponent <= this->m_iOpponentCount; iOpponent++) {
		sprintf(szBuffer, "Opponent %02d", iOpponent);
		if (stream->GetActor(szBuffer, piOpponentActor)) {
			vecOpponentsActors.m_array[vecOpponentsActors.m_size] = piOpponentActor;   // inlined push_back (no check)
			vecOpponentsActors.m_size = vecOpponentsActors.m_size + 1;
		}
	}
	int iCheckpointCount = 0;
	stream->GetInteger((char *)"Checkpoint Count", iCheckpointCount);
	struct fixed_vector_hamster__CAutoPtr_ILifeActor_int__31_ri__fuz_container_failure_policy_ vecCheckpointActors;
	vecCheckpointActors.m_size = 0;
	struct CAutoPtr_ILifeActor_int_ piCheckpointActor = {};   // null: GetActor-style out-params leave it unwritten on a miss
	for (int iCheckpoint = 1; iCheckpoint <= iCheckpointCount; iCheckpoint++) {
		sprintf(szBuffer, "Checkpoint %02d", iCheckpoint);
		if (stream->GetActor(szBuffer, piCheckpointActor)) {
			vecCheckpointActors.m_array[vecCheckpointActors.m_size] = piCheckpointActor;
			vecCheckpointActors.m_size = vecCheckpointActors.m_size + 1;
		}
	}
	if (stream->GetActor((char *)"Start/Finish Volume", piCheckpointActor)) {
		vecCheckpointActors.m_array[vecCheckpointActors.m_size] = piCheckpointActor;
		vecCheckpointActors.m_size = vecCheckpointActors.m_size + 1;
	}
	// by-value fixed_vector arguments: element-wise copies (inlined copy constructors)
	struct fixed_vector_hamster__CAutoPtr_ILifeActor_int__5_ri__fuz_container_failure_policy_ opponentsCopy;
	opponentsCopy.m_size = vecOpponentsActors.m_size;
	for (size_t i = 0; i < vecOpponentsActors.m_size; i++)
		opponentsCopy.m_array[i] = vecOpponentsActors.m_array[i];
	struct fixed_vector_hamster__CAutoPtr_ILifeActor_int__31_ri__fuz_container_failure_policy_ checkpointsCopy;
	checkpointsCopy.m_size = vecCheckpointActors.m_size;
	for (size_t i = 0; i < vecCheckpointActors.m_size; i++)
		checkpointsCopy.m_array[i] = vecCheckpointActors.m_array[i];
	{
		alignas(CRaceManager) unsigned char tmpBuf[sizeof(CRaceManager)];
		CRaceManager *tmp = new (tmpBuf) CRaceManager(m_pDriverActor, opponentsCopy, checkpointsCopy, (uint16_t)this->m_iLapCount, (uint16_t)iCheckpointCount);
		this->m_raceManager = *tmp;
		tmp->~CRaceManager();
	}
	int iFlags;
	stream->GetFlags((char *)"Flags", iFlags);
	this->m_bShowLap = (iFlags >> 16) & 1;
	this->m_bShowTimes = (iFlags >> 18) & 1;
	this->m_bShowPosition = (iFlags >> 17) & 1;
	this->m_piOverlay = ((CGameOverlayManager *)_7hamster_g_aSingletons[0x80])->m_piGameOverlay;
	int eEra = (int)((IInitialisationData *)_7hamster_g_aSingletons[0x4e])->GetEra();
	if (eEra == 1) {
		this->m_eLapTimesGroupID = GROUPID_06LAPTIMES;
		this->m_eRacePositionGroupID = GROUPID_06RACEPOSITION;
	} else {
		this->m_eLapTimesGroupID = GROUPID_LAPTIMES;
		this->m_eRacePositionGroupID = GROUPID_RACEPOSITION;
	}
	this->m_iLastKnownLap = (int)this->m_raceManager.GetCurrentRaceLap();
}

// 0x1bf508 CLifeNode_HUDLapCounterControl::OnEnable
void CLifeNode_HUDLapCounterControl::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// UTF16 *m_pRacePositionUTFText;
	// UTF16 *m_pCurrentLapUTFText;
	// UTF16 *m_pCurrentLapTimeUTFText;
	// UTF16 *m_pBestLapTimeUTFText;
	// UTF16 *m_pPreviousLapTimeUTFText;
	// struct STime time;
	// RI_HTEXT hText;
	if (this->IsEnabled())
		return;
	if (((CCountdownClock *)_7hamster_g_aSingletons[0xb1])->IsEnabled()) {
		// PS2: &owner->m_debug is plain address arithmetic (no load), also for a null owner.
		CLifeDebug *debug = (CLifeDebug *)((char *)this->m_pOwner.m_pPointer + offsetof(CLifeEventData, m_debug));
		debug->AddNodeDebugMessage(this->GetUID(), (char *)"Countdown Clock has already been enabled by another source. Don't want to interfere. Node is DISABLED with NO wires fired.");
		enabled = false;
		return;
	}
	CRaceManager *race = &this->m_raceManager;
	CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
	struct STime time;
	if (profile->GetLapTime((EMiniGame)this->m_pOwner.m_pPointer->GetLifeEventID(), time))
		race->SetCurrentBestLapTime((float)((int)time.minute * 60 + (int)time.second) + (float)(int)time.millisecond * BITCAST(float, 0x3c23db3cu));
	race->StartRace();
	this->m_piOverlay.m_pPointer->DisableOverlayGroup(this->m_eRacePositionGroupID);
	this->m_piOverlay.m_pPointer->AssignValuesToOverlayElement(OVERLAYID_RACEPOSITION, (int)race->GetCurrentRacePosition(), this->m_iOpponentCount, 0, 0);
	if (!this->m_bShowPosition) {
		this->m_piOverlay.m_pPointer->DisableOverlayElement(OVERLAYID_RACEPOS_TEXT);
		this->m_piOverlay.m_pPointer->DisableOverlayElement(OVERLAYID_RACEPOS_ALT_TEXT);
		this->m_piOverlay.m_pPointer->DisableOverlayElement(OVERLAYID_RACEPOSITION);
	} else {
		this->m_piOverlay.m_pPointer->DisableOverlayElement(OVERLAYID_RACEPOS_ALT_TEXT);
		this->m_piOverlay.m_pPointer->EnableOverlayElement(OVERLAYID_RACEPOS_TEXT);
		lc_alt_text(this, this->m_racePositionText, OVERLAYID_RACEPOS_TEXT, OVERLAYID_RACEPOS_ALT_TEXT);
		this->m_piOverlay.m_pPointer->EnableOverlayElement(OVERLAYID_RACEPOSITION);
		this->m_piOverlay.m_pPointer->EnableOverlayGroup(this->m_eRacePositionGroupID);
	}
	this->m_piOverlay.m_pPointer->DisableOverlayGroup(this->m_eLapTimesGroupID);
	this->m_piOverlay.m_pPointer->AssignValuesToOverlayElement(OVERLAYID_LAPCOUNT, (int)race->GetCurrentRaceLap(), this->m_iLapCount, 0, 0);
	if (!this->m_bShowLap) {
		this->m_piOverlay.m_pPointer->DisableOverlayElement(OVERLAYID_LAP_TEXT);
		this->m_piOverlay.m_pPointer->DisableOverlayElement(OVERLAYID_LAP_ALT_TEXT);
		this->m_piOverlay.m_pPointer->DisableOverlayElement(OVERLAYID_LAPCOUNT);
	} else {
		this->m_piOverlay.m_pPointer->DisableOverlayElement(OVERLAYID_LAP_ALT_TEXT);
		this->m_piOverlay.m_pPointer->EnableOverlayElement(OVERLAYID_LAP_TEXT);
		lc_alt_text(this, this->m_currentLapText, OVERLAYID_LAP_TEXT, OVERLAYID_LAP_ALT_TEXT);
		this->m_piOverlay.m_pPointer->EnableOverlayElement(OVERLAYID_LAPCOUNT);
	}
	this->SetOverlayTime(OVERLAYID_LAPTIME, race->GetCurrentLapTime());
	this->SetOverlayTime(OVERLAYID_BESTLAP, race->GetCurrentBestLapTime());
	this->SetOverlayTime(OVERLAYID_PREVLAP, race->GetCurrentPreviousLapTime());
	if (!this->m_bShowTimes) {
		this->m_piOverlay.m_pPointer->DisableOverlayElement(OVERLAYID_LAPTIME);
		this->m_piOverlay.m_pPointer->DisableOverlayElement(OVERLAYID_CURRLAP_TEXT);
		this->m_piOverlay.m_pPointer->DisableOverlayElement(OVERLAYID_CURRLAP_ALT_TEXT);
		this->m_piOverlay.m_pPointer->DisableOverlayElement(OVERLAYID_BESTLAP);
		this->m_piOverlay.m_pPointer->DisableOverlayElement(OVERLAYID_BESTLAP_TEXT);
		this->m_piOverlay.m_pPointer->DisableOverlayElement(OVERLAYID_BESTLAP_ALT_TEXT);
		this->m_piOverlay.m_pPointer->DisableOverlayElement(OVERLAYID_PREVLAP);
		this->m_piOverlay.m_pPointer->DisableOverlayElement(OVERLAYID_PREVLAP_TEXT);
		this->m_piOverlay.m_pPointer->DisableOverlayElement(OVERLAYID_PREVLAP_ALT_TEXT);
	} else {
		this->m_piOverlay.m_pPointer->EnableOverlayElement(OVERLAYID_LAPTIME);
		this->m_piOverlay.m_pPointer->DisableOverlayElement(OVERLAYID_CURRLAP_ALT_TEXT);
		this->m_piOverlay.m_pPointer->EnableOverlayElement(OVERLAYID_CURRLAP_TEXT);
		lc_alt_text(this, this->m_currentLapTimeText, OVERLAYID_CURRLAP_TEXT, OVERLAYID_CURRLAP_ALT_TEXT);
		this->m_piOverlay.m_pPointer->EnableOverlayElement(OVERLAYID_BESTLAP);
		this->m_piOverlay.m_pPointer->EnableOverlayElement(OVERLAYID_BESTLAP_TEXT);
		this->m_piOverlay.m_pPointer->DisableOverlayElement(OVERLAYID_BESTLAP_ALT_TEXT);
		this->m_piOverlay.m_pPointer->EnableOverlayElement(OVERLAYID_BESTLAP_TEXT);
		lc_alt_text(this, this->m_bestLapTimeText, OVERLAYID_BESTLAP_TEXT, OVERLAYID_BESTLAP_ALT_TEXT);
		if (this->m_iLapCount == 1) {
			this->m_piOverlay.m_pPointer->DisableOverlayElement(OVERLAYID_PREVLAP);
			this->m_piOverlay.m_pPointer->DisableOverlayElement(OVERLAYID_PREVLAP_TEXT);
			this->m_piOverlay.m_pPointer->DisableOverlayElement(OVERLAYID_PREVLAP_ALT_TEXT);
		} else {
			this->m_piOverlay.m_pPointer->EnableOverlayElement(OVERLAYID_PREVLAP);
			this->m_piOverlay.m_pPointer->DisableOverlayElement(OVERLAYID_PREVLAP_ALT_TEXT);
			this->m_piOverlay.m_pPointer->EnableOverlayElement(OVERLAYID_PREVLAP_TEXT);
			lc_alt_text(this, this->m_previousLapTimeText, OVERLAYID_PREVLAP_TEXT, OVERLAYID_PREVLAP_ALT_TEXT);
		}
	}
	this->m_piOverlay.m_pPointer->EnableOverlayGroup(this->m_eLapTimesGroupID);
	enabled = true;
}

// 0x1bfc28 CLifeNode_HUDLapCounterControl::OnDisable
void CLifeNode_HUDLapCounterControl::OnDisable() {
  char cVar1;
  bool isEnabled;
  CGameOverlay *this_00;
  
  isEnabled = (this)->IsEnabled();
  if (isEnabled) {
    this_00 = (this->m_piOverlay).m_pPointer;
    if (this->m_bShowPosition != false) {
      this_00->DisableOverlayGroup(this->m_eRacePositionGroupID);
      ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->DisableOverlayElement(OVERLAYID_RACEPOSITION);
      ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->DisableOverlayElement(OVERLAYID_RACEPOS_TEXT);
      ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->DisableOverlayElement(OVERLAYID_RACEPOS_ALT_TEXT)
      ;
      this_00 = (this->m_piOverlay).m_pPointer;
    }
    this_00->DisableOverlayGroup(this->m_eLapTimesGroupID);
    if (this->m_bShowLap == false) {
      cVar1 = this->m_bShowTimes;
    }
    else {
      ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->DisableOverlayElement(OVERLAYID_LAPCOUNT);
      ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->DisableOverlayElement(OVERLAYID_LAP_TEXT);
      ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->DisableOverlayElement(OVERLAYID_LAP_ALT_TEXT);
      cVar1 = this->m_bShowTimes;
    }
    if (cVar1 != '\0') {
      ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->DisableOverlayElement(OVERLAYID_LAPTIME);
      ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->DisableOverlayElement(OVERLAYID_CURRLAP_TEXT);
      ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->DisableOverlayElement(OVERLAYID_CURRLAP_ALT_TEXT)
      ;
      ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->DisableOverlayElement(OVERLAYID_BESTLAP);
      ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->DisableOverlayElement(OVERLAYID_BESTLAP_TEXT);
      ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->DisableOverlayElement(OVERLAYID_BESTLAP_ALT_TEXT)
      ;
      ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->DisableOverlayElement(OVERLAYID_PREVLAP);
      ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->DisableOverlayElement(OVERLAYID_PREVLAP_TEXT);
      ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->DisableOverlayElement(OVERLAYID_PREVLAP_ALT_TEXT)
      ;
    }
    ((CRaceManager *)(&this->m_raceManager))->StopRace();
    ((COneTimeSound *)(&this->m_cSoundChannel))->Stop();
  }
  return;
}

// 0x1bfd60 CLifeNode_HUDLapCounterControl::OnUpdate
int CLifeNode_HUDLapCounterControl::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
  char cVar1;
  bool bVar2;
  uint16_t uVar3;
  int iVar4;
  CGameOverlay *pCVar5;
  CRaceManager *this_00;
  MAreal MVar6;
  
  this_00 = &this->m_raceManager;
  this_00->Update();
  pCVar5 = (this->m_piOverlay).m_pPointer;
  uVar3 = this_00->GetCurrentRacePosition();
  pCVar5->AssignValuesToOverlayElement(OVERLAYID_RACEPOSITION, (int)uVar3, this->m_iOpponentCount + 1, 0, 0);
  pCVar5 = (this->m_piOverlay).m_pPointer;
  uVar3 = this_00->GetCurrentRaceLap();
  pCVar5->AssignValuesToOverlayElement(OVERLAYID_LAPCOUNT, (int)uVar3, this->m_iLapCount, 0, 0);
  MVar6 = this_00->GetCurrentLapTime();
  this->SetOverlayTime(OVERLAYID_LAPTIME, MVar6);
  MVar6 = this_00->GetCurrentBestLapTime();
  this->SetOverlayTime(OVERLAYID_BESTLAP, MVar6);
  MVar6 = this_00->GetCurrentPreviousLapTime();
  this->SetOverlayTime(OVERLAYID_PREVLAP, MVar6);
  if (this->m_bShowTimes == false) {
    iVar4 = this->m_iLapCount;
  }
  else {
    uVar3 = this_00->GetCurrentRaceLap();
    if ((long)uVar3 != (long)this->m_iLastKnownLap) {
      uVar3 = this_00->GetCurrentRaceLap();
      this->m_iLastKnownLap = (int)uVar3;
      ((COneTimeSound *)(&this->m_cSoundChannel))->Stop();
      ((COneTimeSound *)(&this->m_cSoundChannel))->Trigger(6, 0, 1.0f, 1.0f);
    }
    iVar4 = this->m_iLapCount;
  }
  if ((iVar4 != 0) && (bVar2 = ((CRaceManager *)(&this->m_raceManager))->IsMainRacerFinished(), bVar2)) {
    pCVar5 = (this->m_piOverlay).m_pPointer;
    if (this->m_bShowPosition != false) {
      pCVar5->DisableOverlayGroup(this->m_eRacePositionGroupID);
      ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->DisableOverlayElement(OVERLAYID_RACEPOSITION);
      ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->DisableOverlayElement(OVERLAYID_RACEPOS_TEXT);
      ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->DisableOverlayElement(OVERLAYID_RACEPOS_ALT_TEXT)
      ;
      pCVar5 = (this->m_piOverlay).m_pPointer;
    }
    pCVar5->DisableOverlayGroup(this->m_eLapTimesGroupID);
    if (this->m_bShowLap == false) {
      cVar1 = this->m_bShowTimes;
    }
    else {
      ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->DisableOverlayElement(OVERLAYID_LAPCOUNT);
      ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->DisableOverlayElement(OVERLAYID_LAP_TEXT);
      ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->DisableOverlayElement(OVERLAYID_LAP_ALT_TEXT);
      cVar1 = this->m_bShowTimes;
    }
    if (cVar1 != '\0') {
      ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->DisableOverlayElement(OVERLAYID_LAPTIME);
      ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->DisableOverlayElement(OVERLAYID_CURRLAP_TEXT);
      ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->DisableOverlayElement(OVERLAYID_CURRLAP_ALT_TEXT)
      ;
      ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->DisableOverlayElement(OVERLAYID_BESTLAP);
      ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->DisableOverlayElement(OVERLAYID_BESTLAP_TEXT);
      ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->DisableOverlayElement(OVERLAYID_BESTLAP_ALT_TEXT)
      ;
      ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->DisableOverlayElement(OVERLAYID_PREVLAP);
      ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->DisableOverlayElement(OVERLAYID_PREVLAP_TEXT);
      ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->DisableOverlayElement(OVERLAYID_PREVLAP_ALT_TEXT)
      ;
    }
    ((CRaceManager *)(&this->m_raceManager))->StopRace();
    enabled = false;
    wireToFire = eWire_Success;
  }
  return 1;
}

// 0x1c0000 CLifeNode_HUDLapCounterControl::SetOverlayTime
void CLifeNode_HUDLapCounterControl::SetOverlayTime(EOverlayID eOverlayID, MAreal fTime) {
	// locals in the PS2 build (incl. inlined callees):
	// int iMins;
	// int iSecs;
  float fVar1;
  float x;
  
  fVar1 = ABS(fTime);
  x = BITCAST(float,BITCAST(int,fVar1) * (uint)(fVar1 < 5999.99f) | (uint)(fVar1 >= 5999.99f) * 0x45bb7fec);
  fVar1 = floorf(x);
  ((CGameOverlay *)((this->m_piOverlay).m_pPointer))->AssignValuesToOverlayElement(eOverlayID, (int)(x * 0.016666668f), (int)(x - (float)((int)(x * 0.016666668f) * 0x3c)), (int)((x - fVar1) * 100.0f), 0);
  return;
}

