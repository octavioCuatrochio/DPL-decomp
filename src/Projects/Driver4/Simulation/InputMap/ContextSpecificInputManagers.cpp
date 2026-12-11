// STATUS: PORTED intended: PC sizes (init: m_manager.m_buffer is raw storage of an InputManager holding pointers; only those words differ)
// bucket: auto   PS2 file: Projects/Driver4/Simulation/InputMap/ContextSpecificInputManagers.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/InputMap/ContextSpecificInputManagers.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x26bf38 CSIM_detail::impl::init
void CSIM_detail__impl::init(EActionMap type) {
	// locals in the PS2 build (incl. inlined callees):
	// EInputAction start;
	// union DataUnion *data;
  DataUnion *data;
  EInputAction start;
  
  data = ((ActionMaps *)(&g_ActionMaps))->ActionMaps::GetActionMappings(type, start);
  new ((void *)((InputManager *)&this->m_manager)) InputManager(start, data, data + (data->h).number_of_actions * 3 + 1)
  ;
  return;
}

