// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Simulation/Prop/RuntimeProp.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Prop/RuntimeProp.cpp
#include "dpl.h"
#include "vu0_math.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

static PI_MODEL_HANDLE prop_model_handle(const SPropData *prop) {
	uint32_t h = prop->m_unsmashed_model_handle.handle_m;
	PI_MODEL_HANDLE r;
	r.handle_m = ((h >> 10) << 16) | (h & 0x3ff);
	return r;
}

// 0x27b380 prop::RuntimeProp::RuntimeProp
prop__RuntimeProp::prop__RuntimeProp() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 result;
	// uint128_t t2;
	// uint128_t t1;
  
  this->m_prev = (link_prop__RuntimeProp_ri__chain__impl__DefaultGroupId_ *)this;
  AP_SET4((this->m_prop_to_world).m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
  AP_SET4((this->m_prop_to_world).m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
  AP_SET4((this->m_prop_to_world).m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
  AP_SET4((this->m_prop_to_world).m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
  AP_SET4((this->m_prev_prop_to_world).m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
  AP_SET4((this->m_prev_prop_to_world).m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
  AP_SET4((this->m_prev_prop_to_world).m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
  AP_SET4((this->m_prev_prop_to_world).m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
  this->m_next = (link_prop__RuntimeProp_ri__chain__impl__DefaultGroupId_ *)this;
  AP_SET4((this->m_update_prop_to_world).m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
  AP_SET4((this->m_update_prop_to_world).m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
  AP_SET4((this->m_update_prop_to_world).m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
  AP_SET4((this->m_update_prop_to_world).m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
  AP_SET4((this->m_ang_velocity).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
  this->m_bounding_radius = 0.0f;
  (this->m_region_id).xz = 0xffffffff;
  AP_SET4((this->m_velocity).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
  (this->m_prop_data).m_overrides.m_overrides = '\0';
  this->m_callback = nullptr;
  this->m_user_data = 0;
  this->m_physics_object = nullptr;
  (this->m_effects).m_size = 0;
  this->m_state = '\0';
  this->m_steps_since_last_update = 0;
  this->m_issue_number = 0;
}

// 0x27b490 prop::RuntimeProp::Create
struct Handle prop__RuntimeProp::Create(MAm4ref prop_to_world, struct CreationData &creation_data, struct prop__CPropData &prop_data, PHobject *physics_object) {
	// locals in the PS2 build (incl. inlined callees):
	// unsigned int nContainerID;
	// unsigned int nId;
	// struct prop__RuntimeProp *runtime_prop;
	// uint32_t issue_number;
	m_prop_to_world = prop_to_world;
	m_prev_prop_to_world = prop_to_world;
	m_update_prop_to_world = prop_to_world;
	m_velocity = creation_data.m_velocity;
	m_ang_velocity = creation_data.m_ang_velocity;
	m_state = (creation_data.m_creation_flags & 1) ? 3 : 1;
	m_physics_object = physics_object;
	m_region_id = creation_data.m_region_id;
	m_bounding_radius = SDrawHelper::GetBoundingRadius(prop_model_handle(prop_data.m_prop));
	m_draw_distance = -1.0f;
	m_steps_since_last_update = 1;
	m_prop_data = prop_data;
	ModifyOverrides(creation_data.m_overrides);
	m_callback = creation_data.m_callback_receiver;
	m_user_data = creation_data.m_user_data;
	PI_MODEL_HANDLE model = prop_model_handle(m_prop_data.m_prop);
	MAm4 product = m_prop_to_world * m_prop_data.m_prop->m_model_to_inertial_frame;
	ParticleEffectData__CreateParticleEffects_fuz__fixed_vector_ParticleEffectData__EffectRef__2__ri__fuz_container_failure_policy___(model, product, 1, m_effects);
	if (m_callback != nullptr) {
		Handle handle;
		handle.m_runtime_prop = this;
		handle.m_issue_number = m_issue_number;
		m_callback->OnRuntimePropCreate(handle, m_user_data);
	}
	Handle result;
	result.m_runtime_prop = this;
	result.m_issue_number = m_issue_number;
	return result;
}

// 0x27b688 prop::RuntimeProp::UpdatePosition
void prop__RuntimeProp::UpdatePosition(MAm4ref prop_to_world) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv3 position;
	// struct MAq orientation;
	m_update_prop_to_world = prop_to_world;
	m_prop_to_world = prop_to_world;
	if (m_physics_object != nullptr) {
		MAv3 position;
		// vadd vf0+ (asm 0x27b6f0)
		AP_F4(position.m_Vector)[0] = vu0_add(0.0f, AP_F4(prop_to_world.m_Matrix.col[3])[0]);
		AP_F4(position.m_Vector)[1] = vu0_add(0.0f, AP_F4(prop_to_world.m_Matrix.col[3])[1]);
		AP_F4(position.m_Vector)[2] = vu0_add(0.0f, AP_F4(prop_to_world.m_Matrix.col[3])[2]);
		AP_F4(position.m_Vector)[3] = 0.0f;
		MAq orientation = MAq::construct(m_prop_to_world);
		phObjectPositionAndOrientationSet((PHbaseObj *)m_physics_object, &position, &orientation);
	}
	MAm4 product = m_prop_to_world * m_prop_data.m_prop->m_model_to_inertial_frame;
	ParticleEffectData__UpdateParticleEffects_fuz__fixed_vector_ParticleEffectData__EffectRef__2__ri__fuz_container_failure_policy___(m_effects, product);
}

// 0x27b768 prop::RuntimeProp::UpdateVelocity
void prop__RuntimeProp::UpdateVelocity(struct MAv4 velocity, struct MAv4 ang_velocity) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv3 velocity;
	// struct MAv3 ang_velocity;
	// MAreal dummy;
  OBobject *physics_object;
  MAv3 MStack_40;
  MAv3 MStack_30;
  
  *&(this->m_velocity).m_Vector = velocity.m_Vector;
  physics_object = this->m_physics_object;
  *&(this->m_ang_velocity).m_Vector = ang_velocity.m_Vector;
  if (physics_object != nullptr) {
    AP_SET3(MStack_40.m_Vector, AP_F4(velocity.m_Vector)[0] * 120.0f + 0.0f, AP_F4(velocity.m_Vector)[1] * 120.0f + 0.0f, AP_F4(velocity.m_Vector)[2] * 120.0f + 0.0f);
    AP_SET3(MStack_30.m_Vector, AP_F4(ang_velocity.m_Vector)[0] * 120.0f + 0.0f, AP_F4(ang_velocity.m_Vector)[1] * 120.0f + 0.0f, AP_F4(ang_velocity.m_Vector)[2] * 120.0f + 0.0f);
    AP_F4(MStack_40.m_Vector)[3] = 0.0f;
    AP_F4(MStack_30.m_Vector)[3] = 0.0f;
    phObjectVelocitySet(physics_object,&MStack_40);
    phObjectAngularVelocitySet(this->m_physics_object,&MStack_30);
  }
  return;
}

// 0x27b800 prop::RuntimeProp::ModifyOverrides
void prop__RuntimeProp::ModifyOverrides(struct Overrides &overrides) {
	// locals in the PS2 build (incl. inlined callees):
	// struct prop__RuntimeProp *runtime_prop;
	// uint32_t issue_number;
	UpdatePosition(GetPropToWorld());
	m_steps_since_last_update = 0;
	m_prop_data.SetOverrides(overrides);
	uint8_t flags = *m_prop_data.m_flags;
	if (m_physics_object != nullptr) {
		if (flags & 1) {
			if (flags & 0x20) {
				phObjectMakeBallistic((OBobject *)m_physics_object);
			} else {
				phObjectMakeStatic((OBobject *)m_physics_object);
			}
			phObjectCollisionGroupSet((PHbaseObj *)m_physics_object, 6);
			unsigned int lineCheck = phObjectGetLineCheck((PHbaseObj *)m_physics_object);
			phObjectSetLineCheck((PHbaseObj *)m_physics_object, lineCheck ^ 0x40);
			phObjectPreCollisionCallBackDataSet((PHbaseObj *)m_physics_object, this);
		} else {
			phObjectMakeAnimated((OBobject *)m_physics_object);
			phObjectCollisionGroupSet((PHbaseObj *)m_physics_object, 0);
			phObjectSetLineCheck((PHbaseObj *)m_physics_object, 0x1ff);
			phObjectPreCollisionCallBackDataSet((PHbaseObj *)m_physics_object, 0);
		}
		phObjectMassSet((OBobject *)m_physics_object, *m_prop_data.m_mass);
	}
	if (m_callback != nullptr) {
		Handle handle;
		handle.m_runtime_prop = this;
		handle.m_issue_number = m_issue_number;
		m_callback->OnRuntimePropBehaviourChange(handle, overrides, m_user_data);
	}
}

// 0x27b938 prop::RuntimeProp::Step
void prop__RuntimeProp::Step(MAv2ref spool_centre, float spool_radiusSq) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv2 dist;
	// struct MAv2 result;
	uint32_t steps = m_steps_since_last_update;
	m_prev_prop_to_world = m_prop_to_world;
	m_steps_since_last_update = steps + 1;
	if ((m_state & 1) != 0) {
		uint8_t flags = *m_prop_data.m_flags;
		if ((flags & 0x20) != 0) {
			if ((flags & 1) != 0) {
				StepSmashable();
			} else {
				StepNonSmashable();
			}
			MAm4 product = m_prop_to_world * m_prop_data.m_prop->m_model_to_inertial_frame;
			ParticleEffectData__UpdateParticleEffects_fuz__fixed_vector_ParticleEffectData__EffectRef__2__ri__fuz_container_failure_policy___(m_effects, product);
		}
	}
	float dx = AP_F4(m_prop_to_world.m_Matrix.col[3])[0] - ((float *)&spool_centre.m_Vector)[0];
	float dy = AP_F4(m_prop_to_world.m_Matrix.col[3])[2] - ((float *)&spool_centre.m_Vector)[1];
	float distSq = dx * dx + dy * dy;
	float limit = spool_radiusSq * ((m_state & 1) ? 1.05f : 0.95f);
	bool inside = distSq < limit;
	if (inside != ((m_state & 1) != 0)) {
		if (inside) {
			EnterResidentArea();
		} else {
			LeaveResidentArea();
		}
	}
}

// 0x27bac0 prop::RuntimeProp::StepNonSmashable
void prop__RuntimeProp::StepNonSmashable() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 rotation;
	// struct MAm4 ang_vel_cpm;
	// struct MAm4 result;
	// uint128_t t2;
	// uint128_t t1;
	// struct MAv3 position;
	// struct MAq orientation;
	// struct MAv3 velocity;
	// struct MAv3 ang_velocity;
	// MAreal dummy;
	float ax = AP_F4(m_ang_velocity.m_Vector)[0];
	float ay = AP_F4(m_ang_velocity.m_Vector)[1];
	float az = AP_F4(m_ang_velocity.m_Vector)[2];
	for (int i = 0; i < 4; i++) {
		AP_F4(m_prop_to_world.m_Matrix.col[3])[i] = AP_F4(m_prop_to_world.m_Matrix.col[3])[i] + AP_F4(m_velocity.m_Vector)[i];
	}
	MAm4 rotation;
	rotation.m_Matrix.col[0] = m_prop_to_world.m_Matrix.col[0];
	rotation.m_Matrix.col[1] = m_prop_to_world.m_Matrix.col[1];
	rotation.m_Matrix.col[2] = m_prop_to_world.m_Matrix.col[2];
	for (int i = 0; i < 4; i++) {
		AP_F4(rotation.m_Matrix.col[3])[i] = 0.0f;
	}
	MAm4 ang_vel_cpm;
	AP_SET4(ang_vel_cpm.m_Matrix.col[0], 0.0f, az, -ay, 0.0f);
	AP_SET4(ang_vel_cpm.m_Matrix.col[1], -az, 0.0f, ax, 0.0f);
	AP_SET4(ang_vel_cpm.m_Matrix.col[2], ay, -ax, 0.0f, 0.0f);
	AP_SET4(ang_vel_cpm.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 0.0f);
	MAm4 delta = ang_vel_cpm * rotation;
	MAm4 result = m_prop_to_world;
	result += delta;
	m_prop_to_world = result;
	if (m_physics_object != nullptr) {
		MAv3 position;
		// vadd vf0+ (asm 0x27bc18)
		AP_F4(position.m_Vector)[0] = vu0_add(0.0f, AP_F4(result.m_Matrix.col[3])[0]);
		AP_F4(position.m_Vector)[1] = vu0_add(0.0f, AP_F4(result.m_Matrix.col[3])[1]);
		AP_F4(position.m_Vector)[2] = vu0_add(0.0f, AP_F4(result.m_Matrix.col[3])[2]);
		AP_F4(position.m_Vector)[3] = 0.0f;
		MAq orientation = MAq::construct(m_prop_to_world);
		MAv3 velocity;
		MAv3 ang_velocity;
		for (int i = 0; i < 3; i++) {
			// vadd vf0+ (asm 0x27bc64, 0x27bc68)
			AP_F4(velocity.m_Vector)[i] = vu0_add(0.0f, AP_F4(m_velocity.m_Vector)[i] * 120.0f);
			AP_F4(ang_velocity.m_Vector)[i] = vu0_add(0.0f, AP_F4(m_ang_velocity.m_Vector)[i] * 120.0f);
		}
		AP_F4(velocity.m_Vector)[3] = 0.0f;
		AP_F4(ang_velocity.m_Vector)[3] = 0.0f;
		phObjectPositionAndOrientationSet((PHbaseObj *)m_physics_object, &position, &orientation);
		phObjectVelocitySet(m_physics_object, &velocity);
		phObjectAngularVelocitySet(m_physics_object, &ang_velocity);
	}
}

// 0x27bcc8 prop::RuntimeProp::EnterResidentArea
void prop__RuntimeProp::EnterResidentArea() {
	// locals in the PS2 build (incl. inlined callees):
	// struct prop__ICallbackReceiver *callback;
	// MAreal dummy;
	if (m_prop_data.m_prop->m_unsmashed_physics_model_index != 0xffff) {
		SPhysicsObjectData data = m_prop_data.GetPhysicsObjectData();
		MAv4 vel;
		MAv4 ang_vel;
		for (int i = 0; i < 4; i++) {
			AP_F4(vel.m_Vector)[i] = AP_F4(m_velocity.m_Vector)[i] * 120.0f;
			AP_F4(ang_vel.m_Vector)[i] = AP_F4(m_ang_velocity.m_Vector)[i] * 120.0f;
		}
		PHobject *obj = prop__CreatePhysicsObject(data, m_prop_to_world, vel, ang_vel);
		prop__ICallbackReceiver *callback = m_callback;
		m_callback = nullptr;
		m_physics_object = obj;
		ModifyOverrides(m_prop_data.m_overrides);
		m_callback = callback;
		phObjectCollisionGroupSet((PHbaseObj *)m_physics_object, m_collision_group);
	}
	m_state = m_state | 1;
}

// 0x27bd80 prop::RuntimeProp::Draw
void prop__RuntimeProp::Draw(struct SDrawHelper &draw_helper) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 inst_to_world;
	// ELodType lod;
	// MAreal nearest_distance;
	// MAreal bounding_radius;
	// MAreal draw_distance;
	// ELodType &lod;
	// MAreal &nearest_distance;
	// struct SLitStaticInstance instance;
	// uint128_t t2;
	// uint128_t t1;
	// unsigned int nContainerID;
	// unsigned int nId;
	MAm4 inst_to_world = maSimpleBlend(m_prev_prop_to_world, m_prop_to_world, ((CGameTime *)_7hamster_g_aSingletons[0x25])->m_fStepFraction);
	if (m_prop_data.m_prop->m_unsmashed_physics_model_index != 0xffff) {
		inst_to_world = inst_to_world * m_prop_data.m_prop->m_model_to_inertial_frame;
	}
	MAreal bounding_radius = m_bounding_radius;
	MAreal draw_distance = m_draw_distance;
	if (draw_distance < 0.0f) {
		draw_distance = SDrawHelper::GetCutoffDistance(bounding_radius);
	}
	MAv4 cr_position;
	for (int i = 0; i < 4; i++) {
		AP_F4(cr_position.m_Vector)[i] = AP_F4(inst_to_world.m_Matrix.col[3])[i] - AP_F4(draw_helper.m_camera_to_world.m_Matrix.col[3])[i];
	}
	ELodType lod;
	MAreal nearest_distance;
	if (!draw_helper.IsInFrustumCamRel(cr_position, bounding_radius, draw_distance, lod, nearest_distance)) {
		return;
	}
	SLitStaticInstance instance;
	for (int c = 0; c < 4; c++) {
		instance.mtxWorldTransform.m_Matrix.col[c] = inst_to_world.m_Matrix.col[c];
	}
	AP_F4(instance.colour.m_Vector)[0] = 1.0f;
	AP_F4(instance.colour.m_Vector)[1] = 1.0f;
	AP_F4(instance.colour.m_Vector)[2] = 1.0f;
	AP_F4(instance.colour.m_Vector)[3] = 0.0f;
	instance.whichSubstance = 0;
	instance.hModel = prop_model_handle(m_prop_data.m_prop);
	instance.roomMask = 0xffffffff;
	instance.distanceFromCamera = 0.0f;
	instance.eLOD = lod;
	instance.fAlpha = 1.0f;
	MAv4 wherePos;
	wherePos.m_Vector = inst_to_world.m_Matrix.col[3];
	((LightingEnvironment *)_7hamster_g_aSingletons[0x5c])->Illuminate(wherePos, instance);
	draw_helper.m_viewport.m_pPointer->AddStaticInstance(&instance);
}

// 0x27bf50 prop::RuntimeProp::SetDrawDistance
void prop__RuntimeProp::SetDrawDistance(MAreal draw_distance) {
                    /* end of inlined section */
  this->m_draw_distance = draw_distance;
  return;
}

// 0x27bf58 prop::RuntimeProp::Clear
void prop__RuntimeProp::Clear(bool call_callback) {
	// locals in the PS2 build (incl. inlined callees):
	// struct prop__RuntimeProp *runtime_prop;
	// uint32_t issue_number;
	// size_t size;
	if (m_callback != nullptr && call_callback) {
		Handle handle;
		handle.m_runtime_prop = this;
		handle.m_issue_number = m_issue_number;
		m_callback->OnRuntimePropDelete(handle, m_user_data);
	}
	m_callback = nullptr;
	ParticleEffectData__DeletedParticleEffects_fuz__fixed_vector_ParticleEffectData__EffectRef__2__ri__fuz_container_failure_policy___(m_effects);
	m_effects.m_size = 0;
	DeletePhysicsObject();
	m_issue_number = m_issue_number + 1;
}

// 0x27c020 prop::RuntimeProp::StepSmashable
void prop__RuntimeProp::StepSmashable() {
  float *pfVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  
  if (this->m_physics_object != nullptr) {
    pfVar1 = (float *)phObjectTransform((PHbaseObj *)this->m_physics_object);
    fVar2 = pfVar1[1];
    fVar3 = pfVar1[2];
    fVar4 = pfVar1[3];
    AP_SET4((this->m_prop_to_world).m_Matrix.col[0], *pfVar1, fVar2, fVar3, fVar4);
    fVar2 = pfVar1[5];
    fVar3 = pfVar1[6];
    fVar4 = pfVar1[7];
    AP_SET4((this->m_prop_to_world).m_Matrix.col[1], pfVar1[4], fVar2, fVar3, fVar4);
    fVar2 = pfVar1[9];
    fVar3 = pfVar1[10];
    fVar4 = pfVar1[0xb];
    AP_SET4((this->m_prop_to_world).m_Matrix.col[2], pfVar1[8], fVar2, fVar3, fVar4);
    fVar2 = pfVar1[0xd];
    fVar3 = pfVar1[0xe];
    fVar4 = pfVar1[0xf];
    AP_SET4((this->m_prop_to_world).m_Matrix.col[3], pfVar1[0xc], fVar2, fVar3, fVar4);
  }
  return;
}

// 0x27c078 prop::RuntimeProp::DeletePhysicsObject
void prop__RuntimeProp::DeletePhysicsObject() {
  uint8_t phObjectCollisionGroupGet2;
  
  if (this->m_physics_object != nullptr) {
    phObjectCollisionGroupGet2 = phObjectCollisionGroupGet((PHbaseObj *)this->m_physics_object);
    this->m_collision_group = phObjectCollisionGroupGet2;
    phObjectKill((PHbaseObj *)this->m_physics_object);
    this->m_physics_object = nullptr;
  }
  return;
}

// 0x27c0c0 prop::RuntimeProp::LeaveResidentArea
void prop__RuntimeProp::LeaveResidentArea() {
  uint8_t phObjectCollisionGroupGet2;
  byte bVar2;
  
  if (this->m_physics_object == nullptr) {
    bVar2 = this->m_state;
  }
  else {
    phObjectCollisionGroupGet2 = phObjectCollisionGroupGet((PHbaseObj *)this->m_physics_object);
    this->m_collision_group = phObjectCollisionGroupGet2;
    phObjectKill((PHbaseObj *)this->m_physics_object);
    this->m_physics_object = nullptr;
    bVar2 = this->m_state;
  }
  this->m_state = bVar2 & 0xfe;
  return;
}

// 0x27c110 prop::RuntimeProp::GetPropToWorld
MAm4ref prop__RuntimeProp::GetPropToWorld() {
  MAm4 *pMVar1;
  
  pMVar1 = &this->m_prop_to_world;
  if (this->m_physics_object != (PHobject *)0x0) {
    pMVar1 = (MAm4 *)phObjectTransform((PHbaseObj *)this->m_physics_object);
  }
  return *(pMVar1);
}

