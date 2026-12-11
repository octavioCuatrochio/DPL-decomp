// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/ActorControl/AttachObject/LifeNode_AttachObject.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/ActorControl/AttachObject/LifeNode_AttachObject.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1c7ba0 CLifeNode_AttachObject::OnInitialise
void CLifeNode_AttachObject::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ propertiesStream, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// int activity;
  int activity;
  
  activity = 0;
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetActor((char *)"Actor", this->m_pActor);
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetEnum((char *)"Activity", activity);
  ((CLifePropertyStream *)(propertiesStream.m_pPointer))->CLifePropertyStream::GetActor((char *)"Attach To", this->m_pAttachToActor);
  this->m_bAttach = activity == 1;
  return;
}

// 0x1c7c20 CLifeNode_AttachObject::OnEnable
void CLifeNode_AttachObject::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
  (this)->IsEnabled();
  return;
}

// 0x1c7c48 CLifeNode_AttachObject::OnDisable
void CLifeNode_AttachObject::OnDisable() {
  return;
}

// 0x1c7c50 CLifeNode_AttachObject::OnUpdate
int CLifeNode_AttachObject::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
  return 1;
}

