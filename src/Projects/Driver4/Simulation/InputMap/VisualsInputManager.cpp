// STATUS: PORTED
// note (regression 2026-12-11): Initialise FAILs only in m_manager.m_buffer raw aligned storage, filled by the real (ticked) CSIM_detail__impl::init with PC-layout objects (pointers/sizes), compared as PS2 words
// bucket: auto   PS2 file: Projects/Driver4/Simulation/InputMap/VisualsInputManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/InputMap/VisualsInputManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x26c1b0 VisualsInputManager::Initialise
void VisualsInputManager::Initialise() {
	// locals in the PS2 build (incl. inlined callees):
	// int32 i;
  int i;
  bool *pbVar2;
  
  (((CSIM_detail__impl *)this))->CSIM_detail__impl::init(EActionMap_Visuals);
  pbVar2 = this->m_bButtonStatus + 7;
  i = 7;
  do {
    *pbVar2 = true;
    i = i + -1;
    pbVar2 = pbVar2 + -1;
  } while (-1 < i);
  return;
}

// 0x26c200 VisualsInputManager::EnableAction
void VisualsInputManager::EnableAction(EInputAction eAction) {
	// PS2 asm: only actions 0x57..0x5e (signed compare) have a flag, at this+0xbbd+action = m_bButtonStatus[action - 0x57]
	if (0x56 < eAction && eAction < 0x5f) {
		this->m_bButtonStatus[eAction - 0x57] = true;
	}
}

// 0x26c238 VisualsInputManager::DisableAction
void VisualsInputManager::DisableAction(EInputAction eAction) {
	// same range as EnableAction
	if (0x56 < eAction && eAction < 0x5f) {
		this->m_bButtonStatus[eAction - 0x57] = false;
	}
}

// 0x26c268 VisualsInputManager::IsActionEnabled
bool VisualsInputManager::IsActionEnabled(EInputAction eAction) {
	// PS2 asm: actions outside 0x57..0x5e answer true; inside, the stored flag byte is returned
	if (!(0x56 < eAction && eAction < 0x5f)) {
		return true;
	}
	return this->m_bButtonStatus[eAction - 0x57];
}

