// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/PureLogic/LifeNode_Accumulator.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/PureLogic/LifeNode_Accumulator.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1b2198 CLifeNode_Accumulator::OnInitialise
void CLifeNode_Accumulator::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ piStream, struct CAutoPtr_CLifeEventData_int_ unused1) {
  bool bVar1;
  
  (*(uint8_t *)&this->m_bValid) = 0;
  (*(uint32_t *)&this->m_iCount) = 0;
  (*(uint32_t *)&this->m_iReusable) = 0;
  (*(uint32_t *)&this->m_iThreshHold) = 0;
  bVar1 = ((CLifePropertyStream *)(((piStream)).m_pPointer))->CLifePropertyStream::GetWireCollection((char *)"pWireCollection", *(((WireCollection *)&this->m_wires)));
  if ((bVar1) && (bVar1 = ((CLifePropertyStream *)(((piStream)).m_pPointer))->CLifePropertyStream::GetInteger((char *)"Threshold", *(((int *)&this->m_iThreshHold))), bVar1)) {
    ((CLifePropertyStream *)(((piStream)).m_pPointer))->CLifePropertyStream::GetFlags((char *)"Flags", *(((int *)&this->m_iReusable)));
    (*(uint8_t *)&this->m_bValid) = 1;
  }
  return;
}

// 0x1b2238 CLifeNode_Accumulator::OnEnable
void CLifeNode_Accumulator::OnEnable() {
  CLifeEventData *pCVar1;
  int64 iVar2;
  
  if ((this->m_bValid != false) && (-1 < this->m_iCount)) {
    this->m_iCount = this->m_iCount + 1;
    pCVar1 = (this->m_pOwner).m_pPointer;
    iVar2 = (this)->GetUID();
    ((CLifeDebug *)(&pCVar1->m_debug))->CLifeDebug::AddNodeDebugMessage(iVar2, (char *)"Current Value incremented to %d", this->m_iCount);
    if (this->m_iThreshHold <= this->m_iCount) {
      (this)->Disable();
      ((WireCollection *)(&this->m_wires))->WireCollection::NotifySuccess();
    }
  }
  return;
}

// 0x1b22e0 CLifeNode_Accumulator::OnDisable
void CLifeNode_Accumulator::OnDisable() {
  CLifeEventData *pCVar1;
  bool bVar2;
  int64 iVar3;
  
  if (this->m_bValid != false) {
    bVar2 = ((BaseLifeNode *)((BaseLifeNode *)this))->BaseLifeNode::IsReusable();
    if (bVar2) {
      this->m_iCount = 0;
      pCVar1 = (this->m_pOwner).m_pPointer;
      iVar3 = (this)->GetUID();
      ((CLifeDebug *)(&pCVar1->m_debug))->CLifeDebug::AddNodeDebugMessage(iVar3, (char *)"Current Value set to 0");
    }
    else {
      this->m_iCount = -1;
    }
  }
  return;
}

// 0x3a5500 CLifeNode_Accumulator::~CLifeNode_Accumulator
CLifeNode_Accumulator::~CLifeNode_Accumulator() {


  return;
}

