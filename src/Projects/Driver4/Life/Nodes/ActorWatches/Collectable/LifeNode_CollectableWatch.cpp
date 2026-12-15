// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/ActorWatches/Collectable/LifeNode_CollectableWatch.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/ActorWatches/Collectable/LifeNode_CollectableWatch.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1c3568 CLifeNode_CollectableWatch::OnInitialise
void CLifeNode_CollectableWatch::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
	// locals in the PS2 build (incl. inlined callees):
	struct CAutoPtr_ILifeActor_int_ pActor = {};   // null: GetActor-style out-params leave it unwritten on a miss
	pActor.m_pPointer = nullptr;
	int flags = 0;
	// struct ILifeActor *p;
	CLifePropertyStream *stream = propertiesStream.m_pPointer;
	stream->GetActor((char *)"Collectable", pActor);
	stream->GetEnum((char *)"Condition", this->m_condition);
	this->m_pCollectable.m_pPointer = static_cast<CLifeActor_Collectable *>(pActor.m_pPointer);
	stream->GetFlags((char *)"Flags", flags);
	this->m_bIncludeInitialFailure = (flags >> 3) & 1;
	this->m_bSingleShot = flags & 1;
	this->m_bIncludeInitialSuccess = (flags >> 2) & 1;
}

// 0x1c3600 CLifeNode_CollectableWatch::OnEnable
void CLifeNode_CollectableWatch::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// bool status;
	// bool on;
  bool bIncludeInitialSuccess;
  char cVar2;
  bool statusCheck;
  
  statusCheck = this->StatusCheck();
  bIncludeInitialSuccess = this->m_bIncludeInitialSuccess;
  (this->m_stateChaneeHelper).m_state = statusCheck;
  (this->m_stateChaneeHelper).m_bInitialised = true;
  if (bIncludeInitialSuccess != false) {
    if (!statusCheck) {
      cVar2 = this->m_bIncludeInitialFailure;
      goto LAB_001c3658;
    }
    wireToFire = eWire_Success;
    if (this->m_bSingleShot != false) {
      enabled = false;
    }
  }
  cVar2 = this->m_bIncludeInitialFailure;
LAB_001c3658:
  if (((cVar2 != '\0') && (!statusCheck)) && (wireToFire = eWire_Fail, this->m_bSingleShot != false)) {
    enabled = false;
  }
  return;
}

// 0x1c3698 CLifeNode_CollectableWatch::OnDisable
void CLifeNode_CollectableWatch::OnDisable() {
  return;
}

// 0x1c36a0 CLifeNode_CollectableWatch::OnUpdate
int CLifeNode_CollectableWatch::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
  bool bVar1;
  bool statusCheck;
  
  statusCheck = this->StatusCheck();
  bVar1 = (this->m_stateChaneeHelper).m_state;
  (this->m_stateChaneeHelper).m_state = statusCheck;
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

// 0x1c3710 CLifeNode_CollectableWatch::StatusCheck
bool CLifeNode_CollectableWatch::StatusCheck() {
	// locals in the PS2 build (incl. inlined callees):
	// bool status;
  EStatus status2;
  bool status;
  
  status = false;
  if (this->m_condition == 1) {
    status2 = ((CLifeActor_Collectable *)((this->m_pCollectable).m_pPointer))->GetStatus();
    status = status2 == eCollectableStatus_Collected;
  }
  return status;
}

