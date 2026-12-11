// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Vehicles/Dev/Vehicles/drawlinearinterpolate.h
// Bodies: python3 -I tools/agent.py body Projects/Vehicles/Dev/Vehicles/drawlinearinterpolate.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2e3278 DrawLinearInterpolate
struct MAm4 DrawLinearInterpolate(struct MAm4 &from, struct MAm4 &to, float frac) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 m4out;
	// MAint dummy;
	struct MAm4 __ret;
	struct MAm4 *__return_storage_ptr__ = &__ret;
  float to_x;
  float to_x2;
  float to_y;
  float to_y2;
  float to_z;
  float to_z2;
  float to_w;
  float to_w2;
  float from_x;
  float from_y;
  float from_z;
  float from_w;
  float to_x3;
  float from_x2;
  float to_y3;
  float from_y2;
  float to_z3;
  float from_z2;
  float to_w3;
  float from_w2;
  float to_y4;
  float to_z4;
  float to_w4;
  float from_x3;
  float from_y3;
  float from_z3;
  float from_w3;
  float from_x4;
  float from_y4;
  float from_z4;
  float from_w4;
  
  to_x = AP_F4((to.m_Matrix).col[3])[0];
  to_y = AP_F4((to.m_Matrix).col[3])[1];
  to_z = AP_F4((to.m_Matrix).col[3])[2];
  to_w = AP_F4((to.m_Matrix).col[3])[3];
  from_x4 = AP_F4((from.m_Matrix).col[3])[0];
  from_y4 = AP_F4((from.m_Matrix).col[3])[1];
  from_z4 = AP_F4((from.m_Matrix).col[3])[2];
  from_w4 = AP_F4((from.m_Matrix).col[3])[3];
  to_x3 = AP_F4((to.m_Matrix).col[0])[0];
  to_y3 = AP_F4((to.m_Matrix).col[0])[1];
  to_z3 = AP_F4((to.m_Matrix).col[0])[2];
  to_w3 = AP_F4((to.m_Matrix).col[0])[3];
  from_x3 = AP_F4((from.m_Matrix).col[0])[0];
  from_y3 = AP_F4((from.m_Matrix).col[0])[1];
  from_z3 = AP_F4((from.m_Matrix).col[0])[2];
  from_w3 = AP_F4((from.m_Matrix).col[0])[3];
  from_x = AP_F4((from.m_Matrix).col[1])[0];
  from_y = AP_F4((from.m_Matrix).col[1])[1];
  from_z = AP_F4((from.m_Matrix).col[1])[2];
  from_w = AP_F4((from.m_Matrix).col[1])[3];
  to_y4 = AP_F4((to.m_Matrix).col[1])[1];
  to_z4 = AP_F4((to.m_Matrix).col[1])[2];
  to_w4 = AP_F4((to.m_Matrix).col[1])[3];
                    /* end of inlined section */
  from_x2 = AP_F4((from.m_Matrix).col[2])[0];
  from_y2 = AP_F4((from.m_Matrix).col[2])[1];
  from_z2 = AP_F4((from.m_Matrix).col[2])[2];
  from_w2 = AP_F4((from.m_Matrix).col[2])[3];
  to_x2 = AP_F4((to.m_Matrix).col[2])[0];
  to_y2 = AP_F4((to.m_Matrix).col[2])[1];
  to_z2 = AP_F4((to.m_Matrix).col[2])[2];
  to_w2 = AP_F4((to.m_Matrix).col[2])[3];
  AP_F4((__return_storage_ptr__->m_Matrix).col[1])[0] =
       (from_x * 1.0f - from_x * frac) + AP_F4((to.m_Matrix).col[1])[0] * frac;
  AP_F4((__return_storage_ptr__->m_Matrix).col[1])[1] = (from_y * 1.0f - from_y * frac) + to_y4 * frac;
  AP_F4((__return_storage_ptr__->m_Matrix).col[1])[2] = (from_z * 1.0f - from_z * frac) + to_z4 * frac;
  AP_F4((__return_storage_ptr__->m_Matrix).col[1])[3] = (from_w * 1.0f - from_w * frac) + to_w4 * frac;
  AP_SET4((__return_storage_ptr__->m_Matrix).col[2], (from_x2 * 1.0f - from_x2 * frac) + to_x2 * frac, (from_y2 * 1.0f - from_y2 * frac) + to_y2 * frac, (from_z2 * 1.0f - from_z2 * frac) + to_z2 * frac, (from_w2 * 1.0f - from_w2 * frac) + to_w2 * frac);
  AP_SET4((__return_storage_ptr__->m_Matrix).col[3], (from_x4 * 1.0f - from_x4 * frac) + to_x * frac, (from_y4 * 1.0f - from_y4 * frac) + to_y * frac, (from_z4 * 1.0f - from_z4 * frac) + to_z * frac, (from_w4 * 1.0f - from_w4 * frac) + to_w * frac);
  AP_SET4((__return_storage_ptr__->m_Matrix).col[0], (from_x3 * 1.0f - from_x3 * frac) + to_x3 * frac, (from_y3 * 1.0f - from_y3 * frac) + to_y3 * frac, (from_z3 * 1.0f - from_z3 * frac) + to_z3 * frac, (from_w3 * 1.0f - from_w3 * frac) + to_w3 * frac);
  return __ret;
}

