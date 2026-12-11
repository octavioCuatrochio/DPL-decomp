// STATUS: PORTED
// bucket: broken   PS2 file: Projects/Driver4/Simulation/Fragments/Types/Physical.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Fragments/Types/Physical.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x27eb60 fragment::Physical::Create
bool fragment__Physical::Create(struct SCreatePhysical1 &create_parameters) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 &m;
	// struct MAm4 result;
	// uint128_t t1;
	// uint128_t t2;
	float *xf = phObjectTransform((PHbaseObj *)create_parameters.m_physics_object);
	memcpy(&m_prev_instance_to_world, xf, sizeof(MAm4));
	MAq q = MAq::construct(m_prev_instance_to_world);
	m_initial_orientation = q;
	m_initial_position.m_Vector = m_prev_instance_to_world.m_Matrix.col[3];
	if (create_parameters.m_graphics_to_physics == nullptr) {
		for (int c = 0; c < 4; c++) {
			for (int r = 0; r < 4; r++) {
				AP_F4(m_graphics_to_physics.m_Matrix.col[c])[r] = (c == r) ? 1.0f : 0.0f;
			}
		}
	} else {
		m_graphics_to_physics = *create_parameters.m_graphics_to_physics;
	}
	m_model_handle = create_parameters.m_model_handle;
	m_physics_object = create_parameters.m_physics_object;
	m_bounding_radius = SDrawHelper::GetBoundingRadius(m_model_handle);
	m_multi_object = nullptr;
	m_region_id = create_parameters.m_region_id;
	m_prop_overrides = create_parameters.m_prop_overrides;
	m_visible = false;
	// PS2 passes 32-bit pointers as int (tester gap on the PC pointer)
	phObjectPreCollisionCallBackDataSet((PHbaseObj *)m_physics_object, create_parameters.m_pre_collision_callbacks ? this : 0);
	phObjectPostCollisionCallBackDataSet((PHbaseObj *)m_physics_object, &g_post_collision_CB_handler);
	MAm4 product = m_prev_instance_to_world * m_graphics_to_physics;
	ParticleEffectData__CreateParticleEffects_fuz__fixed_vector_ParticleEffectData__EffectRef__2__ri__fuz_container_failure_policy___(m_model_handle, product, 1, m_effects);
	return true;
}

// 0x27ed00 fragment::Physical::Create
bool fragment__Physical::Create(struct SCreatePhysical2 &create_parameters) {
	// locals in the PS2 build (incl. inlined callees):
	// PHobject *physics_object;
	// struct MAv3 position;
	// struct MAq orientation;
	// struct MAv3 velocity;
	// struct MAv3 ang_vel;
	// struct MAv3 mom_of_inertia;
	// struct SCreatePhysical1 create;
	// struct MAm4 &m;
	MAv3 position;
	AP_F4(position.m_Vector)[0] = 0.0f + AP_F4(create_parameters.m_instance_to_world.m_Matrix.col[3])[0];
	AP_F4(position.m_Vector)[1] = 0.0f + AP_F4(create_parameters.m_instance_to_world.m_Matrix.col[3])[1];
	AP_F4(position.m_Vector)[2] = 0.0f + AP_F4(create_parameters.m_instance_to_world.m_Matrix.col[3])[2];
	AP_F4(position.m_Vector)[3] = 0.0f;
	MAq orientation = MAq::construct(create_parameters.m_instance_to_world);
	OBobject *physics_object;
	phObjectCreate(g_physics_engine, create_parameters.m_collision_model, &position, &orientation, &physics_object);
	if (physics_object == nullptr) {
		return false;
	}
	MAv3 velocity;
	AP_F4(velocity.m_Vector)[0] = 0.0f + AP_F4(create_parameters.m_linear_velocity.m_Vector)[0];
	AP_F4(velocity.m_Vector)[1] = 0.0f + AP_F4(create_parameters.m_linear_velocity.m_Vector)[1];
	AP_F4(velocity.m_Vector)[2] = 0.0f + AP_F4(create_parameters.m_linear_velocity.m_Vector)[2];
	AP_F4(velocity.m_Vector)[3] = 0.0f;
	MAv3 ang_vel;
	AP_F4(ang_vel.m_Vector)[0] = 0.0f + AP_F4(create_parameters.m_angular_velocity.m_Vector)[0];
	AP_F4(ang_vel.m_Vector)[1] = 0.0f + AP_F4(create_parameters.m_angular_velocity.m_Vector)[1];
	AP_F4(ang_vel.m_Vector)[2] = 0.0f + AP_F4(create_parameters.m_angular_velocity.m_Vector)[2];
	AP_F4(ang_vel.m_Vector)[3] = 0.0f;
	MAv3 mom_of_inertia;
	AP_F4(mom_of_inertia.m_Vector)[0] = 0.0f + AP_F4(create_parameters.m_moments_of_inertia.m_Vector)[0];
	AP_F4(mom_of_inertia.m_Vector)[1] = 0.0f + AP_F4(create_parameters.m_moments_of_inertia.m_Vector)[1];
	AP_F4(mom_of_inertia.m_Vector)[2] = 0.0f + AP_F4(create_parameters.m_moments_of_inertia.m_Vector)[2];
	AP_F4(mom_of_inertia.m_Vector)[3] = 0.0f;
	phObjectMassSet(physics_object, create_parameters.m_mass);
	phObjectMassTensorSet(physics_object, &mom_of_inertia);
	phObjectVelocitySet(physics_object, &velocity);
	phObjectAngularVelocitySet(physics_object, &ang_vel);
	phObjectCollisionGroupSet((PHbaseObj *)physics_object, create_parameters.m_expensive_collision ? 6 : 3);
	SCreatePhysical1 create;
	create.m_graphics_to_physics = create_parameters.m_graphics_to_physics;
	create.m_model_handle = create_parameters.m_model_handle;
	create.m_pre_collision_callbacks = create_parameters.m_pre_collision_callbacks;
	create.m_region_id = create_parameters.m_region_id;
	create.m_physics_object = (PHobject *)physics_object;
	create.m_prop_overrides = create_parameters.m_prop_overrides;
	return Create(create);
}

// 0x27ee80 fragment::Physical::Create
bool fragment__Physical::Create(struct SCreatePhysical3 &create_parameters) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv3 ms_pos;
	// struct MAv3 ms_axis;
	// struct MAv3 ms_zero;
	// struct MAv3 ws_pos;
	// struct MAv3 ws_axis;
	// struct MAv3 ws_zero;
	if (!Create(create_parameters.m_base)) {
		return false;
	}
	if (phObjectMakeMulti((OBobject *)m_physics_object, &m_multi_object) != 2) {
		return false;
	}
	MAv3 ms_pos;
	AP_F4(ms_pos.m_Vector)[0] = 0.0f + AP_F4(create_parameters.m_ms_position.m_Vector)[0];
	AP_F4(ms_pos.m_Vector)[1] = 0.0f + AP_F4(create_parameters.m_ms_position.m_Vector)[1];
	AP_F4(ms_pos.m_Vector)[2] = 0.0f + AP_F4(create_parameters.m_ms_position.m_Vector)[2];
	AP_F4(ms_pos.m_Vector)[3] = 0.0f;
	MAv3 ms_axis;
	AP_F4(ms_axis.m_Vector)[0] = 0.0f + AP_F4(create_parameters.m_ms_axis.m_Vector)[0];
	AP_F4(ms_axis.m_Vector)[1] = 0.0f + AP_F4(create_parameters.m_ms_axis.m_Vector)[1];
	AP_F4(ms_axis.m_Vector)[2] = 0.0f + AP_F4(create_parameters.m_ms_axis.m_Vector)[2];
	AP_F4(ms_axis.m_Vector)[3] = 0.0f;
	MAv3 ms_zero;
	AP_F4(ms_zero.m_Vector)[0] = 0.0f + AP_F4(create_parameters.m_ms_zero.m_Vector)[0];
	AP_F4(ms_zero.m_Vector)[1] = 0.0f + AP_F4(create_parameters.m_ms_zero.m_Vector)[1];
	AP_F4(ms_zero.m_Vector)[2] = 0.0f + AP_F4(create_parameters.m_ms_zero.m_Vector)[2];
	AP_F4(ms_zero.m_Vector)[3] = 0.0f;
	MAv3 ws_pos;
	AP_F4(ws_pos.m_Vector)[0] = 0.0f + AP_F4(create_parameters.m_ws_position.m_Vector)[0];
	AP_F4(ws_pos.m_Vector)[1] = 0.0f + AP_F4(create_parameters.m_ws_position.m_Vector)[1];
	AP_F4(ws_pos.m_Vector)[2] = 0.0f + AP_F4(create_parameters.m_ws_position.m_Vector)[2];
	AP_F4(ws_pos.m_Vector)[3] = 0.0f;
	MAv3 ws_axis;
	AP_F4(ws_axis.m_Vector)[0] = 0.0f + AP_F4(create_parameters.m_ws_axis.m_Vector)[0];
	AP_F4(ws_axis.m_Vector)[1] = 0.0f + AP_F4(create_parameters.m_ws_axis.m_Vector)[1];
	AP_F4(ws_axis.m_Vector)[2] = 0.0f + AP_F4(create_parameters.m_ws_axis.m_Vector)[2];
	AP_F4(ws_axis.m_Vector)[3] = 0.0f;
	MAv3 ws_zero;
	AP_F4(ws_zero.m_Vector)[0] = 0.0f + AP_F4(create_parameters.m_ws_zero.m_Vector)[0];
	AP_F4(ws_zero.m_Vector)[1] = 0.0f + AP_F4(create_parameters.m_ws_zero.m_Vector)[1];
	AP_F4(ws_zero.m_Vector)[2] = 0.0f + AP_F4(create_parameters.m_ws_zero.m_Vector)[2];
	AP_F4(ws_zero.m_Vector)[3] = 0.0f;
	phMultiFixToWorld(m_multi_object, &ms_pos, &ms_axis, &ms_zero, &ws_pos, &ws_axis, &ws_zero, create_parameters.m_joint_type);
	phObjectSetLowLimit((OBobject *)m_physics_object, create_parameters.m_lower_limit);
	phObjectSetHighLimit((OBobject *)m_physics_object, create_parameters.m_upper_limit);
	phObjectSetJointPos((OBobject *)m_physics_object, create_parameters.m_initial_joint_position);
	phObjectSetSpring((OBobject *)m_physics_object, create_parameters.m_spring_constant);
	phObjectSetDamping((OBobject *)m_physics_object, create_parameters.m_damping_constant);
	phObjectSetLimitRestitution((OBobject *)m_physics_object, create_parameters.m_limit_restitution);
	return true;
}

// 0x27efb8 fragment::Physical::Draw
void fragment__Physical::Draw(struct SDrawHelper &draw_helper, float step_fraction) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 inst_to_world;
	// ELodType lod;
	// MAreal dist;
	// MAreal bounding_radius;
	// ELodType &lod;
	// MAreal &nearest_distance;
	// struct SLitStaticInstance instance;
	// uint128_t t2;
	// uint128_t t1;
	MAm4 &target = *reinterpret_cast<MAm4 *>(phObjectTransform((PHbaseObj *)m_physics_object));
	MAm4 blend = maSimpleBlend(m_prev_instance_to_world, target, step_fraction);
	MAm4 inst_to_world = blend * m_graphics_to_physics;
	MAreal bounding_radius = m_bounding_radius;
	MAreal draw_distance = SDrawHelper::GetCutoffDistance(bounding_radius);
	MAv4 cr_position;
	for (int i = 0; i < 4; i++) {
		AP_F4(cr_position.m_Vector)[i] = AP_F4(inst_to_world.m_Matrix.col[3])[i] - AP_F4(draw_helper.m_camera_to_world.m_Matrix.col[3])[i];
	}
	ELodType lod;
	MAreal dist;
	m_visible = draw_helper.IsInFrustumCamRel(cr_position, bounding_radius, draw_distance, lod, dist);
	if (!m_visible) {
		return;
	}
	SLitStaticInstance instance;
	instance.hModel = m_model_handle;
	for (int c = 0; c < 4; c++) {
		instance.mtxWorldTransform.m_Matrix.col[c] = inst_to_world.m_Matrix.col[c];
	}
	AP_F4(instance.colour.m_Vector)[0] = 1.0f;
	AP_F4(instance.colour.m_Vector)[1] = 1.0f;
	AP_F4(instance.colour.m_Vector)[2] = 1.0f;
	AP_F4(instance.colour.m_Vector)[3] = 0.0f;
	instance.fAlpha = 1.0f;
	instance.eLOD = (ELodType)0x1c;
	instance.roomMask = 0xffffffff;
	instance.whichSubstance = 0;
	instance.distanceFromCamera = 0.0f;
	MAv4 wherePos;
	wherePos.m_Vector = inst_to_world.m_Matrix.col[3];
	((LightingEnvironment *)_7hamster_g_aSingletons[0x5c])->Illuminate(wherePos, instance);
	draw_helper.m_viewport.m_pPointer->AddStaticInstance(&instance);
}

// 0x27f178 fragment::Physical::Physical
fragment__Physical::fragment__Physical() {
                    /* end of inlined section */
  this->m_physics_object = nullptr;
  (this->m_model_handle).handle_m = 0xcccccccc;
  this->m_multi_object = nullptr;
  (this->m_prop_overrides).m_overrides = '\0';
  (this->m_effects).m_size = 0;
}

// 0x27f1a0 fragment::Physical::~Physical
fragment__Physical::~fragment__Physical() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
  size_t sVar1;
  int iVar2;
  
  sVar1 = (this->m_effects).m_size;
  if (sVar1 != 0) {
    for (iVar2 = sVar1 - 2; iVar2 != -1; iVar2 = iVar2 + -1) {
    }
  }
  return;
}

// 0x27f208 fragment::Physical::Delete
void fragment__Physical::Delete() {
	if (m_multi_object != nullptr) {
		phMultiKill((OBmulti *)m_multi_object);
		m_physics_object = nullptr;
	} else {
		if (m_physics_object != nullptr) {
			phObjectKill((PHbaseObj *)m_physics_object);
		}
		m_physics_object = nullptr;
	}
	m_multi_object = nullptr;
	ParticleEffectData__DeletedParticleEffects_fuz__fixed_vector_ParticleEffectData__EffectRef__2__ri__fuz_container_failure_policy___(m_effects);
}

// 0x27f268 fragment::Physical::Step
void fragment__Physical::Step() {
	memcpy(&m_prev_instance_to_world, phObjectTransform((PHbaseObj *)m_physics_object), sizeof(MAm4));
	MAm4 product = m_prev_instance_to_world * m_graphics_to_physics;
	ParticleEffectData__UpdateParticleEffects_fuz__fixed_vector_ParticleEffectData__EffectRef__2__ri__fuz_container_failure_policy___(m_effects, product);
}

// 0x27f2d8 fragment::Physical::CalculateStepFraction
float fragment__Physical::CalculateStepFraction(uint32_t step_count, float step_fraction) {
	// locals in the PS2 build (incl. inlined callees):
	// float steps;
  return ((float)(step_count & 3) + step_fraction) / ((float)(step_count & 3) + 1.0f);
}

// 0x3b98b0 FragmentCBHandler::~FragmentCBHandler
FragmentCBHandler::~FragmentCBHandler() {


  return;
}

// 0x3b98e8 FragmentCBHandler::HandleObject
struct CAutoPtr_IPostCollisionCallBack_int_ FragmentCBHandler::HandleObject() {
  IPostCollisionCallBack *ppIVar1;
  
  ppIVar1 = this;
  if (this == (FragmentCBHandler *)0x0) {
    ppIVar1 = (IPostCollisionCallBack *)0x0;
  }
  return CAutoPtr_IPostCollisionCallBack_int_{(decltype(CAutoPtr_IPostCollisionCallBack_int_::m_pPointer))((IPostCollisionCallBack *)ppIVar1)};
}

// 0x3b98f8 FragmentCBHandler::PostCollisionCallBack
void FragmentCBHandler::PostCollisionCallBack(PHbaseObj *unused0, PHbaseObj *unused1, struct sPHcollisionFrameInfo *unused2, struct MAv3 *unused3) {
  return;
}

