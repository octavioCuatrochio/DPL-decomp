// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/ActorWatches/Switch/LifeNode_SwitchWatch.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/ActorWatches/Switch/LifeNode_SwitchWatch.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1c37a8 CLifeNode_SwitchWatch::OnInitialise
void CLifeNode_SwitchWatch::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ILifeActor_int_ actor;
	// int flags;
	// struct ILifeActor *p;
  CAutoPtr_ILifeActor_int_ actor = {};   // null: GetActor-style out-params leave it unwritten on a miss
  int actor__s4 = 0;
  
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetActor((char *)"Switch", actor);
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetEnum((char *)"Condition", *(((int *)&this->m_condition)));
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetFlags((char *)"Flags", actor__s4);
  (*(ILifeActor **)&this->m_pSwitchActor.m_pPointer) = actor.m_pPointer;
  this->m_bIIS = (actor__s4 >> 2) & 1;
  this->m_bIIF = (actor__s4 >> 3) & 1;
  this->m_bSS = actor__s4 & 1;
  return;
}

// 0x1c3840 CLifeNode_SwitchWatch::OnEnable
void CLifeNode_SwitchWatch::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
  bool bIIS;
  bool bVar2;
  char cVar3;
  
  bIIS = this->m_bIIS;
  bVar2 = ((this->m_pSwitchActor).m_pPointer)->m_bPressed;
  (this->m_stateChangeHelper).m_bInitialised = true;
  (this->m_stateChangeHelper).m_state = bVar2;
  if (bIIS != false) {
    if (bVar2 == false) {
      cVar3 = this->m_bIIF;
      goto LAB_001c3884;
    }
    wireToFire = eWire_Success;
    if (this->m_bSS != false) {
      enabled = false;
    }
  }
  cVar3 = this->m_bIIF;
LAB_001c3884:
  if (((cVar3 != '\0') && (bVar2 == false)) && (wireToFire = eWire_Fail, this->m_bSS != false)) {
    enabled = false;
  }
  return;
}

// 0x1c38b0 CLifeNode_SwitchWatch::OnDisable
void CLifeNode_SwitchWatch::OnDisable() {
  return;
}

// 0x1c38b8 CLifeNode_SwitchWatch::OnUpdate
int CLifeNode_SwitchWatch::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
  bool bVar1;
  bool bVar2;
  
  bVar1 = (this->m_stateChangeHelper).m_state;
  bVar2 = ((this->m_pSwitchActor).m_pPointer)->m_bPressed;
  (this->m_stateChangeHelper).m_state = bVar2;
  if (bVar2 != bVar1) {
    if (bVar2 == false) {
      wireToFire = eWire_Fail;
    }
    else {
      wireToFire = eWire_Success;
    }
    if (this->m_bSS != false) {
      enabled = false;
    }
  }
  return 1;
}

