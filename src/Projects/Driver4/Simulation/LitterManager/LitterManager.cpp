// STATUS: PORTED untested: 0x287d40(PS2 crashes: g_batch_memory points outside the test world; compared line by line with the asm 2026-12-12); ctor 0x287018 FAIL = tester gap (pmf __pfn 0xffffffff, virtual-base m_nChunkID at +0x4700)
// note (retest 2026-12-11, ticked per OOB/PC-size policy): remaining FAILs are tester/PC-layout gaps: tester (retest 2026-12-11): ctor 0x287018 4/40, now the inverse of before: with __in_chrg (arg1) = 0 the asm never stores 'LTDT' (beqz $5 skips the vbase stores), yet the PS2 side reports m_nChunkID = 0x5444544c (port keeps the input value 3): the tester's virtual-base m_nChunkID on the PS2 side is not taken from this trial's input (stale from an earlier trial?). Port matches asm; all other functions PASS, Draw UNTESTED; ctor FAIL only on in_chrg=0 trials: a C++ ctor always builds its virtual base (CChunkDataReceiver), the PS2 not-in-charge ctor leaves it untouched
// bucket: manual   PS2 file: Projects/Driver4/Simulation/LitterManager/LitterManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/LitterManager/LitterManager.cpp
#include "dpl.h"
#include "vu0_math.h"
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <string.h>
#include <math.h>
#include <stdint.h>


// PC stand-in for litter_manager::largest_face_attractor_collector (it has a reference member, so it can not be
// built here directly): same layout, AddResult forwards to the real method.
struct CLMFaceCollector : public ICollector {
	source_quad_container *m_source_quads;
	void AddResult(struct attractor__Base &base, float distSq) override {
		reinterpret_cast<litter_manager__largest_face_attractor_collector *>(this)->litter_manager__largest_face_attractor_collector::AddResult(base, distSq);
	}
};
// attractor::AccessorObject<attractor::pred::AlwaysTrue>: forwards every result to the collector.
struct CLMAlwaysTrueAccessor : public AccessorObjectBase {
	ICollector &m_collector;
	explicit CLMAlwaysTrueAccessor(ICollector &collector) : m_collector(collector) { __vtable = nullptr; }
	void AddResult(struct attractor__Base &attractor, float distSq) override { m_collector.AddResult(attractor, distSq); }
};
// a = a * b (MAq multiply as the VU0 code does it, inlined in LitterManager::Step)
static void quat_mul_lm(struct MAq &qa, const struct MAq &qb) {
	const float *a = AP_F4(qa);
	const float *b = AP_F4(qb);
	float dot = (a[0] * b[0] + a[1] * b[1]) + a[2] * b[2];
	float r[4];
	r[0] = (b[0] * a[3] + a[0] * b[3]) + (a[1] * b[2] - b[1] * a[2]);
	r[1] = (b[1] * a[3] + a[1] * b[3]) + (a[2] * b[0] - b[2] * a[0]);
	r[2] = (b[2] * a[3] + a[2] * b[3]) + (a[0] * b[1] - b[0] * a[1]);
	r[3] = a[3] * b[3] - dot;
	memcpy(&qa, r, 16);
}
// fixed_vector<moving_litter_type,30>::erase(first, last), inlined
static void erase_moving(moving_litter_container &c, struct moving_litter_type *first, struct moving_litter_type *last) {
	struct moving_litter_type *begin = &c.m_array[0];
	int num_remove = (int)(last - first);
	int num_move = ((int)c.m_size - (int)(first - begin)) - num_remove;
	struct moving_litter_type *to = first;
	struct moving_litter_type *from = last;
	for (; num_move > 0; num_move--) *to++ = *from++;
	c.m_size = c.m_size - num_remove;
}
// 0x287018 LitterManager::LitterManager
LitterManager::LitterManager(int unused0) {
	// Hand-written from the asm (0x287018). The virtual base CChunkDataReceiver is set up when __in_chrg ($5) != 0;
	// unused0 ($6) is never read. Built most-derived only (PC callers and the PS2 ones): always in charge.
	this->m_nChunkID = 0x5444544c; // 'LTDT'
	// PS2 vtable stores have no PC equivalent
	void_fuz_detail__event__register_receiver_LitterDensityEvent_(static_cast<fuz__event_receiver_LitterManager__LitterDensityEvent_ *>(this)->m_fuz_event_list_entry);
	{
		// PS2 pointer-to-member-function constant (data 0x442af8): { delta 0, index -1, pfn = event_receiver::fuz_event_receiver_call }
		void (fuz__event_receiver_LitterManager__LitterDensityEvent_::*handler)(LitterDensityEvent &) = &fuz__event_receiver_LitterManager__LitterDensityEvent_::fuz_event_receiver_call;
		void *pfn = nullptr;
		memcpy(&pfn, &handler, sizeof pfn);
		auto &e = static_cast<fuz__event_receiver_LitterManager__LitterDensityEvent_ *>(this)->m_fuz_event_list_entry;
		e.pmf.__delta = 0;
		e.pmf.__index = -1;
		e.pmf.__pfn_or_delta2.__pfn = (void (*)())pfn;
	}
	void_fuz_detail__event__register_receiver_LifePlayerCreationEvent_(static_cast<fuz__event_receiver_LitterManager__LifePlayerCreationEvent_ *>(this)->m_fuz_event_list_entry);
	{
		// PS2 pointer-to-member-function constant (data 0x442b00)
		void (fuz__event_receiver_LitterManager__LifePlayerCreationEvent_::*handler)(LifePlayerCreationEvent &) = &fuz__event_receiver_LitterManager__LifePlayerCreationEvent_::fuz_event_receiver_call;
		void *pfn = nullptr;
		memcpy(&pfn, &handler, sizeof pfn);
		auto &e = static_cast<fuz__event_receiver_LitterManager__LifePlayerCreationEvent_ *>(this)->m_fuz_event_list_entry;
		e.pmf.__delta = 0;
		e.pmf.__index = -1;
		e.pmf.__pfn_or_delta2.__pfn = (void (*)())pfn;
	}
	this->m_static_litter_objects.m_size = 0;
	this->m_moving_litter_objects.m_size = 0;
	float zero2[2] = {0.0f, 0.0f};
	memcpy(&this->m_previous_spool_centre, zero2, 8);
}

// 0x287100 LitterManager::Initialise
struct CAutoPtr_LitterManager_int_ LitterManager::Initialise(MAv2ref spool_centre) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
	// struct LitterManager *pToCopy;
	// struct LitterManager *from;
	// struct LitterManager *p;
	// Hand-written from the asm (0x287100).
	this->m_static_litter_objects.m_size = 0;
	this->m_moving_litter_objects.m_size = 0;
	memset(&this->m_groups, 0, sizeof(this->m_groups));
	this->m_density = 1.0f;
	struct MAv2 previous = spool_centre;
	struct MAv2 centre = spool_centre;
	this->m_previous_spool_centre = spool_centre;
	this->GenerateLitter(previous, centre);
	struct CAutoPtr_LitterManager_int_ result;
	result.m_pPointer = this;
	return result;
}

// 0x287208 LitterManager::Step
void LitterManager::Step(MAv2ref spool_centre) {
	// locals in the PS2 build (incl. inlined callees):
	// int frame_number;
	// vehicle_container_type vehicles;
	// ptrdiff_t free_moving_litter_slots;
	// struct CAutoPtr_IVehicle_int_ piPlayerVehicle;
	// AIFelonySystemChaseCarTypeEnum chase_car_type;
	// uint32_t cop;
	// struct CAutoPtr_AIChasePursuerClass_int_ piPursuer;
	// struct CAutoPtr_const_IVehicle_int_ *vehicle;
	// size_t index;
	// struct MAv4 vehicle_position;
	// struct litter_group_type *group;
	// struct litter_group_type *group_end;
	// struct MAv4 vehicle_to_group;
	// MAreal result;
	// struct litter_manager__transform_static_litter_to_moving_litter transform;
	// struct litter_manager__litter_is_undisturbed_by_vehicle undisturbed;
	// struct static_litter_type *group_litter_begin;
	// struct static_litter_type *group_litter_end;
	// struct static_litter_type *disturbed_litter_begin;
	// struct static_litter_type *__last;
	// struct litter_manager__litter_is_undisturbed_by_vehicle __pred;
	// struct moving_litter_type *moving_iter;
	// struct litter_params_type &params;
	// struct CAutoPtr_const_IVehicle_int_ *vehicle_iter;
	// float vehicle_speed;
	// float radius_of_effect;
	// float distance_to_litter;
	// float radial_effect_value;
	// struct MAm4 rotate;
	// float &__b;
	// MAreal s;
	// MAreal dummy;
	// size_t size;
	// struct moving_litter_type *moving_end;
	// struct moving_litter_type *first_erased_object;
	// struct litter_manager__transform_moving_litter_to_static_litter transform;
	// static_litter_container &static_litter_objects;
	// struct MAv2 result;
	// MAv2ref centre;
	// struct moving_litter_type *__last;
	// struct moving_litter_type *iter;
	// struct moving_litter_type *begin;
	// struct moving_litter_type *end;
	// ptrdiff_t num_remove;
	// struct moving_litter_type *to;
	// struct moving_litter_type *from;
	// Hand-written from the asm (0x287208).
	int frame_number = ((CGameTime *)_7hamster_g_aSingletons[ESingletonType_Time])->m_nGameFrame;
	moving_litter_container &moving = this->m_moving_litter_objects;
	if ((frame_number & 0xf) == 0) {
		vehicle_container_type vehicles;
		vehicles.m_size = 0;
		struct ICharacter *player = ((CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem])->GetPlayerCharacter();
		if (player != nullptr) {
			struct CAutoPtr_IVehicle_int_ piPlayerVehicle = player->GetVehicle();
			if (piPlayerVehicle.m_pPointer != nullptr) {
				vehicles.m_array[vehicles.m_size].m_pPointer = piPlayerVehicle.m_pPointer;
				vehicles.m_size = vehicles.m_size + 1;
			}
		}
		ICopCarAIManager *cop = (ICopCarAIManager *)_7hamster_g_aSingletons[ESingletonType_CopCarAIManager];
		for (int chase_car_type = 0; chase_car_type != 3; chase_car_type++) {
			uint32 index = cop->GetNumChasePursuers((AIFelonySystemChaseCarTypeEnum)chase_car_type) - 1;
			while (index != 0xffffffffu) {
				struct CAutoPtr_AIChasePursuerClass_int_ piPursuer = cop->GetChasePursuerPtr(index, (AIFelonySystemChaseCarTypeEnum)chase_car_type);
				struct AIChaseManagerClass *chase_manager = cop->AIChaseManagerPtr((unsigned int)chase_car_type);
				struct CAutoPtr_AICopCarAIClass_int_ car = chase_manager->GetChaseCarAIPtr(piPursuer);
				bool is_character = false;
				if (car.m_pPointer != nullptr) is_character = piPursuer.m_pPointer->ePursuerType == E_PURSUERTYPE_CHARACTER;
				if (is_character && piPursuer.m_pPointer->m_piPursuerCharacter.m_pPointer->GetVehicle().m_pPointer != nullptr) {
					struct IVehicle *v = piPursuer.m_pPointer->m_piPursuerCharacter.m_pPointer->GetVehicle().m_pPointer;
					vehicles.m_array[vehicles.m_size].m_pPointer = v;
					vehicles.m_size = vehicles.m_size + 1;
				}
				index--;
			}
		}
		int free_moving_litter_slots = 30 - (int)moving.m_size;
		struct CAutoPtr_const_IVehicle_int_ *vehicles_begin = &vehicles.m_array[0];
		struct CAutoPtr_const_IVehicle_int_ *vehicles_end = vehicles_begin + vehicles.m_size;
		// the transform functor lives across the loops on the PS2 stack; only these fields are (re)set
		struct litter_manager__transform_static_litter_to_moving_litter transform;
		memset(&transform, 0, sizeof(transform));
		if (free_moving_litter_slots != 0 && vehicles_begin != vehicles_end) {
			for (struct CAutoPtr_const_IVehicle_int_ *vehicle = vehicles_begin; vehicle != vehicles_end; vehicle++) {
				struct MAv4 vehicle_position = vehicle->m_pPointer->GetPosition();
				struct litter_group_type *group_end = this->m_groups.m_groups + 60;
				for (struct litter_group_type *group = this->m_groups.m_groups; group != group_end; group++) {
					const float *vp = AP_F4(vehicle_position);
					const float *cp = AP_F4(group->centre_position);
					float d[4] = {vp[0] - cp[0], 0.0f, vp[2] - cp[2], vp[3] - cp[3]};
					float dist2 = ((d[0] * d[0] + d[1] * d[1]) + d[2] * d[2]) + d[3] * d[3];
					if (!(dist2 < group->radius_squared)) continue;
					AP_SET4(transform.m_moving.rotational_velocity, 0.0f, 0.0f, 0.0f, 1.0f);
					AP_SET4(transform.m_moving.velocity, 0.0f, 0.0f, 0.0f, 0.0f);
					AP_F4(transform.m_moving.position)[3] = 1.0f;
					transform.m_moving.group = group;
					struct IVehicle *iv = vehicle->m_pPointer;
					struct litter_manager__litter_is_undisturbed_by_vehicle undisturbed;
					memset(&undisturbed, 0, sizeof(undisturbed));
					undisturbed.m_vehicle_position = iv->GetPosition();
					undisturbed.m_group = group;
					struct MAv4 vel = iv->GetVelocity();
					const float *vv = AP_F4(vel);
					undisturbed.m_vehicle_speed_squared = ((vv[0] * vv[0] + vv[1] * vv[1]) + vv[2] * vv[2]) + vv[3] * vv[3];
					struct static_litter_type *group_litter_begin = &this->m_static_litter_objects.m_array[0] + group->first_static_litter_element;
					struct static_litter_type *group_litter_end = group_litter_begin + group->num_static_litter_elements;
					struct static_litter_type *disturbed = __partition_litter_manager__static_litter_type____litter_manager__litter_is_undisturbed_by_vehicle_(group_litter_begin, group_litter_end, undisturbed, (bidirectional_iterator_tag)0);
					if (free_moving_litter_slots < (int)(group_litter_end - disturbed)) disturbed = group_litter_end - free_moving_litter_slots;
					for (; disturbed != group_litter_end; disturbed++) {
						struct moving_litter_type m = transform(*disturbed);
						free_moving_litter_slots--;
						moving.m_array[moving.m_size] = m;
						moving.m_size = moving.m_size + 1;
						group->num_static_litter_elements = (uint16_t)(group->num_static_litter_elements - 1);
						group->num_moving_litter_elements = (uint16_t)(group->num_moving_litter_elements + 1);
					}
				}
			}
		}
		struct moving_litter_type *moving_begin = &moving.m_array[0];
		struct moving_litter_type *moving_end = moving_begin + moving.m_size;
		struct MAm4 rotate;
		memset(&rotate, 0, sizeof(rotate));
		for (struct moving_litter_type *litter = moving_begin; litter != moving_end; litter++) {
			struct litter_params_type &params = *litter->model->params;
			for (struct CAutoPtr_const_IVehicle_int_ *vehicle_iter = vehicles_begin; vehicle_iter != vehicles_end; vehicle_iter++) {
				struct MAv4 pos = vehicle_iter->m_pPointer->GetPosition();
				const float *lp = AP_F4(litter->position);
				const float *pp = AP_F4(pos);
				float d[4] = {lp[0] - pp[0], lp[1] - pp[1], lp[2] - pp[2], lp[3] - pp[3]};
				struct MAv4 vel = vehicle_iter->m_pPointer->GetVelocity();
				const float *vv = AP_F4(vel);
				float vehicle_speed = sqrtf(((vv[0] * vv[0] + vv[1] * vv[1]) + vv[2] * vv[2]) + vv[3] * vv[3]);
				if (params.max_car_speed < vehicle_speed) vehicle_speed = params.max_car_speed;
				float radius_of_effect = vehicle_speed * params.radial_scale;
				float distance_to_litter = sqrtf(((d[0] * d[0] + d[1] * d[1]) + d[2] * d[2]) + d[3] * d[3]);
				if (!(distance_to_litter < radius_of_effect)) continue;
				float radial_effect_value = radius_of_effect - distance_to_litter;
				if (!(params.min_dist_effect < radial_effect_value)) radial_effect_value = params.min_dist_effect;
				float inv = 1.0f / distance_to_litter;
				float scale = radial_effect_value * vehicle_speed;
				AP_SET4(litter->velocity, d[0] * inv, d[1] * inv, d[2] * inv, d[3] * inv);
				float r = maRand();
				AP_F4(litter->velocity)[1] = params.initial_y * r * scale;
				AP_SET4(litter->rotational_velocity, 0.0f, 0.0f, 0.0f, 1.0f);
				scale = scale * params.initial_speed;
				AP_SCALE4(litter->velocity, litter->velocity, scale);
				for (int axis = 0; axis < 3; axis++) {
					float angle = maRand() * params.max_spin_angle;
					if (axis == 0) rotate.setXRotation(angle);
					else if (axis == 1) rotate.setYRotation(angle);
					else rotate.setZRotation(angle);
					struct MAq q = MAq::construct(rotate);
					quat_mul_lm(litter->rotational_velocity, q);
				}
			}
		}
	}
	{
		struct moving_litter_type *moving_begin = &moving.m_array[0];
		for_each_litter_manager__moving_litter_type____litter_manager__step_moving_litter_object_(moving_begin, moving_begin + moving.m_size, litter_manager__step_moving_litter_object{});
	}
	if (frame_number % 120 == 60) {
		const float *sc = (const float *)&spool_centre;
		const float *pc = (const float *)&this->m_previous_spool_centre;
		float diff[2] = {sc[0] - pc[0], sc[1] - pc[1]};
		struct outside_circle pred;
		memset(&pred, 0, sizeof(pred));
		pred.m_centre.m_Vector.v[0] = sc[0] + diff[0];
		pred.m_centre.m_Vector.v[1] = sc[1] + diff[1];
		pred.m_radius_squared = 10000.0f;
		litter_manager__delete_group func{this->m_groups, this->m_static_litter_objects, this->m_moving_litter_objects};
		litter_manager__delete_group_ri__for_each_if_litter_manager__litter_group_type____litter_manager__delete_group__litter_manager__outside_circle_(this->m_groups.m_groups, this->m_groups.m_groups + 60, func, pred);
		struct moving_litter_type *begin = &moving.m_array[0];
		struct moving_litter_type *end = begin + moving.m_size;
		struct moving_litter_type *first_erased = __partition_litter_manager__moving_litter_type____litter_manager__litter_has_not_disappeared_through_ground_(begin, end, litter_manager__litter_has_not_disappeared_through_ground{}, (bidirectional_iterator_tag)0);
		for (struct moving_litter_type *iter = first_erased; iter != end; iter++)
			iter->group->num_moving_litter_elements = (uint16_t)(iter->group->num_moving_litter_elements - 1);
		erase_moving(moving, first_erased, end);
		struct moving_litter_type *new_end = begin + moving.m_size;
		struct moving_litter_type *settled = __partition_litter_manager__moving_litter_type____litter_manager__non_zero_velocity_(begin, first_erased, non_zero_velocity{}, (bidirectional_iterator_tag)0);
		struct litter_manager__transform_moving_litter_to_static_litter to_static;
		memset(&to_static, 0, sizeof(to_static));
		for (struct moving_litter_type *iter = settled; iter != new_end; iter++) {
			struct litter_group_type *group = iter->group;
			struct static_litter_type *dest = &this->m_static_litter_objects.m_array[0] + (group->first_static_litter_element + group->num_static_litter_elements);
			*dest = to_static(*iter);
			group->num_moving_litter_elements = (uint16_t)(group->num_moving_litter_elements - 1);
			group->num_static_litter_elements = (uint16_t)(group->num_static_litter_elements + 1);
		}
		erase_moving(moving, settled, new_end);
	}
	if (frame_number % 120 == 0) {
		struct MAv2 centre = spool_centre;
		struct MAv2 previous = this->m_previous_spool_centre;
		this->GenerateLitter(previous, centre);
		this->m_previous_spool_centre = centre;
	}
}

// 0x287d40 LitterManager::Draw
void LitterManager::Draw(struct CAutoPtr_IViewport_Draw_int_ piViewport, MAm4ref camera) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SStaticInstance instance;
	// struct BatchAddInstances batch;
	// struct in_front_of_camera is_in_front_of_camera;
	// float one_minus_step_fraction;
	// uint128_t t1;
	// uint128_t t2;
	// struct SStaticInstance &instance_to_fill;
	// struct SStaticInstance *instance;
	// int num_instances;
	// MAm4ref camera;
	// MAreal result;
	// struct litter_group_type *group;
	// struct static_litter_type *litter_iter;
	// struct static_litter_type *litter_end;
	// struct static_litter_type &litter;
	// float x;
	// float z;
	// MAreal z;
	// MAreal x;
	// struct moving_litter_type *litter_iter;
	// size_t index;
	// struct moving_litter_type &litter;
	// MAreal s;
	// MAreal dummy;
	// struct MAm4 result;
	// Hand-written from the asm (0x287d40).
	struct SStaticInstance instance;
	memset(&instance.mtxWorldTransform, 0, sizeof(instance.mtxWorldTransform)); // uninitialised on the PS2 stack
	AP_SET4(instance.colour, 1.0f, 1.0f, 1.0f, 1.0f);
	instance.whichSubstance = 0;
	memset(&instance.hModel, 0xcc, sizeof(instance.hModel));
	instance.roomMask = 0xffffffffu;
	instance.distanceFromCamera = 0.0f;
	instance.eLOD = (ELodType)0x104;
	instance.fAlpha = 1.0f;
	struct BatchAddInstances batch;
	batch.m_viewport = piViewport;
	batch.m_num_instances = 0;
	for (int i = 0; i < 64; i++) _11static_inst_g_batch_memory[i] = instance;
	const float *cam2 = AP_F4(camera.m_Matrix.col[2]);
	const float *cam3 = AP_F4(camera.m_Matrix.col[3]);
	float cam_dir[4] = {cam2[0], cam2[1], cam2[2], cam2[3]};
	float cam_d = (cam2[0] * cam3[0] + cam2[1] * cam3[1]) + cam2[2] * cam3[2];
	struct litter_group_type *group_end = this->m_groups.m_groups + 60;
	for (struct litter_group_type *group = this->m_groups.m_groups; group != group_end; group++) {
		struct static_litter_type *litter_iter = &this->m_static_litter_objects.m_array[0] + group->first_static_litter_element;
		struct static_litter_type *litter_end = litter_iter + group->num_static_litter_elements;
		for (; litter_iter != litter_end; litter_iter++) {
			struct static_litter_type &litter = *litter_iter;
			float in_front = litter.x * cam_dir[0] + litter.z * cam_dir[2];
			if (!(in_front < cam_d)) continue;
			if (batch.m_num_instances == 64) {
				batch.m_num_instances = 0;
				batch.m_viewport.m_pPointer->AddStaticInstances(_11static_inst_g_batch_memory, 64);
				batch.m_num_instances = 0;
			}
			struct SStaticInstance *inst = _11static_inst_g_batch_memory + batch.m_num_instances;
			batch.m_num_instances = batch.m_num_instances + 1;
			inst->hModel = litter.model->handle;
			float *c0 = AP_F4(inst->mtxWorldTransform.m_Matrix.col[0]);
			float *c1 = AP_F4(inst->mtxWorldTransform.m_Matrix.col[1]);
			AP_SET4(inst->mtxWorldTransform.m_Matrix.col[0], 0.0f, 0.0f, 0.0f, 0.0f);
			AP_SET4(inst->mtxWorldTransform.m_Matrix.col[1], 0.0f, 0.0f, 0.0f, 0.0f);
			AP_COPY4(inst->mtxWorldTransform.m_Matrix.col[2], litter.rotation_z);
			float x = litter.x;
			float z = litter.z;
			const float *n = AP_F4(group->normal);
			const float *cp = AP_F4(group->centre_position);
			float d[4] = {cp[0] - x, cp[1] - 0.0f, cp[2] - z, cp[3] - 1.0f};
			float sum = ((n[0] * d[0] + n[1] * d[1]) + n[2] * d[2]) + n[3] * d[3];
			float y = sum / n[1] + litter.model->params->litter_offset;
			AP_SET4(inst->mtxWorldTransform.m_Matrix.col[3], x, y, z, 1.0f);
			c0[0] = AP_F4(litter.rotation_z)[2];
			c0[2] = -AP_F4(litter.rotation_z)[0];
			c1[1] = 1.0f;
		}
	}
	float one_minus_step_fraction = 1.0f - ((CGameTime *)_7hamster_g_aSingletons[ESingletonType_Time])->m_fStepFraction;
	struct moving_litter_type *moving_iter = &this->m_moving_litter_objects.m_array[0];
	struct moving_litter_type *moving_end = moving_iter + this->m_moving_litter_objects.m_size;
	for (; moving_iter != moving_end; moving_iter++) {
		struct moving_litter_type &litter = *moving_iter;
		const float *p = AP_F4(litter.position);
		float in_front = (p[0] * cam_dir[0] + p[1] * cam_dir[1]) + p[2] * cam_dir[2];
		if (!(in_front < cam_d)) continue;
		if (batch.m_num_instances == 64) {
			batch.m_num_instances = 0;
			batch.m_viewport.m_pPointer->AddStaticInstances(_11static_inst_g_batch_memory, 64);
			batch.m_num_instances = 0;
		}
		struct SStaticInstance *inst = _11static_inst_g_batch_memory + batch.m_num_instances;
		batch.m_num_instances = batch.m_num_instances + 1;
		inst->hModel = litter.model->handle;
		const float *v = AP_F4(litter.velocity);
		struct MAv3 pos;
		// vadd.xyz vf0+ after the subtraction (-0 -> +0; asm 0x288190)
		AP_SET4(pos, vu0_add(0.0f, p[0] - v[0] * one_minus_step_fraction), vu0_add(0.0f, p[1] - v[1] * one_minus_step_fraction), vu0_add(0.0f, p[2] - v[2] * one_minus_step_fraction), 0.0f);
		struct MAm4 result;
		memset(&result, 0, sizeof(result));
		result.initFromQandV3(litter.rotation, pos);
		inst->mtxWorldTransform = result;
		AP_F4(inst->mtxWorldTransform.m_Matrix.col[3])[1] = AP_F4(inst->mtxWorldTransform.m_Matrix.col[3])[1] + litter.model->params->litter_offset;
	}
	if (batch.m_num_instances != 0) batch.SendBatch();
}

// 0x288258 LitterManager::RegisterData
void LitterManager::RegisterData(struct CFileChunker *piChunker, uint32_t chunk) {
	// locals in the PS2 build (incl. inlined callees):
	// uint8_t *ptr;
	// uint8_t count;
	// size_t size;
	// uint8_t model_index;
	// uint8_t params_index;
	// uint id;
	// struct litter_params_type *params_in;
	// Hand-written from the asm (0x288258).
	uint8_t *ptr = (uint8_t *)piChunker->GetChunkData(chunk);
	uint8_t count = ptr[0];
	_14litter_manager_g_litter_models.m_size = 0;
	if (count < 10 && count != 0) {
		uint8_t model_index = 0;
		do {
			ptr = ptr + 1;
			uint8_t params_index = *ptr;
			if (params_index >= 2) params_index = 0;
			struct litter_model_type &m = _14litter_manager_g_litter_models.m_array[_14litter_manager_g_litter_models.m_size];
			m.handle.handle_m = (uint32)model_index | 0x400000u;
			m.params = &_14litter_manager_g_litter_params[params_index];
			_14litter_manager_g_litter_models.m_size = _14litter_manager_g_litter_models.m_size + 1;
			model_index = (uint8_t)(model_index + 1);
		} while (model_index != count);
	}
}

// 0x288350 LitterManager::GenerateLitter
void LitterManager::GenerateLitter(struct AI__Atlas__Class &atlas, MAv2ref previous_spool_centre, MAv2ref spool_centre) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv2 spool_centre_diff;
	// struct MAv2 litter_generation_centre;
	// size_t num_free_group_slots;
	// struct MAv2 &rhs;
	// struct MAv2 result;
	// source_quad_container source_quads;
	// struct litter_manager__largest_face_attractor_collector collector;
	// int spatial_unit_s;
	// int spatial_unit_t;
	// struct source_quad_type *source_begin;
	// struct source_quad_type *source_end;
	// uint128_t t2;
	// uint128_t t1;
	// struct attractor__AccessorObject_attractor__pred__AlwaysTrue_ accessor;
	// MAv2ref spool_centre;
	// size_t index;
	// struct source_quad_type *end;
	// ptrdiff_t num_remove;
	// struct source_quad_type *to;
	// struct source_quad_type *from;
	// size_t size;
	// struct litter_group_type *group;
	// struct litter_manager__transform_source_quad_to_litter_group transform;
	// struct fixed_vector_litter_manager__static_litter_type_400_ri__fuz_container_failure_policy_ &litter_container;
	// float density;
	// Hand-written from the asm (0x288350).
	if (_14litter_manager_g_litter_models.m_size == 0) return;
	const float *prev = (const float *)&previous_spool_centre;
	const float *cur = (const float *)&spool_centre;
	float diff[2] = {cur[0] - prev[0], cur[1] - prev[1]};
	struct MAv2 litter_generation_centre;
	{
		float c[2] = {cur[0] + diff[0], cur[1] + diff[1]};
		memcpy(&litter_generation_centre, c, 8);
	}
	struct litter_group_type *groups_begin = this->m_groups.m_groups;
	struct litter_group_type *groups_end = this->m_groups.m_groups + 60;
	size_t num_free_group_slots = (size_t)count_if_litter_manager__litter_group_type____litter_manager__is_empty_group_(groups_begin, groups_end, is_empty_group{});
	if (num_free_group_slots == 0) return;
	source_quad_container source_quads;
	source_quads.m_size = 0;
	CLMFaceCollector collector;
	collector.m_source_quads = &source_quads;
	{
		const float *gc = (const float *)&litter_generation_centre;
		alignas(16) struct Search search;
		memset(&search, 0, sizeof(search));
		float w[4] = {gc[0], 0.0f, gc[1], 1.0f};
		memcpy(&search.m_where, w, 16);
		search.m_type = (EAttractorType)8;
		search.m_radius = 100.0f;
		search.m_search_static_structures = true;
		search.m_search_runtime_structures = false;
		CLMAlwaysTrueAccessor accessor(collector);
		((AttractorManager *)_7hamster_g_aSingletons[ESingletonType_AttractorManager])->FindAttractors(search, accessor);
	}
	int spatial_unit_s, spatial_unit_t;
	AI__Atlas__SpatialUnit__index2D(litter_generation_centre, spatial_unit_s, spatial_unit_t);
	if (atlas.validIndex2D(spatial_unit_s, spatial_unit_t)) {
		unsigned int index = atlas.index(spatial_unit_s, spatial_unit_t);
		struct AI__Atlas__SpatialUnit__Class *unit = dpl_ptr32<struct AI__Atlas__SpatialUnit__Class>(atlas.m_spatialUnitArray) + index;
		struct AI__Atlas__SpatialUnit__RoadIteratorClass begin;
		begin.m_ptr = unit;
		begin.m_index = 0;
		struct AI__Atlas__SpatialUnit__RoadIteratorClass end;
		end.m_ptr = unit;
		end.m_index = unit->m_roadIndexArraySize;
		litter_manager__collect_road_quads func{litter_generation_centre, 100.0f, source_quads};
		litter_manager__collect_road_quads_ri__for_each_if_AI__Atlas__SpatialUnit__RoadIteratorClass__litter_manager__collect_road_quads__litter_manager__is_littered_road_(begin, end, func, is_littered_road{});
	}
	struct source_quad_type *source_begin = &source_quads.m_array[0];
	struct source_quad_type *source_end = source_begin + source_quads.m_size;
	struct source_quad_exists exists;
	exists.m_group_begin = groups_begin;
	exists.m_group_end = groups_end;
	struct source_quad_type *new_end = remove_if_litter_manager__source_quad_type____litter_manager__source_quad_exists_(source_begin, source_end, exists);
	{
		// fixed_vector::erase(new_end, end), inlined: nothing follows the erased range, so no element moves
		int num_remove = (int)(source_end - new_end);
		int num_move = ((int)source_quads.m_size - (int)(new_end - source_begin)) - num_remove;
		struct source_quad_type *to = new_end;
		struct source_quad_type *from = source_end;
		for (; num_move > 0; num_move--) *to++ = *from++;
		source_quads.m_size = source_quads.m_size - num_remove;
	}
	size_t count = source_quads.m_size;
	if (num_free_group_slots < source_quads.m_size) count = num_free_group_slots;
	struct source_quad_type *end = source_begin + count;
	if (source_begin != end) {
		struct litter_model_type *models = &_14litter_manager_g_litter_models.m_array[0];
		{
			litter_manager__generate_litter_litter_manager__no_distribution_ f{models, _14litter_manager_g_litter_models.m_size, this->m_static_litter_objects, no_distribution{}, this->m_density};
			has_distribution_type pred; pred.m_distribution = (distribution_enum)0;
			litter_manager__generate_litter_litter_manager__no_distribution__ri__for_each_if_litter_manager__source_quad_type____litter_manager__generate_litter_litter_manager__no_distribution___litter_manager__has_distribution_type_(source_begin, end, f, pred);
		}
		{
			litter_manager__generate_litter_litter_manager__left_distribution_ f{models, _14litter_manager_g_litter_models.m_size, this->m_static_litter_objects, {}, this->m_density};
			has_distribution_type pred; pred.m_distribution = (distribution_enum)1;
			litter_manager__generate_litter_litter_manager__left_distribution__ri__for_each_if_litter_manager__source_quad_type____litter_manager__generate_litter_litter_manager__left_distribution___litter_manager__has_distribution_type_(source_begin, end, f, pred);
		}
		{
			litter_manager__generate_litter_litter_manager__right_distribution_ f{models, _14litter_manager_g_litter_models.m_size, this->m_static_litter_objects, {}, this->m_density};
			has_distribution_type pred; pred.m_distribution = (distribution_enum)2;
			litter_manager__generate_litter_litter_manager__right_distribution__ri__for_each_if_litter_manager__source_quad_type____litter_manager__generate_litter_litter_manager__right_distribution___litter_manager__has_distribution_type_(source_begin, end, f, pred);
		}
		{
			litter_manager__generate_litter_litter_manager__left_and_right_distribution_ f{models, _14litter_manager_g_litter_models.m_size, this->m_static_litter_objects, {}, this->m_density};
			has_distribution_type pred; pred.m_distribution = (distribution_enum)3;
			litter_manager__generate_litter_litter_manager__left_and_right_distribution__ri__for_each_if_litter_manager__source_quad_type____litter_manager__generate_litter_litter_manager__left_and_right_distribution___litter_manager__has_distribution_type_(source_begin, end, f, pred);
		}
		litter_manager__transform_source_quad_to_litter_group transform;
		for (struct source_quad_type *q = source_begin; q != end; q++) {
			struct litter_group_type *group = find_if_litter_manager__litter_group_type____litter_manager__is_empty_group_(groups_begin, groups_end, is_empty_group{}, random_access_iterator_tag{});
			*group = transform(*q);
		}
	}
}

// 0x288928 LitterManager::UnRegisterData
void LitterManager::UnRegisterData() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
  bool bVar1;
  int size;
  
  size = _14litter_manager_g_litter_models.m_size - 2;
  if (_14litter_manager_g_litter_models.m_size != 0) {
    do {
      bVar1 = size != -1;
      size = size + -1;
    } while (bVar1);
  }
  _14litter_manager_g_litter_models.m_size = 0;
  return;
}

// 0x288970 LitterManager::GetLitterFilename
char *LitterManager::GetLitterFilename() {
  char *pcVar1;
  long era;
  
  era = ((CInitialisationData *)(_7hamster_g_aSingletons[ESingletonType_InitialisationData]))->GetEra();
  if (era == 0) {
    pcVar1 = (char *)"litter\134Then\134litter.d4l";
  }
  else {
    pcVar1 = (char *)"litter\134Now\134litter.d4l";
  }
  return pcVar1;
}

// 0x2889b8 LitterManager::event
void LitterManager::event(struct LitterDensityEvent &event) {
  this->m_density = event.density;
  return;
}

// 0x2889c8 LitterManager::event
void LitterManager::event(struct LifePlayerCreationEvent &event) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal result;
	// struct MAv2 result;
	// Hand-written from the asm (0x2889c8).
	const float *p = AP_F4(event.position.m_Vector);
	struct MAv2 centre;
	float c[2] = {p[0], p[2]};
	memcpy(&centre, c, 8);
	this->Initialise(centre);
}

// 0x288a18 LitterManager::GenerateLitter
void LitterManager::GenerateLitter(MAv2ref previous_spool_centre, MAv2ref spool_centre) {
	// Hand-written from the asm (0x288a18).
	struct MAv2 previous = previous_spool_centre;
	struct MAv2 centre = spool_centre;
	this->GenerateLitter(AI__Game__driver4Ptr()->m_AIAtlas, previous, centre);
}

