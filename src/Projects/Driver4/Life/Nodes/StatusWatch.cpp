// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/StatusWatch.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/StatusWatch.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1a8e70 CStatusWatchNode::StatusCheck
bool CStatusWatchNode::StatusCheck() {
	// locals in the PS2 build (incl. inlined callees):
	// int ret;
  int iVar1;
  bool bVar2;
  CLifeProgression *pCVar3;
  int iVar4;
  
  if (this->m_condition == 7) {
    pCVar3 = &GetLifeProgression();
    bVar2 = ((CLifeProgression *)(pCVar3))->CLifeProgression::PlayingPlotOrMiniLifeEvent();
  }
  else if (this->m_condition == 5) {
    pCVar3 = &GetLifeProgression();
    bVar2 = ((CLifeProgression *)(pCVar3))->CLifeProgression::PlayingLifeEvent((EMS_MissionID)(this->m_lifeEventID));
  }
  else {
    pCVar3 = &GetLifeProgression();
    iVar4 = ((CLifeProgression *)(pCVar3))->CLifeProgression::GetLifeEventStatus(this->m_lifeEventID);
    if (iVar4 == -1) {
      bVar2 = false;
    }
    else {
      iVar1 = this->m_condition;
      if (iVar1 == 9) {
        bVar2 = iVar4 == 8;
      }
      else if (iVar1 == 8) {
        bVar2 = iVar4 == 7;
      }
      else {
        bVar2 = iVar4 == iVar1;
      }
    }
  }
  return bVar2;
}

// 0x1a8f78 CStatusWatchNode::OnInitialise
void CStatusWatchNode::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ properties, struct CAutoPtr_CLifeEventData_int_ pLifeEventData) {
	// locals in the PS2 build (incl. inlined callees):
	// int nFlags;
  int nFlags;
  
  ((CLifePropertyStream *)(properties.m_pPointer))->CLifePropertyStream::GetWireCollection((char *)"pWireCollection", this->m_wireCollection);
  ((CLifePropertyStream *)(properties.m_pPointer))->CLifePropertyStream::GetEnum((char *)"Sub Mission ID", this->m_lifeEventID)
  ;
  ((CLifePropertyStream *)(properties.m_pPointer))->CLifePropertyStream::GetEnum((char *)"Condition", this->m_condition);
  ((CLifePropertyStream *)(properties.m_pPointer))->CLifePropertyStream::GetFlags((char *)"Flags", nFlags);
  this->m_iIncludeInitialSuccess = (bool)((byte)(nFlags >> 2) & 1);
  this->m_iSingleShot = nFlags & 1;
  this->m_iIncludeInitialFailure = (bool)((byte)(nFlags >> 3) & 1);
  return;
}

// 0x1a9018 CStatusWatchNode::OnEnable
void CStatusWatchNode::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// bool initialStatus;
	// bool on;
  bool iIncludeInitialSuccess;
  char cVar2;
  bool statusCheck;
  
  statusCheck = this->StatusCheck();
  iIncludeInitialSuccess = this->m_iIncludeInitialSuccess;
  (this->m_stateChanger).m_state = statusCheck;
  (this->m_stateChanger).m_bInitialised = true;
  if (iIncludeInitialSuccess != false) {
    if (!statusCheck) {
      cVar2 = this->m_iIncludeInitialFailure;
      goto LAB_001a9070;
    }
    wireToFire = eWire_Success;
    if (this->m_iSingleShot != 0) {
      enabled = false;
    }
  }
  cVar2 = this->m_iIncludeInitialFailure;
LAB_001a9070:
  if (((cVar2 != '\0') && (!statusCheck)) && (wireToFire = eWire_Fail, this->m_iSingleShot != 0)) {
    enabled = false;
  }
  return;
}

// 0x1a90b0 CStatusWatchNode::OnDisable
void CStatusWatchNode::OnDisable() {
  return;
}

// 0x1a90b8 CStatusWatchNode::OnUpdate
int CStatusWatchNode::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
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
    if (this->m_iSingleShot != 0) {
      enabled = false;
    }
  }
  return 1;
}

// 0x3a4f20 CStatusWatchNode::~CStatusWatchNode
CStatusWatchNode::~CStatusWatchNode() {


  return;
}

