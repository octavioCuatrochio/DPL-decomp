// STATUS: PORTED untested: 0x278c88(SmashRuntimeProp: PS2 crashes on null handles) 0x279178(SmashDestroy: PS2 crashes on null prop data) fails: 0x278160(garbage m_size past capacity) 0x2797e0/0x2799a8/0x279f98/0x27aea0(phGetModel typed int in dpl.h: tester replays a pointer, int truncates it) 0x27ab00/0x27b148/0x27b1f0/0x27b248(Handle pointer into the middle of a struct) | untested 0x278c88/0x279178 asm-reviewed line by line 2026-12-12
// bucket: broken   PS2 file: Projects/Driver4/Simulation/Prop/PropManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Prop/PropManager.cpp
#include "dpl.h"
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <cmath>

// VU0 quaternion product as SmashBreakDislodge computes it (asm 0x279d34..0x279da4)
static void HAQuatMul(float out[4], const float a[4], const float b[4]) {
	float dot = (a[0] * b[0] + a[1] * b[1]) + a[2] * b[2];
	float cx = a[1] * b[2] - b[1] * a[2];
	float cy = a[2] * b[0] - b[2] * a[0];
	float cz = a[0] * b[1] - b[0] * a[1];
	out[0] = (b[0] * a[3] + a[0] * b[3]) + cx;
	out[1] = (b[1] * a[3] + a[1] * b[3]) + cy;
	out[2] = (b[2] * a[3] + a[2] * b[3]) + cz;
	out[3] = a[3] * b[3] - dot;
}

// prop::CPropData construction + PropManager::FindPropData, as inlined by the PS2 compiler
static bool HAFindPropData(PI_MODEL_HANDLE model_handle, struct prop__CPropData &prop_data) {
	memset(&prop_data, 0, sizeof(prop_data));
	prop_data.m_overrides.m_overrides = 0;
	PropDataManager *mgr = (PropDataManager *)_7hamster_g_aSingletons[0x39];
	CAutoPtr_PropDataModule_int_ *iter = &mgr->m_module.m_array[0];
	CAutoPtr_PropDataModule_int_ *end = iter + mgr->m_module.m_size;
	uint32_t nContainerID = model_handle.handle_m >> 16;
	for (; iter != end; ++iter) {
		PropDataModule *module = iter->m_pPointer;
		if (module->m_header != nullptr && module->m_header->m_container_id == nContainerID) {
			return module->GetPropData(model_handle, prop_data);
		}
	}
	return false;
}

// model handle of a static instance: PI_HANDLE (high half of m_position_y) -> PI_MODEL_HANDLE
static PI_MODEL_HANDLE HAInstanceModelHandle(struct static_inst__Instance *inst) {
	uint32_t h = inst->m_position_y >> 16;   // lhu 0xa
	PI_MODEL_HANDLE handle;
	handle.handle_m = ((h >> 10) << 16) | (h & 0x3ff);
	return handle;
}

static void HAInstanceToWorld(struct MAm4 &out, struct static_inst__Instance *inst) {
	if ((int32_t)inst->m_position_x < 0) {
		out = inst->GetRotationOnlyTransform();
	} else {
		memcpy(&out.m_Matrix.col, phInstanceTransform(inst), sizeof(out.m_Matrix.col));
	}
}

// DataObservee<33> notification with a {type, smash data} event (inlined loop)
static void HANotifyObservers(PropManager *pm, int type, void *data) {
	struct {
		int type;
		void *data;
	} event = {type, data};
	SObserverData *it = &pm->m_observers.m_array[0];
	SObserverData *end = it + pm->m_observers.m_size;
	for (; it != end; ++it) {
		it->m_observer.m_pPointer->OnDataEvent(&event, it->m_user_data);
	}
}

static void HAExplosion(struct MAm4 &inst_to_world) {
	struct MAv3 position;
	memcpy(&position.m_Vector, &inst_to_world.m_Matrix.col[3], sizeof(position.m_Vector));
	((Ckillkillkill *)(_7hamster_g_aSingletons[0x6b]))->Explosion(position, 2.0f, BITCAST(float, 0x41080000u), (EWeapons)6, (tCSfxExplosionType)2, CAutoPtr_const_IVehicle_int_{nullptr});
}

// 0x277820 PropManager::PropManager
PropManager::PropManager() {
	// locals in the PS2 build (incl. inlined callees):
	// struct prop__RuntimeProp *p;
	// struct link_prop__RuntimeProp_ri__chain__impl__DefaultGroupId_ &what;
	// m_runtime_props[50] are default-constructed by the compiler (the PS2 loop at 0x277870)
	DamageValue *last = &m_bullet_damage.m_values[7];
	m_bullet_damage.m_end = last;
	m_bullet_damage.m_buffer_end = &m_bullet_damage.m_values[8];
	m_observers.m_size = 0;
	m_bullet_damage.m_begin = last;
	link_prop__RuntimeProp_ri__chain__impl__DefaultGroupId_ *freeHead = &m_free_runtime_props;
	m_used_runtime_props.m_next = &m_used_runtime_props;
	m_free_runtime_props.m_prev = freeHead;
	m_free_runtime_props.m_next = freeHead;
	m_used_runtime_props.m_prev = &m_used_runtime_props;
	for (int i = 0; i < 50; ++i) {
		void_ri__chain__insert_prop__RuntimeProp__ri__chain__impl__DefaultGroupId_(*freeHead, m_runtime_props[i]);
	}
}

// 0x2778e8 PropManager::~PropManager
PropManager::~PropManager() {
	// locals in the PS2 build (incl. inlined callees):
	// struct PropManager *pToCopy;
	// struct PropManager *from;
	// struct PropManager *p;
	// struct IDataObserver *from;
	// size_t size;
	// int __in_chrg;
	ClearRuntimeProps();
	((PropDataManager *)_7hamster_g_aSingletons[0x39])->UnregisterObserver(CAutoPtr_IDataObserver_int_{(decltype(CAutoPtr_IDataObserver_int_::m_pPointer))this});
	void_ri__chain__unlink_prop__RuntimeProp__ri__chain__impl__DefaultGroupId_(m_used_runtime_props);
	void_ri__chain__unlink_prop__RuntimeProp__ri__chain__impl__DefaultGroupId_(m_free_runtime_props);
	// ~RuntimeProp, last element first: the fixed_vector m_effects dtor loop does nothing, then ~link unlinks
	for (int i = 49; i >= 0; --i) {
		void_ri__chain__unlink_prop__RuntimeProp__ri__chain__impl__DefaultGroupId_(m_runtime_props[i]);
	}
	// ~DataObservee: the m_observers dtor loop does nothing; the base vtable store and the deleting
	// variant's delete are done by C++
}

// 0x277a40 PropManager::Initialise
void PropManager::Initialise() {
	// locals in the PS2 build (incl. inlined callees):
	// struct PropManager *pToCopy;
	// struct PropManager *from;
	// struct PropManager *p;
	// struct IDataObserver *from;
  this->ClearRuntimeProps();
  _4prop_g_collision_response_scale = 1.0f;
  _4prop_g_collision_strength_scale = 21000.0f;
  _4prop_g_fake_collider_mass = 10.0f;
  _4prop_g_mass_light = 10.0f;
  _4prop_g_mass_medium = 800.0f;
  _4prop_g_mass_heavy = 10000.0f;
  _4prop_g_break_threshold_tough = 0.3f;
  _4prop_g_destroy_threshold_weak = 0.5f;
  _4prop_g_destroy_threshold_tough = 0.8f;
  _4prop_g_fragment_velocity_scale = 0.52f;
  _4prop_g_fragment_velocity_randomiser = 0.086f;
  _4prop_g_fragment_ang_velocity_randomiser = 1.2f;
  _4prop_g_fragment_velocity_upward = 4.2f;
  _4prop_g_dislodge_max_angle = 0.349065f;
  _4prop_g_dislodge_strength_to_movement_scale = 0.004f;
  _4prop_g_break_threshold_weak = 0.0f;
  ((DataObservee_1_ *)(((DataObservee_1_ *)((PropDataManager *)(_7hamster_g_aSingletons[0x39])))))->DataObservee_1_::RegisterObserver(CAutoPtr_IDataObserver_int_{(decltype(CAutoPtr_IDataObserver_int_::m_pPointer))(this)});
  return;
}

// 0x277ba8 PropManager::Step
void PropManager::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv2 spool_centre;
	// float spool_radiusSq;
	// struct iterator_prop__RuntimeProp_ri__chain__impl__DefaultGroupId_ p;
	SpoolManager *spool = (SpoolManager *)_7hamster_g_aSingletons[0x4b];
	struct MAv2 spool_centre = spool->spoolManagerPrimarySpoolCentre().m_pPointer->GetSpoolCentre();
	float radius = spool->spoolManagerPrimarySpoolCentre().m_pPointer->GetSpoolRadius();
	float spool_radiusSq = radius * radius;
	link_prop__RuntimeProp_ri__chain__impl__DefaultGroupId_ *end = &m_used_runtime_props;
	for (link_prop__RuntimeProp_ri__chain__impl__DefaultGroupId_ *p = m_used_runtime_props.m_next; p != end; p = p->m_next) {
		static_cast<prop__RuntimeProp *>(p)->Step(spool_centre, spool_radiusSq);
	}
}

// 0x277c48 PropManager::OnDataEvent
void PropManager::OnDataEvent(void *unused0, void *event_data) {
	// locals in the PS2 build (incl. inlined callees):
	// struct IChunkDataModule *p;
	// uint32_t container_id;
	// struct iterator_prop__RuntimeProp_ri__chain__impl__DefaultGroupId_ p;
	// struct link_prop__RuntimeProp_ri__chain__impl__DefaultGroupId_ *elem;
	// unsigned int nContainerID;
	// uint32_t issue_number;
	// struct Handle prop_handle;
	// the event is the first argument here: a SpoolEvent {int type; IChunkDataModule *module} (module: PS2 +4, PC +8)
	struct SpoolEvent *event = (struct SpoolEvent *)unused0;
	if (event->m_event_type != 1) {
		return;
	}
	PropDataModule *module = (PropDataModule *)event->m_module.m_pPointer;
	uint32_t container_id = module->m_header->m_container_id;
	link_prop__RuntimeProp_ri__chain__impl__DefaultGroupId_ *end = &m_used_runtime_props;
	link_prop__RuntimeProp_ri__chain__impl__DefaultGroupId_ *p = m_used_runtime_props.m_next;
	while (p != end) {
		prop__RuntimeProp *rtprop = static_cast<prop__RuntimeProp *>(p);
		p = p->m_next;
		if ((uint32_t)((uint16_t)rtprop->m_prop_data.m_prop->m_unsmashed_model_handle.handle_m >> 10) == container_id) {
			struct Handle prop_handle = {rtprop, rtprop->m_issue_number};
			DeleteRuntimeProp(prop_handle, true);
		}
	}
}

// 0x277d00 PropManager::PreCollisionCallback_Prop
PHstatus PropManager::PreCollisionCallback_Prop(PHbaseObj *object1, PHbaseObj *object2, PHcollisionFrameInfo *collision_frame_info) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CollisionInstance inst[2];
	// struct buffer_ri_detail__type_traits__type_with_alignment__impl_16___type_32_ obj_velocity_buffer;
	// struct buffer_ri_detail__type_traits__type_with_alignment__impl_16___type_32_ obj_impact_point_buffer;
	// PHbaseObj *object[2];
	// PHobject *obj_physics[2];
	// struct MAv3 *obj_velocity;
	// struct MAv3 *obj_impact_point;
	// float collision_strength;
	// bool force_break;
	// bool obj_collide[2];
	// EType__68_23232 type;
	// PHobject *obj;
	// MAreal bash;
	// PHuint pccbdat;
	// MAreal result;
	// struct MAv3 dummy;
	// struct CAutoPtr_IVehicle_int_ piVehicle;
	// struct SmashBase base_smash_data;
	// uint128_t t2;
	// uint128_t t1;
	// (uint32_t) casts: the int-typed callback data is a 32-bit PS2 pointer
	struct CollisionInstance inst[2];
	inst[0] = GetPhysicsObjectInstanceType((void *)phObjectPreCollisionCallBackData(object1));
	inst[1] = GetPhysicsObjectInstanceType((void *)phObjectPreCollisionCallBackData(object2));
	if (!((uint32_t)inst[0].m_type - 1u < 3u) && !((uint32_t)inst[1].m_type - 1u < 3u)) {
		return 10;
	}
	PHbaseObj *object[2] = {object1, object2};
	PHobject *obj_physics[2];
	float obj_velocity[2][4];
	float obj_impact_point[2][4];
	bool always_break = false;
	float collision_strength = 0.0f;
	float R[3][4];
	memcpy(R, &collision_frame_info->frame.frameToWorld.m_Matrix.col, sizeof(R));
	for (int k = 0; k < 2; ++k) {
		float p[4];
		memcpy(p, &collision_frame_info->object[k].impactPoint.m_Vector, sizeof(p));
		float ip[4];
		for (int l = 0; l < 3; ++l) {
			ip[l] = 0.0f - ((R[0][l] * p[0] + R[1][l] * p[1]) + R[2][l] * p[2]);
		}
		ip[3] = 0.0f;
		memcpy(obj_impact_point[k], ip, sizeof(ip));
		if (!phObjectIsPHobject(object[k])) {
			obj_physics[k] = nullptr;
			memset(obj_velocity[k], 0, sizeof(obj_velocity[k]));
			continue;
		}
		obj_physics[k] = (PHobject *)object[k];
		OBobject *base = phObjectGetMultiBase((OBobject *)object[k]);
		if (base == nullptr) {
			base = obj_physics[k];
		}
		struct MAv3 at;
		memcpy(&at.m_Vector, obj_impact_point[k], sizeof(obj_impact_point[k]));
		memcpy(obj_velocity[k], phObjectVelocityAt(base, &at), sizeof(obj_velocity[k]));
		float mass = phObjectMass(base);
		float *v = obj_velocity[k];
		float momentum = mass * sqrtf((v[0] * v[0] + v[1] * v[1]) + v[2] * v[2]);
		IPostCollisionCallbackHandle *ud = (IPostCollisionCallbackHandle *)phObjectPostCollisionCallBackData((PHbaseObj *)base);
		if (ud != nullptr) {
			struct CAutoPtr_IVehicle_int_ vehicle = ud->postCollisionCallbackHandleVehicleAutoPtr();   // vtable[4]
			if (vehicle.m_pPointer != nullptr) {
				struct CAutoPtr_const_IVehicleSpecification_int_ spec = vehicle.m_pPointer->GetSpecification();   // vtable[25]
				eVehicleType cls = ((CVehicleSpecification *)spec.m_pPointer)->GetVehicleClass();
				if (cls == 3 || cls == 9 || cls == 10) {   // bike, road bike, moped
					momentum = momentum * 3.0f;
				}
				if (vehicle.m_pPointer->GetPhysicsPriority() == 6) {   // IVehicleInteractions vtable[3]
					always_break = true;
				}
			}
		}
		collision_strength = collision_strength + momentum;
	}
	collision_strength = collision_strength * (1.0f / _4prop_g_collision_strength_scale);
	bool obj_collide[2] = {true, true};   // data 0x4527a8
	for (int k = 0; k < 2; ++k) {
		if (!((uint32_t)inst[k].m_type - 1u < 3u)) {
			continue;
		}
		struct SmashBase base_smash_data;
		memset(&base_smash_data, 0, sizeof(base_smash_data));
		float cv[4] = {obj_velocity[1 - k][0], obj_velocity[1 - k][1], obj_velocity[1 - k][2], 0.0f};
		float ip[4] = {obj_impact_point[k][0], obj_impact_point[k][1], obj_impact_point[k][2], 1.0f};
		memcpy(&base_smash_data.m_collider_velocity.m_Vector, cv, sizeof(cv));
		memcpy(&base_smash_data.m_impact_point.m_Vector, ip, sizeof(ip));
		base_smash_data.m_collision_strength = collision_strength;
		base_smash_data.m_colliding_object = obj_physics[1 - k];
		base_smash_data.m_region_id.xz = 0xffffffffu;
		base_smash_data.m_always_break = always_break;
		base_smash_data.m_always_break_dislodgeables = always_break;
		base_smash_data.m_bullet_hit = false;
		base_smash_data.m_triggered = false;
		base_smash_data.m_smash_result = (ESmashResult)0;
		base_smash_data.m_threshold = 0.0f;
		base_smash_data.m_collide = true;
		SmashCollisionInstance(inst[k], base_smash_data);
		obj_collide[k] = base_smash_data.m_collide;
	}
	if (obj_collide[0] && obj_collide[1]) {
		return 10;
	}
	return 9;
}

// 0x278160 PropManager::SmashCollisionInstance
void PropManager::SmashCollisionInstance(struct CollisionInstance &instance, struct SmashBase &base_smash_data) {
	// locals in the PS2 build (incl. inlined callees):
	// struct StaticInstSmashData smash_data;
	// uint128_t t1;
	// uint128_t t2;
	// struct FragmentInstSmashData smash_data;
	// struct RuntimeInstSmashData smash_data;
	// uint32_t issue_number;
	switch ((int)instance.m_type) {
	case 1: {
		struct StaticInstSmashData data;
		memset(&data, 0, sizeof(data));
		*(struct SmashBase *)&data = base_smash_data;
		data.m_region_id.xz = instance._anon4.m_static_inst.m_region->m_config.m_region_id.xz;
		data.m_instance_ref = instance._anon4.m_static_inst;
		SmashStaticInstance(data);
		base_smash_data.m_collide = data.m_collide;
		base_smash_data.m_threshold = data.m_threshold;
		base_smash_data.m_smash_result = data.m_smash_result;
		break;
	}
	case 2: {
		struct FragmentInstSmashData data;
		memset(&data, 0, sizeof(data));
		*(struct SmashBase *)&data = base_smash_data;
		struct fragment__Physical *frag = instance._anon4.m_fragment;
		data.m_fragment = frag;
		data.m_region_id = frag->m_region_id;
		SmashFragment(data);
		base_smash_data.m_collide = data.m_collide;
		base_smash_data.m_threshold = data.m_threshold;
		base_smash_data.m_smash_result = data.m_smash_result;
		break;
	}
	case 3: {
		struct RuntimeInstSmashData data;
		memset(&data, 0, sizeof(data));
		*(struct SmashBase *)&data = base_smash_data;
		struct prop__RuntimeProp *rtprop = instance._anon4.m_rtprop;
		data.m_region_id = rtprop->m_region_id;
		data.m_rtprop_handle.m_runtime_prop = rtprop;
		data.m_rtprop_handle.m_issue_number = rtprop->m_issue_number;
		SmashRuntimeProp(data);
		base_smash_data.m_collide = data.m_collide;
		base_smash_data.m_threshold = data.m_threshold;
		base_smash_data.m_smash_result = data.m_smash_result;
		break;
	}
	default:
		break;
	}
}

// 0x278398 PropManager::SmashStaticInstance
void PropManager::SmashStaticInstance(struct StaticInstSmashData &static_inst_smash_data) {
	// locals in the PS2 build (incl. inlined callees):
	// struct RuntimeInstRef &inst_ref;
	// struct MAm4 instance_to_world;
	// struct prop__CPropData prop_data;
	// struct SmashData smash_data;
	// struct SmashEvent smash_event;
	// uint32_t original_inst_index;
	// uint32_t stack_inst_index;
	// uint32_t instance_index;
	// unsigned int bit;
	// uint16_t handle;
	// unsigned int nContainerID;
	// unsigned int nId;
	// struct CAutoPtr_PropDataModule_int_ *iter;
	// size_t index;
	// struct SObserverData *iter;
	// struct StaticInstSmashData stack_inst_smash_data;
	// uint128_t t1;
	// uint128_t t2;
	// uint32_t index;
	struct static_inst__Region *region = static_inst_smash_data.m_instance_ref.m_region;
	uint32_t index = static_inst_smash_data.m_instance_ref.m_index;
	static_inst_smash_data.m_smash_result = (ESmashResult)0;
	static_inst_smash_data.m_region_id.xz = region->m_config.m_region_id.xz;
	if ((region->m_instance_state.m_disabled.m_bits[index >> 5] >> (index & 0x1f)) & 1) {
		static_inst_smash_data.m_collide = false;
		return;
	}
	struct InstanceDataHeader *header = region->m_config.m_instance_data;
	if (!(index >= header->m_smashable && index < header->m_non_physical)) {
		static_inst_smash_data.m_collide = true;
		return;
	}
	struct static_inst__Instance *inst = &dpl_ptr32<static_inst__Instance>(header->m_instances)[index];
	struct MAm4 inst_to_world;
	HAInstanceToWorld(inst_to_world, inst);
	struct prop__CPropData prop_data;
	PI_MODEL_HANDLE model_handle = HAInstanceModelHandle(inst);
	if (!HAFindPropData(model_handle, prop_data)) {
		static_inst_smash_data.m_collide = true;
		return;
	}
	struct SmashData smash_data;
	memset(&smash_data, 0, sizeof(smash_data));
	*(struct SmashBase *)&smash_data = *(struct SmashBase *)&static_inst_smash_data;
	smash_data.m_instance_to_world = &inst_to_world;
	smash_data.m_fragment = nullptr;
	smash_data.m_unique_instance_id = (uint32_t)(uintptr_t)inst;   // PS2: the instance address is the id
	smash_data.m_model_handle = model_handle;
	SmashMain(smash_data, prop_data);
	static_inst_smash_data.m_collide = smash_data.m_collide;
	static_inst_smash_data.m_threshold = smash_data.m_threshold;
	static_inst_smash_data.m_smash_result = smash_data.m_smash_result;
	if (smash_data.m_smash_result == 0) {
		return;
	}
	HANotifyObservers(this, 0, &static_inst_smash_data);
	region->m_instance_state.m_disabled.m_bits[index >> 5] |= 1u << (index & 0x1f);
	if ((*prop_data.m_flags & 0x10) && static_inst_smash_data.m_smash_result == 2) {
		HAExplosion(inst_to_world);
	}
	// the linked instances (m_position_z >> 20 chains them in a ring) are smashed too
	uint32_t start = index;
	uint32_t next = inst->m_position_z >> 20;
	if (next == start) {
		return;
	}
	float zero[4] = {0.0f, 0.0f, 0.0f, 0.0f};
	smash_data.m_collision_strength = 0.0f;
	memcpy(&smash_data.m_collider_velocity.m_Vector, zero, sizeof(zero));
	memcpy(&smash_data.m_impact_point.m_Vector, zero, sizeof(zero));
	smash_data.m_colliding_object = nullptr;
	smash_data.m_always_break = true;
	smash_data.m_bullet_hit = false;
	struct StaticInstSmashData chained_smash_data;
	memset(&chained_smash_data, 0, sizeof(chained_smash_data));
	*(struct SmashBase *)&chained_smash_data = *(struct SmashBase *)&smash_data;
	do {
		chained_smash_data.m_instance_ref.m_region = static_inst_smash_data.m_instance_ref.m_region;
		chained_smash_data.m_instance_ref.m_index = next;
		struct static_inst__Region *r = static_inst_smash_data.m_instance_ref.m_region;
		inst = &dpl_ptr32<static_inst__Instance>(r->m_config.m_instance_data->m_instances)[next];
		HAInstanceToWorld(inst_to_world, inst);
		struct static_inst__Region *r2 = static_inst_smash_data.m_instance_ref.m_region;
		if (!((r2->m_instance_state.m_disabled.m_bits[next >> 5] >> (next & 0x1f)) & 1)) {
			struct prop__CPropData chained_prop_data;
			PI_MODEL_HANDLE chained_handle = HAInstanceModelHandle(inst);
			if (HAFindPropData(chained_handle, chained_prop_data)) {
				smash_data.m_instance_to_world = &inst_to_world;
				smash_data.m_unique_instance_id = (uint32_t)(uintptr_t)inst;
				smash_data.m_fragment = nullptr;
				smash_data.m_model_handle = chained_handle;
				smash_data.m_smash_result = (ESmashResult)0;
				SmashMain(smash_data, chained_prop_data);
				if (smash_data.m_smash_result != 0) {
					HANotifyObservers(this, 0, &chained_smash_data);
					struct static_inst__Region *r3 = static_inst_smash_data.m_instance_ref.m_region;
					r3->m_instance_state.m_disabled.m_bits[next >> 5] |= 1u << (next & 0x1f);
					if ((*chained_prop_data.m_flags & 0x10) && static_inst_smash_data.m_smash_result == 2) {
						HAExplosion(inst_to_world);
					}
				}
			}
		}
		next = inst->m_position_z >> 20;
	} while (next != start);
}

// 0x278a28 PropManager::SmashFragment
void PropManager::SmashFragment(struct FragmentInstSmashData &frag_smash_data) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fragment__Physical &fragment;
	// struct prop__CPropData prop_data;
	// struct MAm4 instance_to_world;
	// struct SmashData smash_data;
	// struct prop__CPropData &prop_data;
	// struct CAutoPtr_PropDataModule_int_ *iter;
	// size_t index;
	// unsigned int nContainerID;
	// struct SmashEvent smash_event;
	// struct SObserverData *iter;
	struct fragment__Physical *frag = frag_smash_data.m_fragment;
	// prop::CPropData prop_data; FindPropData(frag->m_model_handle, prop_data) inlined
	struct prop__CPropData prop_data;
	memset(&prop_data, 0, sizeof(prop_data));
	prop_data.m_overrides.m_overrides = 0;
	bool found = false;
	{
		PropDataManager *mgr = (PropDataManager *)_7hamster_g_aSingletons[0x39];
		CAutoPtr_PropDataModule_int_ *iter = &mgr->m_module.m_array[0];
		CAutoPtr_PropDataModule_int_ *end = iter + mgr->m_module.m_size;
		uint32_t nContainerID = frag->m_model_handle.handle_m >> 16;
		for (; iter != end; ++iter) {
			PropDataModule *module = iter->m_pPointer;
			if (module->m_header != nullptr && module->m_header->m_container_id == nContainerID) {
				found = module->GetPropData(frag->m_model_handle, prop_data);
				break;
			}
		}
	}
	if (!found) {
		frag_smash_data.m_collide = true;
		return;
	}
	prop_data.SetOverrides(frag->m_prop_overrides);
	struct MAm4 &physics_to_world = *(struct MAm4 *)phObjectTransform((PHbaseObj *)frag->m_physics_object);
	struct MAm4 instance_to_world = physics_to_world * prop_data.m_prop->m_model_to_inertial_frame;
	struct SmashData smash_data;
	memset(&smash_data, 0, sizeof(smash_data));
	*(struct SmashBase *)&smash_data = *(struct SmashBase *)&frag_smash_data;
	smash_data.m_instance_to_world = &instance_to_world;
	smash_data.m_fragment = frag;
	smash_data.m_unique_instance_id = (uint32_t)(uintptr_t)frag;   // PS2: the fragment address is the id
	smash_data.m_model_handle = frag->m_model_handle;
	SmashMain(smash_data, prop_data);
	frag_smash_data.m_collide = smash_data.m_collide;
	frag_smash_data.m_threshold = smash_data.m_threshold;
	frag_smash_data.m_smash_result = smash_data.m_smash_result;
	if (smash_data.m_smash_result == 0) {
		return;
	}
	struct {
		int type;
		struct FragmentInstSmashData *data;
	} event = {1, &frag_smash_data};
	SObserverData *it = &m_observers.m_array[0];
	SObserverData *oend = it + m_observers.m_size;
	for (; it != oend; ++it) {
		it->m_observer.m_pPointer->OnDataEvent(&event, it->m_user_data);
	}
	if ((*prop_data.m_flags & 0x10) && frag_smash_data.m_smash_result == 2) {
		struct MAv3 position;
		memcpy(&position.m_Vector, &instance_to_world.m_Matrix.col[3], sizeof(position.m_Vector));
		((Ckillkillkill *)(_7hamster_g_aSingletons[0x6b]))->Explosion(position, 2.0f, BITCAST(float, 0x41080000u), (EWeapons)6, (tCSfxExplosionType)2, CAutoPtr_const_IVehicle_int_{nullptr});
	}
}

// 0x278c88 PropManager::SmashRuntimeProp
void PropManager::SmashRuntimeProp(struct RuntimeInstSmashData &rtprop_smash_data) {
	// locals in the PS2 build (incl. inlined callees):
	// struct prop__RuntimeProp &rtprop;
	// struct MAm4 instance_to_world;
	// struct SmashData smash_data;
	// unsigned int nContainerID;
	// unsigned int nId;
	// struct SmashEvent smash_event;
	// void *event;
	// struct SObserverData *iter;
	// size_t index;
	// struct Handle prop_handle;
	struct prop__RuntimeProp *rtprop = rtprop_smash_data.m_rtprop_handle.m_runtime_prop;
	if (rtprop->m_callback != nullptr) {
		struct Handle handle = rtprop_smash_data.m_rtprop_handle;
		if (!rtprop->m_callback->OnRuntimePropCollision(handle, rtprop_smash_data, rtprop->m_user_data)) {
			return;
		}
	}
	struct prop__CPropData &prop_data = rtprop->m_prop_data;
	struct MAm4 instance_to_world = rtprop->GetPropToWorld() * prop_data.m_prop->m_model_to_inertial_frame;
	struct SmashData smash_data;
	memset(&smash_data, 0, sizeof(smash_data));
	*(struct SmashBase *)&smash_data = *(struct SmashBase *)&rtprop_smash_data;
	smash_data.m_instance_to_world = &instance_to_world;
	smash_data.m_fragment = nullptr;
	smash_data.m_unique_instance_id = (uint32_t)(uintptr_t)rtprop;   // PS2: the RuntimeProp address is the id
	uint32_t h = prop_data.m_prop->m_unsmashed_model_handle.handle_m;
	smash_data.m_model_handle.handle_m = ((h >> 10) << 16) | (h & 0x3ff);
	SmashMain(smash_data, prop_data);
	rtprop_smash_data.m_collide = smash_data.m_collide;
	rtprop_smash_data.m_threshold = smash_data.m_threshold;
	rtprop_smash_data.m_smash_result = smash_data.m_smash_result;
	if (smash_data.m_smash_result != 0) {
		struct {
			int type;
			struct RuntimeInstSmashData *data;
		} event = {2, &rtprop_smash_data};
		SObserverData *it = &m_observers.m_array[0];
		SObserverData *end = it + m_observers.m_size;
		for (; it != end; ++it) {
			it->m_observer.m_pPointer->OnDataEvent(&event, it->m_user_data);
		}
	}
	if (rtprop_smash_data.m_smash_result != 0) {
		if (rtprop->m_callback != nullptr) {
			struct Handle handle = rtprop_smash_data.m_rtprop_handle;
			rtprop->m_callback->OnRuntimePropSmashed(handle, rtprop_smash_data, rtprop->m_user_data);
		}
		DeleteRuntimeProp(rtprop_smash_data.m_rtprop_handle, true);
	}
	if ((*prop_data.m_flags & 0x10) && rtprop_smash_data.m_smash_result == 2) {
		struct MAv3 position;
		memcpy(&position.m_Vector, &instance_to_world.m_Matrix.col[3], sizeof(position.m_Vector));
		((Ckillkillkill *)(_7hamster_g_aSingletons[0x6b]))->Explosion(position, 2.0f, BITCAST(float, 0x41080000u), (EWeapons)6, (tCSfxExplosionType)2, CAutoPtr_const_IVehicle_int_{nullptr});
	}
}

// 0x278f48 PropManager::SmashMain
void PropManager::SmashMain(struct SmashData &smash_data, struct prop__CPropData &prop_data) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32_t prop_flags;
	// struct const_iterator_var begin;
	// struct const_iterator_var end;
	// unsigned int index;
	// float damage_amount;
	// struct DamageValue *value;
	uint8_t flags = *prop_data.m_flags;
	if (!(flags & 1)) {
		return;
	}
	if ((flags & 2) && *(const uint8_t *)&smash_data.m_triggered == 0) {
		return;
	}
	if (*(const uint8_t *)&smash_data.m_bullet_hit != 0) {
		if (!(flags & 8)) {
			return;
		}
		// DamageAccumulator: add the hit to this instance's running total (inlined)
		DamageAccumulator &acc = m_bullet_damage;
		uint32_t id = smash_data.m_unique_instance_id;
		float strength = smash_data.m_collision_strength;
		DamageValue *p = acc.m_begin;
		bool found = false;
		if (p != acc.m_end) {
			for (;;) {
				if (p->m_index == id) {
					found = true;
					break;
				}
				acc.Inc(p);
				if (p == acc.m_end) {
					break;
				}
			}
		}
		if (found) {
			float total = p->m_value + strength;
			p->m_value = total;
			smash_data.m_collision_strength = total;
		} else {
			acc.Dec(acc.m_begin);
			if (acc.m_begin == acc.m_end) {
				acc.Dec(acc.m_end);
			}
			acc.m_begin->m_index = id;
			acc.m_begin->m_value = strength;
			smash_data.m_collision_strength = strength;
		}
	}
	float *brk = prop_data.m_break;
	if (*(const uint8_t *)&smash_data.m_always_break == 0 && smash_data.m_collision_strength < *brk) {
		return;
	}
	smash_data.m_threshold = *brk;
	struct const_iterator_var begin, end;
	begin.m_iter = nullptr;
	end.m_iter = nullptr;
	AttractorManager *attractors = (AttractorManager *)_7hamster_g_aSingletons[0x30];
	if (attractors->GetModelAttractors(smash_data.m_model_handle, begin, end)) {
		CreateOneShotParticleEffects(*smash_data.m_instance_to_world, begin, end);
	}
	if (flags & 4) {
		return;
	}
	uint8_t fragment = *prop_data.m_fragment;
	if (fragment == 1) {
		if (prop_data.m_prop->m_num_fragments != 0 && *prop_data.m_destroy < smash_data.m_collision_strength) {
			SmashDestroy(smash_data, prop_data);
		} else {
			SmashBreak(smash_data, prop_data);
		}
	} else if (fragment == 0) {
		SmashBreak(smash_data, prop_data);
	} else if (fragment == 2) {
		if (prop_data.m_prop->m_num_fragments != 0) {
			SmashDestroy(smash_data, prop_data);
		} else {
			SmashBreak(smash_data, prop_data);
		}
	}
}

// 0x279178 PropManager::SmashDestroy
void PropManager::SmashDestroy(struct SmashData &smash_data, struct prop__CPropData &prop_data) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 initial_vel;
	// struct MAm4 inertial_prop_to_world;
	// uint32_t num_fragments;
	// uint128_t t1;
	// uint128_t t2;
	// struct MAv4 result;
	// uint32_t f;
	// struct prop__CFragmentData fragment_data;
	// struct MAm4 frag_to_world;
	// struct const_iterator_var begin;
	// struct const_iterator_var end;
	// uint32_t fragment_number;
	// unsigned int nContainerID;
	// unsigned int nId;
	// PHobject *physics_object;
	// PHuint line_check_mask;
	// struct SCreatePhysical1 frag;
	// struct MAv3 impulse;
	// struct MAv3 where;
	// MAreal dummy;
	// struct MAv4 frag_vel;
	// struct MAv4 frag_ang_vel;
	// struct SCreateStaticNonPhysical frag;
	// struct SCreateNonPhysical frag;
	void_FragmentManager *fragments = (void_FragmentManager *)_7hamster_g_aSingletons[0x59];
	float base_vel[4] = {0.0f, 0.0f, 0.0f, 0.0f};
	if (smash_data.m_fragment != nullptr) {
		float *v = phObjectVelocity(smash_data.m_fragment->m_physics_object);
		base_vel[0] = v[0] * 1.0f;
		base_vel[1] = v[1] * 1.0f;
		base_vel[2] = v[2] * 1.0f;
		base_vel[3] = 0.0f;
		fragments->RemoveFragmentImpl(smash_data.m_fragment, fragments->m_physical);
		smash_data.m_fragment = nullptr;
	}
	struct MAm4 smashable_to_world = *smash_data.m_instance_to_world * prop_data.m_inertial_frame_to_model;
	float sm[4][4], ip[4], ws[4];
	memcpy(sm, &smashable_to_world.m_Matrix.col, sizeof(sm));
	memcpy(ip, &smash_data.m_impact_point.m_Vector, sizeof(ip));
	for (int k = 0; k < 4; ++k) {
		ws[k] = sm[0][k] * ip[0] + sm[1][k] * ip[1] + sm[2][k] * ip[2] + sm[3][k] * ip[3];
	}
	struct MAv4 ws_impact;
	memcpy(&ws_impact.m_Vector, ws, sizeof(ws));
	uint32_t num_fragments = prop_data.m_prop->m_num_fragments;
	struct MAv4 zero;
	memset(&zero, 0, sizeof(zero));
	for (uint32_t i = 0; i < num_fragments; ++i) {
		struct prop__CFragmentData fragment_data;
		fragment_data.Set(prop_data.m_header, &dpl_ptr32<struct SFragmentData>(prop_data.m_header->m_fragment)[prop_data.m_prop->m_first_fragment_index + i]);
		struct SFragmentData *frag = fragment_data.m_fragment;
		struct MAm4 frag_to_world = *smash_data.m_instance_to_world * frag->m_fragment_to_smashable;
		struct const_iterator_var begin, end;
		begin.m_iter = nullptr;
		end.m_iter = nullptr;
		AttractorManager *attractors = (AttractorManager *)_7hamster_g_aSingletons[0x30];
		uint32_t h = frag->m_model_handle.handle_m;
		PI_MODEL_HANDLE model_handle;
		model_handle.handle_m = ((h >> 10) << 16) | (h & 0x3ff);
		if (attractors->GetModelAttractors(model_handle, begin, end)) {
			CreateOneShotParticleEffects(frag_to_world, begin, end);
		}
		if (frag->m_physics_model_index != 0xffff) {
			struct SPhysicsObjectData physics_object_data = fragment_data.GetPhysicsObjectData();
			PHobject *obj = prop__CreatePhysicsObject(physics_object_data, frag_to_world, zero, zero);
			if (obj == nullptr) {
				continue;
			}
			unsigned int line_check = phObjectGetLineCheck((PHbaseObj *)obj);
			if (frag->m_collision_type == 3) {
				phObjectCollisionGroupSet((PHbaseObj *)obj, 6);
				phObjectSetLineCheck((PHbaseObj *)obj, line_check ^ 0x60);
			} else {
				phObjectCollisionGroupSet((PHbaseObj *)obj, 3);
				phObjectSetLineCheck((PHbaseObj *)obj, line_check ^ 0x160);
			}
			if (frag->m_flags & 1) {
				phObjectMakeStatic(obj);
				phObjectCollisionGroupSet((PHbaseObj *)obj, 0);
			} else if (smash_data.m_colliding_object != nullptr) {
				phEngineAddAdditionalCollisionPair(g_physics_engine, obj, smash_data.m_colliding_object);
			} else {
				float cv[4];
				memcpy(cv, &smash_data.m_collider_velocity.m_Vector, sizeof(cv));
				float imp[4] = {0.0f + cv[0] * _4prop_g_fake_collider_mass, 0.0f + cv[1] * _4prop_g_fake_collider_mass,
				                0.0f + cv[2] * _4prop_g_fake_collider_mass, 0.0f};
				float pt[4] = {0.0f + ip[0], 0.0f + ip[1], 0.0f + ip[2], 0.0f};
				struct MAv3 impulse, point;
				memcpy(&impulse.m_Vector, imp, sizeof(imp));
				memcpy(&point.m_Vector, pt, sizeof(pt));
				phObjectApplyImpulse(obj, &impulse, &point);
			}
			struct SCreatePhysical1 create;
			memset(&create, 0, sizeof(create));
			create.m_graphics_to_physics = nullptr;
			create.m_physics_object = obj;
			create.m_model_handle = model_handle;
			create.m_pre_collision_callbacks = false;
			create.m_region_id = smash_data.m_region_id;
			create.m_prop_overrides = prop_data.m_overrides;
			fragments->CreateFragmentImpl(create, fragments->m_physical, nullptr);
		} else {
			struct MAv4 frag_vel, frag_ang_vel;
			memcpy(&frag_vel.m_Vector, base_vel, sizeof(base_vel));
			memset(&frag_ang_vel, 0, sizeof(frag_ang_vel));
			struct MAv4 frag_pos;
			memcpy(&frag_pos.m_Vector, &frag_to_world.m_Matrix.col[3], sizeof(frag_pos.m_Vector));
			RandomiseFragmentVelocities(frag_vel, frag_ang_vel, ws_impact, frag_pos, smash_data.m_collider_velocity);
			if (frag->m_flags & 1) {
				struct SCreateStaticNonPhysical create;
				memset(&create, 0, sizeof(create));
				create.m_instance_to_world = frag_to_world;
				create.m_model_handle = model_handle;
				create.m_region_id = smash_data.m_region_id;
				fragments->CreateFragmentImpl(create, fragments->m_static_non_physical, nullptr);
			} else {
				struct SCreateNonPhysical create;
				memset(&create, 0, sizeof(create));
				create.m_instance_to_world = frag_to_world;
				create.m_linear_velocity = frag_vel;
				create.m_angular_velocity = frag_ang_vel;
				create.m_model_handle = model_handle;
				create.m_region_id = smash_data.m_region_id;
				fragments->CreateFragmentImpl(create, fragments->m_non_physical, nullptr);
			}
		}
	}
	smash_data.m_collide = false;
	smash_data.m_smash_result = (ESmashResult)2;
}

// 0x279638 PropManager::SmashBreak
void PropManager::SmashBreak(struct SmashData &smash_data, struct prop__CPropData &prop_data) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 prop_to_world;
	uint8_t behaviour = prop_data.m_prop->m_break_behaviour;
	if (behaviour == 1) {
		if (smash_data.m_collision_strength < *prop_data.m_destroy && *(const uint8_t *)&smash_data.m_always_break_dislodgeables == 0) {
			SmashBreakDislodge(smash_data, prop_data);
			return;
		}
		struct fragment__Physical *frag = smash_data.m_fragment;
		if (frag == nullptr) {
			SmashBreakMove(smash_data, prop_data);
			return;
		}
		PHobject *obj = frag->m_physics_object;
		phObjectMakeBallistic(obj);
		phObjectCollisionGroupSet((PHbaseObj *)obj, 6);
		phObjectSetLineCheck((PHbaseObj *)obj, phObjectGetLineCheck((PHbaseObj *)obj) ^ 0x60);
		phObjectPreCollisionCallBackDataSet((PHbaseObj *)obj, 0);
	} else if (behaviour == 0) {
		SmashBreakMove(smash_data, prop_data);
	} else if (behaviour == 2) {
		if (smash_data.m_collision_strength < *prop_data.m_destroy) {
			SmashBreakHinge(smash_data, prop_data);
			return;
		}
		struct fragment__Physical *frag = smash_data.m_fragment;
		if (frag == nullptr) {
			SmashBreakMove(smash_data, prop_data);
			return;
		}
		struct MAm4 &physics_to_world = *(struct MAm4 *)phObjectTransform((PHbaseObj *)frag->m_physics_object);
		struct MAm4 product = physics_to_world * prop_data.m_prop->m_model_to_inertial_frame;
		struct MAm4 instance_to_world = product;   // sp+0: m_instance_to_world points here (dangles after return, as on the PS2)
		smash_data.m_instance_to_world = &instance_to_world;
		void_FragmentManager *fragments = (void_FragmentManager *)_7hamster_g_aSingletons[0x59];
		fragments->RemoveFragmentImpl(smash_data.m_fragment, fragments->m_physical);
		SmashBreakMove(smash_data, prop_data);
	}
}

// 0x2797e0 PropManager::SmashBreakMove
void PropManager::SmashBreakMove(struct SmashData &smash_data, struct prop__CPropData &prop_data) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 prop_to_world;
	// PHobject *physics_object;
	// struct SCreatePhysical1 frag;
	// uint128_t t1;
	// uint128_t t2;
	// struct MAv3 impulse;
	// struct MAv3 where;
	// MAreal dummy;
	// unsigned int nContainerID;
	// unsigned int nId;
	if (smash_data.m_fragment != nullptr) {
		smash_data.m_collide = true;
		smash_data.m_smash_result = (ESmashResult)1;
		return;
	}
	struct MAm4 inertial_to_world = *smash_data.m_instance_to_world * prop_data.m_inertial_frame_to_model;
	struct SPhysicsObjectData physics_object_data = prop_data.GetPhysicsObjectData();
	struct MAv4 zero;
	memset(&zero, 0, sizeof(zero));
	PHobject *obj = prop__CreatePhysicsObject(physics_object_data, inertial_to_world, zero, zero);
	if (obj == nullptr) {
		smash_data.m_smash_result = (ESmashResult)0;
		smash_data.m_collide = true;
		return;
	}
	phObjectCollisionGroupSet((PHbaseObj *)obj, 6);
	phObjectSetLineCheck((PHbaseObj *)obj, phObjectGetLineCheck((PHbaseObj *)obj) ^ 0x60);
	if (smash_data.m_colliding_object != nullptr) {
		phEngineAddAdditionalCollisionPair(g_physics_engine, obj, smash_data.m_colliding_object);
	} else {
		float cv[4], ip[4];
		memcpy(cv, &smash_data.m_collider_velocity.m_Vector, sizeof(cv));
		memcpy(ip, &smash_data.m_impact_point.m_Vector, sizeof(ip));
		float imp[4] = {0.0f + cv[0] * _4prop_g_fake_collider_mass, 0.0f + cv[1] * _4prop_g_fake_collider_mass,
		                0.0f + cv[2] * _4prop_g_fake_collider_mass, 0.0f};
		float pt[4] = {0.0f + ip[0], 0.0f + ip[1], 0.0f + ip[2], 0.0f};
		struct MAv3 impulse, point;
		memcpy(&impulse.m_Vector, imp, sizeof(imp));
		memcpy(&point.m_Vector, pt, sizeof(pt));
		phObjectApplyImpulse(obj, &impulse, &point);
	}
	struct SPropData *prop = prop_data.m_prop;
	struct SCreatePhysical1 create;
	memset(&create, 0, sizeof(create));
	create.m_graphics_to_physics = &prop->m_model_to_inertial_frame;
	create.m_physics_object = obj;
	uint32_t h = prop->m_unsmashed_model_handle.handle_m;
	create.m_model_handle.handle_m = ((h >> 10) << 16) | (h & 0x3ff);
	create.m_pre_collision_callbacks = prop->m_num_fragments != 0;
	create.m_region_id = smash_data.m_region_id;
	create.m_prop_overrides = prop_data.m_overrides;
	void_FragmentManager *fragments = (void_FragmentManager *)_7hamster_g_aSingletons[0x59];
	fragments->CreateFragmentImpl(create, fragments->m_physical, &smash_data.m_fragment);
	smash_data.m_collide = false;
	smash_data.m_smash_result = (ESmashResult)1;
}

// 0x2799a8 PropManager::SmashBreakDislodge
void PropManager::SmashBreakDislodge(struct SmashData &smash_data, struct prop__CPropData &prop_data) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 initial_prop_to_world;
	// PHobject *physics_object;
	// struct SCreatePhysical1 frag;
	// uint128_t t1;
	// uint128_t t2;
	// unsigned int nContainerID;
	// unsigned int nId;
	// struct MAm4 result;
	// MAreal z;
	// MAreal y;
	// MAreal x;
	// struct MAv4 &rhs;
	// MAreal result;
	// MAreal max_;
	// struct MAq original;
	// struct MAq orientation;
	// struct MAq orientation_diff;
	// float dislodge_angle;
	// struct MAq new_orientation;
	// struct MAv3 new_position;
	// MAreal dummy;
	// MAreal halfTheta;
	// int128_t vec1;
	// float result;
	// MAreal cosine;
	// MAreal fResult;
	struct MAm4 initial_prop_to_world;
	if (smash_data.m_fragment == nullptr) {
		initial_prop_to_world = *smash_data.m_instance_to_world * prop_data.m_inertial_frame_to_model;
		struct SPhysicsObjectData physics_object_data = prop_data.GetPhysicsObjectData();
		struct MAv4 zero;
		memset(&zero, 0, sizeof(zero));
		PHobject *obj = prop__CreatePhysicsObject(physics_object_data, initial_prop_to_world, zero, zero);
		if (obj == nullptr) {
			smash_data.m_smash_result = (ESmashResult)0;
			smash_data.m_collide = true;
			return;
		}
		phObjectMakeStatic(obj);
		phObjectCollisionGroupSet((PHbaseObj *)obj, 0);
		phObjectSetLineCheck((PHbaseObj *)obj, phObjectGetLineCheck((PHbaseObj *)obj) ^ 0x40);
		struct SPropData *prop = prop_data.m_prop;
		struct SCreatePhysical1 create;
		memset(&create, 0, sizeof(create));
		create.m_graphics_to_physics = &prop->m_model_to_inertial_frame;
		create.m_physics_object = obj;
		uint32_t h = prop->m_unsmashed_model_handle.handle_m;
		create.m_model_handle.handle_m = ((h >> 10) << 16) | (h & 0x3ff);
		create.m_pre_collision_callbacks = true;
		create.m_region_id = smash_data.m_region_id;
		create.m_prop_overrides = prop_data.m_overrides;
		void_FragmentManager *fragments = (void_FragmentManager *)_7hamster_g_aSingletons[0x59];
		fragments->CreateFragmentImpl(create, fragments->m_physical, &smash_data.m_fragment);
	} else {
		struct fragment__Physical *frag = smash_data.m_fragment;
		float ip[4];
		memcpy(ip, &frag->m_initial_position.m_Vector, sizeof(ip));
		float p3[4] = {vu0_add(0.0f, ip[0]), vu0_add(0.0f, ip[1]), vu0_add(0.0f, ip[2]), 0.0f};   // vadd.xyz vf0+ (asm 0x279b14)
		struct MAv3 pos3;
		memcpy(&pos3.m_Vector, p3, sizeof(p3));
		initial_prop_to_world.initFromQandV3(frag->m_initial_orientation, pos3);
	}
	float M[4][4];
	memcpy(M, &initial_prop_to_world.m_Matrix.col, sizeof(M));
	struct SBreakBehaviourData *dislodge = &dpl_ptr32<struct SBreakBehaviourData>(prop_data.m_header->m_break_behaviour)[prop_data.m_prop->m_break_behaviour_index];
	PHobject *obj = smash_data.m_fragment->m_physics_object;
	float pivot[4] = {dislodge->m_float_data[0], dislodge->m_float_data[1], dislodge->m_float_data[2], 0.0f};
	float T[4][4];
	memcpy(T, phObjectTransform((PHbaseObj *)obj), sizeof(T));
	float ws_pivot[4];
	for (int k = 0; k < 4; ++k) {
		ws_pivot[k] = T[0][k] * pivot[0] + T[1][k] * pivot[1] + T[2][k] * pivot[2] + T[3][k] * pivot[3];
	}
	float cv[4], imp[4];
	memcpy(cv, &smash_data.m_collider_velocity.m_Vector, sizeof(cv));
	memcpy(imp, &smash_data.m_impact_point.m_Vector, sizeof(imp));
	float r[4];
	for (int k = 0; k < 4; ++k) {
		r[k] = imp[k] - ws_pivot[k];
	}
	// torque = r x v
	float tq[4] = {r[1] * cv[2] - cv[1] * r[2], r[2] * cv[0] - cv[2] * r[0], r[0] * cv[1] - cv[0] * r[1], 0.0f};
	float torque = sqrtf(((tq[0] * tq[0] + tq[1] * tq[1]) + tq[2] * tq[2]) + 0.0f * 0.0f);
	float angle = torque * _4prop_g_dislodge_strength_to_movement_scale;
	angle = fminf(angle, _4prop_g_dislodge_max_angle);
	angle = fmaxf(angle, 0.0f);
	const float kEps = BITCAST(float, 0x3727c5acu);
	if (!(kEps < angle) || !(kEps < torque)) {
		smash_data.m_collide = true;
		smash_data.m_smash_result = (ESmashResult)1;
		return;
	}
	float inv = 1.0f / torque;
	float half = angle * 0.5f;
	float axis[4];
	for (int k = 0; k < 4; ++k) {
		axis[k] = tq[k] * inv;
	}
	for (int k = 0; k < 3; ++k) {
		axis[k] = vu0_add(0.0f, axis[k]);   // vadd.xyz vf0+ (asm 0x279ca4)
	}
	axis[3] = 0.0f;
	float q = 1.0f / sqrtf((axis[0] * axis[0] + axis[1] * axis[1]) + axis[2] * axis[2]);   // vrsqrt
	for (int k = 0; k < 4; ++k) {
		axis[k] = axis[k] * q;
	}
	float s = vu0_sin(half);
	float c = vu0_cos(half);
	float qr[4] = {axis[0] * s, axis[1] * s, axis[2] * s, c};
	struct MAq original = MAq::construct(initial_prop_to_world);
	float qo[4];
	memcpy(qo, &original.m_Quaternion, sizeof(qo));
	float conj[4] = {0.0f - qo[0], 0.0f - qo[1], 0.0f - qo[2], qo[3]};
	float qb[4];
	memcpy(qb, phObjectOrientation(obj), sizeof(qb));
	float A[4], B[4];
	HAQuatMul(A, qr, qb);
	HAQuatMul(B, A, conj);
	float len2 = ((B[0] * B[0] + B[1] * B[1]) + B[2] * B[2]) + B[3] * B[3];
	float rs = 1.0f / sqrtf(len2);   // rsqrt.s
	for (int k = 0; k < 4; ++k) {
		B[k] = B[k] * rs;
	}
	// acos(B.w) approximation
	float w = B[3];
	float cur;
	if (w < 0.0f) {
		w = -w;
		float poly = w * BITCAST(float, 0xbc996e30u);
		float root = sqrtf(1.0f - w);
		poly = poly + BITCAST(float, 0x3d981627u);
		poly = poly * w;
		poly = poly - BITCAST(float, 0x3e593484u);
		poly = poly * w;
		poly = poly + BITCAST(float, 0x3fc90da4u);
		poly = poly * root;
		cur = BITCAST(float, 0x40490fdbu) - poly;
	} else {
		float poly = w * BITCAST(float, 0xbc996e30u);
		float root = sqrtf(1.0f - w);
		poly = poly + BITCAST(float, 0x3d981627u);
		poly = poly * w;
		poly = poly - BITCAST(float, 0x3e593484u);
		poly = poly * w;
		poly = poly + BITCAST(float, 0x3fc90da4u);
		cur = poly * root;
	}
	float cur_angle = cur + cur;
	float t = fmaxf(0.0f, cur_angle - _4prop_g_dislodge_max_angle) / cur_angle;
	struct MAq orientation;
	memcpy(&orientation.m_Quaternion, A, sizeof(A));
	struct MAq new_orientation = orientation.slerp(original, t);
	struct MAv3 ms_pivot;
	float pv3[4] = {vu0_add(0.0f, pivot[0]), vu0_add(0.0f, pivot[1]), vu0_add(0.0f, pivot[2]), 0.0f};   // vadd.xyz vf0+ (asm 0x279ee0)
	memcpy(&ms_pivot.m_Vector, pv3, sizeof(pv3));
	float ws_initial_pivot[4];
	for (int k = 0; k < 4; ++k) {
		ws_initial_pivot[k] = M[0][k] * pivot[0] + M[1][k] * pivot[1] + M[2][k] * pivot[2] + M[3][k] * pivot[3];
	}
	for (int k = 0; k < 3; ++k) {
		ws_initial_pivot[k] = vu0_add(0.0f, ws_initial_pivot[k]);   // vadd.xyz vf0+ (asm 0x279f10)
	}
	ws_initial_pivot[3] = 0.0f;
	struct MAv3 rotated = ms_pivot.rotate(new_orientation);
	float rot[4];
	memcpy(rot, &rotated.m_Vector, sizeof(rot));
	float np[4] = {vu0_add(0.0f, M[3][0]), vu0_add(0.0f, M[3][1]), vu0_add(0.0f, M[3][2]), 0.0f};   // vadd.xyz vf0+ (asm 0x279f38)
	for (int k = 0; k < 4; ++k) {
		np[k] = (np[k] + ws_initial_pivot[k]) - rot[k];
	}
	struct MAv3 new_position;
	memcpy(&new_position.m_Vector, np, sizeof(np));
	phObjectPositionAndOrientationSet((PHbaseObj *)obj, &new_position, &new_orientation);
	smash_data.m_collide = true;
	smash_data.m_smash_result = (ESmashResult)1;
}

// 0x279f98 PropManager::SmashBreakHinge
void PropManager::SmashBreakHinge(struct SmashData &smash_data, struct prop__CPropData &prop_data) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 prop_to_world;
	// PHobject *physics_object;
	// struct MAv4 ms_hinge_axis;
	// struct MAv4 ms_zero;
	// struct MAv4 ws_zero;
	// struct SCreatePhysical3 frag;
	// uint128_t t1;
	// uint128_t t2;
	// struct MAv3 impulse;
	// struct MAv3 where;
	// MAreal dummy;
	// MAreal z;
	// MAreal y;
	// MAreal x;
	// struct MAv4 result;
	if (smash_data.m_fragment != nullptr) {
		smash_data.m_collide = true;
		smash_data.m_smash_result = (ESmashResult)1;
		return;
	}
	struct MAm4 inertial_to_world = *smash_data.m_instance_to_world * prop_data.m_inertial_frame_to_model;
	struct SPhysicsObjectData physics_object_data = prop_data.GetPhysicsObjectData();
	struct MAv4 zero;
	memset(&zero, 0, sizeof(zero));
	PHobject *obj = prop__CreatePhysicsObject(physics_object_data, inertial_to_world, zero, zero);
	if (obj == nullptr) {
		smash_data.m_smash_result = (ESmashResult)0;
		smash_data.m_collide = true;
		return;
	}
	phObjectCollisionGroupSet((PHbaseObj *)obj, 6);
	phObjectSetLineCheck((PHbaseObj *)obj, phObjectGetLineCheck((PHbaseObj *)obj) ^ 0x40);
	if (smash_data.m_colliding_object != nullptr) {
		phEngineAddAdditionalCollisionPair(g_physics_engine, obj, smash_data.m_colliding_object);
	} else {
		float cv[4], ip[4];
		memcpy(cv, &smash_data.m_collider_velocity.m_Vector, sizeof(cv));
		memcpy(ip, &smash_data.m_impact_point.m_Vector, sizeof(ip));
		float imp[4] = {0.0f + cv[0] * _4prop_g_fake_collider_mass, 0.0f + cv[1] * _4prop_g_fake_collider_mass,
		                0.0f + cv[2] * _4prop_g_fake_collider_mass, 0.0f};
		float pt[4] = {0.0f + ip[0], 0.0f + ip[1], 0.0f + ip[2], 0.0f};
		struct MAv3 impulse, point;
		memcpy(&impulse.m_Vector, imp, sizeof(imp));
		memcpy(&point.m_Vector, pt, sizeof(pt));
		phObjectApplyImpulse(obj, &impulse, &point);
	}
	struct SPropData *prop = prop_data.m_prop;
	struct SBreakBehaviourData *hinge = &dpl_ptr32<struct SBreakBehaviourData>(prop_data.m_header->m_break_behaviour)[prop->m_break_behaviour_index];
	float m[4][4];
	memcpy(m, &inertial_to_world.m_Matrix.col, sizeof(m));
	float axis[4] = {hinge->m_float_data[0], hinge->m_float_data[1], hinge->m_float_data[2], 0.0f};
	float position[4] = {hinge->m_float_data[3], hinge->m_float_data[4], hinge->m_float_data[5], 1.0f};
	float ws_axis[4], ws_position[4];
	for (int k = 0; k < 4; ++k) {
		ws_axis[k] = m[0][k] * axis[0] + m[1][k] * axis[1] + m[2][k] * axis[2] + m[3][k] * axis[3];
		ws_position[k] = m[0][k] * position[0] + m[1][k] * position[1] + m[2][k] * position[2] + m[3][k] * position[3];
	}
	float ms_zero[4], ws_zero[4];
	if (fabsf(axis[0]) < fabsf(axis[1])) {
		float z[4] = {1.0f, 0.0f, 0.0f, 0.0f};
		memcpy(ms_zero, z, sizeof(z));
		memcpy(ws_zero, m[0], sizeof(ws_zero));
	} else {
		float z[4] = {0.0f, 1.0f, 0.0f, 0.0f};
		memcpy(ms_zero, z, sizeof(z));
		memcpy(ws_zero, m[1], sizeof(ws_zero));
	}
	struct SCreatePhysical3 create;
	memset(&create, 0, sizeof(create));
	create.m_base.m_graphics_to_physics = &prop->m_model_to_inertial_frame;
	create.m_base.m_physics_object = obj;
	create.m_base.m_model_handle = smash_data.m_model_handle;
	create.m_base.m_pre_collision_callbacks = prop->m_num_fragments != 0;
	create.m_base.m_region_id = smash_data.m_region_id;
	create.m_base.m_prop_overrides.m_overrides = 0;   // PS2: only this byte of the overrides is set
	memcpy(&create.m_ms_position.m_Vector, position, sizeof(position));
	memcpy(&create.m_ms_axis.m_Vector, axis, sizeof(axis));
	memcpy(&create.m_ms_zero.m_Vector, ms_zero, sizeof(ms_zero));
	memcpy(&create.m_ws_position.m_Vector, ws_position, sizeof(ws_position));
	memcpy(&create.m_ws_axis.m_Vector, ws_axis, sizeof(ws_axis));
	memcpy(&create.m_ws_zero.m_Vector, ws_zero, sizeof(ws_zero));
	create.m_joint_type = 1;
	create.m_initial_joint_position = 0.0f;
	const float kAngleScale = BITCAST(float, 0x38d67744u);
	const float kPi = BITCAST(float, 0x40490fdbu);
	uint32_t limits = hinge->m_uint_data[0];
	if (limits == 0) {
		create.m_lower_limit = BITCAST(float, 0xf149f2cau);   // -1e30
	} else {
		create.m_lower_limit = (float)(int32_t)(limits & 0xffff) * kAngleScale - kPi;
	}
	limits = hinge->m_uint_data[0];
	if (limits == 0) {
		create.m_upper_limit = BITCAST(float, 0x7149f2cau);   // 1e30
	} else {
		create.m_upper_limit = (float)(limits >> 16) * kAngleScale - kPi;
	}
	create.m_spring_constant = 0.0f;
	create.m_damping_constant = BITCAST(float, 0x3dcccccdu);
	create.m_limit_restitution = 0.0f;
	void_FragmentManager *fragments = (void_FragmentManager *)_7hamster_g_aSingletons[0x59];
	fragments->CreateFragmentImpl(create, fragments->m_physical, &smash_data.m_fragment);
	smash_data.m_collide = false;
	smash_data.m_smash_result = (ESmashResult)1;
}

// 0x27a360 PropManager::CreateOneShotParticleEffects
void PropManager::CreateOneShotParticleEffects(MAm4ref instance_to_world, struct const_iterator_var begin, struct const_iterator_var end) {
	// locals in the PS2 build (incl. inlined callees):
	// struct const_iterator_var attractor;
	// struct CParticleEffectData *effect_data;
	// struct MAm4 effect_to_world;
	struct attractor__Base *attractor = begin.m_iter;
	if (attractor == end.m_iter) {
		return;
	}
	CParticleEffectManager *effects = (CParticleEffectManager *)_7hamster_g_aSingletons[0x7a];
	do {
		if ((attractor->m_flags >> 10) == 7) {   // particle effect attractor
			struct SAttractorParticleEffect *pe = (struct SAttractorParticleEffect *)attractor;
			uint16_t eflags = pe->m_effect_flags;
			if (!(eflags & 1) && (eflags & 2)) {
				uint32_t uid = ((uint32_t)pe->m_effect_uid_hi << 16) | pe->m_effect_uid_lo;
				struct CParticleEffectData *effect_data = effects->GetEffect((Type)uid);
				if (effect_data != nullptr && !effect_data->IsContinuous()) {
					struct MAv4 pos = attractor->GetPosition();
					float m[4][4], p[4];
					memcpy(m, &instance_to_world.m_Matrix.col, sizeof(m));
					memcpy(p, &pos.m_Vector, sizeof(p));
					float e[4][4] = {{1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 0.0f, 0.0f}};
					for (int k = 0; k < 4; ++k) {
						e[3][k] = m[0][k] * p[0] + m[1][k] * p[1] + m[2][k] * p[2] + m[3][k] * p[3];
					}
					struct MAm4 effect_to_world;
					memcpy(&effect_to_world.m_Matrix.col, e, sizeof(e));
					effects->AddOneShotParticleEffect((Type)uid, effect_to_world);
				}
			}
		}
		uint32_t size = unsigned_int_attractor__impl__GetSize_void_((uint32_t)attractor->m_flags >> 10);
		attractor = (struct attractor__Base *)((uint8_t *)attractor + size);
	} while (attractor != end.m_iter);
}

// 0x27a4e0 PropManager::RandomiseFragmentVelocities
void PropManager::RandomiseFragmentVelocities(struct MAv4 &frag_vel, struct MAv4 &frag_ang_vel, struct MAv4 unused2, MAv4ref ws_frag_pos, MAv4ref collider_velocity) {
	// locals in the PS2 build (incl. inlined callees):
	// float scatter_vel;
	// float ang_scatter_vel;
	// struct PHLineCollisionParameters in;
	// struct PHLineCollisionResult out;
	// MAreal result;
	// MAreal dummy;
	// float mx;
	// uint128_t t1;
	// uint128_t t2;
	// struct MAv4 &rhs;
	float cv[4], wp[4];
	memcpy(cv, &collider_velocity.m_Vector, sizeof(cv));
	memcpy(wp, &ws_frag_pos.m_Vector, sizeof(wp));
	float speed = sqrtf(((cv[0] * cv[0] + cv[1] * cv[1]) + cv[2] * cv[2]) + 0.0f * 0.0f);
	float fv[4];
	for (int k = 0; k < 4; ++k) {
		fv[k] = cv[k] * _4prop_g_fragment_velocity_scale;
	}
	memcpy(&frag_vel.m_Vector, fv, sizeof(fv));
	float scatter_vel = speed * _4prop_g_fragment_velocity_randomiser;
	float ang_scatter_vel = speed * _4prop_g_fragment_ang_velocity_randomiser;
	float lo = -scatter_vel;
	float r = maRand();
	float alo = -ang_scatter_vel;
	float range = scatter_vel - lo;
	float arange = ang_scatter_vel - alo;
	float x = r * range + lo;
	r = maRand();
	float y = (r * range + lo) + _4prop_g_fragment_velocity_upward;
	r = maRand();
	float z = r * range + lo;
	memcpy(fv, &frag_vel.m_Vector, sizeof(fv));
	fv[0] = fv[0] + x;
	fv[1] = fv[1] + y;
	fv[2] = fv[2] + z;
	fv[3] = fv[3] + 0.0f;
	memcpy(&frag_vel.m_Vector, fv, sizeof(fv));
	r = maRand();
	float ax = r * arange + alo;
	r = maRand();
	float ay = r * arange + alo;
	r = maRand();
	float az = r * arange + alo;
	float av[4];
	memcpy(av, &frag_ang_vel.m_Vector, sizeof(av));
	av[0] = av[0] + ax;
	av[1] = av[1] + ay;
	av[2] = av[2] + az;
	av[3] = av[3] + 0.0f;
	memcpy(&frag_ang_vel.m_Vector, av, sizeof(av));
	struct PHLineCollisionParameters in;
	struct PHLineCollisionResult out;
	memset(&in, 0, sizeof(in));
	memset(&out, 0, sizeof(out));
	in.exclude = nullptr;
	float pt[4] = {0.0f + wp[0], 0.0f + wp[1], 0.0f + wp[2], 0.0f};
	memcpy(fv, &frag_vel.m_Vector, sizeof(fv));
	float dir[4] = {0.0f + fv[0], 0.0f + fv[1], 0.0f + fv[2], 0.0f};
	memcpy(&in.point, pt, sizeof(pt));
	memcpy(&in.direction, dir, sizeof(dir));
	in.length = BITCAST(float, 0x3c088889u);   // 1/120
	in.lineCheck = 0x20;
	phLineCollision(g_physics_engine, &in, &out, 1, 0.0f, nullptr, nullptr, 4);   // result unused
}

// 0x27a6d0 PropManager::CreateRuntimeProp
struct Handle PropManager::CreateRuntimeProp(struct CreationData &creation_data) {
	// locals in the PS2 build (incl. inlined callees):
	// bool low_priority;
	// struct prop__CPropData prop_data;
	// struct MAm4 prop_to_world;
	// PHobject *physics_object;
	// struct prop__RuntimeProp *rtprop;
	// struct prop__CPropData &prop_data;
	// struct CAutoPtr_PropDataModule_int_ *iter;
	// size_t index;
	// unsigned int nContainerID;
	bool low_priority = (creation_data.m_creation_flags & 1) != 0;
	link_prop__RuntimeProp_ri__chain__impl__DefaultGroupId_ *free_head = &m_free_runtime_props;
	bool free_empty = false;
	if (m_free_runtime_props.m_next == free_head) {
		free_empty = m_free_runtime_props.m_prev == m_free_runtime_props.m_next;
	}
	if (free_empty) {
		if (low_priority) {
			return _4prop_InvalidHandle;
		}
		struct prop__RuntimeProp *oldest = (struct prop__RuntimeProp *)m_used_runtime_props.m_prev;
		if (!((oldest->m_state >> 1) & 1)) {
			return _4prop_InvalidHandle;
		}
		DeleteRuntimeProp(*oldest, true);
	}
	// prop::CPropData prop_data; FindPropData(...) inlined
	struct prop__CPropData prop_data;
	memset(&prop_data, 0, sizeof(prop_data));
	prop_data.m_overrides.m_overrides = 0;
	bool found = false;
	{
		PropDataManager *mgr = (PropDataManager *)_7hamster_g_aSingletons[0x39];
		CAutoPtr_PropDataModule_int_ *iter = &mgr->m_module.m_array[0];
		CAutoPtr_PropDataModule_int_ *end = iter + mgr->m_module.m_size;
		uint32_t nContainerID = creation_data.m_model_handle.handle_m >> 16;
		for (; iter != end; ++iter) {
			PropDataModule *module = iter->m_pPointer;
			if (module->m_header != nullptr && module->m_header->m_container_id == nContainerID) {
				found = module->GetPropData(creation_data.m_model_handle, prop_data);
				break;
			}
		}
	}
	if (!found) {
		return _4prop_InvalidHandle;
	}
	struct MAm4 prop_to_world = creation_data.m_instance_to_world * prop_data.m_inertial_frame_to_model;
	PHobject *physics_object = nullptr;
	if (prop_data.m_prop->m_unsmashed_physics_model_index != 0xffff) {
		struct SPhysicsObjectData physics_object_data = prop_data.GetPhysicsObjectData();
		physics_object = prop__CreatePhysicsObject(physics_object_data, prop_to_world, creation_data.m_velocity, creation_data.m_ang_velocity);
		if (physics_object == nullptr) {
			return _4prop_InvalidHandle;
		}
	}
	struct prop__RuntimeProp *rtprop;
	if (!low_priority) {
		void_ri__chain__insert_prop__RuntimeProp__ri__chain__impl__DefaultGroupId_(*m_used_runtime_props.m_next, *m_free_runtime_props.m_next);
		rtprop = (struct prop__RuntimeProp *)m_used_runtime_props.m_next;
	} else {
		void_ri__chain__insert_prop__RuntimeProp__ri__chain__impl__DefaultGroupId_(m_used_runtime_props, *m_free_runtime_props.m_next);
		rtprop = (struct prop__RuntimeProp *)m_used_runtime_props.m_prev;
	}
	return rtprop->Create(prop_to_world, creation_data, prop_data, physics_object);
}

// 0x27a8b8 PropManager::CreateRuntimeProp
struct Handle PropManager::CreateRuntimeProp(struct RuntimeInstRef instance_ref, struct CreationData &creation_data) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 identity;
	// struct CreationData create_rtprop;
	// struct Handle prop_handle;
	// struct MAm4 result;
	// uint128_t t2;
	// uint128_t t1;
	// uint32_t instance_index;
	// uint32_t index;
	// uint16_t handle;
	// unsigned int nContainerID;
	// unsigned int nId;
	// unsigned int bit;
	struct static_inst__Region *region = instance_ref.m_region;
	uint32_t index = instance_ref.m_index;
	struct static_inst__Instance *inst = &dpl_ptr32<static_inst__Instance>(region->m_config.m_instance_data->m_instances)[index];
	struct CreationData data = creation_data;
	uint32_t h = inst->m_position_y >> 16;   // lhu 0xa
	data.m_model_handle.handle_m = ((h >> 10) << 16) | (h & 0x3ff);
	data.m_region_id.xz = region->m_config.m_region_id.xz;
	struct MAm4 identity;
	float id[4][4] = {{1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 0.0f, 1.0f}};
	memcpy(&identity.m_Matrix.col, id, sizeof(id));
	if (creation_data.m_instance_to_world.approxEqual(identity)) {
		if ((int32_t)inst->m_position_x < 0) {
			data.m_instance_to_world = inst->GetRotationOnlyTransform();
		} else {
			float *t = phInstanceTransform(inst);
			memcpy(&data.m_instance_to_world.m_Matrix.col, t, 64);
		}
	}
	struct Handle handle = CreateRuntimeProp(data);
	if (handle.m_runtime_prop == _4prop_InvalidHandle.m_runtime_prop && handle.m_issue_number == _4prop_InvalidHandle.m_issue_number) {
		return handle;
	}
	region->m_instance_state.m_disabled.m_bits[index >> 5] |= 1u << (index & 0x1f);
	return handle;
}

// 0x27ab00 PropManager::UpdateRuntimeProp
void PropManager::UpdateRuntimeProp(struct Handle prop_handle, MAm4ref prop_to_world) {
	// locals in the PS2 build (incl. inlined callees):
	// struct prop__RuntimeProp &rtprop;
	// struct Handle prop_handle;
	// struct MAv4 result;
	// MAreal dummy;
	if (!(prop_handle.m_runtime_prop != nullptr && prop_handle.m_runtime_prop->m_issue_number == prop_handle.m_issue_number)) {
		return;
	}
	prop__RuntimeProp *rtprop = prop_handle.m_runtime_prop;
	if (rtprop->m_steps_since_last_update == 0) {
		return;
	}
	float p[4], q[4];
	memcpy(p, &prop_to_world.m_Matrix.col[3], sizeof(p));
	memcpy(q, &rtprop->m_update_prop_to_world.m_Matrix.col[3], sizeof(q));
	float s = 1.0f / (float)rtprop->m_steps_since_last_update;   // unsigned -> float
	float v[4];
	for (int k = 0; k < 4; ++k) {
		v[k] = (p[k] - q[k]) * s;
	}
	struct MAv4 ang = DetermineAngularVelocity(prop_to_world, rtprop->m_update_prop_to_world);
	float s2 = 1.0f / (float)rtprop->m_steps_since_last_update;
	float av[4];
	memcpy(av, &ang.m_Vector, sizeof(av));
	for (int k = 0; k < 4; ++k) {
		av[k] = av[k] * s2;
	}
	rtprop->UpdatePosition(prop_to_world);
	struct MAv4 velocity, ang_velocity;
	memcpy(&velocity.m_Vector, v, sizeof(v));
	memcpy(&ang_velocity.m_Vector, av, sizeof(av));
	rtprop->UpdateVelocity(velocity, ang_velocity);
	rtprop->m_steps_since_last_update = 0;
}

// 0x27ac58 PropManager::FindRuntimeProps
bool PropManager::FindRuntimeProps(MAv4ref where, MAreal radius, struct prop__IFindRuntimeProps &find_results) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal radiusSq;
	// struct const_iterator_prop__RuntimeProp_ri__chain__impl__DefaultGroupId_ rtp;
	// MAreal result;
	// uint32_t issue_number;
	float w[4];
	memcpy(w, &where.m_Vector, sizeof(w));
	float radiusSq = radius * radius;
	link_prop__RuntimeProp_ri__chain__impl__DefaultGroupId_ *end = &m_used_runtime_props;
	for (link_prop__RuntimeProp_ri__chain__impl__DefaultGroupId_ *p = m_used_runtime_props.m_next; p != end; p = p->m_next) {
		prop__RuntimeProp *rtprop = static_cast<prop__RuntimeProp *>(p);
		MAm4ref m = rtprop->GetPropToWorld();
		float pos[4];
		memcpy(pos, &m.m_Matrix.col[3], sizeof(pos));
		float d[4];
		for (int k = 0; k < 4; ++k) {
			d[k] = pos[k] - w[k];
			d[k] = d[k] * d[k];
		}
		float distSq = (d[0] + d[1]) + d[2];
		if (distSq < radiusSq) {
			// dpl.h gives prop::IFindRuntimeProps::AddResult the static_inst::IFindInstances signature; the
			// original is AddResult(Handle rtprop_handle, MAreal dist_sq) (vtable[2]). Same registers on the
			// PS2: $5 -> the 8-byte {runtime prop, issue number}, $f12 = dist_sq.
			struct RuntimeInstRef handle_bytes;
			memset(&handle_bytes, 0, sizeof(handle_bytes));
			handle_bytes.m_region = (static_inst__Region *)rtprop;
			handle_bytes.m_index = rtprop->m_issue_number;
			if (!find_results.AddResult(handle_bytes, distSq, 0.0f)) {
				return false;
			}
		}
	}
	return true;
}

// 0x27ad30 PropManager::DetermineAngularVelocity
struct MAv4 PropManager::DetermineAngularVelocity(MAm4ref inst2_to_world, MAm4ref inst1_to_world) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAm4 cpm_x_i2wR;
	// struct MAm4 i2wR;
	// struct MAm4 w2iR;
	// struct MAm4 cpm;
	// uint128_t t2;
	// uint128_t t1;
	float a[4][4], b[4][4];
	memcpy(a, &inst2_to_world.m_Matrix.col, sizeof(a));
	memcpy(b, &inst1_to_world.m_Matrix.col, sizeof(b));
	float diff[4][4], rot[4][4];
	for (int c = 0; c < 4; ++c) {
		for (int k = 0; k < 4; ++k) {
			diff[c][k] = a[c][k] - b[c][k];
			rot[c][k] = c < 3 ? b[c][k] : 0.0f - 0.0f;
		}
	}
	struct MAm4 delta, rotation, transposed;
	memcpy(&delta.m_Matrix.col, diff, sizeof(diff));
	memcpy(&rotation.m_Matrix.col, rot, sizeof(rot));
	memset(&transposed, 0, sizeof(transposed));
	transposed.getTranspose(rotation);
	struct MAm4 product = delta * transposed;
	float pc[4][4];
	memcpy(pc, &product.m_Matrix.col, sizeof(pc));
	float r[4] = {pc[1][2], pc[2][0], pc[0][1], 0.0f};
	struct MAv4 result;
	memcpy(&result.m_Vector, r, sizeof(r));
	return result;
}

// 0x27ae00 PropManager::DeleteRuntimeProps
void PropManager::DeleteRuntimeProps(union RegionId region_id) {
	// locals in the PS2 build (incl. inlined callees):
	// struct iterator_prop__RuntimeProp_ri__chain__impl__DefaultGroupId_ p;
	// struct link_prop__RuntimeProp_ri__chain__impl__DefaultGroupId_ *elem;
	// uint32_t issue_number;
	// struct Handle prop_handle;
	link_prop__RuntimeProp_ri__chain__impl__DefaultGroupId_ *end = &m_used_runtime_props;
	link_prop__RuntimeProp_ri__chain__impl__DefaultGroupId_ *p = m_used_runtime_props.m_next;
	while (p != end) {
		prop__RuntimeProp *rtprop = static_cast<prop__RuntimeProp *>(p);
		p = p->m_next;
		if (rtprop->m_region_id.xz == region_id.xz) {
			struct Handle prop_handle = {rtprop, rtprop->m_issue_number};
			DeleteRuntimeProp(prop_handle, true);
		}
	}
}

// 0x27aea0 prop::CreatePhysicsObject
PHobject *prop__CreatePhysicsObject(struct SPhysicsObjectData &physics_object_data, MAm4ref inst_to_world, MAv4ref vel, MAv4ref ang_vel) {
	// locals in the PS2 build (incl. inlined callees):
	// PHobject *physics_object;
	// PHmodelList *physics_model_list;
	// struct PHcollisionModel *collision_model;
	// struct MAv3 position;
	// struct MAq orientation;
	// struct MAv3 v3velocity;
	// struct MAv3 v3ang_velocity;
	// struct MAv3 moments_of_inertia;
	// unsigned int nContainerID;
	// struct CAutoPtr_SuperRegionPhysicsDataModule_int_ *i;
	// size_t index;
	// struct MAm4 &m;
	PHobject *physics_object = nullptr;
	SuperRegionPhysicsDataManager *mgr = (SuperRegionPhysicsDataManager *)_7hamster_g_aSingletons[0x33];
	uint32_t nContainerID = physics_object_data.m_model_handle.handle_m >> 16;   // lhu of the high half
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
	// dpl.h: phGetModel returns the collision model pointer as an int (type lost)
	struct PHcollisionModel *collision_model =
	    (struct PHcollisionModel *)phGetModel((MMmodelList *)physics_model_list, (int)physics_object_data.m_physics_model_index);
	float m[4][4];
	memcpy(m, &inst_to_world.m_Matrix.col, sizeof(m));
	struct MAv3 position;
	float pos[4] = {0.0f + m[3][0], 0.0f + m[3][1], 0.0f + m[3][2], 0.0f};
	memcpy(&position.m_Vector, pos, sizeof(pos));
	struct MAq orientation = MAq::construct(inst_to_world);
	float v[4], av[4];
	memcpy(v, &vel.m_Vector, sizeof(v));
	memcpy(av, &ang_vel.m_Vector, sizeof(av));
	struct MAv3 v3velocity, v3ang_velocity, moments_of_inertia;
	float v3[4] = {0.0f + v[0], 0.0f + v[1], 0.0f + v[2], 0.0f};
	float a3[4] = {0.0f + av[0], 0.0f + av[1], 0.0f + av[2], 0.0f};
	memcpy(&v3velocity.m_Vector, v3, sizeof(v3));
	memcpy(&v3ang_velocity.m_Vector, a3, sizeof(a3));
	moments_of_inertia = physics_object_data.m_mass_moments_of_inertia;
	phObjectCreate(g_physics_engine, collision_model, &position, &orientation, &physics_object);
	if (physics_object == nullptr) {
		return nullptr;
	}
	phObjectMassSet(physics_object, physics_object_data.m_mass);
	phObjectMassTensorSet(physics_object, &moments_of_inertia);
	phObjectVelocitySet(physics_object, &v3velocity);
	phObjectAngularMomentumSet(physics_object, &v3ang_velocity);
	return physics_object;
}

// 0x27b060 PropManager::Draw
void PropManager::Draw(struct MAm4 &camera_to_world, struct CAutoPtr_IViewport_Draw_int_ viewport) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SDrawHelper draw_helper;
	// struct const_iterator_prop__RuntimeProp_ri__chain__impl__DefaultGroupId_ p;
	SDrawHelper draw_helper(camera_to_world, CAutoPtr_IViewport_int_{viewport.m_pPointer});
	link_prop__RuntimeProp_ri__chain__impl__DefaultGroupId_ *end = (link_prop__RuntimeProp_ri__chain__impl__DefaultGroupId_ *)&m_used_runtime_props;
	for (link_prop__RuntimeProp_ri__chain__impl__DefaultGroupId_ *p = m_used_runtime_props.m_next; p != end; p = p->m_next) {
		static_cast<prop__RuntimeProp *>(p)->Draw(draw_helper);
	}
}

// 0x27b0c0 PropManager::FindPropData
bool PropManager::FindPropData(PI_MODEL_HANDLE model_handle, struct prop__CPropData &prop_data) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_PropDataModule_int_ *iter;
	// size_t index;
	// unsigned int nContainerID;
	PropDataManager *mgr = (PropDataManager *)_7hamster_g_aSingletons[0x39];
	CAutoPtr_PropDataModule_int_ *iter = &mgr->m_module.m_array[0];
	CAutoPtr_PropDataModule_int_ *end = iter + mgr->m_module.m_size;
	for (; iter != end; ++iter) {
		PropDataModule *module = iter->m_pPointer;
		if (module->m_header != nullptr && module->m_header->m_container_id == (model_handle.handle_m >> 16)) {
			return module->GetPropData(model_handle, prop_data);
		}
	}
	return false;
}

// 0x27b138 PropManager::IsSmashableInstanceType
bool PropManager::IsSmashableInstanceType(EType__68_23232 type) {
	return (uint32_t)type - 1u < 3u;   // sltiu: unsigned
}

// 0x27b148 PropManager::UpdateRuntimeProp
void PropManager::UpdateRuntimeProp(struct Handle prop_handle, MAm4ref prop_to_world, MAv4ref velocity, MAv4ref ang_velocity) {
	// locals in the PS2 build (incl. inlined callees):
	// struct Handle prop_handle;
	// MAreal s;
	// MAreal dummy;
	if (!(prop_handle.m_runtime_prop != nullptr && prop_handle.m_runtime_prop->m_issue_number == prop_handle.m_issue_number)) {
		return;
	}
	prop__RuntimeProp *rtprop = prop_handle.m_runtime_prop;
	rtprop->UpdatePosition(prop_to_world);
	const float k = BITCAST(float, 0x3c088889u);   // 1/120
	float v[4], av[4];
	memcpy(v, &velocity.m_Vector, sizeof(v));
	memcpy(av, &ang_velocity.m_Vector, sizeof(av));
	for (int i = 0; i < 4; ++i) {
		v[i] = v[i] * k;
		av[i] = av[i] * k;
	}
	struct MAv4 vel, angVel;
	memcpy(&vel.m_Vector, v, sizeof(v));
	memcpy(&angVel.m_Vector, av, sizeof(av));
	rtprop->UpdateVelocity(vel, angVel);
	rtprop->m_steps_since_last_update = 0;
}

// 0x27b1f0 PropManager::DeleteRuntimeProp
void PropManager::DeleteRuntimeProp(struct Handle prop_handle, bool call_callback) {
	// locals in the PS2 build (incl. inlined callees):
	// struct Handle prop_handle;
	if (prop_handle.m_runtime_prop != nullptr && prop_handle.m_runtime_prop->m_issue_number == prop_handle.m_issue_number) {
		DeleteRuntimeProp(*prop_handle.m_runtime_prop, call_callback);
	}
}

// 0x27b248 PropManager::SetPropDrawDistance
void PropManager::SetPropDrawDistance(struct Handle prop_handle, MAreal draw_distance) {
	// locals in the PS2 build (incl. inlined callees):
	// struct Handle prop_handle;
	if (prop_handle.m_runtime_prop != nullptr && prop_handle.m_runtime_prop->m_issue_number == prop_handle.m_issue_number) {
		prop_handle.m_runtime_prop->SetDrawDistance(draw_distance);
	}
}

// 0x27b2a0 PropManager::DeleteRuntimeProp
void PropManager::DeleteRuntimeProp(struct prop__RuntimeProp &rtprop, bool call_callback) {
	// locals in the PS2 build (incl. inlined callees):
	// struct link_prop__RuntimeProp_ri__chain__impl__DefaultGroupId_ &what;
	auto *rtprop__p = &rtprop;
  ((prop__RuntimeProp *)(rtprop__p))->prop__RuntimeProp::Clear(call_callback);
  void_ri__chain__insert_prop__RuntimeProp__ri__chain__impl__DefaultGroupId_(*((link_prop__RuntimeProp_ri__chain__impl__DefaultGroupId_ *)&this->m_free_runtime_props), *((link_prop__RuntimeProp_ri__chain__impl__DefaultGroupId_ *)rtprop__p));
  return;
}

// 0x27b2e8 PropManager::ClearRuntimeProps
void PropManager::ClearRuntimeProps() {
  prop__RuntimeProp *this_00;
  bool bVar1;
  
  while( true ) {
    this_00 = (prop__RuntimeProp *)(this->m_used_runtime_props).m_next;
    bVar1 = false;
    if (this_00 == (prop__RuntimeProp *)&this->m_used_runtime_props) {
      bVar1 = (prop__RuntimeProp *)(this->m_used_runtime_props).m_prev == this_00;
    }
    if (bVar1) break;
    ((prop__RuntimeProp *)(this_00))->prop__RuntimeProp::Clear(true);
    void_ri__chain__insert_prop__RuntimeProp__ri__chain__impl__DefaultGroupId_(*((link_prop__RuntimeProp_ri__chain__impl__DefaultGroupId_ *) &this->m_free_runtime_props), *((link_prop__RuntimeProp_ri__chain__impl__DefaultGroupId_ *)this_00));
  }
  return;
}

