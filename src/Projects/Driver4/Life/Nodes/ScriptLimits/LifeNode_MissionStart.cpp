// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/ScriptLimits/LifeNode_MissionStart.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/ScriptLimits/LifeNode_MissionStart.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1b3eb0 CLifeNode_MissionStart::~CLifeNode_MissionStart
CLifeNode_MissionStart::~CLifeNode_MissionStart() {


  return;
}

// 0x1b3f00 CLifeNode_MissionStart::OnInitialise
void CLifeNode_MissionStart::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ properties, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
  ((CLifePropertyStream *)(properties.m_pPointer))->CLifePropertyStream::GetWireCollection((char *)"pWireCollection", this->m_WireCollection);
  return;
}

// 0x1b3f28 CLifeNode_MissionStart::OnEnable
void CLifeNode_MissionStart::OnEnable() {
  return;
}

// 0x1b3f30 CLifeNode_MissionStart::OnDisable
void CLifeNode_MissionStart::OnDisable() {
  return;
}

// 0x1b3f38 CLifeNode_MissionStart::OnUpdate
int CLifeNode_MissionStart::OnUpdate() {
	// locals in the PS2 build (incl. inlined callees):
	// bool bGotPlayer;
  bool bGotPlayer;
  CLifeInstances *this_00;
  IPlayer *pIVar2;
  CLifeProgression *this_01;
  EMS_MissionID eID;
  
  this_00 = &getLifeInstanceManager();
  bGotPlayer = ((CLifeInstances *)(this_00))->CLifeInstances::WaitingForCreation();
  pIVar2 = ((CLifeSystem *)(_7hamster_g_aSingletons[0xa8]))->CLifeSystem::GetPlayer(EPlayer1);
  if ((!bGotPlayer) && (pIVar2 != (IPlayer *)0x0)) {
    this_01 = &GetLifeProgression();
    eID = ((CLifeEventData *)((this->m_pOwner).m_pPointer))->CLifeEventData::GetLifeEventID();
    ((CLifeProgression *)(this_01))->CLifeProgression::SetLifeEventStatus(eID, 5, false);
    ((WireCollection *)(&this->m_WireCollection))->WireCollection::NotifySuccess();
    ((BaseLifeNode *)((BaseLifeNode *)this))->BaseLifeNode::Disable();
  }
  return 1;
}

