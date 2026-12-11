// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/PureLogic/LifeNode_CounterControl.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/PureLogic/LifeNode_CounterControl.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1b2450 CLifeNode_CounterControl::OnInitialise
void CLifeNode_CounterControl::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ pStream, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// int iNameIndex;
	// struct CStringCollection *pToCopy;
	// struct CStringCollection *from;
	// struct CStringCollection *p;
  CStringCollection *this_00;
  size_t index;
  char *pcVar1;
  
  ((CLifePropertyStream *)(pStream.m_pPointer))->CLifePropertyStream::GetWireCollection((char *)"pWireCollection", this->m_wireCollection);
  ((CLifePropertyStream *)(pStream.m_pPointer))->CLifePropertyStream::GetScriptedCounter((char *)"Counter Index", this->m_scriptedCounter);
  ((CLifePropertyStream *)(pStream.m_pPointer))->CLifePropertyStream::GetEnum((char *)"Action", this->m_action);
  ((CLifePropertyStream *)(pStream.m_pPointer))->CLifePropertyStream::GetInteger((char *)"Value", this->m_value);
  this_00 = (pStream.m_pPointer)->m_pStringCollection;
  index = ((ScriptedCounter *)(&this->m_scriptedCounter))->ScriptedCounter::GetNameIndex();
  if (index != 0xffffffff) {
    pcVar1 = ((CStringCollection *)(this_00))->CStringCollection::GetString(index);
    this->m_name = pcVar1;
  }
  return;
}

// 0x1b2500 CLifeNode_CounterControl::OnEnable
void CLifeNode_CounterControl::OnEnable() {
	if (this->m_action == 2) {
		this->m_scriptedCounter.Add(this->m_value);
		this->m_pOwner.m_pPointer->m_debug.AddCounterLogMessage(this->m_name, (char *)"Add", this->m_value);
	} else if (this->m_action == 3) {
		this->m_scriptedCounter.Add(-this->m_value);
		this->m_pOwner.m_pPointer->m_debug.AddCounterLogMessage(this->m_name, (char *)"Subtract", this->m_value);
	} else if (this->m_action == 1) {
		this->m_scriptedCounter.SetValue(this->m_value);
		this->m_pOwner.m_pPointer->m_debug.AddCounterLogMessage(this->m_name, (char *)"Set", this->m_value);
	}
	this->m_wireCollection.NotifySuccess();
	this->Disable();
}

// 0x1b2620 CLifeNode_CounterControl::OnDisable
void CLifeNode_CounterControl::OnDisable() {
  return;
}

// 0x3a5620 CLifeNode_CounterControl::~CLifeNode_CounterControl
CLifeNode_CounterControl::~CLifeNode_CounterControl() {


  return;
}

