// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/Progression/PlayerProfileWatch/LifeNode_PlayerProfileWatch.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Progression/PlayerProfileWatch/LifeNode_PlayerProfileWatch.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1c51a8 CLifeNode_PlayerProfileWatch::StatusCheck
bool CLifeNode_PlayerProfileWatch::StatusCheck() {
  int iVar1;
  void *this_00;
  bool bVar2;
  EMiniGame eGame;
  EMiniGameState EVar3;
  
  this_00 = _7hamster_g_aSingletons[0xa1];
  iVar1 = this->m_condition;
  if (iVar1 == 1) {
    bVar2 = this->m_value <= (*(int *)&((CProfileSettings *)(_7hamster_g_aSingletons[0xa1]))->m_current.sGameSettings.iMoney);
  }
  else if (iVar1 == 6) {
    bVar2 = (*(char *)&((CProfileSettings *)(_7hamster_g_aSingletons[0xa1]))->m_current.sGameSettings.bGameCompleted) != '\0';
  }
  else {
    bVar2 = false;
    if (iVar1 == 3) {
      eGame = (EMiniGame)(((CLifeEventData *)((this->m_pOwner).m_pPointer))->CLifeEventData::GetLifeEventID());
      EVar3 = ((CProfileSettings *)(this_00))->CProfileSettings::GetState(eGame);
      bVar2 = EVar3 == eMiniGameState_Perfect;
    }
  }
  return bVar2;
}

// 0x1c5280 CLifeNode_PlayerProfileWatch::OnInitialise
void CLifeNode_PlayerProfileWatch::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
	// locals in the PS2 build (incl. inlined callees):
	int flags = 0;
	CLifePropertyStream *ps = propertiesStream.m_pPointer;
	if (ps->GetFlags((char *)"Flags", flags)) {
		this->m_bIncludeInitialSuccess = (flags >> 2) & 1;
		this->m_bSingleShot = flags & 1;
		this->m_bIncludeInitialFailure = (flags >> 3) & 1;
	} else {
		this->m_bIncludeInitialFailure = true;
		this->m_bSingleShot = true;
		this->m_bIncludeInitialSuccess = true;
	}
	ps->GetEnum((char *)"Condition", this->m_condition);
	ps->GetInteger((char *)"Value", this->m_value);
}

// 0x1c5328 CLifeNode_PlayerProfileWatch::OnEnable
void CLifeNode_PlayerProfileWatch::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// bool status;
	// bool on;
  bool bIncludeInitialSuccess;
  char cVar2;
  bool statusCheck;
  
  statusCheck = this->StatusCheck();
  bIncludeInitialSuccess = this->m_bIncludeInitialSuccess;
  (this->m_stateChanger).m_state = statusCheck;
  (this->m_stateChanger).m_bInitialised = true;
  if (bIncludeInitialSuccess != false) {
    if (!statusCheck) {
      cVar2 = this->m_bIncludeInitialFailure;
      goto LAB_001c5384;
    }
    wireToFire = eWire_Success;
    if (this->m_bSingleShot != false) {
      enabled = false;
    }
  }
  cVar2 = this->m_bIncludeInitialFailure;
LAB_001c5384:
  if (((cVar2 != '\0') && (!statusCheck)) && (wireToFire = eWire_Fail, this->m_bSingleShot != false)) {
    enabled = false;
  }
  return;
}

// 0x1c53c0 CLifeNode_PlayerProfileWatch::OnDisable
void CLifeNode_PlayerProfileWatch::OnDisable() {
  (this)->IsEnabled();
  return;
}

// 0x1c53e8 CLifeNode_PlayerProfileWatch::OnUpdate
int CLifeNode_PlayerProfileWatch::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
  bool bVar1;
  bool statusCheck;
  
  statusCheck = this->StatusCheck();
  bVar1 = (this->m_stateChanger).m_state;
  (this->m_stateChanger).m_state = statusCheck;
  if (statusCheck != bVar1) {
    if (statusCheck) {
      wireToFire = eWire_Success;
    }
    else {
      wireToFire = eWire_Fail;
    }
    if (this->m_bSingleShot != false) {
      enabled = false;
    }
  }
  return 0x78;
}

