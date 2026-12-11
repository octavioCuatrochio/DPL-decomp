// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Simulation/Fragments/Types/StaticNonPhysical.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Fragments/Types/StaticNonPhysical.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x27fb68 fragment::StaticNonPhysical::Draw
void fragment__StaticNonPhysical::Draw(struct SDrawHelper &draw_helper) {
	// locals in the PS2 build (incl. inlined callees):
	// ELodType lod;
	// MAreal dist;
	// MAreal bounding_radius;
	// ELodType &lod;
	// MAreal &nearest_distance;
	// struct SLitStaticInstance instance;
	// uint128_t t2;
	// uint128_t t1;
	if (m_active == Inactive) {
		return;
	}
	float bounding_radius = m_bounding_radius;
	MAv4 position;
	for (int i = 0; i < 4; i++) AP_F4(position.m_Vector)[i] = AP_F4(m_instance_to_world.m_Matrix.col[3])[i];
	float draw_distance = SDrawHelper::GetCutoffDistance(bounding_radius);
	MAv4 cr_position;
	for (int i = 0; i < 4; i++) AP_F4(cr_position.m_Vector)[i] = AP_F4(position.m_Vector)[i] - AP_F4(draw_helper.m_camera_to_world.m_Matrix.col[3])[i];
	ELodType lod = (ELodType)0;
	float dist = 0.0f;
	m_visible = draw_helper.SDrawHelper::IsInFrustumCamRel(cr_position, bounding_radius, draw_distance, lod, dist);
	if (!m_visible) {
		return;
	}
	SLitStaticInstance instance;
	memset(&instance, 0, sizeof(instance));
	instance.mtxWorldTransform = m_instance_to_world;
	AP_F4(instance.colour.m_Vector)[0] = 1.0f;
	AP_F4(instance.colour.m_Vector)[1] = 1.0f;
	AP_F4(instance.colour.m_Vector)[2] = 1.0f;
	AP_F4(instance.colour.m_Vector)[3] = 0.0f;
	instance.whichSubstance = 0;
	instance.hModel = m_model_handle;
	instance.roomMask = 0xffffffff;
	instance.distanceFromCamera = 0.0f;
	instance.eLOD = LT_1;
	instance.fAlpha = 1.0f;
	((LightingEnvironment *)_7hamster_g_aSingletons[0x5c])->LightingEnvironment::Illuminate(position, instance);
	static_cast<CPS2Viewport *>(draw_helper.m_viewport.m_pPointer)->CPS2Viewport::AddStaticInstance(&instance);
}

// 0x27fca8 fragment::StaticNonPhysical::Create
bool fragment__StaticNonPhysical::Create(struct SCreateStaticNonPhysical &create_parameters) {
	m_instance_to_world = create_parameters.m_instance_to_world;
	m_model_handle = create_parameters.m_model_handle;
	m_bounding_radius = SDrawHelper::GetBoundingRadius(m_model_handle);
	m_active = Active;
	m_visible = false;
	m_region_id = create_parameters.m_region_id;
	ParticleEffectData__CreateParticleEffects_fuz__fixed_vector_ParticleEffectData__EffectRef__2__ri__fuz_container_failure_policy___(m_model_handle, m_instance_to_world, 1, m_effects);
	return true;
}

// 0x27fd30 fragment::StaticNonPhysical::Delete
void fragment__StaticNonPhysical::Delete() {
	ParticleEffectData__DeletedParticleEffects_fuz__fixed_vector_ParticleEffectData__EffectRef__2__ri__fuz_container_failure_policy___(m_effects);
	m_active = Inactive;
}

