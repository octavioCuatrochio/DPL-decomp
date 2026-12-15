// STATUS: PORTED untested: 0x198d30(OnInstanceDataEvent: PS2 crashes on every random event pointer; reviewed twice vs asm)
// bucket: manual   PS2 file: Projects/Driver4/Life/Actors/WorldProp/LifeActor_WorldProp.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Actors/WorldProp/LifeActor_WorldProp.cpp
#include "dpl.h"
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "fuz_inline.h"

// The inlined DataObservee<N>::RegisterObserver.
template <class Observee>
static void wp_register(Observee *observee, struct IDataObserver *self, void *user_data) {
	struct SObserverData observer;
	observer.m_observer.m_pPointer = self;
	observer.m_user_data = user_data;
	struct SObserverData *begin = &observee->m_observers.m_array[0];
	struct SObserverData *end = begin + observee->m_observers.m_size;
	random_access_iterator_tag tag = {};
	struct SObserverData *found = find_SObserverData____SObserverData_(begin, end, observer, tag);
	if (found == &observee->m_observers.m_array[0] + observee->m_observers.m_size) {
		*found = observer;
		observee->m_observers.m_size = observee->m_observers.m_size + 1;
	} else {
		found->m_user_data = observer.m_user_data;
	}
}

static bool wp_is_invalid(const Handle__183_10039 &h) {
	return h.m_anim_prop == _8anim_obj_InvalidHandle.m_anim_prop && h.m_issue_number == _8anim_obj_InvalidHandle.m_issue_number;
}

static bool wp_is_invalid(const Handle &h) {
	return h.m_runtime_prop == _4prop_InvalidHandle.m_runtime_prop && h.m_issue_number == _4prop_InvalidHandle.m_issue_number;
}

// clear the instance's disabled bit and, for a physical instance, reset the overlap caches
static void wp_enable_instance(static_inst__Region *region, uint32_t index) {
	region->m_instance_state.m_disabled.m_bits[index >> 5] &= ~(1u << (index & 0x1f));
	if (index < (uint16_t)region->m_instance_state.m_instance_data->m_non_physical) {
		phResetOverlapCaches();
	}
}

static static_inst__Region *wp_find_region(uint32_t region_xz) {
	StaticInstanceManager *sim = (StaticInstanceManager *)_7hamster_g_aSingletons[0x57];
	typedef fuz_inline::node_t<fixed_list_static_inst__Region_11_ri__fuz_container_failure_policy_> RegionNode;
	for (struct fixed_list_node_pointers *p = sim->m_region.m_end.next; p != &sim->m_region.m_end; p = p->next) {
		static_inst__Region *candidate = &fuz_inline::value<RegionNode>(p);
		if (candidate->m_config.m_region_id.xz == region_xz) {
			return candidate;
		}
	}
	return nullptr;
}

// 0x197b68 CLifeActor_WorldProp::Initialise
struct CAutoPtr_ILifeActor_int_ CLifeActor_WorldProp::Initialise(struct CAutoPtr_CLifePropertyStream_int_ propStream, unsigned int nObjectIndex, uint64 uid, struct SLifeDataObjects *pDataObjects) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SMD5Key key;
	// int flags;
	// struct CLifeActor_WorldProp *pToCopy;
	// struct CLifeActor_WorldProp *from;
	// struct CLifeActor_WorldProp *p;
	// struct ILifeActor *from;
	m_uid = uid;
	m_pOwner.m_pPointer = pDataObjects->m_lifeEventData.m_pPointer;
	m_bPropSmashed = false;
	m_bHideProp = false;
	m_bSmashProp = false;
	m_animHandle = _8anim_obj_InvalidHandle;
	m_runtimeHandle = _4prop_InvalidHandle;
	SMD5Key key;
	memset(&key, 0, 0x10);
	propStream.m_pPointer->GetMD5Key("Key", key);
	int flags = 0;
	propStream.m_pPointer->GetFlags("Flags", flags);
	m_bTargetable = ((flags >> 16) & 1) != 0;
	SWORMSData *wormsData = ((CWorldObjectReferencing *)_7hamster_g_aSingletons[0xac])->GetWorldObjectInfo(key);
	m_bCreated = false;
	m_pWormsData = wormsData;
	if (wormsData != nullptr) {
		Create();
	}
	CAutoPtr_ILifeActor_int_ result = {};   // null: GetActor-style out-params leave it unwritten on a miss
	result.m_pPointer = this;
	return result;
}

// 0x197c58 CLifeActor_WorldProp::Create
bool CLifeActor_WorldProp::Create() {
	// locals in the PS2 build (incl. inlined callees):
	// struct SObserverData obs;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_static_inst__Region_11_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ r;
	// struct CLifeActor_WorldProp *rhs;
	// struct CLifeActor_WorldProp *from;
	// struct CLifeActor_WorldProp *p;
	// struct SObserverData observer;
	// size_t index;
	// struct CLifeActor_WorldProp *pToCopy;
	// struct ILifeActor_Prop *from;
	m_pOwner.m_pPointer->m_debug.AddActorLogMessage(m_uid, "World Prop", "Enable");
	if (m_bCreated) {
		return true;
	}
	static_inst__Region *region = wp_find_region(m_pWormsData->m_regionID.xz);
	m_pRegion = region;
	if (region == nullptr) {
		m_bRegionSpooled = false;
	} else {
		m_bRegionSpooled = true;
		GetInstanceData();
	}
	wp_register(static_cast<DataObservee_30_ *>((InstanceDataManager *)_7hamster_g_aSingletons[0x35]), static_cast<IDataObserver *>(this), nullptr);
	wp_register(static_cast<DataObservee_33_ *>((PropManager *)_7hamster_g_aSingletons[0x58]), static_cast<IDataObserver *>(this), (void *)(intptr_t)1);
	CAutoPtr_ILifeEntity_int_ entity;
	entity.m_pPointer = static_cast<ILifeEntity *>(this);
	((CLifeEntityManager *)_7hamster_g_aSingletons[0xa6])->RegisterUpdate(entity);
	if (m_bTargetable) {
		CAutoPtr_ILifeActor_Prop_int_ prop;
		prop.m_pPointer = this;
		((CTargetManager *)_7hamster_g_aSingletons[0xb2])->RegisterTargetProp(prop);
	}
	m_bCreated = true;
	return true;
}

// 0x197e80 CLifeActor_WorldProp::Delete
void CLifeActor_WorldProp::Delete() {
	// locals in the PS2 build (incl. inlined callees):
	// struct Handle prop_handle;
	// uint32_t instance_index;
	// unsigned int bit;
	// uint32_t index;
	// struct CLifeActor_WorldProp *pToCopy;
	// struct CLifeActor_WorldProp *from;
	// struct CLifeActor_WorldProp *p;
	// struct ILifeActor_Prop *from;
	m_pOwner.m_pPointer->m_debug.AddActorLogMessage(m_uid, "World Prop", "Disable");
	if (!m_bCreated) {
		return;
	}
	if (!wp_is_invalid(m_animHandle)) {
		DeleteAnimatedProp();
	} else if (!wp_is_invalid(m_runtimeHandle)) {
		Handle prop_handle = m_runtimeHandle;
		((PropManager *)_7hamster_g_aSingletons[0x58])->DeleteRuntimeProp(prop_handle, true);
		m_runtimeHandle = _4prop_InvalidHandle;
		if (m_pRegion != nullptr) {
			wp_enable_instance(m_pRegion, m_pWormsData->m_uiInstanceIndex);
		}
	} else if (m_bPropSmashed) {
		if (m_pRegion != nullptr) {
			wp_enable_instance(m_pRegion, m_pWormsData->m_uiInstanceIndex);
		}
	}
	CAutoPtr_IDataObserver_int_ observer;
	observer.m_pPointer = static_cast<IDataObserver *>(this);
	(static_cast<DataObservee_30_ *>((InstanceDataManager *)_7hamster_g_aSingletons[0x35]))->UnregisterObserver(observer);
	static_cast<DataObservee_33_ *>((PropManager *)_7hamster_g_aSingletons[0x58])->UnregisterObserver(observer);
	CAutoPtr_ILifeEntity_int_ entity;
	entity.m_pPointer = static_cast<ILifeEntity *>(this);
	((CLifeEntityManager *)_7hamster_g_aSingletons[0xa6])->UnregisterUpdate(entity);
	if (m_bTargetable) {
		CAutoPtr_ILifeActor_Prop_int_ prop;
		prop.m_pPointer = this;
		((CTargetManager *)_7hamster_g_aSingletons[0xb2])->UnregisterTargetProp(prop);
		((CCharacterTargetManager *)_7hamster_g_aSingletons[0x73])->Notify_Deletion(this, ETarget_LifeSystemProp);
	}
}

// 0x1980c8 CLifeActor_WorldProp::HideProp
void CLifeActor_WorldProp::HideProp(bool hide) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32_t instance_index;
	// unsigned int bit;
	// struct CLifeActor_WorldProp *pToCopy;
	// struct CLifeActor_WorldProp *from;
	// struct CLifeActor_WorldProp *p;
	// struct ILifeActor_Prop *from;
	// uint32_t index;
  char cVar1;
  static_inst__Region *pRVar2;
  uint uVar3;
  bool bVar4;
  unsigned int *puVar5;
  
  this->m_bHideProp = hide;
  pRVar2 = this->m_pRegion;
  if (pRVar2 != (static_inst__Region *)0x0) {
    if (hide) {
      uVar3 = this->m_pWormsData->m_uiInstanceIndex;
      puVar5 = (pRVar2->m_instance_state).m_disabled.m_bits + (uVar3 >> 5);
      *puVar5 = *puVar5 | 1 << (uVar3 & 0x1f);
      if (this->m_bTargetable != false) {
        ((CTargetManager *)(_7hamster_g_aSingletons[0xb2]))->CTargetManager::UnregisterTargetProp(CAutoPtr_ILifeActor_Prop_int_{(decltype(CAutoPtr_ILifeActor_Prop_int_::m_pPointer))(this)});
      }
      bVar4 = false;
      if ((this->m_animHandle).m_anim_prop == _8anim_obj_InvalidHandle.m_anim_prop) {
        bVar4 = (this->m_animHandle).m_issue_number == _8anim_obj_InvalidHandle.m_issue_number;
      }
      if (!bVar4) {
        this->DeleteAnimatedProp();
      }
    }
    else {
      uVar3 = this->m_pWormsData->m_uiInstanceIndex;
      puVar5 = (pRVar2->m_instance_state).m_disabled.m_bits + (uVar3 >> 5);
      *puVar5 = *puVar5 & ~(1 << (uVar3 & 0x1f));
      if (uVar3 < (ushort)((pRVar2->m_instance_state).m_instance_data)->m_non_physical) {
        phResetOverlapCaches();
        cVar1 = this->m_bTargetable;
      }
      else {
        cVar1 = this->m_bTargetable;
      }
      if (cVar1 != '\0') {
        ((CTargetManager *)(_7hamster_g_aSingletons[0xb2]))->CTargetManager::RegisterTargetProp(CAutoPtr_ILifeActor_Prop_int_{(decltype(CAutoPtr_ILifeActor_Prop_int_::m_pPointer))(this)});
      }
    }
  }
  return;
}

// 0x1981f0 CLifeActor_WorldProp::SmashProp
void CLifeActor_WorldProp::SmashProp(MAv4ref impactDirection, MAreal impactForce) {
	// locals in the PS2 build (incl. inlined callees):
	// struct Handle propHandle;
	// struct RuntimeInstSmashData smashData;
	// struct StaticInstSmashData smashData;
	// uint128_t t1;
	// uint128_t t2;
	// struct CLifeActor_WorldProp *pToCopy;
	// struct CLifeActor_WorldProp *from;
	// struct CLifeActor_WorldProp *p;
	// struct ILifeActor_Prop *from;
	m_staticSmashData.m_collider_velocity = impactDirection;
	m_staticSmashData.m_collision_strength = impactForce;
	m_staticSmashData.m_triggered = true;
	m_staticSmashData.m_always_break = true;
	if (m_pRegion == nullptr) {
		m_bSmashProp = true;
	} else {
		PropManager *propManager = (PropManager *)_7hamster_g_aSingletons[0x58];
		if (wp_is_invalid(m_animHandle) && wp_is_invalid(m_runtimeHandle)) {
			StaticInstSmashData smashData;
			static_cast<SmashBase &>(smashData) = m_staticSmashData;
			smashData.m_instance_ref.m_region = m_pRegion;
			smashData.m_instance_ref.m_index = m_pWormsData->m_uiInstanceIndex;
			smashData.m_region_id = m_pRegion->m_config.m_region_id;
			propManager->SmashStaticInstance(smashData);
		} else {
			Handle handle;
			handle.m_runtime_prop = nullptr;
			handle.m_issue_number = 0;
			if (wp_is_invalid(m_animHandle)) {
				handle = m_runtimeHandle;
			} else {
				handle = ((AnimatedObjectManager *)_7hamster_g_aSingletons[0x5a])->GetAnimatedObjectPropHandle(m_animHandle);
			}
			if (!wp_is_invalid(handle)) {
				RuntimeInstSmashData smashData;
				static_cast<SmashBase &>(smashData) = m_staticSmashData;
				smashData.m_rtprop_handle = handle;
				propManager->SmashRuntimeProp(smashData);
			}
		}
	}
	if (m_bTargetable) {
		CAutoPtr_ILifeActor_Prop_int_ prop;
		prop.m_pPointer = this;
		((CTargetManager *)_7hamster_g_aSingletons[0xb2])->UnregisterTargetProp(prop);
	}
}

// 0x1984b0 CLifeActor_WorldProp::AnimateProp
void CLifeActor_WorldProp::AnimateProp(MAreal speed, bool forwards) {
	// locals in the PS2 build (incl. inlined callees):
	// struct RuntimeInstRef animRef;
	// struct RuntimeInstRef instance_ref;
	if (m_pRegion == nullptr) {
		return;
	}
	AnimatedObjectManager *animManager = (AnimatedObjectManager *)_7hamster_g_aSingletons[0x5a];
	m_bPlayingForwards = forwards;
	if (wp_is_invalid(m_animHandle)) {
		RuntimeInstRef instance_ref;
		instance_ref.m_region = m_pRegion;
		instance_ref.m_index = m_pWormsData->m_uiInstanceIndex;
		m_animHandle = animManager->CreateAnimatedProp(instance_ref, 0);
	}
	if (!wp_is_invalid(m_animHandle)) {
		m_staticSmashData.m_smash_result = ESmashResult_Unaffected;
		animManager->SetAnimSpeed(m_animHandle, forwards ? speed : -speed);
		animManager->Play(m_animHandle);
	}
}

// 0x198618 CLifeActor_WorldProp::IsAnimating
bool CLifeActor_WorldProp::IsAnimating() {
	// locals in the PS2 build (incl. inlined callees):
	// bool animating;
	// MAreal animTime;
	// MAreal checkValue;
	bool animating = false;
	if (!wp_is_invalid(m_animHandle)) {
		float animTime = ((AnimatedObjectManager *)_7hamster_g_aSingletons[0x5a])->GetAnimTime(m_animHandle);
		float checkValue = m_bPlayingForwards ? 1.0f : 0.0f;
		animating = !(animTime == checkValue);
	}
	return animating;
}

// 0x1986c8 CLifeActor_WorldProp::Move
void CLifeActor_WorldProp::Move(MAm4ref _matrix) {
	// locals in the PS2 build (incl. inlined callees):
	// struct RuntimeInstRef instRef;
	// struct CreationData creationData;
	// struct MAm4 invRot;
	// uint128_t t2;
	// uint128_t t1;
	// uint16_t handle;
	// unsigned int nContainerID;
	// unsigned int nId;
	// struct MAm4 prop_matrix;
	// struct Handle prop_handle;
	if (wp_is_invalid(m_animHandle) && wp_is_invalid(m_runtimeHandle) && m_pRegion != nullptr) {
		RuntimeInstRef instRef;
		instRef.m_region = m_pRegion;
		instRef.m_index = m_pWormsData->m_uiInstanceIndex;
		CreationData creationData;
		memset(&creationData, 0, sizeof(creationData));
		AP_F4(creationData.m_velocity.m_Vector)[0] = 0.0f;
		AP_F4(creationData.m_velocity.m_Vector)[1] = 0.0f;
		AP_F4(creationData.m_velocity.m_Vector)[2] = 0.0f;
		AP_F4(creationData.m_velocity.m_Vector)[3] = 0.0f;
		AP_F4(creationData.m_ang_velocity.m_Vector)[0] = 0.0f;
		AP_F4(creationData.m_ang_velocity.m_Vector)[1] = 0.0f;
		AP_F4(creationData.m_ang_velocity.m_Vector)[2] = 0.0f;
		AP_F4(creationData.m_ang_velocity.m_Vector)[3] = 0.0f;
		creationData.m_model_handle.handle_m = 0xcccccccc;
		creationData.m_region_id.xz = 0xffffffff;
		creationData.m_overrides.m_overrides = 0;
		creationData.m_callback_receiver = nullptr;
		creationData.m_user_data = nullptr;
		creationData.m_creation_flags = 0;
		PropManager *propManager = (PropManager *)_7hamster_g_aSingletons[0x58];
		creationData.m_instance_to_world = GetMatrix();
		uint32_t h = (uint16_t)(m_exportedInstanceData->m_position_y);
		creationData.m_model_handle.handle_m = ((h >> 10) << 16) | (h & 0x3ff);
		creationData.m_instance_to_world = GetMatrix();
		m_runtimeHandle = propManager->CreateRuntimeProp(instRef, creationData);
		MAm4 invRot;
		invRot.invertRotateTranslate(_matrix);
		MAm4 world = GetMatrix();
		MAm4 diff = invRot * world;
		m_diffRotation.m_Matrix.col[0] = diff.m_Matrix.col[0];
		m_diffRotation.m_Matrix.col[1] = diff.m_Matrix.col[1];
		m_diffRotation.m_Matrix.col[2] = diff.m_Matrix.col[2];
		AP_SET4(m_diffRotation.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
	}
	if (!wp_is_invalid(m_runtimeHandle)) {
		PropManager *propManager = (PropManager *)_7hamster_g_aSingletons[0x58];
		MAm4 first = _matrix * m_diffRotation;
		MAm4 second = first * m_runtimeHandle.m_runtime_prop->m_prop_data.m_inertial_frame_to_model;
		propManager->UpdateRuntimeProp(m_runtimeHandle, second);
	}
}

// 0x1989f0 CLifeActor_WorldProp::GetPhysicsObject
PHbaseObj *CLifeActor_WorldProp::GetPhysicsObject() {
	// locals in the PS2 build (incl. inlined callees):
	// PHobject *pObject;
	// struct Handle prop_handle;
	PHobject *physicsObject = nullptr;
	if (m_pRegion != nullptr) {
		if (!wp_is_invalid(m_animHandle)) {
			Handle propHandle = ((AnimatedObjectManager *)_7hamster_g_aSingletons[0x5a])->GetAnimatedObjectPropHandle(m_animHandle);
			physicsObject = propHandle.m_runtime_prop->m_physics_object;
		}
		if (!wp_is_invalid(m_runtimeHandle)) {
			physicsObject = m_runtimeHandle.m_runtime_prop->m_physics_object;
		}
	}
	return (PHbaseObj *)physicsObject;
}

// 0x198ad0 CLifeActor_WorldProp::Update
int CLifeActor_WorldProp::Update() {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_static_inst__Region_11_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ r;
	// struct StaticInstSmashData smashData;
	// uint128_t t1;
	// uint128_t t2;
	// uint32_t instance_index;
	// unsigned int bit;
	// struct Handle__183_10039 anim_obj_handle;
	// void *pointer;
	// size_t offset;
	if (m_bRegionSpooled) {
		if (m_pRegion == nullptr) {
			m_pRegion = wp_find_region(m_pWormsData->m_regionID.xz);
			if (m_pRegion != nullptr) {
				PropManager *propManager = (PropManager *)_7hamster_g_aSingletons[0x58];
				GetInstanceData();
				if (m_bPropSmashed) {
					StaticInstSmashData smashData;
					static_cast<SmashBase &>(smashData) = m_staticSmashData;
					smashData.m_instance_ref.m_region = m_pRegion;
					smashData.m_instance_ref.m_index = 0;
					smashData.m_region_id = m_pRegion->m_config.m_region_id;
					propManager->SmashStaticInstance(smashData);
				}
				if (m_bHideProp) {
					uint32_t index = m_pWormsData->m_uiInstanceIndex;
					m_pRegion->m_instance_state.m_disabled.m_bits[index >> 5] |= 1u << (index & 0x1f);
				}
				if (m_bSmashProp) {
					SmashProp(m_staticSmashData.m_collider_velocity, m_staticSmashData.m_collision_strength);
					m_bSmashProp = false;
				}
			}
		}
	}
	if (!wp_is_invalid(m_animHandle)) {
		anim_obj__AnimProp *animProp = m_animHandle.m_anim_prop;
		AnimatedObjectManager *animManager = (AnimatedObjectManager *)_7hamster_g_aSingletons[0x5a];
		uintptr_t offset = (uintptr_t)animProp - (uintptr_t)&animManager->m_anim_object[0];
		bool valid = false;
		if (offset < sizeof(animManager->m_anim_object) && offset % sizeof(anim_obj__AnimProp) == 0) {
			if (animProp->m_issue_number == m_animHandle.m_issue_number) {
				valid = true;
			}
		}
		if (!valid) {
			DeleteAnimatedProp();
			m_animHandle = _8anim_obj_InvalidHandle;
		}
	}
	return 1;
}

// 0x198d30 CLifeActor_WorldProp::OnInstanceDataEvent
void CLifeActor_WorldProp::OnInstanceDataEvent(void *event_data) {
	// locals in the PS2 build (incl. inlined callees):
	// struct IChunkDataModule *p;
	// struct Handle prop_handle;
	SpoolEvent *event = (SpoolEvent *)event_data;
	InstanceDataModule *module = (InstanceDataModule *)event->m_module.m_pPointer;
	if (module->m_instance_data->m_region_id.xz != m_pWormsData->m_regionID.xz) {
		return;
	}
	if (event->m_event_type == ESpoolEvent_Registered) {
		m_bRegionSpooled = true;
		return;
	}
	if (!wp_is_invalid(m_animHandle)) {
		((AnimatedObjectManager *)_7hamster_g_aSingletons[0x5a])->DeleteAnimatedProp(m_animHandle);
		m_animHandle = _8anim_obj_InvalidHandle;
	}
	if (!wp_is_invalid(m_runtimeHandle)) {
		Handle prop_handle = m_runtimeHandle;
		((PropManager *)_7hamster_g_aSingletons[0x58])->DeleteRuntimeProp(prop_handle, true);
		m_runtimeHandle = _4prop_InvalidHandle;
	}
	m_pRegion = nullptr;
	m_bRegionSpooled = false;
}

// 0x198e78 CLifeActor_WorldProp::OnPropDataEvent
void CLifeActor_WorldProp::OnPropDataEvent(void *event_data) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeActor_WorldProp *pToCopy;
	// struct CLifeActor_WorldProp *from;
	// struct CLifeActor_WorldProp *p;
	// struct ILifeActor_Prop *from;
	// struct Handle propHandle;
	SmashEvent *event = (SmashEvent *)event_data;
	if (event->m_type == ESmashEvent_SmashFragmentInstance) {
		return;
	}
	if (event->m_type == ESmashEvent_SmashStaticInstance) {
		StaticInstSmashData *data = event->m_smash_data.m_static;
		if (data->m_instance_ref.m_region == m_pRegion && data->m_instance_ref.m_index == m_pWormsData->m_uiInstanceIndex) {
			m_bPropSmashed = true;
				m_staticSmashData = *static_cast<SmashBase *>(data);
				if (m_bTargetable) {
				CAutoPtr_ILifeActor_Prop_int_ prop;
				prop.m_pPointer = this;
				((CTargetManager *)_7hamster_g_aSingletons[0xb2])->UnregisterTargetProp(prop);
			}
		}
	} else if (event->m_type == ESmashEvent_SmashRuntimeProp) {
		Handle propHandle;
		if (wp_is_invalid(m_animHandle)) {
			propHandle = m_runtimeHandle;
		} else {
			propHandle = ((AnimatedObjectManager *)_7hamster_g_aSingletons[0x5a])->GetAnimatedObjectPropHandle(m_animHandle);
		}
		RuntimeInstSmashData *data = event->m_smash_data.m_rt_prop;
		if (data->m_rtprop_handle.m_runtime_prop == propHandle.m_runtime_prop && data->m_rtprop_handle.m_issue_number == propHandle.m_issue_number) {
			m_bPropSmashed = true;
				m_staticSmashData = *static_cast<SmashBase *>(data);
				if (m_bTargetable) {
				CAutoPtr_ILifeActor_Prop_int_ prop;
				prop.m_pPointer = this;
				((CTargetManager *)_7hamster_g_aSingletons[0xb2])->UnregisterTargetProp(prop);
			}
		}
	}
}

// 0x199040 CLifeActor_WorldProp::GetInstanceData
void CLifeActor_WorldProp::GetInstanceData() {
	// locals in the PS2 build (incl. inlined callees):
	// struct prop__CPropData propData;
	// uint32_t instance_index;
	// uint32_t index;
	// uint16_t handle;
	// unsigned int nContainerID;
	// unsigned int nId;
	// struct MAm4 itw;
	if (m_pRegion == nullptr) {
		return;
	}
	PropManager *propManager = (PropManager *)_7hamster_g_aSingletons[0x58];
	m_exportedInstanceData = &dpl_ptr32<static_inst__Instance>(m_pRegion->m_config.m_instance_data->m_instances)[m_pWormsData->m_uiInstanceIndex];
	uint32_t h = (uint16_t)m_exportedInstanceData->m_position_y;
	prop__CPropData propData;
	memset(&propData, 0, sizeof(propData));
	propData.m_overrides.m_overrides = 0;
	PI_MODEL_HANDLE model;
	model.handle_m = ((h >> 10) << 16) | (h & 0x3ff);
	if (!propManager->FindPropData(model, propData)) {
		return;
	}
	MAm4 itw;
	if ((int32_t)m_exportedInstanceData->m_position_x < 0) {
		itw = m_exportedInstanceData->GetRotationOnlyTransform();
	} else {
		memcpy(&itw, phInstanceTransform(m_exportedInstanceData), sizeof(MAm4));
	}
	MAm4 product = itw * propData.m_inertial_frame_to_model;
	m_centre.m_Vector = product.m_Matrix.col[3];
}

// 0x199140 CLifeActor_WorldProp::DeleteAnimatedProp
void CLifeActor_WorldProp::DeleteAnimatedProp() {
	// locals in the PS2 build (incl. inlined callees):
	// uint32_t instance_index;
	// unsigned int bit;
	// uint32_t index;
	((AnimatedObjectManager *)_7hamster_g_aSingletons[0x5a])->DeleteAnimatedProp(m_animHandle);
	m_animHandle = _8anim_obj_InvalidHandle;
	if (m_pRegion != nullptr && !m_bPropSmashed) {
		wp_enable_instance(m_pRegion, m_pWormsData->m_uiInstanceIndex);
	}
}

// 0x199240 CLifeActor_WorldProp::~CLifeActor_WorldProp
CLifeActor_WorldProp::~CLifeActor_WorldProp() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;
                    /* end of inlined section */

  this->Delete();

  return;
}

// 0x1992e0 CLifeActor_WorldProp::GetMatrix
struct MAm4 CLifeActor_WorldProp::GetMatrix() {
	if ((int32_t)m_exportedInstanceData->m_position_x < 0) {
		return m_exportedInstanceData->GetRotationOnlyTransform();
	}
	MAm4 result;
	memcpy(&result, phInstanceTransform(m_exportedInstanceData), sizeof(MAm4));
	return result;
}

// 0x199348 CLifeActor_WorldProp::GetPosition
struct MAv4 CLifeActor_WorldProp::GetPosition() {
  return AP_VEC<MAv4>(*&(this->m_centre).m_Vector);
}

// 0x199350 CLifeActor_WorldProp::IsSmashed
bool CLifeActor_WorldProp::IsSmashed() {
  return (this->m_staticSmashData).m_smash_result == ESmashResult_Broken;
}

// 0x199360 CLifeActor_WorldProp::IsDestroyed
bool CLifeActor_WorldProp::IsDestroyed() {
  return (this->m_staticSmashData).m_smash_result == ESmashResult_Destroyed;
}

// 0x199370 CLifeActor_WorldProp::StopAnimation
void CLifeActor_WorldProp::StopAnimation() {
	if (m_pRegion != nullptr) {
		AnimatedObjectManager *animManager = (AnimatedObjectManager *)_7hamster_g_aSingletons[0x5a];
		if (!wp_is_invalid(m_animHandle)) {
			animManager->Pause(m_animHandle);
		}
	}
}

// 0x1993e8 CLifeActor_WorldProp::GetInstance
struct static_inst__Instance *CLifeActor_WorldProp::GetInstance() {
  return this->m_exportedInstanceData;
}

// 0x1993f0 CLifeActor_WorldProp::QueryInterface
struct CAutoPtr_IQueryActorInterface_int_ CLifeActor_WorldProp::QueryInterface(EActorInterface eInterface) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeActor_WorldProp *pToCopy;
	// struct CLifeActor_WorldProp *from;
	// struct CLifeActor_WorldProp *p;
	CAutoPtr_IQueryActorInterface_int_ result;
	result.m_pPointer = nullptr;
	if (eInterface == EActorInterface_GetPhysicsObject) {
		result.m_pPointer = static_cast<IQueryActorInterface *>(static_cast<QueryGameInterface_IGetPhysicsObject_ *>(this));
	}
	return result;
}

// 0x199418 CLifeActor_WorldProp::QueryInterface
struct CAutoPtr_const_IQueryActorInterface_int_ CLifeActor_WorldProp::QueryInterface__c(EActorInterface eInterface) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CLifeActor_WorldProp *pToCopy;
	// struct CLifeActor_WorldProp *from;
	// struct CLifeActor_WorldProp *p;
	CAutoPtr_const_IQueryActorInterface_int_ result;
	result.m_pPointer = nullptr;
	if (eInterface == EActorInterface_GetPhysicsObject) {
		result.m_pPointer = static_cast<IQueryActorInterface *>(static_cast<QueryGameInterface_IGetPhysicsObject_ *>(this));
	}
	return result;
}

// 0x199440 CLifeActor_WorldProp::OnDataEvent
void CLifeActor_WorldProp::OnDataEvent(void *event_data, void *observer_user_data) {
	if (observer_user_data == nullptr) {
		OnInstanceDataEvent(event_data);
	} else if (observer_user_data == (void *)(intptr_t)1) {
		OnPropDataEvent(event_data);
	}
}

