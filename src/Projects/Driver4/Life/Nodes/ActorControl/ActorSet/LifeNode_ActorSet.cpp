// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/ActorControl/ActorSet/LifeNode_ActorSet.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/ActorControl/ActorSet/LifeNode_ActorSet.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1c6f30 CLifeNode_ActorSet::OnInitialise
void CLifeNode_ActorSet::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetActorSet((char *)"Actor Set ID", *(((CActorSetCollection *)&this->m_actorSet)));
  ((CLifePropertyStream *)(((propertiesStream)).m_pPointer))->CLifePropertyStream::GetEnum((char *)"Activity", *(((int *)&this->m_activity)));
  return;
}

// 0x1c6f88 CLifeNode_ActorSet::OnEnable
void CLifeNode_ActorSet::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
  bool isEnabled;
  
  isEnabled = (this)->IsEnabled();
  if (!isEnabled) {
    if (this->m_activity == 1) {
      ((CActorSetCollection *)(&this->m_actorSet))->Enable();
      enabled = false;
    }
    else {
      ((CActorSetCollection *)(&this->m_actorSet))->Disable();
      enabled = false;
    }
    wireToFire = eWire_Success;
  }
  return;
}

// 0x1c7010 CLifeNode_ActorSet::OnDisable
void CLifeNode_ActorSet::OnDisable() {
  return;
}

// 0x1c7018 CLifeNode_ActorSet::OnUpdate
int CLifeNode_ActorSet::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
  return 0x78;
}

