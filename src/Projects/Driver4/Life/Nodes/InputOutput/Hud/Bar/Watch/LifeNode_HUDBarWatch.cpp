// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/InputOutput/Hud/Bar/Watch/LifeNode_HUDBarWatch.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/InputOutput/Hud/Bar/Watch/LifeNode_HUDBarWatch.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1be150 CLifeNode_HUDBarWatch::OnInitialise
void CLifeNode_HUDBarWatch::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	// locals in the PS2 build (incl. inlined callees):
	int iIndex = 0;
	float fValue = 0.0f;
	int iFlags = 0;
	CLifePropertyStream *stream = propertiesStream.m_pPointer;
	stream->GetEnum((char *)"Index", iIndex);
	stream->GetEnum((char *)"Condition", this->m_iCondition);
	stream->GetScalar((char *)"Value", fValue);
	uint32_t scaleBits = 0x42c8000d;
	float scale;
	memcpy(&scale, &scaleBits, sizeof(scale));
	this->m_iValue = (int)(fValue * scale);
	if (iIndex == 2) {
		this->m_eFillerIndex = OVERLAYID_BAR2FILLER;
	} else if (iIndex == 1) {
		this->m_eFillerIndex = OVERLAYID_BAR1FILLER;
	} else if (iIndex == 3) {
		this->m_eFillerIndex = OVERLAYID_BAR3FILLER;
	}
	stream->GetFlags((char *)"Flags", iFlags);
	this->m_bIncludeInitialFailure = (iFlags >> 3) & 1;
	this->m_bSingleShot = iFlags & 1;
	this->m_bIncludeInitialSuccess = (iFlags >> 2) & 1;
}

// 0x1be260 CLifeNode_HUDBarWatch::StatusCheck
bool CLifeNode_HUDBarWatch::StatusCheck() {
	// locals in the PS2 build (incl. inlined callees):
	// int iCurrentValue;
  bool bVar1;
  int32 iCurrentValue;
  
  bVar1 = false;
  if ((*(CGameOverlay **)&((CGameOverlayManager *)(_7hamster_g_aSingletons[ESingletonType_GameOverlayManager]))->m_piGameOverlay.m_pPointer) != nullptr) {
    iCurrentValue = ((CGameOverlay *)((*(CGameOverlay **)&((CGameOverlayManager *)(_7hamster_g_aSingletons[ESingletonType_GameOverlayManager]))->m_piGameOverlay.m_pPointer)))->CGameOverlay::GetValueFromOverlayElement(this->m_eFillerIndex);
    if (this->m_iCondition == 1) {
      bVar1 = this->m_iValue <= iCurrentValue;
    }
    else if (this->m_iCondition == 2) {
      bVar1 = iCurrentValue <= this->m_iValue;
    }
    else {
      bVar1 = false;
    }
  }
  return bVar1;
}

// 0x1be318 CLifeNode_HUDBarWatch::OnEnable
void CLifeNode_HUDBarWatch::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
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
      goto LAB_001be378;
    }
    wireToFire = eWire_Success;
    if (this->m_bSingleShot != false) {
      enabled = false;
    }
  }
  cVar2 = this->m_bIncludeInitialFailure;
LAB_001be378:
  if (((cVar2 != '\0') && (!statusCheck)) && (wireToFire = eWire_Fail, this->m_bSingleShot != false)) {
    enabled = false;
  }
  return;
}

// 0x1be3b8 CLifeNode_HUDBarWatch::OnDisable
void CLifeNode_HUDBarWatch::OnDisable() {
  return;
}

// 0x1be3c0 CLifeNode_HUDBarWatch::OnUpdate
int CLifeNode_HUDBarWatch::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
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

