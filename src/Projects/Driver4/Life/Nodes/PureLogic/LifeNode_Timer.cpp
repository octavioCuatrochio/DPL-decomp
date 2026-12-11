// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Nodes/PureLogic/LifeNode_Timer.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Nodes/PureLogic/LifeNode_Timer.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1b2e20 CLifeNode_Timer::OnInitialise
void CLifeNode_Timer::OnInitialise(struct CAutoPtr_CLifePropertyStream_int_ properties, struct CAutoPtr_CLifeEventData_int_ pOwningLifeEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// float fInterval;
	// int nFlags;
  bool bVar1;
  float fInterval;
  int nFlags;
  
  this->m_bValid = false;
  fInterval = 0.0f;
  ((CLifePropertyStream *)(properties.m_pPointer))->CLifePropertyStream::GetScalar((char *)"Interval", fInterval);
  bVar1 = ((CLifePropertyStream *)(properties.m_pPointer))->CLifePropertyStream::GetWireCollection((char *)"pWireCollection", this->m_wires);
  if (bVar1) {
    ((CLifePropertyStream *)(properties.m_pPointer))->CLifePropertyStream::GetFlags((char *)"Flags", nFlags);
    this->m_bValid = true;
    this->m_bSingleShot = (bool)((byte)nFlags & 1);
    this->m_fDuration = fInterval;
  }
  return;
}

// 0x1b2eb0 CLifeNode_Timer::OnEnable
void CLifeNode_Timer::OnEnable() {
  bool bVar1;
  
  if ((this->m_bValid != false) && (bVar1 = (this)->IsEnabled(), !bVar1) ) {
    this->m_fReferenceTime = (float)((CGameTime *)(_7hamster_g_aSingletons[ESingletonType_Time]))->m_nGameFrame * 0.008333334f;
  }
  return;
}

// 0x1b2f20 CLifeNode_Timer::OnDisable
void CLifeNode_Timer::OnDisable() {
  return;
}

// 0x1b2f28 CLifeNode_Timer::OnUpdate
int CLifeNode_Timer::OnUpdate() {
  float fVar1;
  
  fVar1 = (float)((CGameTime *)(_7hamster_g_aSingletons[ESingletonType_Time]))->m_nGameFrame * 0.008333334f;
  if (this->m_fDuration + this->m_fReferenceTime < fVar1) {
    if (this->m_bSingleShot == false) {
      this->m_fReferenceTime = fVar1;
    }
    else {
      (((BaseLifeNode *)this))->BaseLifeNode::Disable();
    }
    ((WireCollection *)(&this->m_wires))->NotifySuccess();
  }
  return 1;
}

// 0x3a59a0 CLifeNode_Timer::~CLifeNode_Timer
CLifeNode_Timer::~CLifeNode_Timer() {


  return;
}

