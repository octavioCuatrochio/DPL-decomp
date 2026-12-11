// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Simulation/Fragments/Types/NonPhysical.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Fragments/Types/NonPhysical.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x38d3c0 fragment::NonPhysical::NonPhysical
fragment__NonPhysical::fragment__NonPhysical(struct fragment__NonPhysical &_ctor_arg) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
	// member-wise copy (fixed_vector copies only its m_size live elements)
	this->m_instance_to_world = _ctor_arg.m_instance_to_world;
	for (int i = 0; i < 3; i++) {
		this->m_linear_velocity[i] = _ctor_arg.m_linear_velocity[i];
	}
	for (int i = 0; i < 3; i++) {
		this->m_angular_velocity[i] = _ctor_arg.m_angular_velocity[i];
	}
	this->m_bounding_radius = _ctor_arg.m_bounding_radius;
	this->m_model_handle.handle_m = _ctor_arg.m_model_handle.handle_m;
	this->m_iTimeToBounce = _ctor_arg.m_iTimeToBounce;
	this->m_effects.m_size = _ctor_arg.m_effects.m_size;
	uint32 count = (uint32)this->m_effects.m_size;
	for (uint32 i = 0; i != count; i++) {
		this->m_effects.m_array[i] = _ctor_arg.m_effects.m_array[i];
	}
	this->m_region_id.xz = _ctor_arg.m_region_id.xz;
}

