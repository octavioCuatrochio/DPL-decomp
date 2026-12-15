// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Simulation/LitterManager/detail/transform_source_quad_to_litter_group.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/LitterManager/detail/transform_source_quad_to_litter_group.cpp
#include "dpl.h"
#include "vu0_vec.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x289e40 litter_manager::transform_source_quad_to_litter_group::operator()
struct litter_group_type litter_manager__transform_source_quad_to_litter_group::operator()(struct source_quad_type &quad_t) {
	// locals in the PS2 build (incl. inlined callees):
	// struct litter_group_type *group;
	// struct MAv4 corner1_to_3;
	// struct MAv4 &rhs;
	// MAreal dummy;
	// MAreal result;
	struct litter_group_type __ret;
	struct litter_group_type *__return_storage_ptr__ = &__ret;
  uint16_t uVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float corner4_to_3_y;
  float corner4_to_3_z;
  float corner4_to_3_w;
  float fVar8;
  float corner1_to_4_y;
  float fVar10;
  float fVar11;
  float fVar12;
  
  fVar8 = AP_F4((quad_t.quad_t).m_corner1_to_4.m_Vector)[0];
  corner1_to_4_y = AP_F4((quad_t.quad_t).m_corner1_to_4.m_Vector)[1];
  fVar10 = AP_F4((quad_t.quad_t).m_corner1_to_4.m_Vector)[2];
  fVar11 = AP_F4((quad_t.quad_t).m_corner1_to_4.m_Vector)[3];
  fVar4 = AP_F4((quad_t.quad_t).m_corner1_to_2.m_Vector)[0];
  fVar12 = AP_F4((quad_t.quad_t).m_corner1_to_2.m_Vector)[1];
  fVar3 = AP_F4((quad_t.quad_t).m_corner1_to_2.m_Vector)[2];
  fVar2 = fVar12 * fVar10 - corner1_to_4_y * fVar3;
  fVar3 = fVar3 * fVar8 - fVar10 * fVar4;
  fVar4 = fVar4 * corner1_to_4_y - fVar8 * fVar12;
  fVar12 = AP_F4((quad_t.quad_t).m_corner4_to_3.m_Vector)[0];
  corner4_to_3_y = AP_F4((quad_t.quad_t).m_corner4_to_3.m_Vector)[1];
  corner4_to_3_z = AP_F4((quad_t.quad_t).m_corner4_to_3.m_Vector)[2];
  corner4_to_3_w = AP_F4((quad_t.quad_t).m_corner4_to_3.m_Vector)[3];
  AP_SET4((__return_storage_ptr__->normal).m_Vector, fVar2, fVar3, fVar4, 0.0f);
  fVar8 = fVar8 + fVar12;
  fVar10 = fVar10 + corner4_to_3_z;
  fVar11 = fVar11 + corner4_to_3_w;
  fVar12 = vu0_rsqrt(1.0f, fVar2 * fVar2 + fVar3 * fVar3 + fVar4 * fVar4 + 0.0f);
  AP_SET4((__return_storage_ptr__->normal).m_Vector, fVar2 * fVar12, fVar3 * fVar12, fVar4 * fVar12, fVar12 * 0.0f);
  fVar2 = AP_F4((quad_t.quad_t).m_corner1.m_Vector)[1];
  fVar3 = AP_F4((quad_t.quad_t).m_corner1.m_Vector)[2];
  fVar4 = AP_F4((quad_t.quad_t).m_corner1.m_Vector)[3];
  AP_F4((__return_storage_ptr__->centre_position).m_Vector)[0] =
       AP_F4((quad_t.quad_t).m_corner1.m_Vector)[0] + fVar8 * 0.5f;
  AP_F4((__return_storage_ptr__->centre_position).m_Vector)[1] = fVar2 + (corner1_to_4_y + corner4_to_3_y) * 0.5f;
  AP_F4((__return_storage_ptr__->centre_position).m_Vector)[2] = fVar3 + fVar10 * 0.5f;
  AP_F4((__return_storage_ptr__->centre_position).m_Vector)[3] = fVar4 + fVar11 * 0.5f;
  fVar8 = fVar8 * 0.5f;
  fVar10 = fVar10 * 0.5f;
  fVar11 = fVar11 * 0.5f;
  __return_storage_ptr__->first_static_litter_element = (uint16_t)quad_t.first_litter_index;
  uVar1 = (uint16_t)quad_t.num_litter_elements;
  __return_storage_ptr__->num_moving_litter_elements = 0;
  __return_storage_ptr__->num_static_litter_elements = uVar1;
  __return_storage_ptr__->radius_squared = fVar8 * fVar8 + 0.0f + fVar10 * fVar10 + fVar11 * fVar11;
  __return_storage_ptr__->num_total_litter_elements = uVar1;
  return __ret;
}

