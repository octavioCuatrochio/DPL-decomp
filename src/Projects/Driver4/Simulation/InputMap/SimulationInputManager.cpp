// STATUS: PORTED
// note (regression 2026-12-11): Initialise FAILs only in m_manager.m_buffer raw aligned storage, filled by the real (ticked) CSIM_detail__impl::init with PC-layout objects (pointers/sizes), compared as PS2 words
// bucket: auto   PS2 file: Projects/Driver4/Simulation/InputMap/SimulationInputManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/InputMap/SimulationInputManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x26c100 SimulationInputManager::Initialise
void SimulationInputManager::Initialise() {
	// locals in the PS2 build (incl. inlined callees):
	// int32 i;
  int i;
  bool *pbVar2;
  
  (((CSIM_detail__impl *)this))->CSIM_detail__impl::init(EActionMap_Simulation);
  pbVar2 = this->m_bButtonStatus + 0x32;
  i = 0x32;
  do {
    *pbVar2 = true;
    i = i + -1;
    pbVar2 = pbVar2 + -1;
  } while (-1 < i);
  return;
}

