// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/InputOutput/Hud/Clock/Watch/LifeNode_HUDClockWatch.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/InputOutput/Hud/Clock/Watch/LifeNode_HUDClockWatch.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1be918 CLifeNode_HUDClockWatch::OnEnable
void CLifeNode_HUDClockWatch::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// bool bInitialStatus;
	// bool on;
	auto *enabled__p = &enabled;
	auto *wireToFire__p = &wireToFire;
  char cVar1;
  CCountdownClock *this_00;
  CLifeEventData *pCVar2;
  bool bVar3;
  bool bVar4;
  int64 iVar5;
  
  *enabled__p = true;
  this_00 = (this->m_pCountdownClock).m_pPointer;
  if (this_00 == (CCountdownClock *)0x0) {
    pCVar2 = (this->m_pOwner).m_pPointer;
    iVar5 = (this)->GetUID();
    ((CLifeDebug *)(&pCVar2->m_debug))->CLifeDebug::AddNodeDebugMessage(iVar5, (char *)"Couldn't get pointer to Countdown clock. Node is DISABLED with NO wires fired.");
    *enabled__p = false;
    return;
  }
  bVar3 = ((CCountdownClock *)(this_00))->CCountdownClock::IsEnabled();
  if (!bVar3) {
    pCVar2 = (this->m_pOwner).m_pPointer;
    iVar5 = (this)->GetUID();
    ((CLifeDebug *)(&pCVar2->m_debug))->CLifeDebug::AddNodeDebugMessage(iVar5, (char *)"Countdown Clock isn't enabled. Node is DISABLED with NO wires fired.");
    *enabled__p = false;
    return;
  }
  bVar4 = this->StatusCheck();
  (this->m_stateChanger).m_bInitialised = true;
  bVar3 = this->m_bIncludeInitialSuccess;
  (this->m_stateChanger).m_state = bVar4;
  if (bVar3 != false) {
    if (!bVar4) {
      cVar1 = this->m_bIncludeInitialFailure;
      goto LAB_001bea04;
    }
    *wireToFire__p = eWire_Success;
    if (this->m_bSingleShot != false) {
      *enabled__p = false;
    }
  }
  cVar1 = this->m_bIncludeInitialFailure;
LAB_001bea04:
  if (((cVar1 != '\0') && (!bVar4)) && (*wireToFire__p = eWire_Fail, this->m_bSingleShot != false)) {
    *enabled__p = false;
  }
  return;
}

// 0x1bea88 CLifeNode_HUDClockWatch::OnInitialise
void CLifeNode_HUDClockWatch::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// int iFlags;
  int iFlags;
  
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetEnum((char *)"Condition", this->m_iCondition)
  ;
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetInteger((char *)"Value", this->m_iValue);
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetFlags((char *)"Flags", iFlags);
  this->m_bIncludeInitialSuccess = (bool)((byte)(iFlags >> 2) & 1);
  this->m_bSingleShot = (bool)((byte)iFlags & 1);
  this->m_bIncludeInitialFailure = (bool)((byte)(iFlags >> 3) & 1);
  (this->m_pCountdownClock).m_pPointer = (struct CCountdownClock *)(_7hamster_g_aSingletons[0xb1]);
  return;
}

// 0x1beb20 CLifeNode_HUDClockWatch::OnDisable
void CLifeNode_HUDClockWatch::OnDisable() {
  return;
}

// 0x1beb28 CLifeNode_HUDClockWatch::OnUpdate
int CLifeNode_HUDClockWatch::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
  bool bVar1;
  bool statusCheck;
  
  bVar1 = ((CCountdownClock *)((this->m_pCountdownClock).m_pPointer))->IsEnabled();
  if (bVar1) {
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
  }
  return 1;
}

// 0x1bebb0 CLifeNode_HUDClockWatch::StatusCheck
bool CLifeNode_HUDClockWatch::StatusCheck() {
	// locals in the PS2 build (incl. inlined callees):
	// float fCurrentTime;
  bool bVar1;
  float fCurrentTime;
  
  fCurrentTime = ((CCountdownClock *)((this->m_pCountdownClock).m_pPointer))->GetTime();
  if (this->m_iCondition == 1) {
    bVar1 = (float)this->m_iValue <= fCurrentTime;
  }
  else {
    if (this->m_iCondition != 2) {
      return false;
    }
    bVar1 = fCurrentTime <= (float)this->m_iValue;
  }
  return bVar1;
}

