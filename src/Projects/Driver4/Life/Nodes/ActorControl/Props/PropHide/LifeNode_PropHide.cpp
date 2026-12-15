// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/ActorControl/Props/PropHide/LifeNode_PropHide.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/ActorControl/Props/PropHide/LifeNode_PropHide.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1c7548 CLifeNode_PropHide::~CLifeNode_PropHide
CLifeNode_PropHide::~CLifeNode_PropHide() {
  ILifeActor_Prop *pIVar1;

  pIVar1 = (this->m_pPropActor).m_pPointer;
  (pIVar1)->HideProp(false);

  return;
}

// 0x1c75a8 CLifeNode_PropHide::OnInitialise
void CLifeNode_PropHide::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ILifeActor_int_ pActor;
	// int activity;
	// struct ILifeActor *p;
  CAutoPtr_ILifeActor_int_ pActor = {};   // null: GetActor-style out-params leave it unwritten on a miss
  int activity;
  
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetActor((char *)"Prop", pActor);
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetEnum((char *)"Activity", activity);
  if (activity == 1) {
    (*(uint8_t *)&this->m_hide) = 1;
  }
  else {
    (*(uint8_t *)&this->m_hide) = 0;
  }
  (*(ILifeActor **)&this->m_pPropActor.m_pPointer) = pActor.m_pPointer;
  return;
}

// 0x1c7618 CLifeNode_PropHide::OnEnable
void CLifeNode_PropHide::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
  ILifeActor_Prop *pIVar1;
  bool isEnabled;
  
  isEnabled = (this)->IsEnabled();
  if (!isEnabled) {
    pIVar1 = (this->m_pPropActor).m_pPointer;
    (pIVar1)->HideProp(this->m_hide);
    enabled = false;
    wireToFire = eWire_Success;
  }
  return;
}

// 0x1c7690 CLifeNode_PropHide::OnDisable
void CLifeNode_PropHide::OnDisable() {
  return;
}

// 0x1c7698 CLifeNode_PropHide::OnUpdate
int CLifeNode_PropHide::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
  return 0x78;
}

