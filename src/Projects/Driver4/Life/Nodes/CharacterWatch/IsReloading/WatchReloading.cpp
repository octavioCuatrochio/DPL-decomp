// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/CharacterWatch/IsReloading/WatchReloading.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/CharacterWatch/IsReloading/WatchReloading.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1b6428 Life::Node::Watch::Reloading::Class::~Class
Life__Node__Watch__Reloading__Class::~Life__Node__Watch__Reloading__Class() {


  return;
}

// 0x1b6478 Life::Node::Watch::Reloading::Class::OnInitialise
void Life__Node__Watch__Reloading__Class::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ lifePropertyStreamPtr, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ILifeActor_int_ characterLifeActorPtr;
	// int flags;
	// struct ILifeActor *p;
  bool bVar1;
  CAutoPtr_ILifeActor_int_ characterLifeActorPtr = {};   // null: GetActor-style out-params leave it unwritten on a miss
  int flags;
  
  bVar1 = ((CLifePropertyStream *)(lifePropertyStreamPtr.m_pPointer))->CLifePropertyStream::GetWireCollection((char *)"pWireCollection", this->m_wires);
  if (bVar1) {
    bVar1 = ((CLifePropertyStream *)(lifePropertyStreamPtr.m_pPointer))->CLifePropertyStream::GetActor((char *)"First Actor", characterLifeActorPtr);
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

// 0x1b6518 Life::Node::Watch::Reloading::Class::OnEnable
void Life__Node__Watch__Reloading__Class::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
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
      goto LAB_001b6570;
    }
    wireToFire = eWire_Success;
    if (this->m_singleShot != false) {
      enabled = false;
    }
  }
  cVar2 = this->m_includeInitialFail;
LAB_001b6570:
  if (((cVar2 != '\0') && (!statusCheck)) && (wireToFire = eWire_Fail, this->m_singleShot != false)) {
    enabled = false;
  }
  return;
}

// 0x1b65b0 Life::Node::Watch::Reloading::Class::OnDisable
void Life__Node__Watch__Reloading__Class::OnDisable() {
  (this)->IsEnabled();
  return;
}

// 0x1b65d8 Life::Node::Watch::Reloading::Class::StatusCheck
bool Life__Node__Watch__Reloading__Class::StatusCheck() {
  bool isReloading2;
  
  isReloading2 = ((CLifeActor_Character *)((this->m_lifeActor_CharacterPtr).m_pPointer))->isReloading();
  return isReloading2;
}

// 0x1b65f8 Life::Node::Watch::Reloading::Class::OnUpdate
int Life__Node__Watch__Reloading__Class::OnUpdate() {
  bool bVar1;
  char cVar2;
  bool isReloading2;
  
  isReloading2 = ((CLifeActor_Character *)((this->m_lifeActor_CharacterPtr).m_pPointer))->isReloading();
  bVar1 = (this->m_stateChanger).m_state;
  (this->m_stateChanger).m_state = isReloading2;
  if (isReloading2 != bVar1) {
    if (isReloading2) {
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

