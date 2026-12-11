// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Vehicles/Dev/Vehicles/fx/cCameraSpaceInstanceTrail.h
// Bodies: python3 -I tools/agent.py body Projects/Vehicles/Dev/Vehicles/fx/cCameraSpaceInstanceTrail.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3d7990 cCameraSpaceInstanceTrail::Reset
void cCameraSpaceInstanceTrail::Reset() {
  int iVar1;
  int iVar2;
  
  iVar1 = (this->m_trail).m_size;
  this->m_Radius = 0.25f;
  this->m_Length = 1.0f;
  if (0 < iVar1) {
    iVar2 = (this->m_dtrail).m_size;
    do {
      iVar1 = iVar1 + -1;
      iVar2 = iVar2 + -1;
    } while (0 < iVar1);
    (this->m_trail).m_size = iVar1;
    (this->m_dtrail).m_size = iVar2;
  }
  return;
}

