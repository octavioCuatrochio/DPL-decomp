// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/ScriptLimits/LifeNode_MissionComplete.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/ScriptLimits/LifeNode_MissionComplete.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1b3480 CLifeNode_MissionComplete::~CLifeNode_MissionComplete
CLifeNode_MissionComplete::~CLifeNode_MissionComplete() {


  return;
}

// 0x1b34d0 CLifeNode_MissionComplete::OnInitialise
void CLifeNode_MissionComplete::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ properties, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// int flags;
  int flags;
  
  (this->m_pOwner).m_pPointer = pOwningLifeEvent.m_pPointer;
  ((CLifePropertyStream *)(properties.m_pPointer))->CLifePropertyStream::GetFlags((char *)"Flags", flags);
  this->m_bStopLogic = (bool)((byte)flags & 1);
  return;
}

// 0x1b3518 CLifeNode_MissionComplete::OnEnable
void CLifeNode_MissionComplete::OnEnable() {
  CLifeLogic *this_00;
  CLifeProgression *this_01;
  EMS_MissionID eID;
  LocalisedString LStack_30;
  
  this_01 = &GetLifeProgression();
  eID = ((CLifeEventData *)((this->m_pOwner).m_pPointer))->CLifeEventData::GetLifeEventID();
  ((CLifeProgression *)(this_01))->CLifeProgression::SetLifeEventStatus(eID, 3, false);
  ((CLifeLogic *)((((this->m_pOwner).m_pPointer)->m_piMissionLogic).m_pPointer))->CLifeLogic::SetTerminationReason(kMissionSucceeded);
  if (this->m_bStopLogic != false) {
    this_00 = (((this->m_pOwner).m_pPointer)->m_piMissionLogic).m_pPointer;
    new ((void *)(&LStack_30)) LocalisedString();
    ((CLifeLogic *)(this_00))->CLifeLogic::End(LStack_30);
    ((LocalisedString *)(&LStack_30))->~LocalisedString();
  }
  return;
}

// 0x1b35a8 CLifeNode_MissionComplete::OnDisable
void CLifeNode_MissionComplete::OnDisable() {
  return;
}

