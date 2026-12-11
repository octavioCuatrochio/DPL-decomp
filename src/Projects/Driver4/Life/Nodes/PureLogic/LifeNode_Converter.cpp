// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/PureLogic/LifeNode_Converter.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/PureLogic/LifeNode_Converter.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1b23c8 CLifeNode_Converter::OnInitialise
void CLifeNode_Converter::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ pStream, struct CAutoPtr_CLifeEventData_int_ pO) {
  ((CLifePropertyStream *)(pStream.m_pPointer))->CLifePropertyStream::GetWireCollection((char *)"pWireCollection", this->m_wires);
  return;
}

// 0x1b23f0 CLifeNode_Converter::OnEnable
void CLifeNode_Converter::OnEnable() {
  ((WireCollection *)(&this->m_wires))->NotifySuccess();
  return;
}

// 0x1b2410 CLifeNode_Converter::OnDisable
void CLifeNode_Converter::OnDisable() {
  ((WireCollection *)(&this->m_wires))->NotifyFailure();
  return;
}

// 0x3a5590 CLifeNode_Converter::~CLifeNode_Converter
CLifeNode_Converter::~CLifeNode_Converter() {


  return;
}

