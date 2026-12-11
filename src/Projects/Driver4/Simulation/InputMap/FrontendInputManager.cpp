// STATUS: PORTED
// note (regression 2026-12-11): Initialise FAILs only in m_manager.m_buffer raw aligned storage, filled by the real (ticked) CSIM_detail__impl::init with PC-layout objects (pointers/sizes), compared as PS2 words
// bucket: auto   PS2 file: Projects/Driver4/Simulation/InputMap/FrontendInputManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/InputMap/FrontendInputManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x26bfc0 FrontendInputManager::Initialise
void FrontendInputManager::Initialise() {
	// locals in the PS2 build (incl. inlined callees):
	// int32 i;
  int i;
  bool *pbVar2;
  
  (((CSIM_detail__impl *)this))->CSIM_detail__impl::init(EActionMap_Frontend);
  pbVar2 = this->m_bButtonStatus + 0x1a;
  i = 0x1a;
  do {
    *pbVar2 = true;
    i = i + -1;
    pbVar2 = pbVar2 + -1;
  } while (-1 < i);
  return;
}

// 0x26c010 FrontendInputManager::EnableAction
void FrontendInputManager::EnableAction(EInputAction eAction) {
	// PS2 asm: actions 5..31 map to m_bButtonStatus[action - 5] (PS2 0xc14 + i); others are ignored
	if (4 < (int)eAction && (int)eAction < 0x20) {
		this->m_bButtonStatus[(int)eAction - 5] = true;
	}
}

// 0x26c048 FrontendInputManager::DisableAction
void FrontendInputManager::DisableAction(EInputAction eAction) {
	if (4 < (int)eAction && (int)eAction < 0x20) {
		this->m_bButtonStatus[(int)eAction - 5] = false;
	}
}

// 0x26c078 FrontendInputManager::IsActionEnabled
bool FrontendInputManager::IsActionEnabled(EInputAction eAction) {
	if ((int)eAction < 5 || 0x1f < (int)eAction) {
		return true;
	}
	return *(const unsigned char *)&this->m_bButtonStatus[(int)eAction - 5] != 0;
}

