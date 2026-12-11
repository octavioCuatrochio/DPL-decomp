// STATUS: PORTED untested: 0x186b48(CLifeSystem_SoftSaveVehicle::CreateVehicle: PS2 crashes on every random input; hand-reviewed twice vs asm) 0x187cf0(CLifeInstances::CreateVehicle: same, thin wrapper)
// bucket: vecmath   PS2 file: Projects/Driver4/Life/LifeInstances.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/LifeInstances.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "fuz_inline.h"
#include "vu0_math.h"

// fixed_list::push_back of an already-built value (the PS2 inlines it): take a node from the allocator, store the
// value, link it last.
template <class List, class Store> static inline void li_push_back(List &list, Store &&store) {
	using Node = fuz_inline::node_t<List>;
	Node *node = fuz_inline::node_of<Node>(list.m_allocator.m_next_free);
	fixed_list_node_pointers *l = fuz_inline::links(node);
	if ((uint32)list.m_allocator.m_num_freed != 0) {
		fixed_list_node_pointers *nextFree = l->prev;
		store(node->value);
		list.m_allocator.m_next_free = nextFree;
		list.m_allocator.m_num_freed = (uint32)list.m_allocator.m_num_freed - 1;
	} else {
		store(node->value);
		list.m_allocator.m_next_free = fuz_inline::links(node + 1);
	}
	list.m_allocator.m_size = (uint32)list.m_allocator.m_size + 1;
	l->prev = list.m_end.prev;
	l->next = &list.m_end;
	list.m_end.prev->next = l;
	list.m_end.prev = l;
}

// The inlined fixed_list clear (pop_back size times).
template <class List> static inline void li_clear(List &list) {
	int count = (int)((uint32)list.m_allocator.m_size - 1);
	while (count != -1) {
		fixed_list_node_pointers *last = list.m_end.prev;
		count = count - 1;
		fixed_list_node_pointers *prev = last->prev;
		last->prev = list.m_allocator.m_next_free;
		list.m_allocator.m_next_free = last;
		list.m_allocator.m_num_freed = (uint32)list.m_allocator.m_num_freed + 1;
		list.m_allocator.m_size = (uint32)list.m_allocator.m_size - 1;
		prev->next = &list.m_end;
		list.m_end.prev = prev;
	}
}

// 0x186b48 CLifeSystem_SoftSaveVehicle::CreateVehicle
struct CAutoPtr_IVehicle_int_ CLifeSystem_SoftSaveVehicle::CreateVehicle(tVehicleModelUID type, MAv4ref position, MAreal heading) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ICreateVehicle_int_ piVehicleManager;
	// struct ICreateVehicle *result;
	// ResidentAreaAutoPtrClass resi;
	// struct SPingRadii radii;
	ICreateVehicle *piVehicleManager = nullptr;
	if (_7hamster_g_aSingletons[0xc4] != nullptr) {
		piVehicleManager = static_cast<ICreateVehicle *>((IVehicleManager *)_7hamster_g_aSingletons[0xc4]);
	}
	if (this->m_pVehicle.m_pPointer != nullptr) {
		this->DeleteVehicle();
	}
	this->m_position = position;
	this->RequestResource(type);
	_21CVehicleSpecification_g_bTankEnable = true;
	this->m_pVehicle = piVehicleManager->CreateVehicle(type, position, heading, false, true, true);
	_21CVehicleSpecification_g_bTankEnable = false;
	CAutoPtr_IVehicle_int_ result;
	result.m_pPointer = nullptr;
	if (this->m_pVehicle.m_pPointer != nullptr) {
		CAutoPtr_ILifeInstance_Vehicle_int_ noInstance;
		noInstance.m_pPointer = nullptr;
		lifeAcquirableVehicleManagerGetSingleton()->lifeAcquirableVehicleManagerAddVehicle(this->m_pVehicle, noInstance);
		ResidentAreaAutoPtrClass resident = residentAreaGetSingleton();
		SPingRadii radii = ((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->GetPingRadii();
		resident->residentAreaAddResidentAreaDependant(static_cast<ResidentAreaDependantInterface *>(this), static_cast<ResidentAreaDependantEventInterface *>(this), radii.fOut, radii.fIn, true);
		result = this->m_pVehicle;
	}
	return result;
}

// 0x186c90 CLifeSystem_SoftSaveVehicle::DeleteVehicle
void CLifeSystem_SoftSaveVehicle::DeleteVehicle() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ICreateVehicle_int_ piVehicleManager;
	// struct ICreateVehicle *result;
	// struct CAutoPtr_const_IVehicle_int_ piToDelete1;
	// struct IVehicle *p;
	// struct IVehicle *from;
	if (this->m_pVehicle.m_pPointer != nullptr) {
		CAutoPtr_const_IVehicle_int_ vehiclePingingOut;
		vehiclePingingOut.m_pPointer = this->m_pVehicle.m_pPointer;
		((AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b])->Notify_VehiclePingOut(vehiclePingingOut);
		ICreateVehicle *piVehicleManager = nullptr;
		if (_7hamster_g_aSingletons[0xc4] != nullptr) {
			piVehicleManager = static_cast<ICreateVehicle *>((IVehicleManager *)_7hamster_g_aSingletons[0xc4]);
		}
		lifeAcquirableVehicleManagerGetSingleton()->lifeAcquirableVehicleManagerRemoveVehicle(this->m_pVehicle);
		this->UnRequestResource();
		residentAreaGetSingleton()->residentAreaRemoveResidentAreaDependant(static_cast<ResidentAreaDependantInterface *>(this), static_cast<ResidentAreaDependantEventInterface *>(this));
		CAutoPtr_const_IVehicle_int_ piToDelete1;
		piToDelete1.m_pPointer = this->m_pVehicle.m_pPointer;
		this->m_pVehicle.m_pPointer = nullptr;
		piVehicleManager->DeleteObject(piToDelete1);
		this->m_pVehicle.m_pPointer = nullptr;
	}
}

// 0x186d58 CLifeInstances::CLifeInstances
CLifeInstances::CLifeInstances() {
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  
  pfVar1 = &(this->m_instances).m_end;
  pfVar2 = &(this->m_removalList).m_end;
  pfVar3 = &(this->m_attemptCreationList).m_end;
  pfVar4 = &(this->m_creationList).m_end;
  (this->m_instances).m_allocator.m_next_free = (fixed_list_node_pointers *)&this->m_instances;
  (this->m_instances).m_end.prev = pfVar1;
  (this->m_removalList).m_allocator.m_next_free = (fixed_list_node_pointers *)&this->m_removalList;
  (this->m_removalList).m_end.prev = pfVar2;
  (this->m_attemptCreationList).m_allocator.m_next_free =
       (fixed_list_node_pointers *)&this->m_attemptCreationList;
  (this->m_attemptCreationList).m_end.prev = pfVar3;
  (this->m_creationList).m_allocator.m_next_free = (fixed_list_node_pointers *)&this->m_creationList
  ;
  (this->m_creationList).m_end.prev = pfVar4;

  (this->m_lastPlayerVehicle).m_vehicleType = -1;
  (this->m_instances).m_allocator.m_num_freed = 0;
  (this->m_instances).m_allocator.m_size = 0;
  (this->m_instances).m_end.next = pfVar1;
  (this->m_removalList).m_allocator.m_num_freed = 0;
  (this->m_removalList).m_allocator.m_size = 0;
  (this->m_removalList).m_end.next = pfVar2;
  (this->m_attemptCreationList).m_allocator.m_num_freed = 0;
  (this->m_attemptCreationList).m_allocator.m_size = 0;
  (this->m_attemptCreationList).m_end.next = pfVar3;
  (this->m_creationList).m_allocator.m_num_freed = 0;
  (this->m_creationList).m_allocator.m_size = 0;
  (this->m_creationList).m_end.next = pfVar4;
  (this->m_softSaveVehicle).m_pVehicle.m_pPointer = nullptr;
  (this->m_softSaveVehicle).m_bResourceRequested = false;
}

// 0x186df8 CLifeInstances::AskForInstance
void CLifeInstances::AskForInstance(struct CAutoPtr_ILifeActor_int_ pActor, bool bCreateOnStart) {
	// locals in the PS2 build (incl. inlined callees):
	// bool bNeedOnStart;
	// struct fixed_node_CLifeInstances__SCreationInfo_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_list_node_pointers *ptr;
	// struct fixed_node_CLifeInstances__SCreationInfo_fuz__fixed_list_node_pointers_ *to;
	// void *place;
	SCreationInfo info;
	info.pObject = pActor;
	info.bCreateOnStart = bCreateOnStart;
	li_push_back(this->m_creationList, [&](SCreationInfo &slot) { slot = info; });
}

// 0x186e88 CLifeInstances::RemoveInstance
void CLifeInstances::RemoveInstance(struct CAutoPtr_ISpoolableMissionObject_int_ pLifeInstance) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_ISpoolableMissionObject_int__132_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ iterCurrent;
	// struct fixed_list_node_pointers *ptrs;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
  fixed_list_node_pointers *next2;
  fixed_list_node_pointers *next3;
  size_t sVar3;
  fixed_list_node_pointers *pfVar4;
  fixed_list_node_pointers *pfVar5;
  fixed_list_node_pointers *pfVar6;
  
  pfVar6 = (this->m_instances).m_end.next;
  pfVar4 = &(this->m_instances).m_end;
  if (pfVar6 != pfVar4) {
    pfVar5 = pfVar6[1].prev;
    while( true ) {
      if (pfVar5 == (fixed_list_node_pointers *)pLifeInstance.m_pPointer) {
        pfVar5 = pfVar6->prev;
        next2 = pfVar6->next;
        next3 = pfVar6->next;
        pfVar5->next = next2;
        next2->prev = pfVar5;
        pfVar6->prev = (this->m_instances).m_allocator.m_next_free;
        (this->m_instances).m_allocator.m_next_free = pfVar6;
        sVar3 = (this->m_instances).m_allocator.m_size;
        (this->m_instances).m_allocator.m_num_freed =
             (this->m_instances).m_allocator.m_num_freed + 1;
        (this->m_instances).m_allocator.m_size = sVar3 - 1;
        pfVar6 = next3;
      }
      else {
        pfVar6 = pfVar6->next;
      }
      if (pfVar6 == pfVar4) break;
      pfVar5 = pfVar6[1].prev;
    }
  }
  return;
}

// 0x186ef8 CLifeInstances::Step
void CLifeInstances::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_ISpoolableMissionObject_int__132_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ iterCurrent;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_ISpoolableMissionObject_int__132_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// struct void_hamster__void_hamster__SHamsterDelete d;
	// size_t s;
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
	// struct fixed_list_node_pointers *ptrs;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_CLifeInstances__SCreationInfo_132_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ iterCurrent;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_CLifeInstances__SCreationInfo_132_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// struct fixed_node_hamster__CAutoPtr_ISpoolableMissionObject_int__fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_list_node_pointers *ptr;
	// struct fixed_node_hamster__CAutoPtr_ISpoolableMissionObject_int__fuz__fixed_list_node_pointers_ *to;
	// void *place;
	// MAreal result;
	if ((uint32)this->m_removalList.m_allocator.m_size != 0) {
		for (fixed_list_node_pointers *p = this->m_removalList.m_end.next; p != &this->m_removalList.m_end; p = p->next) {
			CAutoPtr_ISpoolableMissionObject_int_ object = fuz_inline::value<fuz_inline::node_t<decltype(this->m_removalList)>>(p);
			this->RemoveInstance(object);
			void_hamster__SHamsterDelete d;
			d(fuz_inline::value<fuz_inline::node_t<decltype(this->m_removalList)>>(p).m_pPointer);
		}
		li_clear(this->m_removalList);
	}
	if ((uint32)this->m_attemptCreationList.m_allocator.m_size != 0) {
		fixed_list_node_pointers *p = this->m_attemptCreationList.m_end.next;
		while (p != &this->m_attemptCreationList.m_end) {
			ISpoolableMissionObject *object = fuz_inline::value<fuz_inline::node_t<decltype(this->m_attemptCreationList)>>(p).m_pPointer;
			fixed_list_node_pointers *next = p->next;
			if (!object->IsCreated() || object->GetSpoolHandler()->CreateObjects()) {
				fuz_inline::erase(this->m_attemptCreationList, p);
			}
			p = next;
		}
	}
	if ((uint32)this->m_creationList.m_allocator.m_size != 0) {
		fixed_list_node_pointers *p = this->m_creationList.m_end.next;
		while (p != &this->m_creationList.m_end) {
			ILifeActor *actor = fuz_inline::value<fuz_inline::node_t<decltype(this->m_creationList)>>(p).pObject.m_pPointer;
			CAutoPtr_ISpoolableMissionObject_int_ instance = actor->CreateInstance();
			if (instance.m_pPointer != nullptr) {
				li_push_back(this->m_instances, [&](CAutoPtr_ISpoolableMissionObject_int_ &slot) { slot = instance; });
				fixed_list_node_pointers *next = p->next;
				fuz_inline::erase(this->m_creationList, p);
				p = next;
			} else {
				p = p->next;
			}
		}
	}
	if (this->m_lastPlayerVehicle.m_vehicleType != -1) {
		MAv4 playerPosition = ((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->GetPlayerPosition();
		float *player = AP_F4(playerPosition);
		float *last = AP_F4(this->m_lastPlayerVehicle.m_position);
		float diff[4];
		for (int i = 0; i < 4; ++i) diff[i] = vu0_sub(player[i], last[i]);
		float sq[4];
		for (int i = 0; i < 4; ++i) sq[i] = vu0_mul(diff[i], diff[i]);
		float sum = vu0_add(sq[0], sq[1]);
		sum = vu0_add(sum, sq[2]);
		sum = vu0_add(sum, sq[3]);
		if (4900.0f < sum) {
			this->UnrequestPlayerVehicle(this->m_lastPlayerVehicle.m_vehicleType);
			this->m_lastPlayerVehicle.m_vehicleType = -1;
		}
	}
}

// 0x1871e8 CLifeInstances::MarkForRemoval
void CLifeInstances::MarkForRemoval(struct CAutoPtr_ISpoolableMissionObject_int_ pObject) {
	// locals in the PS2 build (incl. inlined callees):
	// bool add;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_ISpoolableMissionObject_int__132_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ iterCurrent;
	// struct fixed_node_hamster__CAutoPtr_ISpoolableMissionObject_int__fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_list_node_pointers *ptr;
	// struct fixed_node_hamster__CAutoPtr_ISpoolableMissionObject_int__fuz__fixed_list_node_pointers_ *to;
	// void *place;
  bool add;
  fixed_list_node_pointers *pfVar2;
  fixed_list_node_pointers *ptr2;
  fixed_list_node_pointers *pfVar4;
  
  add = true;
  if ((this->m_removalList).m_allocator.m_size != 0) {
    pfVar4 = (this->m_removalList).m_end.next;
    pfVar2 = &(this->m_removalList).m_end;
    if (pfVar4 != pfVar2) {
      ptr2 = pfVar4[1].prev;
      while( true ) {
        pfVar4 = pfVar4->next;
        if (ptr2 == (fixed_list_node_pointers *)pObject.m_pPointer) {
          add = false;
        }
        if ((pfVar4 == pfVar2) || (!add)) break;
        ptr2 = pfVar4[1].prev;
      }
    }
  }
  if (add) {
    pfVar4 = (this->m_removalList).m_allocator.m_next_free;
    if ((this->m_removalList).m_allocator.m_num_freed == 0) {
      pfVar4[1].prev = (fixed_list_node_pointers *)pObject.m_pPointer;
      (this->m_removalList).m_allocator.m_next_free = (fixed_list_node_pointers *)&pfVar4[1].next;
    }
    else {
      pfVar2 = ((this->m_removalList).m_allocator.m_next_free)->prev;
      pfVar4[1].prev = (fixed_list_node_pointers *)pObject.m_pPointer;
      (this->m_removalList).m_allocator.m_next_free = pfVar2;
      (this->m_removalList).m_allocator.m_num_freed =
           (this->m_removalList).m_allocator.m_num_freed - 1;
    }
    pfVar2 = (this->m_removalList).m_end.prev;
    (this->m_removalList).m_allocator.m_size = (this->m_removalList).m_allocator.m_size + 1;
    pfVar4->prev = pfVar2;
    pfVar4->next = &(this->m_removalList).m_end;
    ((this->m_removalList).m_end.prev)->next = pfVar4;
    (this->m_removalList).m_end.prev = pfVar4;
  }
  return;
}

// 0x187298 CLifeInstances::MarkForCreation
void CLifeInstances::MarkForCreation(struct CAutoPtr_ISpoolableMissionObject_int_ pObject) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_node_hamster__CAutoPtr_ISpoolableMissionObject_int__fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_list_node_pointers *ptr;
	// struct fixed_node_hamster__CAutoPtr_ISpoolableMissionObject_int__fuz__fixed_list_node_pointers_ *to;
	// void *place;
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;
  
  pfVar1 = (this->m_attemptCreationList).m_allocator.m_next_free;
  if ((this->m_attemptCreationList).m_allocator.m_num_freed == 0) {
    pfVar1[1].prev = (fixed_list_node_pointers *)pObject.m_pPointer;
    (this->m_attemptCreationList).m_allocator.m_next_free =
         (fixed_list_node_pointers *)&pfVar1[1].next;
  }
  else {
    pfVar2 = ((this->m_attemptCreationList).m_allocator.m_next_free)->prev;
    pfVar1[1].prev = (fixed_list_node_pointers *)pObject.m_pPointer;
    (this->m_attemptCreationList).m_allocator.m_next_free = pfVar2;
    (this->m_attemptCreationList).m_allocator.m_num_freed =
         (this->m_attemptCreationList).m_allocator.m_num_freed - 1;
  }
  pfVar2 = (this->m_attemptCreationList).m_end.prev;
  (this->m_attemptCreationList).m_allocator.m_size =
       (this->m_attemptCreationList).m_allocator.m_size + 1;
  pfVar1->prev = pfVar2;
  pfVar1->next = &(this->m_attemptCreationList).m_end;
  ((this->m_attemptCreationList).m_end.prev)->next = pfVar1;
  (this->m_attemptCreationList).m_end.prev = pfVar1;
  return;
}

// 0x187300 CLifeInstances::RemoveAll
void CLifeInstances::RemoveAll() {
	// locals in the PS2 build (incl. inlined callees):
	// struct void_hamster__void_hamster__SHamsterDelete d;
	using Node = fuz_inline::node_t<decltype(this->m_instances)>;
	for (fixed_list_node_pointers *p = this->m_instances.m_end.next; p != &this->m_instances.m_end; p = p->next) {
		void_hamster__SHamsterDelete d;
		d(fuz_inline::value<Node>(p).m_pPointer);
	}
	li_clear(this->m_instances);
	li_clear(this->m_creationList);
	li_clear(this->m_removalList);
	li_clear(this->m_attemptCreationList);
	this->m_lastPlayerVehicle.m_vehicleType = -1;
	this->m_softSaveVehicle.DeleteVehicle();
}

// 0x187508 CLifeInstances::RemoveAllUnwanted
void CLifeInstances::RemoveAllUnwanted(bool destroyAttemptedList) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_ISpoolableMissionObject_int__132_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ iterCurrent;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_ISpoolableMissionObject_int__132_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// size_t s;
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
	using Node = fuz_inline::node_t<decltype(this->m_instances)>;
	fixed_list_node_pointers *p = this->m_instances.m_end.next;
	while (p != &this->m_instances.m_end) {
		ISpoolableMissionObject *object = fuz_inline::value<Node>(p).m_pPointer;
		if (object->IsCreated()) {
			object->GetSpoolHandler()->DeletionCheck(true);
			p = p->next;
		} else {
			if (!object->IsOwned()) {
				this->MarkForRemoval(fuz_inline::value<Node>(p));
			}
			p = p->next;
		}
	}
	if (destroyAttemptedList) {
		li_clear(this->m_attemptCreationList);
	}
}

// 0x187640 CLifeInstances::RemoveUnwantedInCylinder
void CLifeInstances::RemoveUnwantedInCylinder(MAv4ref position, MAreal radiusSquared, MAreal height) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_ISpoolableMissionObject_int__132_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ iterCurrent;
	// struct MAv2 XZPosition;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_ISpoolableMissionObject_int__132_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// MAreal result;
	// struct MAv2 result;
	// bool wantToDelete;
	// struct CSpoolableMissionObject *so;
	// struct MAv2 diff;
	// struct CAutoPtr_IVehicle_int_ pPlayerVehicle;
	// struct CAutoPtr_IVehicle_int_ pPlayerEnteringVehicle;
	// struct MAv4 vehiclePosition;
	using Node = fuz_inline::node_t<decltype(this->m_instances)>;
	float *pos = AP_F4(position);
	float posX = pos[0];
	float posZ = pos[2];
	fixed_list_node_pointers *p = this->m_instances.m_end.next;
	while (p != &this->m_instances.m_end) {
		ISpoolableMissionObject *object = fuz_inline::value<Node>(p).m_pPointer;
		if (object->IsCreated()) {
			CSpoolableMissionObject *so = object->GetSpoolHandler();
			MAv4 objectPosition = so->m_ref.list->GetObjectPosition();
			float *obj = AP_F4(objectPosition);
			bool wantToDelete = false;
			if (pos[1] - height < obj[1] && obj[1] < pos[1] + height) {
				float dx = posX - obj[0];
				float dz = posZ - obj[2];
				if (dx * dx + dz * dz < radiusSquared) {
					wantToDelete = true;
				}
			}
			if (wantToDelete) {
				so->DeletionCheck(true);
			}
			p = p->next;
		} else {
			if (!object->IsOwned()) {
				this->MarkForRemoval(fuz_inline::value<Node>(p));
			}
			p = p->next;
		}
	}
	if (this->m_softSaveVehicle.m_pVehicle.m_pPointer != nullptr) {
		CAutoPtr_IVehicle_int_ playerVehicle = ((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->GetPlayerCharacter()->GetVehicle();
		CAutoPtr_IVehicle_int_ playerEnteringVehicle = ((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->GetPlayerCharacter()->GetEnteringVehicle();
		IVehicle *softSave = this->m_softSaveVehicle.m_pVehicle.m_pPointer;
		if (playerVehicle.m_pPointer != softSave && playerEnteringVehicle.m_pPointer != softSave) {
			MAv4 vehiclePosition = static_cast<IMovingObject *>(softSave)->GetPosition();
			float *veh = AP_F4(vehiclePosition);
			if (pos[1] - height < veh[1] && veh[1] < pos[1] + height) {
				float dx = posX - veh[0];
				float dz = posZ - veh[2];
				if (dx * dx + dz * dz < radiusSquared) {
					this->DeleteSoftSaveVehicle();
				}
			}
		}
	}
}

// 0x1879a0 CLifeInstances::RemoveAllWaiting
void CLifeInstances::RemoveAllWaiting(int eID) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_ISpoolableMissionObject_int__132_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ iter_current;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_ISpoolableMissionObject_int__132_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// int ownerID;
	// struct fixed_list_node_pointers *ptrs;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
	using Node = fuz_inline::node_t<decltype(this->m_attemptCreationList)>;
	fixed_list_node_pointers *p = this->m_attemptCreationList.m_end.next;
	while (p != &this->m_attemptCreationList.m_end) {
		int ownerID = fuz_inline::value<Node>(p).m_pPointer->GetOwnerLifeEventID();
		fixed_list_node_pointers *next = p->next;
		if (ownerID == -1 || ownerID == eID) {
			fuz_inline::erase(this->m_attemptCreationList, p);
		}
		p = next;
	}
}

// 0x187a70 CLifeInstances::WaitingForCreation
bool CLifeInstances::WaitingForCreation() {
	// locals in the PS2 build (incl. inlined callees):
	// bool bWaiting;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_CLifeInstances__SCreationInfo_132_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ iterCurrent;
  char cVar1;
  bool bWaiting;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  
  bWaiting = false;
  if ((this->m_creationList).m_allocator.m_size != 0) {
    pfVar3 = (this->m_creationList).m_end.next;
    pfVar4 = &(this->m_creationList).m_end;
    if (pfVar3 != pfVar4) {
      cVar1 = *(char *)&pfVar3[1].next;
      while( true ) {
        pfVar3 = pfVar3->next;
        if (cVar1 != '\0') {
          bWaiting = true;
        }
        if ((pfVar3 == pfVar4) || (bWaiting)) break;
        cVar1 = *(char *)&pfVar3[1].next;
      }
    }
  }
  return bWaiting;
}

// 0x187ab0 CLifeInstances::RemoveFromCreationList
void CLifeInstances::RemoveFromCreationList(struct CAutoPtr_ILifeActor_int_ pActor) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_CLifeInstances__SCreationInfo_132_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ iterCurrent;
	// struct fixed_list_node_pointers *ptrs;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
  fixed_list_node_pointers *next2;
  fixed_list_node_pointers *next3;
  size_t sVar3;
  fixed_list_node_pointers *pfVar4;
  fixed_list_node_pointers *pfVar5;
  fixed_list_node_pointers *pfVar6;
  
  pfVar6 = (this->m_creationList).m_end.next;
  pfVar4 = &(this->m_creationList).m_end;
  if (pfVar6 != pfVar4) {
    pfVar5 = pfVar6[1].prev;
    while( true ) {
      if (pfVar5 == (fixed_list_node_pointers *)pActor.m_pPointer) {
        pfVar5 = pfVar6->prev;
        next2 = pfVar6->next;
        next3 = pfVar6->next;
        pfVar5->next = next2;
        next2->prev = pfVar5;
        pfVar6->prev = (this->m_creationList).m_allocator.m_next_free;
        (this->m_creationList).m_allocator.m_next_free = pfVar6;
        sVar3 = (this->m_creationList).m_allocator.m_size;
        (this->m_creationList).m_allocator.m_num_freed =
             (this->m_creationList).m_allocator.m_num_freed + 1;
        (this->m_creationList).m_allocator.m_size = sVar3 - 1;
        pfVar6 = next3;
      }
      else {
        pfVar6 = pfVar6->next;
      }
      if (pfVar6 == pfVar4) break;
      pfVar5 = pfVar6[1].prev;
    }
  }
  return;
}

// 0x187b50 getLifeInstanceManager
struct CLifeInstances &getLifeInstanceManager() {
                    /* end of inlined section */
  return g_lifeInstances;
}

// 0x187b60 CLifeSystem_SoftSaveVehicle::~CLifeSystem_SoftSaveVehicle
CLifeSystem_SoftSaveVehicle::~CLifeSystem_SoftSaveVehicle() {
	// locals in the PS2 build (incl. inlined callees):
	// int __in_chrg;


  this->DeleteVehicle();

  return;
}

// 0x187bc8 CLifeSystem_SoftSaveVehicle::RequestResource
void CLifeSystem_SoftSaveVehicle::RequestResource(tVehicleModelUID type) {
  this->m_type = type;
  ((SpoolableResourceManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager]))->SetEntityPriority(SpooledPackageType_Vehicles, (SpooledEntryID)type, ESpoolPriority_Required);
  this->m_bResourceRequested = true;
  return;
}

// 0x187c10 CLifeSystem_SoftSaveVehicle::UnRequestResource
void CLifeSystem_SoftSaveVehicle::UnRequestResource() {
  if (this->m_bResourceRequested != false) {
    ((SpoolableResourceManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager]))->SetEntityPriority(SpooledPackageType_Vehicles, (short)this->m_type, ESpoolPriority_Preferred);
    this->m_bResourceRequested = false;
  }
  return;
}

// 0x187c58 CLifeSystem_SoftSaveVehicle::residentAreaDependantEventLeftResidentArea
void CLifeSystem_SoftSaveVehicle::residentAreaDependantEventLeftResidentArea(struct ResidentAreaDependantInterface *unused0) {
  this->DeleteVehicle();
  return;
}

// 0x187c78 CLifeSystem_SoftSaveVehicle::residentAreaDependantEventEnteredResidentArea
void CLifeSystem_SoftSaveVehicle::residentAreaDependantEventEnteredResidentArea(struct ResidentAreaDependantInterface *unused0) {
  return;
}

// 0x187c80 CLifeSystem_SoftSaveVehicle::residentAreaDependantPosition
struct MAv2 CLifeSystem_SoftSaveVehicle::residentAreaDependantPosition() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 position;
	// MAreal x;
	// MAreal y;
	// struct MAv2 result;
	MAv4 position = static_cast<IMovingObject *>(this->m_pVehicle.m_pPointer)->GetPosition();
	MAv2 result;
	result.m_Vector.v[0] = AP_F4(position)[0];
	result.m_Vector.v[1] = AP_F4(position)[2];
	return result;
}

// 0x187ce0 CLifeSystem_SoftSaveVehicle::residentAreaDependantRadius
float CLifeSystem_SoftSaveVehicle::residentAreaDependantRadius() {
  return 0.0f;
}

// 0x187cf0 CLifeInstances::CreateVehicle
struct CAutoPtr_IVehicle_int_ CLifeInstances::CreateVehicle(tVehicleModelUID type, MAv4ref position, MAreal heading) {
  CAutoPtr_IVehicle_int_ CVar1;
  
  CVar1 = ((CLifeSystem_SoftSaveVehicle *)(&this->m_softSaveVehicle))->CLifeSystem_SoftSaveVehicle::CreateVehicle(type, position, heading)
  ;
  return CAutoPtr_IVehicle_int_{(decltype(CAutoPtr_IVehicle_int_::m_pPointer))(CVar1.m_pPointer)};
}

// 0x187d10 CLifeInstances::DeleteSoftSaveVehicle
void CLifeInstances::DeleteSoftSaveVehicle() {
  ((CLifeSystem_SoftSaveVehicle *)(&this->m_softSaveVehicle))->DeleteVehicle();
  return;
}

// 0x187d30 CLifeInstances::GetSoftSaveVehicle
struct CAutoPtr_IVehicle_int_ CLifeInstances::GetSoftSaveVehicle() {
  return CAutoPtr_IVehicle_int_{(decltype(CAutoPtr_IVehicle_int_::m_pPointer))((this->m_softSaveVehicle).m_pVehicle.m_pPointer)};
}

// 0x187d40 CLifeInstances::ClearLastPlayerVehicle
void CLifeInstances::ClearLastPlayerVehicle() {
  int vehicleType;
  
  vehicleType = (this->m_lastPlayerVehicle).m_vehicleType;
  if (vehicleType != -1) {
    this->UnrequestPlayerVehicle(vehicleType);
    (this->m_lastPlayerVehicle).m_vehicleType = -1;
  }
  return;
}

// 0x187d88 CLifeInstances::InformPlayerEnteringVehicle
void CLifeInstances::InformPlayerEnteringVehicle(int vehicleType) {
  int vehicleType_00;
  
  vehicleType_00 = (this->m_lastPlayerVehicle).m_vehicleType;
  if (vehicleType_00 != -1) {
    this->UnrequestPlayerVehicle(vehicleType_00);
    (this->m_lastPlayerVehicle).m_vehicleType = -1;
  }
  this->RequestPlayerVehicle(vehicleType);
  return;
}

// 0x187de8 CLifeInstances::InformPlayerExitingVehicle
void CLifeInstances::InformPlayerExitingVehicle(int vehicleType, MAv4ref position) {
  AP_COPY4((this->m_lastPlayerVehicle).m_position.m_Vector, position.m_Vector);
  (this->m_lastPlayerVehicle).m_vehicleType = vehicleType;
  return;
}

// 0x187df8 CLifeInstances::RequestPlayerVehicle
void CLifeInstances::RequestPlayerVehicle(int vehicleType) {
  ((SpoolableResourceManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager]))->SetEntityPriority(SpooledPackageType_Vehicles, (SpooledEntryID)vehicleType, ESpoolPriority_Required);
  return;
}

// 0x187e28 CLifeInstances::UnrequestPlayerVehicle
void CLifeInstances::UnrequestPlayerVehicle(int vehicleType) {
  ((SpoolableResourceManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager]))->SetEntityPriority(SpooledPackageType_Vehicles, (SpooledEntryID)vehicleType, ESpoolPriority_Preferred);
  return;
}

