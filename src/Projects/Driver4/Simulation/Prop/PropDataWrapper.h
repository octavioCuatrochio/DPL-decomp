// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Simulation/Prop/PropDataWrapper.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Prop/PropDataWrapper.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

#include <cstring>
#include "ps2_data.h"

// 16-bit packed handle (container id in bits 10..15, index in 0..9) -> 32-bit model handle
static uint32 unpackModelHandle(uint16 packed) {
	return ((uint32)(packed >> 10) << 16) | (packed & 0x3ff);
}

static struct SPhysicsObjectData makePhysicsObjectData(uint16 packedHandle, uint16 physicsModelIndex, float *pMass, float *moments) {
	struct SPhysicsObjectData data;
	memset(&data, 0, 0x20);
	data.m_model_handle.handle_m = unpackModelHandle(packedHandle);
	data.m_physics_model_index = physicsModelIndex;
	data.m_mass = *pMass;
	float mass = *pMass;
	AP_F4(data.m_mass_moments_of_inertia.m_Vector)[0] = moments[0] * mass;
	AP_F4(data.m_mass_moments_of_inertia.m_Vector)[1] = moments[1] * mass;
	AP_F4(data.m_mass_moments_of_inertia.m_Vector)[2] = moments[2] * mass;
	AP_F4(data.m_mass_moments_of_inertia.m_Vector)[3] = 0.0f;
	return data;
}

// 0x3b7890 prop::CPropData::GetPhysicsObjectData
struct SPhysicsObjectData prop__CPropData::GetPhysicsObjectData() {
	// locals in the PS2 build (incl. inlined callees):
	// struct SPhysicsObjectData data;
	// unsigned int nContainerID;
	// unsigned int nId;
	// uint128_t t2;
	// uint128_t t1;
	struct SPropData *prop = this->m_prop;
	return makePhysicsObjectData(prop->m_unsmashed_model_handle.handle_m, prop->m_unsmashed_physics_model_index, this->m_mass,
	                             prop->m_unsmashed_moments_of_inertia);
}

// 0x3b7950 prop::CFragmentData::GetPhysicsObjectData
struct SPhysicsObjectData prop__CFragmentData::GetPhysicsObjectData() {
	// locals in the PS2 build (incl. inlined callees):
	// struct SPhysicsObjectData data;
	// unsigned int nContainerID;
	// unsigned int nId;
	// uint128_t t2;
	// uint128_t t1;
	struct SFragmentData *frag = this->m_fragment;
	struct SMassProperties *massProps =
	    &dpl_ptr32<struct SMassProperties>(this->m_header->m_mass_properties)[(uint16)frag->m_mass_properties_index];
	return makePhysicsObjectData(frag->m_model_handle.handle_m, frag->m_physics_model_index, this->m_mass,
	                             massProps->m_moments_of_inertia);
}

