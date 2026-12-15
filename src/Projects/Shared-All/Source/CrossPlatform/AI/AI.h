// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Shared-All/Source/CrossPlatform/AI/AI.h
// Bodies: python3 -I tools/agent.py body Projects/Shared-All/Source/CrossPlatform/AI/AI.h
#include "dpl.h"
#include "vu0_vec.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3a5d30 angleBetweenTwoVectors
float angleBetweenTwoVectors(struct MAv4 first, struct MAv4 second) {
	// locals in the PS2 build (incl. inlined callees):
	// float resultantValue;
	// MAreal result;
	// MAreal cosine;
	// MAreal fResult;
  float fVar1;
  float first_y;
  float first_z;
  float first_w;
  float second_x;
  float second_y;
  float second_z;
  float second_w;
  float fVar9;
  float fVar10;
  
  fVar1 = AP_F4(first.m_Vector)[0];
  first_y = AP_F4(first.m_Vector)[1];
  first_z = AP_F4(first.m_Vector)[2];
  first_w = AP_F4(first.m_Vector)[3];
  second_x = AP_F4(second.m_Vector)[0];
  second_y = AP_F4(second.m_Vector)[1];
  second_z = AP_F4(second.m_Vector)[2];
  second_w = AP_F4(second.m_Vector)[3];
  fVar9 = vu0_rsqrt(1.0f, fVar1 * fVar1 + first_y * first_y + first_z * first_z + first_w * first_w);
  fVar10 = vu0_rsqrt(1.0f, second_x * second_x + second_y * second_y + second_z * second_z + second_w * second_w);
  // PS2: both vectors are normalised first (vmulq by Q), then dotted: (a*r1)*(b*r2), sum x+y, +z, +w
  fVar1 = (fVar1 * fVar9) * (second_x * fVar10) + (first_y * fVar9) * (second_y * fVar10) +
          (first_z * fVar9) * (second_z * fVar10) + (first_w * fVar9) * (second_w * fVar10);
  if (fVar1 < 0.0f) {
    fVar1 = -fVar1;
    fVar1 = 3.1415927f -
            (((fVar1 * -0.0187293f + 0.074261f) * fVar1 - 0.2121144f) * fVar1 + 1.5707288f) *
            SQRT(1.0f - fVar1);
  }
  else {
    fVar1 = (((fVar1 * -0.0187293f + 0.074261f) * fVar1 - 0.2121144f) * fVar1 + 1.5707288f) *
            SQRT(1.0f - fVar1);
  }
  return fVar1;
}

