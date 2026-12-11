// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Hamster/02.28_d4/Hamster/Framework/StatusText.cpp
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_d4/Hamster/Framework/StatusText.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2bd770 CStatusText::Initialise
void CStatusText::Initialise() {
  (this->m_piStatusText).m_pPointer = nullptr;
  return;
}

// 0x2bd778 CStatusText::SetOSControlInterface
void CStatusText::SetOSControlInterface(struct CAutoPtr_IStatusText_OSControl_int_ piOSControl) {
  (this->m_piStatusText).m_pPointer = piOSControl.m_pPointer;
  return;
}

// 0x2bd780 CStatusText::SetStatusText
void CStatusText::SetStatusText(char *text) {
  IStatusText_OSControl *pIVar1;
  
  pIVar1 = (this->m_piStatusText).m_pPointer;
  if (pIVar1 != (IStatusText_OSControl *)0x0) {
    (pIVar1)->SetStatusText();
  }
  return;
}

// 0x3c89b8 CStatusText::~CStatusText
CStatusText::~CStatusText() {

  return;
}

