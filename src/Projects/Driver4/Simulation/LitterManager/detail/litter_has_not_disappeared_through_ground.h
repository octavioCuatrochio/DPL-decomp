// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Simulation/LitterManager/detail/litter_has_not_disappeared_through_ground.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/LitterManager/detail/litter_has_not_disappeared_through_ground.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3bd4c8 litter_manager::litter_has_not_disappeared_through_ground::operator()
bool litter_manager__litter_has_not_disappeared_through_ground::operator()(struct moving_litter_type &litter) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 position;
	// float x;
	// float z;
	// MAreal z;
	// MAreal x;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal result;
  litter_group_type *group2;
  float normal_y;
  MAv4 position;
  
  group2 = litter.group;
  normal_y = AP_F4((group2->normal).m_Vector)[1];
  return (AP_F4((group2->normal).m_Vector)[0] * (AP_F4((group2->centre_position).m_Vector)[0] - AP_F4((litter.position).m_Vector)[0]) + normal_y * (AP_F4((group2->centre_position).m_Vector)[1] - 0.0f) + AP_F4((group2->normal).m_Vector)[2] * (AP_F4((group2->centre_position).m_Vector)[2] - AP_F4((litter.position).m_Vector)[2]) + AP_F4((group2->normal).m_Vector)[3] * (AP_F4((group2->centre_position).m_Vector)[3] - 1.0f)) / normal_y -
         AP_F4((litter.position).m_Vector)[1] < 1.0f;
}

