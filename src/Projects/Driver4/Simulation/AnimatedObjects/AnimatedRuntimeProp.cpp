// STATUS: PORTED untested: 0x2836a0(PS2 crashed on every random input; reviewed against asm twice)
// bucket: manual   PS2 file: Projects/Driver4/Simulation/AnimatedObjects/AnimatedRuntimeProp.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/AnimatedObjects/AnimatedRuntimeProp.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2836a0 anim_obj::AnimProp::Step
void anim_obj__AnimProp::Step(MAv2ref spool_centre, float spool_radiusSq) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv2 dist;
	// struct MAm4 offset;
	// struct Handle prop_handle;
	// struct MAv2 result;
	prop__RuntimeProp *rp = m_prop_handle.m_runtime_prop;
	uint32_t elapsed_steps = rp->m_steps_since_last_update;
	MAm4ref propToWorld = m_prop_handle.m_runtime_prop->GetPropToWorld();
	float *col3 = AP_F4(propToWorld.m_Matrix.col[3]);
	MAv2 dist;
	dist.m_Vector.v[0] = col3[0] - spool_centre.m_Vector.v[0];
	dist.m_Vector.v[1] = col3[2] - spool_centre.m_Vector.v[1];
	bool inRange = dist.m_Vector.v[0] * dist.m_Vector.v[0] + dist.m_Vector.v[1] * dist.m_Vector.v[1] < spool_radiusSq;
	if (inRange || elapsed_steps >= 0x14) {
		m_anim_context.Step(elapsed_steps);
		// PS2 copies the whole CPropData (0x70 bytes) by value twice; only the matrix and m_prop are read
		prop__CPropData propData1 = m_prop_handle.m_runtime_prop->m_prop_data;
		MAm4 anim = propData1.m_prop->m_model_to_inertial_frame * m_anim_context.m_anim_transform;
		prop__CPropData propData2 = m_prop_handle.m_runtime_prop->m_prop_data;
		MAm4 offset = anim * propData2.m_inertial_frame_to_model;
		MAm4 result = m_initial_prop_to_world * offset;
		m_prop_manager.m_pPointer->UpdateRuntimeProp(m_prop_handle, result);
	}
}

// 0x2838b0 anim_obj::AnimProp::AnimProp
anim_obj__AnimProp::anim_obj__AnimProp() {
                    /* end of inlined section */
  this->m_prev = (link_anim_obj__AnimProp_ri__chain__impl__DefaultGroupId_ *)this;
  this->m_next = (link_anim_obj__AnimProp_ri__chain__impl__DefaultGroupId_ *)this;

  this->m_prop_handle = _4prop_InvalidHandle;
  this->m_issue_number = 0;
  this->m_owns_prop = false;
  (this->m_prop_manager).m_pPointer = nullptr;
}

// 0x283908 anim_obj::AnimProp::~AnimProp
anim_obj__AnimProp::~anim_obj__AnimProp() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;
  void_ri__chain__unlink_anim_obj__AnimProp__ri__chain__impl__DefaultGroupId_(*((link_anim_obj__AnimProp_ri__chain__impl__DefaultGroupId_ *)this));
  return;
}

// 0x283950 anim_obj::AnimProp::Create
struct Handle__183_10039 anim_obj__AnimProp::Create(struct AnimData &anim_data, struct Handle prop_handle, bool owns_prop) {
	// locals in the PS2 build (incl. inlined callees):
	// struct Handle prop_handle;
	// struct anim_obj__AnimProp *anim_prop;
	// uint32_t issue_number;
	m_prop_manager.m_pPointer = (PropManager *)_7hamster_g_aSingletons[0x58];
	Handle handle = prop_handle;
	m_initial_prop_to_world = handle.m_runtime_prop->GetPropToWorld();
	m_anim_context.Initialise(anim_data);
	m_prop_handle = prop_handle;
	m_owns_prop = owns_prop;
	m_prop_manager.m_pPointer->UpdateRuntimeProp(m_prop_handle, m_initial_prop_to_world);
	Handle__183_10039 ret;
	ret.m_anim_prop = this;
	ret.m_issue_number = m_issue_number;
	return ret;
}

// 0x283a40 anim_obj::AnimProp::Clear
void anim_obj__AnimProp::Clear() {
	if (!(m_prop_handle.m_runtime_prop == _4prop_InvalidHandle.m_runtime_prop && m_prop_handle.m_issue_number == _4prop_InvalidHandle.m_issue_number)) {
		if (m_owns_prop) {
			m_prop_manager.m_pPointer->DeleteRuntimeProp(m_prop_handle, false);
		}
		m_prop_handle = _4prop_InvalidHandle;
		m_issue_number = m_issue_number + 1;
	}
}

