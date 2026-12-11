// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/PureLogic/LifeNode_Iterator.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/PureLogic/LifeNode_Iterator.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1b2a00 CLifeNode_Iterator::OnInitialise
void CLifeNode_Iterator::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ pStream, struct CAutoPtr_CLifeEventData_int_ pOwner) {
  uint32 uVar1;
  
  ((CLifePropertyStream *)(pStream.m_pPointer))->CLifePropertyStream::GetWireCollection((char *)"pWireCollection", this->m_wireCollection);
  uVar1 = ((WireCollection *)(&this->m_wireCollection))->WireCollection::GetNumberOfWires();
  this->m_numWires = uVar1;
  this->m_currentWire = 0;
  return;
}

// 0x1b2a50 CLifeNode_Iterator::OnEnable
void CLifeNode_Iterator::OnEnable() {
  uint uVar1;
  
  ((WireCollection *)(&this->m_wireCollection))->NotifyWireSuccess(this->m_currentWire);
  uVar1 = this->m_currentWire + 1;
  this->m_currentWire = uVar1;
  if (this->m_numWires <= uVar1) {
    this->m_currentWire = 0;
  }
  return;
}

// 0x1b2a98 CLifeNode_Iterator::OnDisable
void CLifeNode_Iterator::OnDisable() {
  return;
}

// 0x3a57f0 CLifeNode_Iterator::~CLifeNode_Iterator
CLifeNode_Iterator::~CLifeNode_Iterator() {


  return;
}

