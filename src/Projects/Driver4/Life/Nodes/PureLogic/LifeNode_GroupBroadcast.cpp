// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/PureLogic/LifeNode_GroupBroadcast.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/PureLogic/LifeNode_GroupBroadcast.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1b2938 CLifeNode_GroupBroadcast::OnInitialise
void CLifeNode_GroupBroadcast::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ pStream, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
  ((CLifePropertyStream *)(pStream.m_pPointer))->CLifePropertyStream::GetWireCollection((char *)"pWireCollection", this->m_wires);
  return;
}

// 0x1b2960 CLifeNode_GroupBroadcast::OnEnable
void CLifeNode_GroupBroadcast::OnEnable() {
  ((WireCollection *)(&this->m_wires))->NotifySuccess();
  return;
}

// 0x1b2980 CLifeNode_GroupBroadcast::OnDisable
void CLifeNode_GroupBroadcast::OnDisable() {
  ((WireCollection *)(&this->m_wires))->NotifyFailure();
  return;
}

// 0x3a5760 CLifeNode_GroupBroadcast::~CLifeNode_GroupBroadcast
CLifeNode_GroupBroadcast::~CLifeNode_GroupBroadcast() {


  return;
}

