// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/CharacterWatch/Crouched/WatchCrouchedNode.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/CharacterWatch/Crouched/WatchCrouchedNode.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1b4170 Life::Node::Watch::Crouched::Class::~Class
Life__Node__Watch__Crouched__Class::~Life__Node__Watch__Crouched__Class() {


  return;
}

// 0x1b41c0 Life::Node::Watch::Crouched::Class::OnInitialise
void Life__Node__Watch__Crouched__Class::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ lifePropertyStreamPtr, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ILifeActor_int_ characterLifeActorPtr;
	// int flags;
	// struct ILifeActor *p;
  bool bVar1;
  CAutoPtr_ILifeActor_int_ characterLifeActorPtr = {};   // null: GetActor-style out-params leave it unwritten on a miss
  int flags;
  
  bVar1 = ((CLifePropertyStream *)(lifePropertyStreamPtr.m_pPointer))->CLifePropertyStream::GetWireCollection((char *)"pWireCollection", this->m_wires);
  if (bVar1) {
    bVar1 = ((CLifePropertyStream *)(lifePropertyStreamPtr.m_pPointer))->CLifePropertyStream::GetActor((char *)"Character", characterLifeActorPtr)
    ;
    if (bVar1) {
      (this->m_lifeActor_CharacterPtr).m_pPointer =
           (CLifeActor_Character *)characterLifeActorPtr.m_pPointer;
      ((CLifePropertyStream *)(lifePropertyStreamPtr.m_pPointer))->CLifePropertyStream::GetFlags((char *)"Flags", flags);
      this->m_includeInitialFail = (bool)((byte)(flags >> 3) & 1);
      this->m_singleShot = (bool)((byte)flags & 1);
      this->m_includeInitialSuccess = (bool)((byte)(flags >> 2) & 1);
    }
  }
  return;
}

// 0x1b4260 Life::Node::Watch::Crouched::Class::OnEnable
void Life__Node__Watch__Crouched__Class::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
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
      goto LAB_001b42b8;
    }
    wireToFire = eWire_Success;
    if (this->m_singleShot != false) {
      enabled = false;
    }
  }
  cVar2 = this->m_includeInitialFail;
LAB_001b42b8:
  if (((cVar2 != '\0') && (!statusCheck)) && (wireToFire = eWire_Fail, this->m_singleShot != false)) {
    enabled = false;
  }
  return;
}

// 0x1b42f8 Life::Node::Watch::Crouched::Class::OnDisable
void Life__Node__Watch__Crouched__Class::OnDisable() {
  (this)->IsEnabled();
  return;
}

// 0x1b4320 Life::Node::Watch::Crouched::Class::StatusCheck
bool Life__Node__Watch__Crouched__Class::StatusCheck() {
  bool crouch2;
  
  crouch2 = ((CLifeActor_Character *)((this->m_lifeActor_CharacterPtr).m_pPointer))->crouch();
  return crouch2;
}

// 0x1b4340 Life::Node::Watch::Crouched::Class::OnUpdate
int Life__Node__Watch__Crouched__Class::OnUpdate() {
  bool bVar1;
  char cVar2;
  bool crouch2;
  
  crouch2 = ((CLifeActor_Character *)((this->m_lifeActor_CharacterPtr).m_pPointer))->crouch();
  bVar1 = (this->m_stateChanger).m_state;
  (this->m_stateChanger).m_state = crouch2;
  if (crouch2 != bVar1) {
    if (crouch2) {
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

