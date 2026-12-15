// STATUS: PORTED fails: 0x27fab0 Delete (1/40 trials: m_smoke_trail.m_pEffect points into a garbage object; GetIssueNum issue compare differs PS2 vs port; same tester gap as Grenade::Delete; code matches asm)
// bucket: manual   PS2 file: Projects/Driver4/Simulation/Fragments/Types/Rocket.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Fragments/Types/Rocket.cpp
#include "dpl.h"
#include "vu0_vec.h"   // vu0_rsqrt: the PS2 rsqrt rounds the root to a float first
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <string.h>
#include <math.h>
#include <float.h>

// 0x27f350 fragment::Rocket::Create
bool fragment__Rocket::Create(struct SCreateRocket &create_parameters) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 m4Transform;
	// struct DynamicLightSettings light_settings;
	// uint128_t t1;
	// uint128_t t2;
	// unsigned int nContainerID;
	// unsigned int nId;
	// MAreal result;
	// MAreal dummy;
	float vel[4];
	memcpy(vel, &create_parameters.m_velocity, 16);
	// vrsqrt on x*x + y*y + z*z (no zero-length check on the PS2)
	float lenSq = vu0_add(vu0_add(vu0_mul(vel[0], vel[0]), vu0_mul(vel[1], vel[1])), vu0_mul(vel[2], vel[2]));
	float q = vu0_rsqrt(1.0f, lenSq);
	float dir[4];
	for (int i = 0; i < 4; i++) dir[i] = vu0_mul(vel[i], q);
	dir[3] = 0.0f;
	memcpy(&m_direction, dir, 16);
	float up[4] = {0.0f, 0.0f, -1.0f, 0.0f};
	MAv4 upVec, dirVec;
	memcpy(&upVec, up, 16);
	memcpy(&dirVec, dir, 16);
	m_instance_to_world = MakeInstanceToWorld(upVec, create_parameters.m_position, dirVec);
	PI_HANDLE h = ((CGadgetHandler *)_7hamster_g_aSingletons[ESingletonType_GadgetHandler])->GetGadgetModelHandle(0x4b);
	uint32_t hv = (uint32_t)h.handle_m;
	m_model_handle.handle_m = (((hv & 0xffff) >> 10) << 16) | (hv & 0x3ff);
	uint32_t inv = (uint32_t)_12GadgetLookup_PI_HANDLE_INVALID.handle_m;
	uint32_t invKey = (((inv & 0xffff) >> 10) << 16) | (inv & 0x3ff);
	if ((uint32_t)m_model_handle.handle_m == invKey) {
		h = ((CGadgetHandler *)_7hamster_g_aSingletons[ESingletonType_GadgetHandler])->GetGadgetModelHandle(0x15);
		hv = (uint32_t)h.handle_m;
		m_model_handle.handle_m = (((hv & 0xffff) >> 10) << 16) | (hv & 0x3ff);
		if ((uint32_t)m_model_handle.handle_m == invKey) {
			return false;
		}
	}
	// velocity magnitude: sqrt((x*x + y*y) + z*z) with the w lane zeroed
	float v3[4] = {vel[0], vel[1], vel[2], 0.0f};
	float sum = vu0_add(vu0_add(vu0_add(vu0_mul(v3[0], v3[0]), vu0_mul(v3[1], v3[1])), vu0_mul(v3[2], v3[2])), vu0_mul(v3[3], v3[3]));
	float pos[4], back[4];
	memcpy(pos, &m_instance_to_world.m_Matrix.col[3], 16);
	for (int i = 0; i < 4; i++) back[i] = vu0_sub(pos[i], vu0_mul(dir[i], 0.25f));
	m_velocity = sqrtf(fabsf(sum));  // PS2 FPU: sqrt of |x|
	float m4f[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
	memcpy(&m4f[12], back, 16);
	MAm4 m4Transform;
	memcpy(&m4Transform, m4f, sizeof(m4f));
	m_acceleration = create_parameters.m_acceleration;
	m_max_velocity = create_parameters.m_max_velocity;
	m_range = create_parameters.m_max_range;
	m_p_charIgnore.m_pPointer = create_parameters.m_p_charIgnore.m_pPointer;
	m_p_vehIgnore.m_pPointer = create_parameters.m_p_vehIgnore.m_pPointer;
	m_smoke_trail = ((CParticleEffectManager *)_7hamster_g_aSingletons[ESingletonType_ParticleEffectManager])->AddContinuousParticleEffect((Type)0x168d0aab, m4Transform);
	DynamicLightSettings light_settings;
	memset(&light_settings, 0, sizeof(light_settings));
	memcpy(&light_settings.m_position, back, 16);
	float colour[4] = {1.0f, vu0_from_bits(0x3f5eb852), 0.0f, 1.0f};
	memcpy(&light_settings.m_colour, colour, 16);
	light_settings.m_power = 4.0f;
	light_settings.m_radius = 15.0f;
	light_settings.m_decay_time = 0.0f;
	m_light_handle = ((LightingEnvironment *)_7hamster_g_aSingletons[0x5c])->CreateLight(light_settings);
	MAv4 backVec;
	memcpy(&backVec, back, 16);
	m_cSound.Trigger(2, 2, 1.0f, 1.0f, backVec);
	return true;
}

// 0x27f618 fragment::Rocket::Step
StepResult fragment__Rocket::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// float step_s;
	// float distance_this_step;
	// PHobject *phIgnore;
	// struct PHLineCollisionParameters in;
	// struct PHLineCollisionResult out;
	// float nearest_intercept;
	// float fDistance;
	// MAreal s;
	// MAreal dummy;
	// struct Handle__10_33240 handle;
	// struct MAm4 m4Transform;
	const float k60 = vu0_from_bits(0x3c888889);
	float dist = vu0_add(vu0_mul(m_velocity, k60), vu0_mul(vu0_mul(m_acceleration, vu0_from_bits(0x3c088889)), k60));
	PHobject *exclude = nullptr;
	if (m_p_vehIgnore.m_pPointer != nullptr) {
		CAutoPtr_IHandling_int_ piHandling = m_p_vehIgnore.m_pPointer->GetHandling();
		exclude = static_cast<IHandlingInternal *>(piHandling.m_pPointer)->GetPhysicsObject();
	}
	float col3[4], dir[4];
	memcpy(col3, &m_instance_to_world.m_Matrix.col[3], 16);
	memcpy(dir, &m_direction, 16);
	PHLineCollisionParameters in;
	PHLineCollisionResult out;
	memset(&in, 0, sizeof(in));
	memset(&out, 0, sizeof(out));
	in.exclude = exclude;
	float pt[4] = {vu0_add(0.0f, col3[0]), vu0_add(0.0f, col3[1]), vu0_add(0.0f, col3[2]), 0.0f};
	float dr[4] = {vu0_add(0.0f, dir[0]), vu0_add(0.0f, dir[1]), vu0_add(0.0f, dir[2]), 0.0f};
	memcpy(&in.point, pt, 16);
	memcpy(&in.direction, dr, 16);
	in.lineCheck = 0x80;
	in.length = dist;
	phLineCollision(g_physics_engine, &in, &out, 1, 0.0f, nullptr, nullptr, 4);
	float newRange;
	if (out.result == 2) {
		float intercept = out.intercept;
		if (out.water_intercept != -1.0f && out.water_intercept < intercept) {
			intercept = out.water_intercept;
		}
		newRange = -intercept;
	} else {
		float scaled[4], endv[4];
		for (int i = 0; i < 4; i++) endv[i] = vu0_add(col3[i], vu0_mul(dir[i], dist));
		MAv4 fromV, toV;
		memcpy(&fromV, col3, 16);
		memcpy(&toV, endv, 16);
		(void)scaled;
		float hit = ((Ckillkillkill *)_7hamster_g_aSingletons[ESingletonType_killkillkill])->LineToCharactersCollision(fromV, toV, m_p_charIgnore);
		if (hit == FLT_MAX) {  // .rodata 0x4426ec: "no character hit" distance
			newRange = vu0_sub(m_range, dist);
		} else {
			newRange = -hit;
		}
	}
	m_range = newRange;
	float lightPos[4];
	if (m_range < 0.0f) {
		float d = vu0_add(dist, m_range);
		float p[4];
		for (int i = 0; i < 4; i++) p[i] = vu0_add(col3[i], vu0_mul(dir[i], d));
		p[0] = vu0_add(0.0f, p[0]);
		p[1] = vu0_add(0.0f, p[1]);
		p[2] = vu0_add(0.0f, p[2]);
		p[3] = 0.0f;
		MAv3 position;
		memcpy(&position, p, 16);
		((Ckillkillkill *)_7hamster_g_aSingletons[ESingletonType_killkillkill])->Explosion(position, 2.0f, vu0_from_bits(0x41080000), (EWeapons)6, (tCSfxExplosionType)2, CAutoPtr_const_IVehicle_int_{m_p_vehIgnore.m_pPointer});
		return Inactive;
	}
	float newPos[4];
	for (int i = 0; i < 4; i++) newPos[i] = vu0_add(col3[i], vu0_mul(dir[i], dist));
	memcpy(&m_instance_to_world.m_Matrix.col[3], newPos, 16);
	for (int i = 0; i < 4; i++) lightPos[i] = vu0_sub(newPos[i], vu0_mul(dir[i], 0.25f));
	Handle__10_33240 handle = m_light_handle;
	if (((LightingEnvironment *)_7hamster_g_aSingletons[0x5c])->IsValidHandle(handle)) {
		memcpy(&handle.m_light->m_position, lightPos, 16);
	}
	bool valid = false;
	if (m_smoke_trail.m_pEffect != nullptr) {
		uint32_t issue = m_smoke_trail.m_pEffect->GetIssueNum();
		valid = (m_smoke_trail.m_uiEffectIssueNum == issue);
	}
	if (valid) {
		float m4f[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
		memcpy(&m4f[12], lightPos, 16);
		MAm4 m4Transform;
		memcpy(&m4Transform, m4f, sizeof(m4f));
		((CParticleEffectManager *)_7hamster_g_aSingletons[ESingletonType_ParticleEffectManager])->UpdateParticleEffectTransform(m_smoke_trail, m4Transform);
	}
	if (m_max_velocity < m_velocity) {
		m_acceleration = 0.0f;
	} else {
		m_velocity = vu0_add(m_velocity, vu0_mul(m_acceleration, k60));
	}
	memcpy(&m_cSound.m_pos, lightPos, 16);
	return Active;
}

// 0x27f9a8 fragment::Rocket::Draw
void fragment__Rocket::Draw(struct SDrawHelper &draw_helper, float step_fraction) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SStaticInstance instance;
	// float seconds;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal dummy;
  float fVar1;
  SStaticInstance instance;
  
  fVar1 = step_fraction * 0.016666668f;
  AP_SET4(instance.mtxWorldTransform.m_Matrix.col[0], AP_F4((this->m_instance_to_world).m_Matrix.col[0])[0], AP_F4((this->m_instance_to_world).m_Matrix.col[0])[1], AP_F4((this->m_instance_to_world).m_Matrix.col[0])[2], AP_F4((this->m_instance_to_world).m_Matrix.col[0])[3]);
  AP_SET4(instance.mtxWorldTransform.m_Matrix.col[1], AP_F4((this->m_instance_to_world).m_Matrix.col[1])[0], AP_F4((this->m_instance_to_world).m_Matrix.col[1])[1], AP_F4((this->m_instance_to_world).m_Matrix.col[1])[2], AP_F4((this->m_instance_to_world).m_Matrix.col[1])[3]);
  fVar1 = this->m_velocity * fVar1 + this->m_acceleration * fVar1 * 0.5f * fVar1;
  AP_SET4(instance.mtxWorldTransform.m_Matrix.col[2], AP_F4((this->m_instance_to_world).m_Matrix.col[2])[0], AP_F4((this->m_instance_to_world).m_Matrix.col[2])[1], AP_F4((this->m_instance_to_world).m_Matrix.col[2])[2], AP_F4((this->m_instance_to_world).m_Matrix.col[2])[3]);
  instance.hModel.handle_m = (this->m_model_handle).handle_m;
  AP_F4(instance.mtxWorldTransform.m_Matrix.col[3])[0] =
       AP_F4((this->m_instance_to_world).m_Matrix.col[3])[0] + AP_F4((this->m_direction).m_Vector)[0] * fVar1;
  AP_F4(instance.mtxWorldTransform.m_Matrix.col[3])[1] =
       AP_F4((this->m_instance_to_world).m_Matrix.col[3])[1] + AP_F4((this->m_direction).m_Vector)[1] * fVar1;
  AP_F4(instance.mtxWorldTransform.m_Matrix.col[3])[2] =
       AP_F4((this->m_instance_to_world).m_Matrix.col[3])[2] + AP_F4((this->m_direction).m_Vector)[2] * fVar1;
  AP_F4(instance.mtxWorldTransform.m_Matrix.col[3])[3] =
       AP_F4((this->m_instance_to_world).m_Matrix.col[3])[3] + AP_F4((this->m_direction).m_Vector)[3] * fVar1;
  AP_SET4(instance.colour.m_Vector, 1.0f, 1.0f, 1.0f, 0.0f);
  instance.distanceFromCamera = 0.0f;
  instance.fAlpha = 1.0f;
  instance.eLOD = LT_LODS;
  instance.roomMask = 0xffffffff;
  instance.whichSubstance = 0;
  ((CPS2Viewport *)((draw_helper.m_viewport).m_pPointer))->AddStaticInstance(&instance);
  return;
}

// 0x27fab0 fragment::Rocket::Delete
void fragment__Rocket::Delete() {
	((LightingEnvironment *)_7hamster_g_aSingletons[0x5c])->DeleteLight(m_light_handle);
	bool valid = false;
	if (m_smoke_trail.m_pEffect != nullptr) {
		uint32_t issue = m_smoke_trail.m_pEffect->GetIssueNum();
		valid = (m_smoke_trail.m_uiEffectIssueNum == issue);
	}
	if (valid) {
		((CParticleEffectManager *)_7hamster_g_aSingletons[ESingletonType_ParticleEffectManager])->EndParticleEffect(m_smoke_trail);
	}
	m_cSound.Stop();
}

