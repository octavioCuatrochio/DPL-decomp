// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/PureLogic/LifeNode_CounterWatch.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/PureLogic/LifeNode_CounterWatch.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1b2688 CLifeNode_CounterWatch::OnInitialise
void CLifeNode_CounterWatch::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ pStream, struct CAutoPtr_CLifeEventData_int_ pOwner) {
	// locals in the PS2 build (incl. inlined callees):
	// int flags;
  int flags;
  
  ((CLifePropertyStream *)(pStream.m_pPointer))->CLifePropertyStream::GetScriptedCounter((char *)"Counter Index", this->m_scriptedCounter);
  ((CLifePropertyStream *)(pStream.m_pPointer))->CLifePropertyStream::GetWireCollection((char *)"pWireCollection", this->m_wireCollection);
  ((CLifePropertyStream *)(pStream.m_pPointer))->CLifePropertyStream::GetEnum((char *)"Condition", this->m_condition);
  ((CLifePropertyStream *)(pStream.m_pPointer))->CLifePropertyStream::GetInteger((char *)"Value", this->m_threshold);
  ((CLifePropertyStream *)(pStream.m_pPointer))->CLifePropertyStream::GetFlags((char *)"Flags", flags);
  this->m_bIncludeInitialSuccess = (bool)((byte)(flags >> 2) & 1);
  this->m_bSingleShot = (bool)((byte)flags & 1);
  this->m_bIncludeInitialFailure = (bool)((byte)(flags >> 3) & 1);
  return;
}

// 0x1b2740 CLifeNode_CounterWatch::OnEnable
void CLifeNode_CounterWatch::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
  char cVar1;
  bool checkCondition;
  int value;
  
  value = ((ScriptedCounter *)(&this->m_scriptedCounter))->GetValue();
  checkCondition = this->CheckCondition(value);
  this->m_bState = checkCondition;
  if (checkCondition) {
    if (this->m_bIncludeInitialSuccess != false) {
      wireToFire = eWire_Success;
      if (this->m_bSingleShot == false) {
        return;
      }
      enabled = false;
      return;
    }
    cVar1 = this->m_bState;
  }
  else {
    cVar1 = this->m_bState;
  }
  if (((cVar1 == '\0') && (this->m_bIncludeInitialFailure != false)) && (wireToFire = eWire_Fail, this->m_bSingleShot != false)) {
    enabled = false;
  }
  return;
}

// 0x1b27e8 CLifeNode_CounterWatch::OnDisable
void CLifeNode_CounterWatch::OnDisable() {
  return;
}

// 0x1b27f0 CLifeNode_CounterWatch::OnUpdate
int CLifeNode_CounterWatch::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
	// locals in the PS2 build (incl. inlined callees):
	// bool condition;
  bool condition;
  int value;
  
  value = ((ScriptedCounter *)(&this->m_scriptedCounter))->GetValue();
  condition = this->CheckCondition(value);
  if (condition != this->m_bState) {
    if (condition) {
      wireToFire = eWire_Success;
    }
    else {
      wireToFire = eWire_Fail;
    }
    if (this->m_bSingleShot != false) {
      enabled = false;
    }
    this->m_bState = condition;
  }
  return 10;
}

// 0x1b2878 CLifeNode_CounterWatch::CheckCondition
bool CLifeNode_CounterWatch::CheckCondition(int value) {
  int condition;
  
  condition = this->m_condition;
  if (condition == 5) {
    return value < this->m_threshold;
  }
  if (condition < 6) {
    if (condition == 4) {
      return this->m_threshold < value;
    }
    return false;
  }
  if (condition == 6) {
    return value == this->m_threshold;
  }
  return false;
}

// 0x3a56c0 CLifeNode_CounterWatch::~CLifeNode_CounterWatch
CLifeNode_CounterWatch::~CLifeNode_CounterWatch() {


  return;
}

