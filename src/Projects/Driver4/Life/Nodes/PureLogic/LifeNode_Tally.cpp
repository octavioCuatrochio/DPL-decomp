// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/PureLogic/LifeNode_Tally.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/PureLogic/LifeNode_Tally.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1b2cf0 CLifeNode_Tally::OnInitialise
void CLifeNode_Tally::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ pStream, struct CAutoPtr_CLifeEventData_int_ pOwner) {
  this->m_counter = 0;
  ((CLifePropertyStream *)(pStream.m_pPointer))->CLifePropertyStream::GetWireCollection((char *)"pWireCollection", this->m_wireCollection);
  ((CLifePropertyStream *)(pStream.m_pPointer))->CLifePropertyStream::GetInteger((char *)"Threshold", this->m_threshold);
  this->m_bActive = true;
  return;
}

// 0x1b2d50 CLifeNode_Tally::OnEnable
void CLifeNode_Tally::OnEnable() {
  int iVar1;
  
  if ((this->m_bActive != false) && (iVar1 = this->m_counter + 1, this->m_counter = iVar1, this->m_threshold <= iVar1)) {
    ((WireCollection *)(&this->m_wireCollection))->NotifySuccess();
    this->m_bActive = false;
  }
  return;
}

// 0x1b2da0 CLifeNode_Tally::OnDisable
void CLifeNode_Tally::OnDisable() {
  if (this->m_bActive != false) {
    this->m_counter = this->m_counter + -1;
  }
  return;
}

// 0x3a5910 CLifeNode_Tally::~CLifeNode_Tally
CLifeNode_Tally::~CLifeNode_Tally() {


  return;
}

