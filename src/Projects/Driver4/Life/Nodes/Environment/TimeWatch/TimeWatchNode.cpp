// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/Environment/TimeWatch/TimeWatchNode.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/Environment/TimeWatch/TimeWatchNode.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1c95e0 Life::Node::Envrionment::TimeWatchNode::Class::OnInitialise
void Life__Node__Envrionment__TimeWatchNode__Class::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ lifePropertyStreamPtr, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// int condition;
	// int flags;
  bool bVar1;
  int condition;
  int flags;
  
  bVar1 = ((CLifePropertyStream *)(lifePropertyStreamPtr.m_pPointer))->CLifePropertyStream::GetWireCollection((char *)"pWireCollection", this->m_wires);
  if (bVar1) {
    condition = 0;
    ((CLifePropertyStream *)(lifePropertyStreamPtr.m_pPointer))->CLifePropertyStream::GetEnum((char *)"Condition", condition);
    if ((uint)condition < 5) {
      this->m_condition = condition;
    }
    else {
      this->m_condition = 1;
    }
    if (this->m_condition == 4) {
      bVar1 = ((CLifePropertyStream *)(lifePropertyStreamPtr.m_pPointer))->CLifePropertyStream::GetInteger((char *)"Start Hours", this->m_startHours);
      if (!bVar1) {
        this->m_startHours = 0;
      }
      bVar1 = ((CLifePropertyStream *)(lifePropertyStreamPtr.m_pPointer))->CLifePropertyStream::GetInteger((char *)"Start Minutes", this->m_startMins);
      if (!bVar1) {
        this->m_startMins = 0;
      }
      bVar1 = ((CLifePropertyStream *)(lifePropertyStreamPtr.m_pPointer))->CLifePropertyStream::GetInteger((char *)"End Hours", this->m_endHours);
      if (!bVar1) {
        this->m_endHours = 0;
      }
      bVar1 = ((CLifePropertyStream *)(lifePropertyStreamPtr.m_pPointer))->CLifePropertyStream::GetInteger((char *)"End Minutes", this->m_endMins);
      if (!bVar1) {
        this->m_endMins = 0;
      }
    }
    ((CLifePropertyStream *)(lifePropertyStreamPtr.m_pPointer))->CLifePropertyStream::GetFlags((char *)"Flags", flags);
    this->m_includeInitialFail = (bool)((byte)(flags >> 3) & 1);
    this->m_singleShot = (bool)((byte)flags & 1);
    this->m_includeInitialSuccess = (bool)((byte)(flags >> 2) & 1);
  }
  return;
}

// 0x1c9710 Life::Node::Envrionment::TimeWatchNode::Class::StatusCheck
bool Life__Node__Envrionment__TimeWatchNode__Class::StatusCheck() {
	// locals in the PS2 build (incl. inlined callees):
	// struct SLifeTime &Time;
  int iVar1;
  bool bVar2;
  bool bVar3;
  bool bVar4;
  SLifeTime *Time;
  int iVar6;
  int iVar7;
  
  SLifeTime &__rve757e0 = (((CLifeEnvironment *)(_7hamster_g_aSingletons[0xaf]))->CLifeEnvironment::GetLifeTime());
  Time = &__rve757e0;
  if (this->m_condition == 4) {
    iVar6 = Time->minute;
  }
  else {
    this->m_startMins = 0;
    this->m_endMins = 0;
    if (this->m_condition - 1U < 2) {
      this->m_startHours = 6;
      this->m_endHours = 0x12;
    }
    if (this->m_condition == 3) {
      this->m_startHours = 0x10;
      this->m_endHours = 0x14;
      iVar6 = Time->minute;
    }
    else {
      iVar6 = Time->minute;
    }
  }
  bVar2 = false;
  iVar1 = Time->hour;
  if (((iVar1 < this->m_startHours) || (iVar6 < this->m_startMins)) && (iVar1 <= this->m_startHours) ) {
    iVar7 = this->m_endHours;
  }
  else {
    bVar2 = true;
    iVar7 = this->m_endHours;
  }
  bVar3 = false;
  if (((iVar7 < iVar1) || (this->m_endMins <= iVar6)) && (iVar7 <= iVar1)) {
    iVar6 = this->m_condition;
  }
  else {
    bVar3 = true;
    iVar6 = this->m_condition;
  }
  if (iVar6 == 2) {
    if ((!bVar2) || (bVar4 = false, !bVar3)) {
      bVar4 = true;
    }
  }
  else {
    bVar4 = false;
    if (bVar2) {
      bVar4 = bVar3;
    }
  }
  return bVar4;
}

// 0x1c9888 Life::Node::Envrionment::TimeWatchNode::Class::~Class
Life__Node__Envrionment__TimeWatchNode__Class::~Life__Node__Envrionment__TimeWatchNode__Class() {


  return;
}

// 0x1c98d8 Life::Node::Envrionment::TimeWatchNode::Class::OnEnable
void Life__Node__Envrionment__TimeWatchNode__Class::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// bool initialStatus;
	// bool on;
  bool includeInitialSuccess;
  char cVar2;
  bool statusCheck;
  
  statusCheck = this->StatusCheck();
  includeInitialSuccess = this->m_includeInitialSuccess;
  (this->m_stateChanger).m_state = statusCheck;
  (this->m_stateChanger).m_bInitialised = true;
  if (includeInitialSuccess != false) {
    if (!statusCheck) {
      cVar2 = this->m_includeInitialFail;
      goto LAB_001c9930;
    }
    wireToFire = eWire_Success;
    if (this->m_singleShot != false) {
      enabled = false;
    }
  }
  cVar2 = this->m_includeInitialFail;
LAB_001c9930:
  if (((cVar2 != '\0') && (!statusCheck)) && (wireToFire = eWire_Fail, this->m_singleShot != false)) {
    enabled = false;
  }
  return;
}

// 0x1c9970 Life::Node::Envrionment::TimeWatchNode::Class::OnDisable
void Life__Node__Envrionment__TimeWatchNode__Class::OnDisable() {
  (this)->IsEnabled();
  return;
}

// 0x1c9998 Life::Node::Envrionment::TimeWatchNode::Class::OnUpdate
int Life__Node__Envrionment__TimeWatchNode__Class::OnUpdate() {
  bool bVar1;
  char cVar2;
  bool statusCheck;
  
  statusCheck = this->StatusCheck();
  bVar1 = (this->m_stateChanger).m_state;
  (this->m_stateChanger).m_state = statusCheck;
  if (statusCheck != bVar1) {
    if (statusCheck) {
      ((WireCollection *)(&this->m_wires))->NotifySuccess();
      cVar2 = this->m_singleShot;
    }
    else {
      ((WireCollection *)(&this->m_wires))->NotifyFailure();
      cVar2 = this->m_singleShot;
    }
    if (cVar2 != '\0') {
      (this)->Disable();
    }
  }
  return 1;
}

