// STATUS: PORTED untested: 0x289d58(every trial hits a PS2 FPU special value; reviewed twice against asm)
// bucket: manual   PS2 file: Projects/Driver4/Simulation/LitterManager/detail/transform_moving_litter_to_static_litter.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/LitterManager/detail/transform_moving_litter_to_static_litter.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x289d58 litter_manager::transform_moving_litter_to_static_litter::operator()
struct static_litter_type litter_manager__transform_moving_litter_to_static_litter::operator()(struct moving_litter_type &moving_litter) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal result;
	// struct MAm3 result;
	// struct MAv4 &rhs;
	this->m_static.x = AP_F4(moving_litter.position.m_Vector)[0];
	this->m_static.z = AP_F4(moving_litter.position.m_Vector)[2];
	MAm3 result;
	result = moving_litter.rotation;  // MAm3::operator=(MAq) (real call)
	float *c2 = AP_F4(result.m_Matrix.col[2]);
	// z axis of the rotation with y and w cleared, normalised (VU0 vrsqrt: 1 / sqrt(|sum|))
	float x = c2[0] * 1.0f;
	float y = 0.0f;
	float z = c2[2] * 1.0f;
	float w = 0.0f;
	float q = 1.0f / sqrtf(fabsf(x * x + y * y + z * z + w * w));
	AP_SET4(this->m_static.rotation_z.m_Vector, x * q, y * q, z * q, w * q);
	this->m_static.model = moving_litter.model;
	static_litter_type ret = this->m_static;
	return ret;
}

