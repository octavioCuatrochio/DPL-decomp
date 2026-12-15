// STATUS: PORTED untested: 0x282bf8(PS2 crashed) 0x282d20(PS2 crashed) 0x282fc8(PS2 crashed) 0x283220(PS2 crashed) 0x2832d8(PS2 crashed) 0x283460(PS2 crashed) 0x2834a0(PS2 crashed) | all untested asm-reviewed line by line 2026-12-12
// bucket: vecmath   PS2 file: Projects/Driver4/Simulation/AnimatedObjects/AnimatedObjectManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/AnimatedObjects/AnimatedObjectManager.cpp
#include "dpl.h"
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// inlined handle validity check: handle points into m_anim_object[] and the issue number matches
static bool anim_handle_valid(AnimatedObjectManager *mgr, struct Handle__183_10039 &h) {
	uintptr_t offset = (uintptr_t)h.m_anim_prop - (uintptr_t)mgr->m_anim_object;
	if (offset < sizeof(mgr->m_anim_object) && offset % sizeof(anim_obj__AnimProp) == 0) {
		return h.m_anim_prop->m_issue_number == h.m_issue_number;
	}
	return false;
}

// 0x282bf8 AnimatedObjectManager::Step
void AnimatedObjectManager::Step() {
	CAutoPtr_SpoolCentre_int_ centre = ((SpoolManager *)_7hamster_g_aSingletons[0x4b])->spoolManagerPrimarySpoolCentre();
	MAv2 spool_centre = centre.m_pPointer->GetSpoolCentre();
	centre = ((SpoolManager *)_7hamster_g_aSingletons[0x4b])->spoolManagerPrimarySpoolCentre();
	float spool_radius = centre.m_pPointer->GetSpoolRadius();
	float spool_radiusSq = spool_radius * spool_radius;
	link_anim_obj__AnimProp_ri__chain__impl__DefaultGroupId_ *head = &this->m_used_anim_objects;
	for (link_anim_obj__AnimProp_ri__chain__impl__DefaultGroupId_ *p = head->m_next; p != head; p = p->m_next) {
		MAv2 centre_copy = spool_centre;
		static_cast<anim_obj__AnimProp *>(p)->Step(centre_copy, spool_radiusSq);
	}
}

// 0x282c98 AnimatedObjectManager::FindAnimatedObjectData
bool AnimatedObjectManager::FindAnimatedObjectData(PI_MODEL_HANDLE model_handle, struct AnimData *&anim_object_data) {
	AnimatedObjectDataManager *dataManager = (AnimatedObjectDataManager *)_7hamster_g_aSingletons[ESingletonType_AnimatedObjectDataManager];
	for (size_t i = 0; i != dataManager->m_module.m_size; i++) {
		AnimatedObjectDataModule *module = dataManager->m_module.m_array[i].m_pPointer;
		Header *header = module->m_header;
		if (header != nullptr && header->m_container_id == (model_handle.handle_m >> 16)) {
			AnimData *data = module->GetAnimatedObjectData(model_handle);
			anim_object_data = data;
			return data != nullptr;
		}
	}
	return false;
}

// 0x282d20 AnimatedObjectManager::CreateAnimatedProp
struct Handle__183_10039 AnimatedObjectManager::CreateAnimatedProp(struct RuntimeInstRef instance_ref, uint32_t creation_flags) {
	// instance (inlined static_inst::RuntimeInstRef accessors)
	struct static_inst__Instance *inst = &dpl_ptr32<static_inst__Instance>(instance_ref.m_region->m_config.m_instance_data->m_instances)[instance_ref.m_index];
	link_anim_obj__AnimProp_ri__chain__impl__DefaultGroupId_ *freeHead = &this->m_free_anim_objects;
	if (freeHead->m_next == freeHead && freeHead->m_prev == freeHead) {
		anim_obj__AnimProp *recycled = static_cast<anim_obj__AnimProp *>(this->m_used_anim_objects.m_prev);
		recycled->Clear();
		void_ri__chain__insert_anim_obj__AnimProp__ri__chain__impl__DefaultGroupId_(*freeHead, *this->m_used_anim_objects.m_prev);
	}
	uint32_t h = inst->m_position_y >> 16;
	PI_MODEL_HANDLE model;
	model.handle_m = ((h >> 10) << 16) | (h & 0x3ff);
	AnimData *anim_object_data = nullptr;
	if (!this->FindAnimatedObjectData(model, anim_object_data)) {
		return _8anim_obj_InvalidHandle;
	}
	CreationData prop_create;
	memset(&prop_create, 0, sizeof(prop_create));
	anim_obj__AnimProp *anim_prop = static_cast<anim_obj__AnimProp *>(this->m_free_anim_objects.m_next);
	if ((int32_t)inst->m_position_x < 0) {
		prop_create.m_instance_to_world = inst->GetRotationOnlyTransform();
	} else {
		memcpy(&prop_create.m_instance_to_world.m_Matrix.col, phInstanceTransform(inst), sizeof(prop_create.m_instance_to_world.m_Matrix.col));
	}
	prop_create.m_model_handle = model;
	prop_create.m_region_id = instance_ref.m_region->m_config.m_region_id;
	prop_create.m_callback_receiver = this;
	prop_create.m_user_data = anim_prop;
	prop_create.m_creation_flags = creation_flags;
	Handle prop_handle = ((PropManager *)_7hamster_g_aSingletons[0x58])->CreateRuntimeProp(prop_create);
	if (prop_handle.m_runtime_prop == _4prop_InvalidHandle.m_runtime_prop && prop_handle.m_issue_number == _4prop_InvalidHandle.m_issue_number) {
		return _8anim_obj_InvalidHandle;
	}
	void_ri__chain__insert_anim_obj__AnimProp__ri__chain__impl__DefaultGroupId_(*this->m_used_anim_objects.m_next, *anim_prop);
	instance_ref.m_region->m_instance_state.m_disabled.m_bits[instance_ref.m_index >> 5] |= 1u << (instance_ref.m_index & 0x1f);
	return anim_prop->Create(*anim_object_data, prop_handle, true);
}

// 0x282fc8 AnimatedObjectManager::CreateAnimatedProp
struct Handle__183_10039 AnimatedObjectManager::CreateAnimatedProp(struct Handle prop_handle) {
	PI_MODEL_HANDLE model;
	{
		uint32_t h = prop_handle.m_runtime_prop->m_prop_data.m_prop->m_unsmashed_model_handle.handle_m;
		model.handle_m = ((h >> 10) << 16) | (h & 0x3ff);
	}
	link_anim_obj__AnimProp_ri__chain__impl__DefaultGroupId_ *freeHead = &this->m_free_anim_objects;
	if (freeHead->m_next == freeHead && freeHead->m_prev == freeHead) {
		anim_obj__AnimProp *recycled = static_cast<anim_obj__AnimProp *>(this->m_used_anim_objects.m_prev);
		recycled->Clear();
		void_ri__chain__insert_anim_obj__AnimProp__ri__chain__impl__DefaultGroupId_(*freeHead, *this->m_used_anim_objects.m_prev);
	}
	AnimData *anim_object_data = nullptr;
	if (!this->FindAnimatedObjectData(model, anim_object_data)) {
		return _8anim_obj_InvalidHandle;
	}
	anim_obj__AnimProp *anim_prop = static_cast<anim_obj__AnimProp *>(this->m_free_anim_objects.m_next);
	void_ri__chain__insert_anim_obj__AnimProp__ri__chain__impl__DefaultGroupId_(*this->m_used_anim_objects.m_next, *anim_prop);
	return anim_prop->Create(*anim_object_data, prop_handle, false);
}

// 0x2830f8 AnimatedObjectManager::GetAnimTime
float AnimatedObjectManager::GetAnimTime(struct Handle__183_10039 anim_obj_handle) {
	if (!anim_handle_valid(this, anim_obj_handle)) {
		return 0.0f;
	}
	anim_obj__AnimProp *p = anim_obj_handle.m_anim_prop;
	float transMax = p->m_anim_context.m_trans.m_max_time;
	float rotMax = p->m_anim_context.m_rot.m_max_time;
	float result = 0.0f;
	if (rotMax < transMax) {
		if (transMax != 0.0f) {
			result = p->m_anim_context.m_trans.m_time / transMax;
		}
	} else {
		if (rotMax != 0.0f) {
			result = p->m_anim_context.m_rot.m_time / rotMax;
		}
	}
	return result;
}

// 0x283220 AnimatedObjectManager::~AnimatedObjectManager
AnimatedObjectManager::~AnimatedObjectManager() {
	this->ClearAnimatedObjects();
	void_ri__chain__unlink_anim_obj__AnimProp__ri__chain__impl__DefaultGroupId_(this->m_used_anim_objects);
	void_ri__chain__unlink_anim_obj__AnimProp__ri__chain__impl__DefaultGroupId_(this->m_free_anim_objects);
	// the m_anim_object[] destructors run implicitly (PS2 inlined the loop)
}

// 0x2832d8 AnimatedObjectManager::Initialise
void AnimatedObjectManager::Initialise() {
  this->ClearAnimatedObjects();
  return;
}

// 0x2832f8 AnimatedObjectManager::DeleteAnimatedProp
void AnimatedObjectManager::DeleteAnimatedProp(struct Handle__183_10039 anim_obj_handle) {
	if (anim_handle_valid(this, anim_obj_handle)) {
		this->DeleteAnimatedProp(*anim_obj_handle.m_anim_prop);
	}
}

// 0x283378 AnimatedObjectManager::DeleteAnimatedProp
void AnimatedObjectManager::DeleteAnimatedProp(struct anim_obj__AnimProp &anim_prop) {
	// locals in the PS2 build (incl. inlined callees):
	// struct link_anim_obj__AnimProp_ri__chain__impl__DefaultGroupId_ &what;
	auto *anim_prop__p = &anim_prop;
  ((anim_obj__AnimProp *)(anim_prop__p))->anim_obj__AnimProp::Clear();
  void_ri__chain__insert_anim_obj__AnimProp__ri__chain__impl__DefaultGroupId_(*((link_anim_obj__AnimProp_ri__chain__impl__DefaultGroupId_ *)&this->m_free_anim_objects), *((link_anim_obj__AnimProp_ri__chain__impl__DefaultGroupId_ *)anim_prop__p));
  return;
}

// 0x2833b8 AnimatedObjectManager::GetAnimatedObjectPropHandle
struct Handle AnimatedObjectManager::GetAnimatedObjectPropHandle(struct Handle__183_10039 anim_obj_handle) {
	if (!anim_handle_valid((AnimatedObjectManager *)this, anim_obj_handle)) {
		return _4prop_InvalidHandle;
	}
	return anim_obj_handle.m_anim_prop->m_prop_handle;
}

// 0x283460 AnimatedObjectManager::OnRuntimePropDelete
void AnimatedObjectManager::OnRuntimePropDelete(struct Handle prop_handle, void *user_data) {
	anim_obj__AnimProp *anim_prop = (anim_obj__AnimProp *)user_data;
	anim_prop->Clear();
	void_ri__chain__insert_anim_obj__AnimProp__ri__chain__impl__DefaultGroupId_(this->m_free_anim_objects, *anim_prop);
}

// 0x2834a0 AnimatedObjectManager::ClearAnimatedObjects
void AnimatedObjectManager::ClearAnimatedObjects() {
  anim_obj__AnimProp *this_00;
  bool bVar1;
  
  while( true ) {
    this_00 = (anim_obj__AnimProp *)(this->m_used_anim_objects).m_next;
    bVar1 = false;
    if (this_00 == (anim_obj__AnimProp *)&this->m_used_anim_objects) {
      bVar1 = (anim_obj__AnimProp *)(this->m_used_anim_objects).m_prev == this_00;
    }
    if (bVar1) break;
    ((anim_obj__AnimProp *)(this_00))->anim_obj__AnimProp::Clear();
    void_ri__chain__insert_anim_obj__AnimProp__ri__chain__impl__DefaultGroupId_(*((link_anim_obj__AnimProp_ri__chain__impl__DefaultGroupId_ *) &this->m_free_anim_objects), *((link_anim_obj__AnimProp_ri__chain__impl__DefaultGroupId_ *)this_00));
  }
  return;
}

// 0x283510 AnimatedObjectManager::SetAnimSpeed
void AnimatedObjectManager::SetAnimSpeed(struct Handle__183_10039 anim_obj_handle, float multiplier) {
	if (anim_handle_valid(this, anim_obj_handle)) {
		anim_obj__AnimProp *p = anim_obj_handle.m_anim_prop;
		p->m_anim_context.m_trans.m_multiplier = multiplier;
		p->m_anim_context.m_rot.m_multiplier = multiplier;
	}
}

// 0x283590 AnimatedObjectManager::Play
void AnimatedObjectManager::Play(struct Handle__183_10039 anim_obj_handle) {
	if (anim_handle_valid(this, anim_obj_handle)) {
		anim_obj_handle.m_anim_prop->m_anim_context.m_state = EState_Play;
	}
}

// 0x283608 AnimatedObjectManager::Pause
void AnimatedObjectManager::Pause(struct Handle__183_10039 anim_obj_handle) {
	if (anim_handle_valid(this, anim_obj_handle)) {
		anim_obj_handle.m_anim_prop->m_anim_context.m_state = EState_Pause;
	}
}
