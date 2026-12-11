// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Vehicles/Dev/Vehicles/Simulation/Vehicle/cVehicleObjectBuffer.h
// Bodies: python3 -I tools/agent.py body Projects/Vehicles/Dev/Vehicles/Simulation/Vehicle/cVehicleObjectBuffer.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3d8228 cVehicleObjectBuffer::Shutdown
void cVehicleObjectBuffer::Shutdown() {
  bool *p;
  
  if (this->m_pObjectBuffer == 0) {
    p = this->m_ObjectInUse;
  }
  else {
    __builtin_vec_delete(this->m_pObjectBuffer);
    this->m_pObjectBuffer = 0;
    p = this->m_ObjectInUse;
  }
  if (p != nullptr) {
    __builtin_vec_delete(p);
    this->m_ObjectInUse = nullptr;
  }
  return;
}

