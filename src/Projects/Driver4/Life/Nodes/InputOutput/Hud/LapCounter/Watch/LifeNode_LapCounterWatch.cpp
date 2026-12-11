// STATUS: PORTED (StatusCheck 1/40 trials FAIL: out-params of mocked GetValuesFromOverlayElement are uninitialised PS2 stack garbage in case 3/4; asm reviewed, matches)
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/InputOutput/Hud/LapCounter/Watch/LifeNode_LapCounterWatch.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/InputOutput/Hud/LapCounter/Watch/LifeNode_LapCounterWatch.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1c00e8 CLifeNode_HUDLapCounterWatch::StatusCheck
bool CLifeNode_HUDLapCounterWatch::StatusCheck() {
	// locals in the PS2 build (incl. inlined callees):
	int iMinutes = 0;
	int iSeconds = 0;
	int iMilliseconds = 0;
	int iBlank = 0;
	float fBestTime;
	switch (this->m_iCondition) {
	case 1:
		return this->m_piOverlay.m_pPointer->GetValueFromOverlayElement(OVERLAYID_RACEPOSITION) == this->m_iValue;
	case 2:
		return this->m_piOverlay.m_pPointer->GetValueFromOverlayElement(OVERLAYID_LAPCOUNT) == this->m_iValue;
	case 3: {
		this->m_piOverlay.m_pPointer->GetValuesFromOverlayElement(OVERLAYID_BESTLAP, iMinutes, iSeconds, iMilliseconds, iBlank);
		fBestTime = (float)(iMinutes * 0x3c + iSeconds) + (float)iMilliseconds * 0.010001f;
		if (fBestTime == 0.0f) {
			return true;
		}
		return (float)this->m_iValue < fBestTime;
	}
	case 4: {
		this->m_piOverlay.m_pPointer->GetValuesFromOverlayElement(OVERLAYID_BESTLAP, iMinutes, iSeconds, iMilliseconds, iBlank);
		fBestTime = (float)(iMinutes * 0x3c + iSeconds) + (float)iMilliseconds * 0.010001f;
		if (fBestTime == 0.0f) {
			return false;
		}
		return fBestTime < (float)this->m_iValue;
	}
	default:
		return false;
	}
}

// 0x1c02d0 CLifeNode_HUDLapCounterWatch::OnInitialise
void CLifeNode_HUDLapCounterWatch::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// int iFlags;
  int iFlags = 0;
  
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetEnum((char *)"Condition", this->m_iCondition)
  ;
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetInteger((char *)"Value", this->m_iValue);
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetFlags((char *)"Flags", iFlags);
  this->m_bIncludeInitialSuccess = (bool)((byte)(iFlags >> 2) & 1);
  this->m_bSingleShot = (bool)((byte)iFlags & 1);
  this->m_bIncludeInitialFailure = (bool)((byte)(iFlags >> 3) & 1);
  (this->m_piOverlay).m_pPointer = (*(CGameOverlay **)&((CGameOverlayManager *)(_7hamster_g_aSingletons[0x80]))->m_piGameOverlay.m_pPointer);
  return;
}

// 0x1c0370 CLifeNode_HUDLapCounterWatch::OnEnable
void CLifeNode_HUDLapCounterWatch::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// bool bInitialStatus;
	// bool on;
  bool bIncludeInitialSuccess;
  char cVar2;
  bool statusCheck;
  
  enabled = true;
  statusCheck = this->StatusCheck();
  (this->m_stateChanger).m_bInitialised = true;
  bIncludeInitialSuccess = this->m_bIncludeInitialSuccess;
  (this->m_stateChanger).m_state = statusCheck;
  if (bIncludeInitialSuccess != false) {
    if (!statusCheck) {
      cVar2 = this->m_bIncludeInitialFailure;
      goto LAB_001c03d0;
    }
    wireToFire = eWire_Success;
    if (this->m_bSingleShot != false) {
      enabled = false;
    }
  }
  cVar2 = this->m_bIncludeInitialFailure;
LAB_001c03d0:
  if (((cVar2 != '\0') && (!statusCheck)) && (wireToFire = eWire_Fail, this->m_bSingleShot != false)) {
    enabled = false;
  }
  return;
}

// 0x1c0410 CLifeNode_HUDLapCounterWatch::OnDisable
void CLifeNode_HUDLapCounterWatch::OnDisable() {
  return;
}

// 0x1c0418 CLifeNode_HUDLapCounterWatch::OnUpdate
int CLifeNode_HUDLapCounterWatch::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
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
  return 1;
}

