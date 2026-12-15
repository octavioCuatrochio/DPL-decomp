// STATUS: PORTED fails: 0x27e138 Delete (3/200 trials: m_smoke_trail.m_pEffect points into a garbage object; PS2 and port read CParticleEffectInstance::m_uiIssueNum at different layouts -> issue-number compare differs; code matches asm: tester gap)
// bucket: vecmath   PS2 file: Projects/Driver4/Simulation/Fragments/Types/Grenade.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Fragments/Types/Grenade.cpp
#include "dpl.h"
#include "vu0_vec.h"   // vu0_rsqrt: the PS2 rsqrt rounds the root to a float first
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <string.h>

// 0x27dbe8 fragment::MakeGrenadePrimitive
struct PHprimitive fragment__MakeGrenadePrimitive() {
	// locals in the PS2 build (incl. inlined callees):
	// struct PHprimitive prim;
	// PHint shift;
	// the PS2 builds the primitive on the stack and copies it out; boxSize[3] is never written (stack garbage on the PS2)
	struct PHprimitive prim;
	memset(&prim, 0, sizeof(prim));
	prim.as.primitivebox.boxSize[0] = vu0_from_bits(0x3d4ccccd);
	prim.as.primitivebox.boxSize[1] = vu0_from_bits(0x3d4ccccd);
	prim.as.primitivebox.boxSize[2] = vu0_from_bits(0x3d4ccccd);
	// transform = identity (vmr32 rotations of vf0 = (0,0,0,1))
	float ident[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
	memcpy(&prim.transform, ident, sizeof(ident));
	prim.flag = 0x1300;
	prim.elasticity = 0.0f;
	prim.friction = 0.0f;
	prim.eT = 1.0f;
	return prim;
}

// 0x27dc88 fragment::Grenade::Create
bool fragment__Grenade::Create(struct SCreateGrenade &create_parameters) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 direction;
	// struct SCreatePhysical2 create;
	// struct prop__CPropData grenade_prop_data;
	// struct MAm4 m4Transform;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal result;
	// unsigned int nContainerID;
	// unsigned int nId;
	// PHmodelList *physics_model_list;
	// struct CAutoPtr_SuperRegionPhysicsDataModule_int_ *i;
	// size_t index;
	float vel[4];
	memcpy(vel, &create_parameters.m_velocity, 16);
	float dir[4] = {0.0f, -1.0f, 0.0f, 0.0f};
	float lenSq = vu0_add(vu0_add(vu0_add(vu0_mul(vel[0], vel[0]), vu0_mul(vel[1], vel[1])), vu0_mul(vel[2], vel[2])), vu0_mul(vel[3], vel[3]));
	if (!(lenSq < vu0_from_bits(0x2edbe6fe))) {
		// vrsqrt: 1 / sqrt(|lenSq|) (PS2 has no NaN/Inf)
		float q = vu0_rsqrt(1.0f, lenSq);
		for (int i = 0; i < 4; i++) dir[i] = vu0_mul(vel[i], q);
	}
	SCreatePhysical2 create;
	memset(&create, 0, sizeof(create));
	create.m_region_id.xz = 0xffffffff;
	create.m_model_handle.handle_m = 0xcccccccc;
	create.m_prop_overrides.m_overrides = 0;
	float up[4] = {0.0f, 0.0f, 1.0f, 0.0f};
	MAv4 upVec, dirVec;
	memcpy(&upVec, up, 16);
	memcpy(&dirVec, dir, 16);
	create.m_instance_to_world = MakeInstanceToWorld(upVec, create_parameters.m_position, dirVec);
	create.m_graphics_to_physics = nullptr;
	PI_HANDLE gadget = ((CGadgetHandler *)_7hamster_g_aSingletons[ESingletonType_GadgetHandler])->GetGadgetModelHandle(0x15);
	uint32_t gh = (uint32_t)gadget.handle_m;
	create.m_model_handle.handle_m = (((gh & 0xffff) >> 10) << 16) | (gh & 0x3ff);
	uint32_t inv = (uint32_t)_12GadgetLookup_PI_HANDLE_INVALID.handle_m;
	if (create.m_model_handle.handle_m == ((((inv & 0xffff) >> 10) << 16) | (inv & 0x3ff))) {
		return false;
	}
	create.m_linear_velocity = create_parameters.m_velocity;
	float zero4[4] = {0.0f, 0.0f, 0.0f, 0.0f};
	memcpy(&create.m_angular_velocity, zero4, 16);
	create.m_expensive_collision = true;
	create.m_mass = 0.5f;
	float moi[4] = {vu0_from_bits(0x3ba3d70a), vu0_from_bits(0x3ba3d70a), vu0_from_bits(0x3ba3d70a), 0.0f};
	memcpy(&create.m_moments_of_inertia, moi, 16);
	create.m_collision_model = &_8fragment_g_grenade_model;
	create.m_pre_collision_callbacks = false;
	prop__CPropData grenade_prop_data;
	memset(&grenade_prop_data, 0, sizeof(grenade_prop_data));
	grenade_prop_data.m_overrides.m_overrides = 0;
	if (((PropManager *)_7hamster_g_aSingletons[0x58])->FindPropData(create.m_model_handle, grenade_prop_data)) {
		SuperRegionPhysicsDataManager *mgr = (SuperRegionPhysicsDataManager *)_7hamster_g_aSingletons[0x33];
		uint32_t nContainerID = (uint32_t)((uint16_t)grenade_prop_data.m_prop->m_unsmashed_model_handle.handle_m >> 10);
		PHmodelList *physics_model_list = nullptr;
		CAutoPtr_SuperRegionPhysicsDataModule_int_ *iter = &mgr->m_module.m_array[0];
		CAutoPtr_SuperRegionPhysicsDataModule_int_ *end = iter + mgr->m_module.m_size;
		for (; iter != end; ++iter) {
			SPhysicsDataHeader *h = iter->m_pPointer->m_physics;
			if (h != nullptr && h->_anon0.m_model_list_index == nContainerID) {
				physics_model_list = dpl_ptr32<PHmodelList>(h->_anon4.m_model_list);
				break;
			}
		}
		create.m_collision_model = (struct PHcollisionModel *)phGetModel((MMmodelList *)physics_model_list, (int)grenade_prop_data.m_prop->m_unsmashed_physics_model_index);
		float mass = *grenade_prop_data.m_mass;
		create.m_mass = mass;
		float m[4];
		for (int i = 0; i < 3; i++) m[i] = vu0_mul(grenade_prop_data.m_prop->m_unsmashed_moments_of_inertia[i], mass);
		m[3] = 0.0f;
		for (int i = 0; i < 3; i++) m[i] = vu0_mul(m[i], 1.0f);
		memcpy(&create.m_moments_of_inertia, m, 16);
	}
	if (!fragment__Physical::Create(create)) {
		return false;
	}
	phObjectCollisionGroupSet((PHbaseObj *)m_physics_object, 7);
	phObjectSetLineCheck((PHbaseObj *)m_physics_object, 0);
	m_iBoomCounter = create_parameters.m_iGrenadeFuseTime;
	float m4f[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
	MAm4 m4Transform;
	memcpy(&m4Transform, m4f, sizeof(m4f));
	memcpy(&m4Transform.m_Matrix.col[3], &create_parameters.m_position, 16);
	m_smoke_trail = ((CParticleEffectManager *)_7hamster_g_aSingletons[ESingletonType_ParticleEffectManager])->AddContinuousParticleEffect((Type)0x168d0aa9, m4Transform);
	return true;
}

// 0x27dfe0 fragment::Grenade::Step
StepResult fragment__Grenade::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv3 &position;
	// struct MAm4 m4Transform;
	// struct MAv3 &rhs;
	fragment__Physical::Step();
	float *pos = phObjectPosition((PHbaseObj *)m_physics_object);
	int boom = m_iBoomCounter;
	m_iBoomCounter = boom - 1;
	if (boom < 0) {
		MAv3 position;
		memcpy(&position, pos, sizeof(position));
		((Ckillkillkill *)_7hamster_g_aSingletons[ESingletonType_killkillkill])->Explosion(position, 2.0f, vu0_from_bits(0x41080000), (EWeapons)6, (tCSfxExplosionType)2, CAutoPtr_const_IVehicle_int_{nullptr});
		return Inactive;
	}
	bool valid = false;
	if (m_smoke_trail.m_pEffect != nullptr) {
		uint32_t issue = m_smoke_trail.m_pEffect->GetIssueNum();
		valid = (m_smoke_trail.m_uiEffectIssueNum == issue);
	}
	if (valid) {
		float m4f[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0};
		m4f[12] = vu0_mul(pos[0], 1.0f);
		m4f[13] = vu0_mul(pos[1], 1.0f);
		m4f[14] = vu0_mul(pos[2], 1.0f);
		m4f[15] = 0.0f;
		MAm4 m4Transform;
		memcpy(&m4Transform, m4f, sizeof(m4f));
		((CParticleEffectManager *)_7hamster_g_aSingletons[ESingletonType_ParticleEffectManager])->UpdateParticleEffectTransform(m_smoke_trail, m4Transform);
	}
	return Active;
}

// 0x27e138 fragment::Grenade::Delete
void fragment__Grenade::Delete() {
  CParticleEffectInstance *this_00;
  bool bVar1;
  uint32_t uVar2;
  
  this_00 = (this->m_smoke_trail).m_pEffect;
  bVar1 = false;
  if (this_00 != (CParticleEffectInstance *)0x0) {
    uVar2 = ((CParticleEffectInstance *)(this_00))->CParticleEffectInstance::GetIssueNum();
    bVar1 = false;
    if ((this->m_smoke_trail).m_uiEffectIssueNum == uVar2) {
      bVar1 = true;
    }
  }
  if (bVar1) {
    ((CParticleEffectManager *)(_7hamster_g_aSingletons[0x7a]))->CParticleEffectManager::EndParticleEffect(this->m_smoke_trail);
  }
  ((fragment__Physical *)((fragment__Physical *)this))->fragment__Physical::Delete();
  return;
}

