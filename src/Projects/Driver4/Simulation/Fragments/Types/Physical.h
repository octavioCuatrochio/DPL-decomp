// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Simulation/Fragments/Types/Physical.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Fragments/Types/Physical.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x38cf78 fragment::Physical::Physical
fragment__Physical::fragment__Physical(struct fragment__Physical &_ctor_arg) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_vector_ParticleEffectData__EffectRef_2_ri__fuz_container_failure_policy_ &rhs;
	// size_t size;
	// member-wise copy (fixed_vector copies only its m_size live elements)
	this->m_prev_instance_to_world = _ctor_arg.m_prev_instance_to_world;
	this->m_graphics_to_physics = _ctor_arg.m_graphics_to_physics;
	this->m_initial_orientation = _ctor_arg.m_initial_orientation;
	this->m_initial_position = _ctor_arg.m_initial_position;
	this->m_physics_object = _ctor_arg.m_physics_object;
	this->m_multi_object = _ctor_arg.m_multi_object;
	this->m_bounding_radius = _ctor_arg.m_bounding_radius;
	this->m_visible = _ctor_arg.m_visible;
	this->m_region_id.xz = _ctor_arg.m_region_id.xz;
	this->m_prop_overrides = _ctor_arg.m_prop_overrides;
	this->m_model_handle.handle_m = _ctor_arg.m_model_handle.handle_m;
	this->m_effects.m_size = _ctor_arg.m_effects.m_size;
	uint32 count = (uint32)this->m_effects.m_size;
	for (uint32 i = 0; i != count; i++) {
		this->m_effects.m_array[i] = _ctor_arg.m_effects.m_array[i];
	}
}

