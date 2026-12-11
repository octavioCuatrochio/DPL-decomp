// STATUS: PORTED
// bucket: platform   PS2 file: Projects/Maths/PS2/mavectors.h
// Bodies: python3 -I tools/agent.py body Projects/Maths/PS2/mavectors.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3d59d8 MAv3::approxEqual
bool MAv3::approxEqual(struct MAv3 &rhs) {
  bool bVar1;
  float fVar2;
  float fVar3;
  
  fVar3 = AP_F4(this->m_Vector)[0];
  bVar1 = false;
  fVar2 = ABS(fVar3 + fVar3);
  if (((ABS(fVar3 - AP_F4(rhs.m_Vector)[0]) < BITCAST(float,BITCAST(int,fVar2) * (uint)(1.0f < fVar2) | (uint)(1.0f >= fVar2) * 0x3f800000) * 5e-06f) && (fVar3 = AP_F4(this->m_Vector)[1], fVar2 = ABS(fVar3 + fVar3), ABS(fVar3 - AP_F4(rhs.m_Vector)[1]) < BITCAST(float,BITCAST(int,fVar2) * (uint)(1.0f < fVar2) | (uint)(1.0f >= fVar2) * 0x3f800000) * 5e-06f)) && (fVar3 = AP_F4(this->m_Vector)[2], fVar2 = ABS(fVar3 + fVar3), ABS(fVar3 - AP_F4(rhs.m_Vector)[2]) < BITCAST(float,BITCAST(int,fVar2) * (uint)(1.0f < fVar2) | (uint)(1.0f >= fVar2) * 0x3f800000) * 5e-06f)) {
    bVar1 = true;
  }
  return bVar1;
}

