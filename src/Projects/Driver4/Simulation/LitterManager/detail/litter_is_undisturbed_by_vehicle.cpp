// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Simulation/LitterManager/detail/litter_is_undisturbed_by_vehicle.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/LitterManager/detail/litter_is_undisturbed_by_vehicle.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2896d0 litter_manager::litter_is_undisturbed_by_vehicle::operator()
bool litter_manager__litter_is_undisturbed_by_vehicle::operator()(struct static_litter_type &litter) {
	// locals in the PS2 build (incl. inlined callees):
	// float vehicle_speed_squared;
	// float radius_of_effect_squared;
	// float z;
	// MAreal z;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal result;
	// struct MAv4 &rhs;
  litter_group_type *group;
  litter_params_type *params2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float *pfVar7;
  float radial_scale2;
  float afStack_10 [4];
  
  group = this->m_group;
  params2 = litter.model->params;
  fVar4 = AP_F4((group->normal).m_Vector)[1];
  afStack_10[0] = params2->max_car_speed;
  afStack_10[0] = afStack_10[0] * afStack_10[0];
  fVar3 = litter.x - AP_F4((this->m_vehicle_position).m_Vector)[0];
  fVar4 = (AP_F4((group->normal).m_Vector)[0] * (AP_F4((group->centre_position).m_Vector)[0] - litter.x) + fVar4 * (AP_F4((group->centre_position).m_Vector)[1] - 0.0f) + AP_F4((group->normal).m_Vector)[2] * (AP_F4((group->centre_position).m_Vector)[2] - litter.z) + AP_F4((group->normal).m_Vector)[3] * (AP_F4((group->centre_position).m_Vector)[3] - 1.0f)) / fVar4 -
          AP_F4((this->m_vehicle_position).m_Vector)[1];
  fVar5 = litter.z - AP_F4((this->m_vehicle_position).m_Vector)[2];
  fVar6 = 1.0f - AP_F4((this->m_vehicle_position).m_Vector)[3];
  pfVar7 = &this->m_vehicle_speed_squared;
  if (afStack_10[0] < this->m_vehicle_speed_squared) {
    pfVar7 = afStack_10;
  }
  radial_scale2 = params2->radial_scale;
  return *pfVar7 * radial_scale2 * radial_scale2 < fVar3 * fVar3 + fVar4 * fVar4 + fVar5 * fVar5 + fVar6 * fVar6;
}

