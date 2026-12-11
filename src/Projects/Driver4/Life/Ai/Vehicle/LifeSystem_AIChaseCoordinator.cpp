// STATUS: PORTED
// note (regression 2026-12-11): GetPursuer/GetTargetCharacter/GetAntiTarget/dtor port crash = real (ticked) hamster::GetCageFreeSlotCount dereferencing the singleton node global the tester randomises (PS2 first-use guard is a global, port guard a function static; see singleton.hpp); code matches asm
// bucket: auto   PS2 file: Projects/Driver4/Life/Ai/Vehicle/LifeSystem_AIChaseCoordinator.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Ai/Vehicle/LifeSystem_AIChaseCoordinator.cpp
#include "dpl.h"

// 0x1d4128 CLifeSystem_AIChaseCoordinator::CLifeSystem_AIChaseCoordinator
CLifeSystem_AIChaseCoordinator::CLifeSystem_AIChaseCoordinator() {
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;
  fixed_list_node_pointers *pfVar3;
  
  pfVar1 = &(this->m_pursuers).m_end;
  pfVar2 = &(this->m_targets).m_end;
  pfVar3 = &(this->m_antiTargets).m_end;
  (this->m_pursuers).m_allocator.m_num_freed = 0;
  (this->m_pursuers).m_allocator.m_size = 0;
  (this->m_pursuers).m_allocator.m_next_free = (fixed_list_node_pointers *)this;
  (this->m_targets).m_allocator.m_num_freed = 0;
  (this->m_targets).m_allocator.m_size = 0;
  (this->m_antiTargets).m_allocator.m_num_freed = 0;
  (this->m_antiTargets).m_allocator.m_size = 0;
  (this->m_pursuers).m_end.prev = pfVar1;
  (this->m_targets).m_allocator.m_next_free = (fixed_list_node_pointers *)&this->m_targets;
  (this->m_targets).m_end.prev = pfVar2;
  (this->m_antiTargets).m_allocator.m_next_free = (fixed_list_node_pointers *)&this->m_antiTargets;
  (this->m_antiTargets).m_end.prev = pfVar3;
  (this->m_pursuers).m_end.next = pfVar1;
  (this->m_targets).m_end.next = pfVar2;
  (this->m_antiTargets).m_end.next = pfVar3;
  hamster__CreateCageObject(ECageType_Life_AIPursuer,5);
  hamster__CreateCageObject(ECageType_Life_AITarget,6);
  hamster__CreateCageObject(ECageType_Life_AIAntiTarget,5);
}

// 0x1d41c0 CLifeSystem_AIChaseCoordinator::~CLifeSystem_AIChaseCoordinator
CLifeSystem_AIChaseCoordinator::~CLifeSystem_AIChaseCoordinator() {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_CLife_AIAntiTarget_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_CLife_AITarget_int__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_CLife_AIPursuer_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  
  hamster__DeleteCageObject(ECageType_Life_AIAntiTarget);
  hamster__DeleteCageObject(ECageType_Life_AITarget);
  hamster__DeleteCageObject(ECageType_Life_AIPursuer);
  pfVar1 = (this->m_antiTargets).m_end.next;
  pfVar2 = &(this->m_antiTargets).m_end;
                    /* inlined from Z:/SDK/fuz/fuz/container/memory_op.hpp */
  if (pfVar1 == pfVar2) {
    pfVar1 = (this->m_targets).m_end.next;
  }
  else {
    for (pfVar1 = pfVar1->next; pfVar1 != pfVar2; pfVar1 = pfVar1->next) {
    }
    pfVar1 = (this->m_targets).m_end.next;
  }
  pfVar3 = &(this->m_targets).m_end;
  pfVar2 = (this->m_pursuers).m_end.next;
  pfVar4 = &(this->m_pursuers).m_end;
  if (pfVar1 != pfVar3) {
    for (pfVar1 = pfVar1->next; pfVar1 != pfVar3; pfVar1 = pfVar1->next) {
    }
  }
  if (pfVar2 != pfVar4) {
    for (pfVar1 = pfVar2->next; pfVar1 != pfVar4; pfVar1 = pfVar1->next) {
    }
  }
                    /* end of inlined section */
  return;
}

// Inlined fixed_list helpers (node = {prev,next} + value, node storage in m_allocator.m_array).
template <class N, class L, class P>
static void ChaseListPushBack(L &list, P *obj) {
	fixed_list_node_pointers *node = list.m_allocator.m_next_free;
	N *n = (N *)node;
	if (list.m_allocator.m_num_freed == 0) {
		n->value.m_pPointer = obj;
		list.m_allocator.m_next_free = (fixed_list_node_pointers *)(n + 1);
	} else {
		n->value.m_pPointer = obj;
		size_t freed = list.m_allocator.m_num_freed;
		list.m_allocator.m_next_free = node->prev;
		list.m_allocator.m_num_freed = freed - 1;
	}
	fixed_list_node_pointers *last = list.m_end.prev;
	list.m_allocator.m_size = list.m_allocator.m_size + 1;
	node->prev = last;
	node->next = &list.m_end;
	list.m_end.prev->next = node;
	list.m_end.prev = node;
}

// unlink + free a node (inlined fixed_list::erase)
template <class L>
static void ChaseListErase(L &list, fixed_list_node_pointers *node) {
	fixed_list_node_pointers *prev = node->prev;
	fixed_list_node_pointers *next = node->next;
	prev->next = next;
	next->prev = prev;
	node->prev = list.m_allocator.m_next_free;
	list.m_allocator.m_next_free = node;
	size_t size = list.m_allocator.m_size;
	list.m_allocator.m_num_freed = list.m_allocator.m_num_freed + 1;
	list.m_allocator.m_size = size - 1;
}

// 0x1d42b0 CLifeSystem_AIChaseCoordinator::GetPursuer
TPursuerPointer CLifeSystem_AIChaseCoordinator::GetPursuer(struct CAutoPtr_ILifeActor_int_ pActor) {
	typedef fixed_list_node_CAutoPtr_CLife_AIPursuer_int__ Node;
	TPursuerPointer result;
	CLife_AIPursuer *found = nullptr;
	fixed_list_node_pointers *end = &this->m_pursuers.m_end;
	for (fixed_list_node_pointers *it = this->m_pursuers.m_end.next; it != end && found == nullptr; it = it->next) {
		CLife_AIPursuer *cur = ((Node *)it)->value.m_pPointer;
		if (cur->m_characterActor.m_pPointer == pActor.m_pPointer) {
			found = cur;
		}
	}
	if (found == nullptr) {
		if (hamster__GetCageFreeSlotCount(ECageType_Life_AIPursuer) == 0) {
			result.m_pPointer = nullptr;
			return result;
		}
		found = (CLife_AIPursuer *)hamster__CreateObject(EFactoryType_Life_AIPursuer);
		hamster__GetFactoryName(EFactoryType_Life_AIPursuer);
		found->Initialise(pActor);
		ChaseListPushBack<Node>(this->m_pursuers, found);
	} else {
		found->SetUsed();
	}
	result.m_pPointer = found;
	return result;
}

// 0x1d43c8 CLifeSystem_AIChaseCoordinator::GetTargetCharacter
TTargetPointer__164_30894 CLifeSystem_AIChaseCoordinator::GetTargetCharacter(struct CAutoPtr_ILifeActor_int_ pActor) {
	typedef fixed_list_node_CAutoPtr_CLife_AITarget_int__ Node;
	TTargetPointer__164_30894 result;
	CLife_AITarget *found = nullptr;
	fixed_list_node_pointers *end = &this->m_targets.m_end;
	fixed_list_node_pointers *it = this->m_targets.m_end.next;
	if (it != end) {
		do {
			CLife_AITarget *cur = ((Node *)it)->value.m_pPointer;
			CAutoPtr_ILifeActor_int_ actor = cur->GetCharacterActor();
			if (actor.m_pPointer == pActor.m_pPointer) {
				found = ((Node *)it)->value.m_pPointer;
			}
			it = it->next;
		} while (it != end && found == nullptr);
	}
	if (found == nullptr) {
		if (hamster__GetCageFreeSlotCount(ECageType_Life_AITarget) == 0) {
			result.m_pPointer = nullptr;
			return result;
		}
		found = (CLife_AITarget *)hamster__CreateObject(EFactoryType_Life_AITarget);
		hamster__GetFactoryName(EFactoryType_Life_AITarget);
		found->SetTarget(pActor);
		ChaseListPushBack<Node>(this->m_targets, found);
	} else {
		found->SetUsed();
	}
	result.m_pPointer = found;
	return result;
}

// 0x1d44f8 CLifeSystem_AIChaseCoordinator::GetAntiTarget
TAntiTargetPointer CLifeSystem_AIChaseCoordinator::GetAntiTarget(struct CAutoPtr_ILifeActor_int_ pActor) {
	typedef fixed_list_node_CAutoPtr_CLife_AIAntiTarget_int__ Node;
	TAntiTargetPointer result;
	CLife_AIAntiTarget *found = nullptr;
	fixed_list_node_pointers *end = &this->m_antiTargets.m_end;
	fixed_list_node_pointers *it = this->m_antiTargets.m_end.next;
	if (it != end) {
		do {
			CLife_AIAntiTarget *cur = ((Node *)it)->value.m_pPointer;
			CAutoPtr_ILifeActor_int_ actor = cur->GetCharacterActor();
			if (actor.m_pPointer == pActor.m_pPointer) {
				found = ((Node *)it)->value.m_pPointer;
			}
			it = it->next;
		} while (it != end && found == nullptr);
	}
	if (found == nullptr) {
		if (hamster__GetCageFreeSlotCount(ECageType_Life_AIAntiTarget) == 0) {
			result.m_pPointer = nullptr;
			return result;
		}
		found = (CLife_AIAntiTarget *)hamster__CreateObject(EFactoryType_Life_AIAntiTarget);
		hamster__GetFactoryName(EFactoryType_Life_AIAntiTarget);
		found->SetTarget(pActor);
		ChaseListPushBack<Node>(this->m_antiTargets, found);
	} else {
		found->SetUsed();
	}
	result.m_pPointer = found;
	return result;
}

// 0x1d4628 CLifeSystem_AIChaseCoordinator::LinkPursuerToTarget
void CLifeSystem_AIChaseCoordinator::LinkPursuerToTarget(TPursuerPointer pursuerObject, TTargetPointer__164_30894 targetObject) {
	AICopCarAIManagerClass *mgr = (AICopCarAIManagerClass *)_7hamster_g_aSingletons[0x2a];
	if (mgr->RegisterChasePursuer(CAutoPtr_AIChasePursuerClass_int_{pursuerObject.m_pPointer->m_pPursuer.m_pPointer}, (AIFelonySystemChaseCarTypeEnum)2)) {
		if (mgr->RegisterChaseTarget(targetObject.m_pPointer->GetAIObject(), (AIFelonySystemChaseCarTypeEnum)2)) {
			mgr->SetVehicleInPursuit(CAutoPtr_AIChasePursuerClass_int_{pursuerObject.m_pPointer->m_pPursuer.m_pPointer}, targetObject.m_pPointer->GetAIObject(), (AIFelonySystemChaseCarTypeEnum)2);
		}
	}
}

// 0x1d46f0 CLifeSystem_AIChaseCoordinator::LinkPursuerToAntiTarget
void CLifeSystem_AIChaseCoordinator::LinkPursuerToAntiTarget(TPursuerPointer &pursuerObject, TAntiTargetPointer &targetObject) {
	AICopCarAIManagerClass *mgr = (AICopCarAIManagerClass *)_7hamster_g_aSingletons[0x2a];
	if (mgr->RegisterChasePursuer(CAutoPtr_AIChasePursuerClass_int_{pursuerObject.m_pPointer->m_pPursuer.m_pPointer}, (AIFelonySystemChaseCarTypeEnum)2)) {
		if (mgr->RegisterChaseAntiTarget(targetObject.m_pPointer->GetAIObject(), (AIFelonySystemChaseCarTypeEnum)2)) {
			AIChasePursuerClass *pursuer = pursuerObject.m_pPointer->m_pPursuer.m_pPointer;
			mgr->SetPursuerAvoidingAntiTarget(CAutoPtr_AIChasePursuerClass_int_{pursuer}, targetObject.m_pPointer->GetAIObject(), (AIFelonySystemChaseCarTypeEnum)2);
		}
	}
}

// 0x1d47d0 CLifeSystem_AIChaseCoordinator::DeletePursuer
void CLifeSystem_AIChaseCoordinator::DeletePursuer(TPursuerPointer &pursuerObject) {
	AICopCarAIManagerClass *mgr = (AICopCarAIManagerClass *)_7hamster_g_aSingletons[0x2a];
	pursuerObject.m_pPointer->SetUnused();
	if (!pursuerObject.m_pPointer->IsUsed()) {
		mgr->RemoveVehicleFromPursuit(CAutoPtr_AIChasePursuerClass_int_{pursuerObject.m_pPointer->m_pPursuer.m_pPointer}, (AIFelonySystemChaseCarTypeEnum)2);
		mgr->UnregisterChasePursuer(CAutoPtr_AIChasePursuerClass_int_{pursuerObject.m_pPointer->m_pPursuer.m_pPointer}, (AIFelonySystemChaseCarTypeEnum)2);
		RemovePursuer(pursuerObject);
	}
}

// 0x1d4870 CLifeSystem_AIChaseCoordinator::DeleteTarget
void CLifeSystem_AIChaseCoordinator::DeleteTarget(TTargetPointer__164_30894 &targetObject) {
	AICopCarAIManagerClass *mgr = (AICopCarAIManagerClass *)_7hamster_g_aSingletons[0x2a];
	targetObject.m_pPointer->SetUnused();
	if (!targetObject.m_pPointer->IsUsed()) {
		mgr->DeleteChaseCoordinator(targetObject.m_pPointer->GetAIObject(), (AIFelonySystemChaseCarTypeEnum)2);
		mgr->UnregisterChaseTarget(targetObject.m_pPointer->GetAIObject(), (AIFelonySystemChaseCarTypeEnum)2);
		RemoveTarget(targetObject);
	}
}

// 0x1d4930 CLifeSystem_AIChaseCoordinator::StartRandomWander
void CLifeSystem_AIChaseCoordinator::StartRandomWander(TPursuerPointer pursuerObject) {
	AICopCarAIManagerClass *mgr = (AICopCarAIManagerClass *)_7hamster_g_aSingletons[0x2a];
	if (mgr->RegisterChasePursuer(CAutoPtr_AIChasePursuerClass_int_{pursuerObject.m_pPointer->m_pPursuer.m_pPointer}, (AIFelonySystemChaseCarTypeEnum)2)) {
		mgr->SetVehicleRandomRouteFinding(CAutoPtr_AIChasePursuerClass_int_{pursuerObject.m_pPointer->m_pPursuer.m_pPointer}, (AIFelonySystemChaseCarTypeEnum)2);
	}
}

// 0x1d49a0 CLifeSystem_AIChaseCoordinator::StopRandomWander
void CLifeSystem_AIChaseCoordinator::StopRandomWander(TPursuerPointer &pursuerObject) {
	AICopCarAIManagerClass *mgr = (AICopCarAIManagerClass *)_7hamster_g_aSingletons[0x2a];
	if (pursuerObject.m_pPointer != nullptr) {
		mgr->RemoveVehicleFromPursuit(CAutoPtr_AIChasePursuerClass_int_{pursuerObject.m_pPointer->m_pPursuer.m_pPointer}, (AIFelonySystemChaseCarTypeEnum)2);
		mgr->UnregisterChasePursuer(CAutoPtr_AIChasePursuerClass_int_{pursuerObject.m_pPointer->m_pPursuer.m_pPointer}, (AIFelonySystemChaseCarTypeEnum)2);
		RemovePursuer(pursuerObject);
	}
}

// 0x1d4a30 CLifeSystem_AIChaseCoordinator::Stop
bool CLifeSystem_AIChaseCoordinator::Stop(struct CAutoPtr_ILifeActor_int_ pActor) {
	typedef fixed_list_node_CAutoPtr_CLife_AIPursuer_int__ Node;
	fixed_list_node_pointers *end = &this->m_pursuers.m_end;
	for (fixed_list_node_pointers *it = this->m_pursuers.m_end.next; it != end; it = it->next) {
		CLife_AIPursuer *cur = ((Node *)it)->value.m_pPointer;
		if (cur->m_characterActor.m_pPointer == pActor.m_pPointer) {
			((AICopCarAIManagerClass *)_7hamster_g_aSingletons[0x2a])->StopChaseAI(CAutoPtr_AIChasePursuerClass_int_{cur->m_pPursuer.m_pPointer}, (AIFelonySystemChaseCarTypeEnum)2);
			return true;
		}
	}
	return false;
}

// 0x1d4aa0 CLifeSystem_AIChaseCoordinator::RemovePursuer
void CLifeSystem_AIChaseCoordinator::RemovePursuer(TPursuerPointer &pursuerObject) {
	typedef fixed_list_node_CAutoPtr_CLife_AIPursuer_int__ Node;
	fixed_list_node_pointers *end = &this->m_pursuers.m_end;
	for (fixed_list_node_pointers *it = this->m_pursuers.m_end.next; it != end; it = it->next) {
		if (((Node *)it)->value.m_pPointer == pursuerObject.m_pPointer) {
			ChaseListErase(this->m_pursuers, it);
			void_hamster__SHamsterDelete d;
			d = void_hamster__SHamsterDelete();
			d(pursuerObject.m_pPointer);
			return;
		}
	}
}

// 0x1d4b30 CLifeSystem_AIChaseCoordinator::RemoveTarget
void CLifeSystem_AIChaseCoordinator::RemoveTarget(TTargetPointer__164_30894 &targetObject) {
	typedef fixed_list_node_CAutoPtr_CLife_AITarget_int__ Node;
	fixed_list_node_pointers *end = &this->m_targets.m_end;
	for (fixed_list_node_pointers *it = this->m_targets.m_end.next; it != end; it = it->next) {
		if (((Node *)it)->value.m_pPointer == targetObject.m_pPointer) {
			ChaseListErase(this->m_targets, it);
			void_hamster__SHamsterDelete d;
			d = void_hamster__SHamsterDelete();
			d((CLife_AITarget *)targetObject.m_pPointer);
			return;
		}
	}
}

// 0x1d4cf8 CLifeSystem_AIChaseCoordinator::UnlinkPursuerFromTarget
void CLifeSystem_AIChaseCoordinator::UnlinkPursuerFromTarget(TPursuerPointer &pursuerObject, TTargetPointer__164_30894 &targetObject) {
	if (pursuerObject.m_pPointer != nullptr) {
		DeletePursuer(pursuerObject);
	}
	if (targetObject.m_pPointer != nullptr) {
		DeleteTarget(targetObject);
	}
}

// 0x1d4d48 CLifeSystem_AIChaseCoordinator::UnlinkPursuerFromAntiTarget
void CLifeSystem_AIChaseCoordinator::UnlinkPursuerFromAntiTarget(TPursuerPointer &pursuerObject, TAntiTargetPointer &targetObject) {
	AICopCarAIManagerClass *mgr = (AICopCarAIManagerClass *)_7hamster_g_aSingletons[0x2a];
	mgr->RemoveVehicleFromPursuit(CAutoPtr_AIChasePursuerClass_int_{pursuerObject.m_pPointer->m_pPursuer.m_pPointer}, (AIFelonySystemChaseCarTypeEnum)2);
	AIChasePursuerClass *pursuer = pursuerObject.m_pPointer->m_pPursuer.m_pPointer;
	CAutoPtr_AIChaseAntiTargetClass_int_ anti = targetObject.m_pPointer->GetAIObject();
	mgr->StopPursuerAvoidingAntiTarget(CAutoPtr_AIChasePursuerClass_int_{pursuer}, anti, (AIFelonySystemChaseCarTypeEnum)2);
}
