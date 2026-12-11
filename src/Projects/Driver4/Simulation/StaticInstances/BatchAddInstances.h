// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Simulation/StaticInstances/BatchAddInstances.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/StaticInstances/BatchAddInstances.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3b6078 BatchAddInstances::SendBatch
uint32_t BatchAddInstances::SendBatch() {
	// locals in the PS2 build (incl. inlined callees):
	// uint32_t num_instances;
  CPS2Viewport *this_00;
  SStaticInstance *pInstance;
  uint32_t num_instances;
  
  pInstance = _11static_inst_g_batch_memory;
  num_instances = this->m_num_instances;
  this_00 = (this->m_viewport).m_pPointer;
  this->m_num_instances = 0;
  num_instances = this_00->AddStaticInstances(pInstance, num_instances);
  return num_instances;
}

