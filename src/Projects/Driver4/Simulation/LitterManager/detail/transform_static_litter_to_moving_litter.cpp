// STATUS: PORTED
// bucket: vecmath   PS2 file: Projects/Driver4/Simulation/LitterManager/detail/transform_static_litter_to_moving_litter.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/LitterManager/detail/transform_static_litter_to_moving_litter.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x289f08 litter_manager::transform_static_litter_to_moving_litter::operator()
struct moving_litter_type litter_manager__transform_static_litter_to_moving_litter::operator()(struct static_litter_type &static_litter) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm3 mat;
	// MAreal result;
	// struct MAv4 &rhs;
	// float x;
	// float z;
	// MAreal z;
	// MAreal x;
	// uint128_t t1;
	// uint128_t t2;
	const float *rz = AP_F4(static_litter.rotation_z.m_Vector);
	float *pos = AP_F4(this->m_moving.position.m_Vector);
	struct MAm3 mat;
	float *c0 = AP_F4(mat.m_Matrix.col[0]);
	float *c1 = AP_F4(mat.m_Matrix.col[1]);
	float *c2 = AP_F4(mat.m_Matrix.col[2]);
	c0[0] = rz[2]; c0[1] = 0.0f; c0[2] = -rz[0]; c0[3] = 0.0f;
	c1[0] = 0.0f; c1[1] = 1.0f; c1[2] = 0.0f; c1[3] = 0.0f;
	c2[0] = rz[0] + 0.0f; c2[1] = rz[1] + 0.0f; c2[2] = rz[2] + 0.0f; c2[3] = 0.0f;
	pos[0] = static_litter.x;
	const float *n = AP_F4(this->m_moving.group->normal.m_Vector);
	const float *c = AP_F4(this->m_moving.group->centre_position.m_Vector);
	float sum = n[0] * (c[0] - static_litter.x);
	sum = sum + n[1] * (c[1] - 0.0f);
	sum = sum + n[2] * (c[2] - static_litter.z);
	sum = sum + n[3] * (c[3] - 1.0f);
	pos[1] = sum / n[1];
	pos[2] = static_litter.z;
	this->m_moving.rotation = mat;
	this->m_moving.model = static_litter.model;
	return this->m_moving;
}

