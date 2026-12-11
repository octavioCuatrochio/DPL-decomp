// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/ActorWatches/Helicopter/LifeNode_HelicopterWatch.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/ActorWatches/Helicopter/LifeNode_HelicopterWatch.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1c3920 CLifeNode_HelicopterWatch::OnInitialise
void CLifeNode_HelicopterWatch::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// int flags;
	// struct ILifeActor *p;
  int flags;
  
  (this->m_pHelicopterActor).m_pPointer = (CLifeActor_Helicopter *)0x0;
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetFlags((char *)"Flags", flags);
  this->m_bIncludeInitialFailure = (bool)((byte)(flags >> 3) & 1);
  this->m_bSingleShot = (bool)((byte)flags & 1);
  this->m_bIncludeInitialSuccess = (bool)((byte)(flags >> 2) & 1);
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetWireCollection((char *)"pWireCollection", this->m_wireCollection);
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetActor((char *)"Helicopter", this->m_pActor);
  (this->m_pHelicopterActor).m_pPointer = (CLifeActor_Helicopter *)(this->m_pActor).m_pPointer;
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetEnum((char *)"Condition", this->m_iWatchOver)
  ;
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetScalar((char *)"Value", this->m_fValue);
  return;
}

// 0x1c3b28 CLifeNode_HelicopterWatch::OnEnable
void CLifeNode_HelicopterWatch::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// bool initialStatus;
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
      goto LAB_001c3b80;
    }
    wireToFire = eWire_Success;
    if (this->m_bSingleShot != false) {
      enabled = false;
    }
  }
  cVar2 = this->m_bIncludeInitialFailure;
LAB_001c3b80:
  if (((cVar2 != '\0') && (!statusCheck)) && (wireToFire = eWire_Fail, this->m_bSingleShot != false)) {
    enabled = false;
  }
  return;
}

// 0x1c3bc0 CLifeNode_HelicopterWatch::OnDisable
void CLifeNode_HelicopterWatch::OnDisable() {
  return;
}

// 0x1c3bc8 CLifeNode_HelicopterWatch::OnUpdate
int CLifeNode_HelicopterWatch::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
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

// 0x1c3c38 CLifeNode_HelicopterWatch::StatusCheck
bool CLifeNode_HelicopterWatch::StatusCheck() {
  CLifeActor_Helicopter *this_00;
  bool bVar1;
  CAutoPtr_AIHelicopterClass_int_ aIHelicopterObject;
  
  if (this->m_iWatchOver == 1) {
    this_00 = (this->m_pHelicopterActor).m_pPointer;
    if (this_00 == nullptr) {
      bVar1 = false;
    }
    else {
      aIHelicopterObject = this_00->GetAIHelicopterObject();
      bVar1 = true;
      if ((aIHelicopterObject.m_pPointer)->m_rDamage < this->m_fValue) {
        bVar1 = false;
      }
    }
  }
  else {
    bVar1 = false;
  }
  return bVar1;
}

