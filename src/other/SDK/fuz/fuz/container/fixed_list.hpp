// STATUS: PORTED; untested: 0x395150(PS2 crashes on garbage), 0x3b9138 0x3b9278 0x3b9388 splice (PS2 crashes on garbage pointers; reviewed twice against asm)
// bucket: manual   PS2 file: other/SDK/fuz/fuz/container/fixed_list.hpp
// Bodies: python3 -I tools/agent.py body other/SDK/fuz/fuz/container/fixed_list.hpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "fuz_list_ool.h"

// 0x38cb08 fuz::fixed_list<AICivilianCarClass, 32, ri::fuz_container_failure_policy>::push_front
void fuz__fixed_list_AICivilianCarClass__32__ri__fuz_container_failure_policy_::push_front(struct AICivilianCarClass &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AICivilianCarClass &val;
	// struct fixed_node_AICivilianCarClass_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct AICivilianCarClass &from;
	// struct fixed_node_AICivilianCarClass_fuz__fixed_list_node_pointers_ *to;
	// void *place;
	fuz_ool::push_front_copy(*this, val);
}

// 0x38dce0 fuz::fixed_list<fragment::Grenade, 5, ri::fuz_container_failure_policy>::push_front
void fuz__fixed_list_fragment__Grenade__5__ri__fuz_container_failure_policy_::push_front(struct fragment__Grenade &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fragment__Grenade &val;
	// struct fixed_node_fragment__Grenade_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fragment__Grenade &from;
	// struct fixed_node_fragment__Grenade_fuz__fixed_list_node_pointers_ *to;
	// void *place;
	// struct fragment__Grenade &_ctor_arg;
	fuz_ool::push_front(*this, [&](void *place) {
		fragment__Grenade *to = (fragment__Grenade *)place;
		new (place) fragment__Physical(static_cast<fragment__Physical &>(val));
		to->m_iBoomCounter = val.m_iBoomCounter;
		to->m_smoke_trail = val.m_smoke_trail;
	});
}

// 0x38df08 fuz::fixed_list<fragment::Flash, 20, ri::fuz_container_failure_policy>::push_front
void fuz__fixed_list_fragment__Flash__20__ri__fuz_container_failure_policy_::push_front(struct fragment__Flash &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fragment__Flash &val;
	// struct fixed_node_fragment__Flash_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fragment__Flash &from;
	// struct fixed_node_fragment__Flash_fuz__fixed_list_node_pointers_ *to;
	// void *place;
	fuz_ool::push_front_copy(*this, val);
}

// 0x38e0d8 fuz::fixed_list<fragment::Rocket, 10, ri::fuz_container_failure_policy>::push_front
void fuz__fixed_list_fragment__Rocket__10__ri__fuz_container_failure_policy_::push_front(struct fragment__Rocket &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fragment__Rocket &val;
	// struct fixed_node_fragment__Rocket_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fragment__Rocket &from;
	// struct fixed_node_fragment__Rocket_fuz__fixed_list_node_pointers_ *to;
	// void *place;
	fuz_ool::push_front_copy(*this, val);
}

// 0x38ea90 fuz::fixed_list<AIManagerVirtualVehicleDrawOrderClass, 128, ri::fuz_container_failure_policy>::clear
void fuz__fixed_list_AIManagerVirtualVehicleDrawOrderClass__128__ri__fuz_container_failure_policy_::clear() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t s;
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
	uint32 s = (uint32)m_allocator.m_size; // size_t is 32 bits on the PS2
	while (s = s - 1, s != 0xffffffff) {
		fixed_list_node_pointers *back = m_end.prev;
		fixed_list_node_pointers *prev2 = back->prev;
		back->prev = m_allocator.m_next_free;
		m_allocator.m_next_free = back;
		m_allocator.m_num_freed = (uint32)m_allocator.m_num_freed + 1;
		m_allocator.m_size = (uint32)m_allocator.m_size - 1;
		prev2->next = &m_end;
		m_end.prev = prev2;
	}
}

// 0x38ed80 fuz::fixed_list<AIManagerCharacterClass, 32, ri::fuz_container_failure_policy>::remove
void fuz__fixed_list_AIManagerCharacterClass__32__ri__fuz_container_failure_policy_::remove(struct AIManagerCharacterClass &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AIManagerCharacterClass_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AIManagerCharacterClass_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// struct AIManagerCharacterClass &rhs;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
	using Node = fuz_inline::node_t<std::remove_reference_t<decltype(*this)>>;
	fixed_list_node_pointers *it = m_end.next;
	while (it != &m_end) {
		AIManagerCharacterClass &v = fuz_inline::value<Node>(it);
		bool equal = false;
		if (v.m_characterAutoPtr.m_pPointer == val.m_characterAutoPtr.m_pPointer && v.m_VirtualCharacter.m_eCharacterType == val.m_VirtualCharacter.m_eCharacterType && v.m_AIVehicleAutoPtr.m_pPointer == val.m_AIVehicleAutoPtr.m_pPointer && v.m_goingToGetOut == val.m_goingToGetOut) {
			equal = (v.m_timeToGetOut == val.m_timeToGetOut);
		}
		if (equal) {
			fixed_list_node_pointers *next = it->next;
			fixed_list_node_pointers *prev = it->prev;
			prev->next = next;
			next->prev = prev;
			v.~AIManagerCharacterClass(); // after the unlink, before the node goes on the free list
			it->prev = m_allocator.m_next_free;
			m_allocator.m_next_free = it;
			m_allocator.m_num_freed = (uint32)m_allocator.m_num_freed + 1;
			m_allocator.m_size = (uint32)m_allocator.m_size - 1;
			it = next;
		} else {
			it = it->next;
		}
	}
}

// 0x38f880 fuz::fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass, int>, 5, ri::fuz_container_failure_policy>::remove
void fuz__fixed_list_hamster__CAutoPtr_AIChaseAntiTargetClass__int___5__ri__fuz_container_failure_policy_::remove(struct CAutoPtr_AIChaseAntiTargetClass_int_ &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_AIChaseAntiTargetClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_node_pointers *ptrs;
	// struct CAutoPtr_AIChaseAntiTargetClass_int_ &rhs;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
  fixed_list_node_pointers *prev2;
  fixed_list_node_pointers *next2;
  fixed_list_node_pointers *next3;
  AIChaseAntiTargetClass *pAVar4;
  fixed_list_node_pointers *pfVar5;
  
  pfVar5 = (this->m_end).next;
  if (pfVar5 != &this->m_end) {
    pAVar4 = (AIChaseAntiTargetClass *)pfVar5[1].prev;
    while( true ) {
      if (pAVar4 == val.m_pPointer) {
        prev2 = pfVar5->prev;
        next2 = pfVar5->next;
        next3 = pfVar5->next;
        prev2->next = next2;
        next2->prev = prev2;
        pfVar5->prev = (this->m_allocator).m_next_free;
        (this->m_allocator).m_next_free = pfVar5;
        (this->m_allocator).m_num_freed = (this->m_allocator).m_num_freed + 1;
        (this->m_allocator).m_size = (this->m_allocator).m_size - 1;
        pfVar5 = next3;
      }
      else {
        pfVar5 = pfVar5->next;
      }
      if (pfVar5 == &this->m_end) break;
      pAVar4 = (AIChaseAntiTargetClass *)pfVar5[1].prev;
    }
  }
  return;
}

// 0x38ffe8 fuz::fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass, int>, 6, ri::fuz_container_failure_policy>::remove
void fuz__fixed_list_hamster__CAutoPtr_AIChaseAntiTargetClass__int___6__ri__fuz_container_failure_policy_::remove(struct CAutoPtr_AIChaseAntiTargetClass_int_ &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_AIChaseAntiTargetClass_int__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_node_pointers *ptrs;
	// struct CAutoPtr_AIChaseAntiTargetClass_int_ &rhs;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
  fixed_list_node_pointers *prev2;
  fixed_list_node_pointers *next2;
  fixed_list_node_pointers *next3;
  AIChaseAntiTargetClass *pAVar4;
  fixed_list_node_pointers *pfVar5;
  
  pfVar5 = (this->m_end).next;
  if (pfVar5 != &this->m_end) {
    pAVar4 = (AIChaseAntiTargetClass *)pfVar5[1].prev;
    while( true ) {
      if (pAVar4 == val.m_pPointer) {
        prev2 = pfVar5->prev;
        next2 = pfVar5->next;
        next3 = pfVar5->next;
        prev2->next = next2;
        next2->prev = prev2;
        pfVar5->prev = (this->m_allocator).m_next_free;
        (this->m_allocator).m_next_free = pfVar5;
        (this->m_allocator).m_num_freed = (this->m_allocator).m_num_freed + 1;
        (this->m_allocator).m_size = (this->m_allocator).m_size - 1;
        pfVar5 = next3;
      }
      else {
        pfVar5 = pfVar5->next;
      }
      if (pfVar5 == &this->m_end) break;
      pAVar4 = (AIChaseAntiTargetClass *)pfVar5[1].prev;
    }
  }
  return;
}

// 0x3902a0 fuz::fixed_list<AISearchPathFinderCellMapPortalClass, 16, ri::fuz_container_failure_policy>::push_back
void fuz__fixed_list_AISearchPathFinderCellMapPortalClass__16__ri__fuz_container_failure_policy_::push_back(struct AISearchPathFinderCellMapPortalClass &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AISearchPathFinderCellMapPortalClass &val;
	// struct fixed_node_AISearchPathFinderCellMapPortalClass_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct AISearchPathFinderCellMapPortalClass &from;
	// struct fixed_node_AISearchPathFinderCellMapPortalClass_fuz__fixed_list_node_pointers_ *to;
	// void *place;
	// struct AISearchPathFinderCellMapPortalClass &_ctor_arg;
	fuz_ool::push_back_copy(*this, val);
}

// 0x3903d8 fuz::fixed_list<AICopCarCoordinatorClass::targetLocomotiveDataPacket, 30, ri::fuz_container_failure_policy>::push_back
void fuz__fixed_list_AICopCarCoordinatorClass__targetLocomotiveDataPacket__30__ri__fuz_container_failure_policy_::push_back(struct targetLocomotiveDataPacket &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct targetLocomotiveDataPacket &val;
	// struct fixed_node_AICopCarCoordinatorClass__targetLocomotiveDataPacket_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct targetLocomotiveDataPacket &from;
	// struct fixed_node_AICopCarCoordinatorClass__targetLocomotiveDataPacket_fuz__fixed_list_node_pointers_ *to;
	// void *place;
	fuz_ool::push_back_copy(*this, val);
}

// 0x3905a0 fuz::fixed_list<AISearchPathFinderStateClass, 8, ri::fuz_container_failure_policy>::fixed_list
fuz__fixed_list_AISearchPathFinderStateClass__8__ri__fuz_container_failure_policy_::fuz__fixed_list_AISearchPathFinderStateClass__8__ri__fuz_container_failure_policy_(struct fuz__fixed_list_AISearchPathFinderStateClass__8__ri__fuz_container_failure_policy_ &rhs) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AISearchPathFinderStateClass_8_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AISearchPathFinderStateClass_8_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// struct fixed_list_node_pointers *new_node;
	// struct fixed_list_node_pointers *p;
	auto *rhs__p = &rhs;
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  AISearchPathFinderStateClass *val;
  
  pfVar3 = &this->m_end;
  (this->m_allocator).m_num_freed = 0;
  (this->m_allocator).m_size = 0;
  (this->m_allocator).m_next_free = (fixed_list_node_pointers *)this;
  (this->m_end).next = pfVar3;
  (this->m_end).prev = pfVar3;
  pfVar1 = (rhs__p->m_end).next;
  while (pfVar1 != &rhs__p->m_end) {
    val = (AISearchPathFinderStateClass *)(pfVar1 + 1);
    pfVar1 = pfVar1->next;
    pfVar4 = ((fuz__fixed_node_allocator_AISearchPathFinderStateClass__8__fuz__fixed_list_node_pointers__ri__fuz_container_failure_policy_ *)(&this->m_allocator))->fuz__fixed_node_allocator_AISearchPathFinderStateClass__8__fuz__fixed_list_node_pointers__ri__fuz_container_failure_policy_::allocate(*(val));
    pfVar2 = (this->m_end).prev;
    pfVar4->next = pfVar3;
    pfVar4->prev = pfVar2;
    ((this->m_end).prev)->next = pfVar4;
    (this->m_end).prev = pfVar4;
  }
}

// 0x390748 fuz::fixed_list<AICopCarCoordinatorBehaviourStepClass, 6, ri::fuz_container_failure_policy>::push_back
void fuz__fixed_list_AICopCarCoordinatorBehaviourStepClass__6__ri__fuz_container_failure_policy_::push_back(struct AICopCarCoordinatorBehaviourStepClass &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AICopCarCoordinatorBehaviourStepClass &val;
	// struct fixed_node_AICopCarCoordinatorBehaviourStepClass_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct AICopCarCoordinatorBehaviourStepClass &from;
	// struct fixed_node_AICopCarCoordinatorBehaviourStepClass_fuz__fixed_list_node_pointers_ *to;
	// void *place;
	fuz_ool::push_back_copy(*this, val);
}

// 0x393650 fuz::fixed_list<EWeapons, 5, ri::fuz_container_failure_policy>::remove
void fuz__fixed_list_EWeapons__5__ri__fuz_container_failure_policy_::remove(EWeapons &val) {
	using Node = fuz_inline::node_t<std::remove_reference_t<decltype(*this)>>;
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_EWeapons_5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_node_pointers *ptrs;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
  fixed_list_node_pointers *next2;
  fixed_list_node_pointers *next3;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  
  pfVar4 = (this->m_end).next;
  if (pfVar4 != &this->m_end) {
    while( true ) {
      if (fuz_inline::value<Node>(pfVar4) == val) {   // PS2 compares the 4-byte value (lw 0x8 / lw 0x0)
        pfVar3 = pfVar4->prev;
        next2 = pfVar4->next;
        next3 = pfVar4->next;
        pfVar3->next = next2;
        next2->prev = pfVar3;
        pfVar4->prev = (this->m_allocator).m_next_free;
        (this->m_allocator).m_next_free = pfVar4;
        (this->m_allocator).m_num_freed = (this->m_allocator).m_num_freed + 1;
        (this->m_allocator).m_size = (this->m_allocator).m_size - 1;
        pfVar4 = next3;
      }
      else {
        pfVar4 = pfVar4->next;
      }
      if (pfVar4 == &this->m_end) break;
    }
  }
  return;
}

// 0x394fa0 fuz::fixed_list<pair<hamster::CAutoPtr<ICharacter, int>, AIFelonySystemFelonySuspectClass>, 5, ri::fuz_container_failure_policy>::insert
struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ fuz__fixed_list_pair_hamster__CAutoPtr_ICharacter__int___AIFelonySystemFelonySuspectClass___5__ri__fuz_container_failure_policy_::insert(struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ at, struct pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass_ &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_node_pointers *at_prev;
	// struct pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass_ &val;
	// struct fixed_node_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass_ &from;
	// struct fixed_node_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__fuz__fixed_list_node_pointers_ *to;
	// void *place;
	using Node = fuz_inline::node_t<std::remove_reference_t<decltype(*this)>>;
	fixed_list_node_pointers *l = fuz_ool::take_node(*this, [&](void *place) { new (place) std::remove_reference_t<decltype(fuz_inline::value<Node>(nullptr))>(val); });
	m_allocator.m_size = m_allocator.m_size + 1;
	fixed_list_node_pointers *atPtr = at.debug.ptr;
	fixed_list_node_pointers *atPrev = atPtr->prev;
	l->next = atPtr;
	l->prev = atPrev;
	atPtr->prev = l;
	atPrev->next = l;
	decltype(at) result;
	result.debug.ptr = l;
	return result;
}

// 0x395150 fuz::fixed_list<d4::assets::character::type, 5, ri::fuz_container_failure_policy>::remove
void fuz__fixed_list_d4__assets__character__type__5__ri__fuz_container_failure_policy_::remove(ECharacterType &val) {
	using Node = fuz_inline::node_t<std::remove_reference_t<decltype(*this)>>;
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_d4__assets__character__type_5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_node_pointers *ptrs;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
  fixed_list_node_pointers *next2;
  fixed_list_node_pointers *next3;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  
  pfVar4 = (this->m_end).next;
  if (pfVar4 != &this->m_end) {
    while( true ) {
      if (fuz_inline::value<Node>(pfVar4) == val) {   // PS2 compares the 4-byte value (lw 0x8 / lw 0x0)
        pfVar3 = pfVar4->prev;
        next2 = pfVar4->next;
        next3 = pfVar4->next;
        pfVar3->next = next2;
        next2->prev = pfVar3;
        pfVar4->prev = (this->m_allocator).m_next_free;
        (this->m_allocator).m_next_free = pfVar4;
        (this->m_allocator).m_num_freed = (this->m_allocator).m_num_freed + 1;
        (this->m_allocator).m_size = (this->m_allocator).m_size - 1;
        pfVar4 = next3;
      }
      else {
        pfVar4 = pfVar4->next;
      }
      if (pfVar4 == &this->m_end) break;
    }
  }
  return;
}

// 0x3951c8 fuz::fixed_list<int, 5, ri::fuz_container_failure_policy>::remove
void fuz__fixed_list_int__5__ri__fuz_container_failure_policy_::remove(int32 &val) {
	using Node = fuz_inline::node_t<std::remove_reference_t<decltype(*this)>>;
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_int_5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_node_pointers *ptrs;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
  fixed_list_node_pointers *next2;
  fixed_list_node_pointers *next3;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  
  pfVar4 = (this->m_end).next;
  if (pfVar4 != &this->m_end) {
    while( true ) {
      if (fuz_inline::value<Node>(pfVar4) == val) {   // PS2 compares the 4-byte value (lw 0x8 / lw 0x0)
        pfVar3 = pfVar4->prev;
        next2 = pfVar4->next;
        next3 = pfVar4->next;
        pfVar3->next = next2;
        next2->prev = pfVar3;
        pfVar4->prev = (this->m_allocator).m_next_free;
        (this->m_allocator).m_next_free = pfVar4;
        (this->m_allocator).m_num_freed = (this->m_allocator).m_num_freed + 1;
        (this->m_allocator).m_size = (this->m_allocator).m_size - 1;
        pfVar4 = next3;
      }
      else {
        pfVar4 = pfVar4->next;
      }
      if (pfVar4 == &this->m_end) break;
    }
  }
  return;
}

// 0x395240 fuz::fixed_list<tVehicleModelUID, 5, ri::fuz_container_failure_policy>::remove
void fuz__fixed_list_tVehicleModelUID__5__ri__fuz_container_failure_policy_::remove(tVehicleModelUID &val) {
	using Node = fuz_inline::node_t<std::remove_reference_t<decltype(*this)>>;
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_tVehicleModelUID_5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_node_pointers *ptrs;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
  fixed_list_node_pointers *next2;
  fixed_list_node_pointers *next3;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  
  pfVar4 = (this->m_end).next;
  if (pfVar4 != &this->m_end) {
    while( true ) {
      if (fuz_inline::value<Node>(pfVar4) == val) {   // PS2 compares the 4-byte value (lw 0x8 / lw 0x0)
        pfVar3 = pfVar4->prev;
        next2 = pfVar4->next;
        next3 = pfVar4->next;
        pfVar3->next = next2;
        next2->prev = pfVar3;
        pfVar4->prev = (this->m_allocator).m_next_free;
        (this->m_allocator).m_next_free = pfVar4;
        (this->m_allocator).m_num_freed = (this->m_allocator).m_num_freed + 1;
        (this->m_allocator).m_size = (this->m_allocator).m_size - 1;
        pfVar4 = next3;
      }
      else {
        pfVar4 = pfVar4->next;
      }
      if (pfVar4 == &this->m_end) break;
    }
  }
  return;
}

// 0x395820 fuz::fixed_list<hamster::CAutoPtr<IVirtualVehicle, int>, 10, ri::fuz_container_failure_policy>::remove
void fuz__fixed_list_hamster__CAutoPtr_IVirtualVehicle__int___10__ri__fuz_container_failure_policy_::remove(struct CAutoPtr_IVirtualVehicle_int_ &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_IVirtualVehicle_int__10_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_node_pointers *ptrs;
	// struct CAutoPtr_IVirtualVehicle_int_ &rhs;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
  fixed_list_node_pointers *next2;
  fixed_list_node_pointers *next3;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  
  pfVar4 = (this->m_end).next;
  if (pfVar4 != &this->m_end) {
    pfVar3 = pfVar4[1].prev;
    while( true ) {
      if (pfVar3 == (fixed_list_node_pointers *)val.m_pPointer) {
        pfVar3 = pfVar4->prev;
        next2 = pfVar4->next;
        next3 = pfVar4->next;
        pfVar3->next = next2;
        next2->prev = pfVar3;
        pfVar4->prev = (this->m_allocator).m_next_free;
        (this->m_allocator).m_next_free = pfVar4;
        (this->m_allocator).m_num_freed = (this->m_allocator).m_num_freed + 1;
        (this->m_allocator).m_size = (this->m_allocator).m_size - 1;
        pfVar4 = next3;
      }
      else {
        pfVar4 = pfVar4->next;
      }
      if (pfVar4 == &this->m_end) break;
      pfVar3 = pfVar4[1].prev;
    }
  }
  return;
}

// 0x395898 fuz::fixed_list<hamster::CAutoPtr<AIHelicopterClass, int>, 1, ri::fuz_container_failure_policy>::remove
void fuz__fixed_list_hamster__CAutoPtr_AIHelicopterClass__int___1__ri__fuz_container_failure_policy_::remove(struct CAutoPtr_AIHelicopterClass_int_ &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_AIHelicopterClass_int__1_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_node_pointers *ptrs;
	// struct CAutoPtr_AIHelicopterClass_int_ &rhs;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
  fixed_list_node_pointers *prev2;
  fixed_list_node_pointers *next2;
  fixed_list_node_pointers *next3;
  AIHelicopterClass *pAVar4;
  fixed_list_node_pointers *pfVar5;
  
  pfVar5 = (this->m_end).next;
  if (pfVar5 != &this->m_end) {
    pAVar4 = (AIHelicopterClass *)pfVar5[1].prev;
    while( true ) {
      if (pAVar4 == val.m_pPointer) {
        prev2 = pfVar5->prev;
        next2 = pfVar5->next;
        next3 = pfVar5->next;
        prev2->next = next2;
        next2->prev = prev2;
        pfVar5->prev = (this->m_allocator).m_next_free;
        (this->m_allocator).m_next_free = pfVar5;
        (this->m_allocator).m_num_freed = (this->m_allocator).m_num_freed + 1;
        (this->m_allocator).m_size = (this->m_allocator).m_size - 1;
        pfVar5 = next3;
      }
      else {
        pfVar5 = pfVar5->next;
      }
      if (pfVar5 == &this->m_end) break;
      pAVar4 = (AIHelicopterClass *)pfVar5[1].prev;
    }
  }
  return;
}

// 0x395910 fuz::fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolCharacterClass, int>, 10, ri::fuz_container_failure_policy>::remove
void fuz__fixed_list_hamster__CAutoPtr_AIFelonySystemPatrolCharacterClass__int___10__ri__fuz_container_failure_policy_::remove(struct CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_AIFelonySystemPatrolCharacterClass_int__10_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_node_pointers *ptrs;
	// struct CAutoPtr_AIFelonySystemPatrolCharacterClass_int_ &rhs;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
  fixed_list_node_pointers *prev2;
  fixed_list_node_pointers *next2;
  fixed_list_node_pointers *next3;
  AIFelonySystemPatrolCharacterClass *pAVar4;
  fixed_list_node_pointers *pfVar5;
  
  pfVar5 = (this->m_end).next;
  if (pfVar5 != &this->m_end) {
    pAVar4 = (AIFelonySystemPatrolCharacterClass *)pfVar5[1].prev;
    while( true ) {
      if (pAVar4 == val.m_pPointer) {
        prev2 = pfVar5->prev;
        next2 = pfVar5->next;
        next3 = pfVar5->next;
        prev2->next = next2;
        next2->prev = prev2;
        pfVar5->prev = (this->m_allocator).m_next_free;
        (this->m_allocator).m_next_free = pfVar5;
        (this->m_allocator).m_num_freed = (this->m_allocator).m_num_freed + 1;
        (this->m_allocator).m_size = (this->m_allocator).m_size - 1;
        pfVar5 = next3;
      }
      else {
        pfVar5 = pfVar5->next;
      }
      if (pfVar5 == &this->m_end) break;
      pAVar4 = (AIFelonySystemPatrolCharacterClass *)pfVar5[1].prev;
    }
  }
  return;
}

// 0x395988 fuz::fixed_list<hamster::CAutoPtr<AIFelonySystemPatrolVehicleClass, int>, 5, ri::fuz_container_failure_policy>::remove
void fuz__fixed_list_hamster__CAutoPtr_AIFelonySystemPatrolVehicleClass__int___5__ri__fuz_container_failure_policy_::remove(struct CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_AIFelonySystemPatrolVehicleClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_node_pointers *ptrs;
	// struct CAutoPtr_AIFelonySystemPatrolVehicleClass_int_ &rhs;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
  fixed_list_node_pointers *prev2;
  fixed_list_node_pointers *next2;
  fixed_list_node_pointers *next3;
  AIFelonySystemPatrolVehicleClass *pAVar4;
  fixed_list_node_pointers *pfVar5;
  
  pfVar5 = (this->m_end).next;
  if (pfVar5 != &this->m_end) {
    pAVar4 = (AIFelonySystemPatrolVehicleClass *)pfVar5[1].prev;
    while( true ) {
      if (pAVar4 == val.m_pPointer) {
        prev2 = pfVar5->prev;
        next2 = pfVar5->next;
        next3 = pfVar5->next;
        prev2->next = next2;
        next2->prev = prev2;
        pfVar5->prev = (this->m_allocator).m_next_free;
        (this->m_allocator).m_next_free = pfVar5;
        (this->m_allocator).m_num_freed = (this->m_allocator).m_num_freed + 1;
        (this->m_allocator).m_size = (this->m_allocator).m_size - 1;
        pfVar5 = next3;
      }
      else {
        pfVar5 = pfVar5->next;
      }
      if (pfVar5 == &this->m_end) break;
      pAVar4 = (AIFelonySystemPatrolVehicleClass *)pfVar5[1].prev;
    }
  }
  return;
}

// 0x396218 fuz::fixed_list<AI::Cop::Felon::Anonymous::Class, 4, ri::fuz_container_failure_policy>::push_front
void fuz__fixed_list_AI__Cop__Felon__Anonymous__Class__4__ri__fuz_container_failure_policy_::push_front(struct AI__Cop__Felon__Anonymous__Class &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AI__Cop__Felon__Anonymous__Class &val;
	// struct fixed_node_AI__Cop__Felon__Anonymous__Class_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct AI__Cop__Felon__Anonymous__Class &from;
	// struct fixed_node_AI__Cop__Felon__Anonymous__Class_fuz__fixed_list_node_pointers_ *to;
	// void *place;
	// struct AI__Cop__Felon__Anonymous__Class &_ctor_arg;
	fuz_ool::push_front_copy(*this, val);
}

// 0x3962c8 void fuz::fixed_list<AI::Cop::Felon::Anonymous::Class, 4, ri::fuz_container_failure_policy>::remove_if<bool (*)>
void fuz__fixed_list_AI__Cop__Felon__Anonymous__Class__4__ri__fuz_container_failure_policy_::remove_if(bool (*pred)(struct AI__Cop__Felon__Anonymous__Class &)) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Cop__Felon__Anonymous__Class_4_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Cop__Felon__Anonymous__Class_4_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// struct fixed_list_node_pointers *ptrs;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
	fuz_ool::remove_if(*this, [&](AI__Cop__Felon__Anonymous__Class &v) { return ((bool (*)(AI__Cop__Felon__Anonymous__Class &))pred)(v) != 0; });
}

// 0x3963c8 fuz::fixed_list<AI::Cop::Character::Class *, 8, ri::fuz_container_failure_policy>::fixed_list
fuz__fixed_list_AI__Cop__Character__Class____8__ri__fuz_container_failure_policy_::fuz__fixed_list_AI__Cop__Character__Class____8__ri__fuz_container_failure_policy_(struct fuz__fixed_list_AI__Cop__Character__Class____8__ri__fuz_container_failure_policy_ &rhs) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_const_AI__Cop__Character__Class___8_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_node_const_AI__Cop__Character__Class___fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_node_const_AI__Cop__Character__Class___fuz__fixed_list_node_pointers_ *to;
	// void *place;
  fixed_list_node_pointers *next2;
  fixed_list_node_pointers *pfVar2;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *end;
  
  end = &this->m_end;
  (this->m_allocator).m_num_freed = 0;
  (this->m_allocator).m_size = 0;
  (this->m_allocator).m_next_free = (fixed_list_node_pointers *)this;
  (this->m_end).next = end;
  (this->m_end).prev = end;
  pfVar3 = (rhs.m_end).next;
  while (pfVar3 != &rhs.m_end) {
    next2 = pfVar3->next;
    pfVar2 = (this->m_allocator).m_next_free;
    if ((this->m_allocator).m_num_freed == 0) {
      pfVar2[1].prev = pfVar3[1].prev;
      (this->m_allocator).m_next_free = (fixed_list_node_pointers *)&pfVar2[1].next;
    }
    else {
      pfVar2[1].prev = pfVar3[1].prev;
      (this->m_allocator).m_next_free = pfVar2->prev;
      (this->m_allocator).m_num_freed = (this->m_allocator).m_num_freed - 1;
    }
    pfVar3 = (this->m_end).prev;
    (this->m_allocator).m_size = (this->m_allocator).m_size + 1;
    pfVar2->prev = pfVar3;
    pfVar2->next = end;
    ((this->m_end).prev)->next = pfVar2;
    (this->m_end).prev = pfVar2;
    pfVar3 = next2;
  }
}

// 0x396478 fuz::fixed_list<AI::Cop::Felon::Suspect::CharacterData::Class, 10, ri::fuz_container_failure_policy>::push_back
void fuz__fixed_list_AI__Cop__Felon__Suspect__CharacterData__Class__10__ri__fuz_container_failure_policy_::push_back(struct AI__Cop__Felon__Suspect__CharacterData__Class &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AI__Cop__Felon__Suspect__CharacterData__Class &val;
	// struct fixed_node_AI__Cop__Felon__Suspect__CharacterData__Class_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct AI__Cop__Felon__Suspect__CharacterData__Class &from;
	// struct fixed_node_AI__Cop__Felon__Suspect__CharacterData__Class_fuz__fixed_list_node_pointers_ *to;
	// void *place;
	fuz_ool::push_back_copy(*this, val);
}

// 0x396508 fuz::fixed_list<AI::Cop::Character::Class *, 8, ri::fuz_container_failure_policy>::remove
void fuz__fixed_list_AI__Cop__Character__Class____8__ri__fuz_container_failure_policy_::remove(struct AI__Cop__Character__Class *&val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_const_AI__Cop__Character__Class___8_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_node_pointers *ptrs;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
  fixed_list_node_pointers *prev2;
  fixed_list_node_pointers *next2;
  fixed_list_node_pointers *next3;
  AI__Cop__Character__Class *pCVar4;
  fixed_list_node_pointers *pfVar5;
  
  pfVar5 = (this->m_end).next;
  if (pfVar5 != &this->m_end) {
    pCVar4 = (AI__Cop__Character__Class *)pfVar5[1].prev;
    while( true ) {
      if (pCVar4 == val) {
        prev2 = pfVar5->prev;
        next2 = pfVar5->next;
        next3 = pfVar5->next;
        prev2->next = next2;
        next2->prev = prev2;
        pfVar5->prev = (this->m_allocator).m_next_free;
        (this->m_allocator).m_next_free = pfVar5;
        (this->m_allocator).m_num_freed = (this->m_allocator).m_num_freed + 1;
        (this->m_allocator).m_size = (this->m_allocator).m_size - 1;
        pfVar5 = next3;
      }
      else {
        pfVar5 = pfVar5->next;
      }
      if (pfVar5 == &this->m_end) break;
      pCVar4 = (AI__Cop__Character__Class *)pfVar5[1].prev;
    }
  }
  return;
}

// 0x396580 void fuz::fixed_list<AI::Cop::Felon::Suspect::CharacterData::Class, 10, ri::fuz_container_failure_policy>::remove_if<AI::Cop::Felon::Suspect::SameCharacterClass>
void fuz__fixed_list_AI__Cop__Felon__Suspect__CharacterData__Class__10__ri__fuz_container_failure_policy_::remove_if(struct SameCharacterClass pred) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Cop__Felon__Suspect__CharacterData__Class_10_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_node_pointers *ptrs;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
	fuz_ool::remove_if(*this, [&](AI__Cop__Felon__Suspect__CharacterData__Class &v) { return pred.m_characterPtr == v.m_characterPtr; });
}

// 0x396cc0 fuz::fixed_list<PedestrianAction, 8, ri::fuz_container_failure_policy>::push_front
void fuz__fixed_list_PedestrianAction__8__ri__fuz_container_failure_policy_::push_front(struct PedestrianAction &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct PedestrianAction &val;
	// struct fixed_node_PedestrianAction_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct PedestrianAction &from;
	// struct fixed_node_PedestrianAction_fuz__fixed_list_node_pointers_ *to;
	// void *place;
	fuz_ool::push_front_copy(*this, val);
}

// 0x396d58 fuz::fixed_list<PedestrianAction, 8, ri::fuz_container_failure_policy>::push_back
void fuz__fixed_list_PedestrianAction__8__ri__fuz_container_failure_policy_::push_back(struct PedestrianAction &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct PedestrianAction &val;
	// struct fixed_node_PedestrianAction_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct PedestrianAction &from;
	// struct fixed_node_PedestrianAction_fuz__fixed_list_node_pointers_ *to;
	// void *place;
	fuz_ool::push_back_copy(*this, val);
}

// 0x397990 fuz::fixed_list<attractor::Store<SAttractorCollectable, 200>::Element, 200, ri::fuz_container_failure_policy>::push_front
void fuz__fixed_list_attractor__Store_SAttractorCollectable__200___Element__200__ri__fuz_container_failure_policy_::push_front(struct Element__79_12791 &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct Element__79_12791 &val;
	// struct fixed_node_attractor__Store_SAttractorCollectable_200___Element_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct Element__79_12791 &from;
	// struct fixed_node_attractor__Store_SAttractorCollectable_200___Element_fuz__fixed_list_node_pointers_ *to;
	// void *place;
	fuz_ool::push_front_copy(*this, val);
}

// 0x39f530 fuz::fixed_list<hamster::CAutoPtr<IWatchPhysicsObject, int>, 5, ri::fuz_container_failure_policy>::remove
void fuz__fixed_list_hamster__CAutoPtr_IWatchPhysicsObject__int___5__ri__fuz_container_failure_policy_::remove(struct CAutoPtr_IWatchPhysicsObject_int_ &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_const_hamster__CAutoPtr_IWatchPhysicsObject_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_node_pointers *ptrs;
	// struct CAutoPtr_IWatchPhysicsObject_int_ &rhs;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
  fixed_list_node_pointers *next2;
  fixed_list_node_pointers *next3;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  
  pfVar4 = (this->m_end).next;
  if (pfVar4 != &this->m_end) {
    pfVar3 = pfVar4[1].prev;
    while( true ) {
      if (pfVar3 == (fixed_list_node_pointers *)val.m_pPointer) {
        pfVar3 = pfVar4->prev;
        next2 = pfVar4->next;
        next3 = pfVar4->next;
        pfVar3->next = next2;
        next2->prev = pfVar3;
        pfVar4->prev = (this->m_allocator).m_next_free;
        (this->m_allocator).m_next_free = pfVar4;
        (this->m_allocator).m_num_freed = (this->m_allocator).m_num_freed + 1;
        (this->m_allocator).m_size = (this->m_allocator).m_size - 1;
        pfVar4 = next3;
      }
      else {
        pfVar4 = pfVar4->next;
      }
      if (pfVar4 == &this->m_end) break;
      pfVar3 = pfVar4[1].prev;
    }
  }
  return;
}

// 0x39f628 fuz::fixed_list<mission_dependencies::SObject, 8, ri::fuz_container_failure_policy>::fixed_list
fuz__fixed_list_mission_dependencies__SObject__8__ri__fuz_container_failure_policy_::fuz__fixed_list_mission_dependencies__SObject__8__ri__fuz_container_failure_policy_(struct fuz__fixed_list_mission_dependencies__SObject__8__ri__fuz_container_failure_policy_ &rhs) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_mission_dependencies__SObject_8_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_node_pointers *ptrs;
	// struct fixed_node_mission_dependencies__SObject_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_node_mission_dependencies__SObject_fuz__fixed_list_node_pointers_ *to;
	// void *place;
  fixed_list_node_pointers *next2;
  fixed_list_node_pointers *pfVar2;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *end;
  
  end = &this->m_end;
  (this->m_allocator).m_num_freed = 0;
  (this->m_allocator).m_size = 0;
  (this->m_allocator).m_next_free = (fixed_list_node_pointers *)this;
  (this->m_end).next = end;
  (this->m_end).prev = end;
  pfVar3 = (rhs.m_end).next;
  while (pfVar3 != &rhs.m_end) {
    next2 = pfVar3->next;
    pfVar2 = (this->m_allocator).m_next_free;
    if ((this->m_allocator).m_num_freed == 0) {
      pfVar2[1] = pfVar3[1];
      (this->m_allocator).m_next_free = pfVar2 + 2;
    }
    else {
      pfVar2[1] = pfVar3[1];
      (this->m_allocator).m_next_free = pfVar2->prev;
      (this->m_allocator).m_num_freed = (this->m_allocator).m_num_freed - 1;
    }
    pfVar3 = (this->m_end).prev;
    (this->m_allocator).m_size = (this->m_allocator).m_size + 1;
    pfVar2->prev = pfVar3;
    pfVar2->next = end;
    ((this->m_end).prev)->next = pfVar2;
    (this->m_end).prev = pfVar2;
    pfVar3 = next2;
  }
}

// 0x3a1458 fuz::fixed_list<hamster::CAutoPtr<Life::Actor::Character::PositionCallBackClass, int>, 5, ri::fuz_container_failure_policy>::remove
void fuz__fixed_list_hamster__CAutoPtr_Life__Actor__Character__PositionCallBackClass__int___5__ri__fuz_container_failure_policy_::remove(struct CAutoPtr_const_Life__Actor__Character__PositionCallBackClass_int_ &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_const_Life__Actor__Character__PositionCallBackClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_node_pointers *ptrs;
	// struct CAutoPtr_const_Life__Actor__Character__PositionCallBackClass_int_ &rhs;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
  fixed_list_node_pointers *next2;
  fixed_list_node_pointers *next3;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  
  pfVar4 = (this->m_end).next;
  if (pfVar4 != &this->m_end) {
    pfVar3 = pfVar4[1].prev;
    while( true ) {
      if (pfVar3 == (fixed_list_node_pointers *)val.m_pPointer) {
        pfVar3 = pfVar4->prev;
        next2 = pfVar4->next;
        next3 = pfVar4->next;
        pfVar3->next = next2;
        next2->prev = pfVar3;
        pfVar4->prev = (this->m_allocator).m_next_free;
        (this->m_allocator).m_next_free = pfVar4;
        (this->m_allocator).m_num_freed = (this->m_allocator).m_num_freed + 1;
        (this->m_allocator).m_size = (this->m_allocator).m_size - 1;
        pfVar4 = next3;
      }
      else {
        pfVar4 = pfVar4->next;
      }
      if (pfVar4 == &this->m_end) break;
      pfVar3 = pfVar4[1].prev;
    }
  }
  return;
}

// 0x3a14d0 fuz::fixed_list<hamster::CAutoPtr<Life::Actor::Character::PositionChangePerGameStepCallBackClass, int>, 5, ri::fuz_container_failure_policy>::remove
void fuz__fixed_list_hamster__CAutoPtr_Life__Actor__Character__PositionChangePerGameStepCallBackClass__int___5__ri__fuz_container_failure_policy_::remove(struct CAutoPtr_const_Life__Actor__Character__PositionChangePerGameStepCallBackClass_int_ &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_const_Life__Actor__Character__PositionChangePerGameStepCallBackClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_node_pointers *ptrs;
	// struct CAutoPtr_const_Life__Actor__Character__PositionChangePerGameStepCallBackClass_int_ &rhs;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
  fixed_list_node_pointers *next2;
  fixed_list_node_pointers *next3;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  
  pfVar4 = (this->m_end).next;
  if (pfVar4 != &this->m_end) {
    pfVar3 = pfVar4[1].prev;
    while( true ) {
      if (pfVar3 == (fixed_list_node_pointers *)val.m_pPointer) {
        pfVar3 = pfVar4->prev;
        next2 = pfVar4->next;
        next3 = pfVar4->next;
        pfVar3->next = next2;
        next2->prev = pfVar3;
        pfVar4->prev = (this->m_allocator).m_next_free;
        (this->m_allocator).m_next_free = pfVar4;
        (this->m_allocator).m_num_freed = (this->m_allocator).m_num_freed + 1;
        (this->m_allocator).m_size = (this->m_allocator).m_size - 1;
        pfVar4 = next3;
      }
      else {
        pfVar4 = pfVar4->next;
      }
      if (pfVar4 == &this->m_end) break;
      pfVar3 = pfVar4[1].prev;
    }
  }
  return;
}

// 0x3a1548 fuz::fixed_list<hamster::CAutoPtr<Life::Actor::Character::ConstrainPositionChangeCallBackClass, int>, 5, ri::fuz_container_failure_policy>::remove
void fuz__fixed_list_hamster__CAutoPtr_Life__Actor__Character__ConstrainPositionChangeCallBackClass__int___5__ri__fuz_container_failure_policy_::remove(struct CAutoPtr_const_Life__Actor__Character__ConstrainPositionChangeCallBackClass_int_ &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_const_Life__Actor__Character__ConstrainPositionChangeCallBackClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_node_pointers *ptrs;
	// struct CAutoPtr_const_Life__Actor__Character__ConstrainPositionChangeCallBackClass_int_ &rhs;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
  fixed_list_node_pointers *next2;
  fixed_list_node_pointers *next3;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  
  pfVar4 = (this->m_end).next;
  if (pfVar4 != &this->m_end) {
    pfVar3 = pfVar4[1].prev;
    while( true ) {
      if (pfVar3 == (fixed_list_node_pointers *)val.m_pPointer) {
        pfVar3 = pfVar4->prev;
        next2 = pfVar4->next;
        next3 = pfVar4->next;
        pfVar3->next = next2;
        next2->prev = pfVar3;
        pfVar4->prev = (this->m_allocator).m_next_free;
        (this->m_allocator).m_next_free = pfVar4;
        (this->m_allocator).m_num_freed = (this->m_allocator).m_num_freed + 1;
        (this->m_allocator).m_size = (this->m_allocator).m_size - 1;
        pfVar4 = next3;
      }
      else {
        pfVar4 = pfVar4->next;
      }
      if (pfVar4 == &this->m_end) break;
      pfVar3 = pfVar4[1].prev;
    }
  }
  return;
}

// 0x3a15c0 fuz::fixed_list<hamster::CAutoPtr<Life::Actor::Character::PhysicsObjectTypesCallBackClass, int>, 5, ri::fuz_container_failure_policy>::remove
void fuz__fixed_list_hamster__CAutoPtr_Life__Actor__Character__PhysicsObjectTypesCallBackClass__int___5__ri__fuz_container_failure_policy_::remove(struct CAutoPtr_const_Life__Actor__Character__PhysicsObjectTypesCallBackClass_int_ &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_const_Life__Actor__Character__PhysicsObjectTypesCallBackClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_node_pointers *ptrs;
	// struct CAutoPtr_const_Life__Actor__Character__PhysicsObjectTypesCallBackClass_int_ &rhs;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
  fixed_list_node_pointers *next2;
  fixed_list_node_pointers *next3;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  
  pfVar4 = (this->m_end).next;
  if (pfVar4 != &this->m_end) {
    pfVar3 = pfVar4[1].prev;
    while( true ) {
      if (pfVar3 == (fixed_list_node_pointers *)val.m_pPointer) {
        pfVar3 = pfVar4->prev;
        next2 = pfVar4->next;
        next3 = pfVar4->next;
        pfVar3->next = next2;
        next2->prev = pfVar3;
        pfVar4->prev = (this->m_allocator).m_next_free;
        (this->m_allocator).m_next_free = pfVar4;
        (this->m_allocator).m_num_freed = (this->m_allocator).m_num_freed + 1;
        (this->m_allocator).m_size = (this->m_allocator).m_size - 1;
        pfVar4 = next3;
      }
      else {
        pfVar4 = pfVar4->next;
      }
      if (pfVar4 == &this->m_end) break;
      pfVar3 = pfVar4[1].prev;
    }
  }
  return;
}

// 0x3a1638 fuz::fixed_list<hamster::CAutoPtr<Life::Actor::Character::HeadingCallBackClass, int>, 5, ri::fuz_container_failure_policy>::remove
void fuz__fixed_list_hamster__CAutoPtr_Life__Actor__Character__HeadingCallBackClass__int___5__ri__fuz_container_failure_policy_::remove(struct CAutoPtr_const_Life__Actor__Character__HeadingCallBackClass_int_ &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_const_Life__Actor__Character__HeadingCallBackClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_node_pointers *ptrs;
	// struct CAutoPtr_const_Life__Actor__Character__HeadingCallBackClass_int_ &rhs;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
  fixed_list_node_pointers *next2;
  fixed_list_node_pointers *next3;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  
  pfVar4 = (this->m_end).next;
  if (pfVar4 != &this->m_end) {
    pfVar3 = pfVar4[1].prev;
    while( true ) {
      if (pfVar3 == (fixed_list_node_pointers *)val.m_pPointer) {
        pfVar3 = pfVar4->prev;
        next2 = pfVar4->next;
        next3 = pfVar4->next;
        pfVar3->next = next2;
        next2->prev = pfVar3;
        pfVar4->prev = (this->m_allocator).m_next_free;
        (this->m_allocator).m_next_free = pfVar4;
        (this->m_allocator).m_num_freed = (this->m_allocator).m_num_freed + 1;
        (this->m_allocator).m_size = (this->m_allocator).m_size - 1;
        pfVar4 = next3;
      }
      else {
        pfVar4 = pfVar4->next;
      }
      if (pfVar4 == &this->m_end) break;
      pfVar3 = pfVar4[1].prev;
    }
  }
  return;
}

// 0x3a16b0 fuz::fixed_list<hamster::CAutoPtr<Life::Actor::Character::HeadingChangePerGameStepCallBackClass, int>, 5, ri::fuz_container_failure_policy>::remove
void fuz__fixed_list_hamster__CAutoPtr_Life__Actor__Character__HeadingChangePerGameStepCallBackClass__int___5__ri__fuz_container_failure_policy_::remove(struct CAutoPtr_const_Life__Actor__Character__HeadingChangePerGameStepCallBackClass_int_ &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_const_Life__Actor__Character__HeadingChangePerGameStepCallBackClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_node_pointers *ptrs;
	// struct CAutoPtr_const_Life__Actor__Character__HeadingChangePerGameStepCallBackClass_int_ &rhs;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
  fixed_list_node_pointers *next2;
  fixed_list_node_pointers *next3;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  
  pfVar4 = (this->m_end).next;
  if (pfVar4 != &this->m_end) {
    pfVar3 = pfVar4[1].prev;
    while( true ) {
      if (pfVar3 == (fixed_list_node_pointers *)val.m_pPointer) {
        pfVar3 = pfVar4->prev;
        next2 = pfVar4->next;
        next3 = pfVar4->next;
        pfVar3->next = next2;
        next2->prev = pfVar3;
        pfVar4->prev = (this->m_allocator).m_next_free;
        (this->m_allocator).m_next_free = pfVar4;
        (this->m_allocator).m_num_freed = (this->m_allocator).m_num_freed + 1;
        (this->m_allocator).m_size = (this->m_allocator).m_size - 1;
        pfVar4 = next3;
      }
      else {
        pfVar4 = pfVar4->next;
      }
      if (pfVar4 == &this->m_end) break;
      pfVar3 = pfVar4[1].prev;
    }
  }
  return;
}

// 0x3a1728 fuz::fixed_list<hamster::CAutoPtr<Life::Actor::Character::CrouchCallBackClass, int>, 5, ri::fuz_container_failure_policy>::remove
void fuz__fixed_list_hamster__CAutoPtr_Life__Actor__Character__CrouchCallBackClass__int___5__ri__fuz_container_failure_policy_::remove(struct CAutoPtr_const_Life__Actor__Character__CrouchCallBackClass_int_ &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_const_Life__Actor__Character__CrouchCallBackClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_node_pointers *ptrs;
	// struct CAutoPtr_const_Life__Actor__Character__CrouchCallBackClass_int_ &rhs;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
  fixed_list_node_pointers *next2;
  fixed_list_node_pointers *next3;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  
  pfVar4 = (this->m_end).next;
  if (pfVar4 != &this->m_end) {
    pfVar3 = pfVar4[1].prev;
    while( true ) {
      if (pfVar3 == (fixed_list_node_pointers *)val.m_pPointer) {
        pfVar3 = pfVar4->prev;
        next2 = pfVar4->next;
        next3 = pfVar4->next;
        pfVar3->next = next2;
        next2->prev = pfVar3;
        pfVar4->prev = (this->m_allocator).m_next_free;
        (this->m_allocator).m_next_free = pfVar4;
        (this->m_allocator).m_num_freed = (this->m_allocator).m_num_freed + 1;
        (this->m_allocator).m_size = (this->m_allocator).m_size - 1;
        pfVar4 = next3;
      }
      else {
        pfVar4 = pfVar4->next;
      }
      if (pfVar4 == &this->m_end) break;
      pfVar3 = pfVar4[1].prev;
    }
  }
  return;
}

// 0x3a17a0 fuz::fixed_list<hamster::CAutoPtr<Life::Actor::Character::StrafeAndWeaponDrawnCallBackClass, int>, 5, ri::fuz_container_failure_policy>::remove
void fuz__fixed_list_hamster__CAutoPtr_Life__Actor__Character__StrafeAndWeaponDrawnCallBackClass__int___5__ri__fuz_container_failure_policy_::remove(struct CAutoPtr_const_Life__Actor__Character__StrafeAndWeaponDrawnCallBackClass_int_ &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_const_Life__Actor__Character__StrafeAndWeaponDrawnCallBackClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_node_pointers *ptrs;
	// struct CAutoPtr_const_Life__Actor__Character__StrafeAndWeaponDrawnCallBackClass_int_ &rhs;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
  fixed_list_node_pointers *next2;
  fixed_list_node_pointers *next3;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  
  pfVar4 = (this->m_end).next;
  if (pfVar4 != &this->m_end) {
    pfVar3 = pfVar4[1].prev;
    while( true ) {
      if (pfVar3 == (fixed_list_node_pointers *)val.m_pPointer) {
        pfVar3 = pfVar4->prev;
        next2 = pfVar4->next;
        next3 = pfVar4->next;
        pfVar3->next = next2;
        next2->prev = pfVar3;
        pfVar4->prev = (this->m_allocator).m_next_free;
        (this->m_allocator).m_next_free = pfVar4;
        (this->m_allocator).m_num_freed = (this->m_allocator).m_num_freed + 1;
        (this->m_allocator).m_size = (this->m_allocator).m_size - 1;
        pfVar4 = next3;
      }
      else {
        pfVar4 = pfVar4->next;
      }
      if (pfVar4 == &this->m_end) break;
      pfVar3 = pfVar4[1].prev;
    }
  }
  return;
}

// 0x3a1818 fuz::fixed_list<hamster::CAutoPtr<Life::Actor::Character::ShootIfWeaponDrawnCallBackClass, int>, 5, ri::fuz_container_failure_policy>::remove
void fuz__fixed_list_hamster__CAutoPtr_Life__Actor__Character__ShootIfWeaponDrawnCallBackClass__int___5__ri__fuz_container_failure_policy_::remove(struct CAutoPtr_const_Life__Actor__Character__ShootIfWeaponDrawnCallBackClass_int_ &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_const_Life__Actor__Character__ShootIfWeaponDrawnCallBackClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_node_pointers *ptrs;
	// struct CAutoPtr_const_Life__Actor__Character__ShootIfWeaponDrawnCallBackClass_int_ &rhs;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
  fixed_list_node_pointers *next2;
  fixed_list_node_pointers *next3;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  
  pfVar4 = (this->m_end).next;
  if (pfVar4 != &this->m_end) {
    pfVar3 = pfVar4[1].prev;
    while( true ) {
      if (pfVar3 == (fixed_list_node_pointers *)val.m_pPointer) {
        pfVar3 = pfVar4->prev;
        next2 = pfVar4->next;
        next3 = pfVar4->next;
        pfVar3->next = next2;
        next2->prev = pfVar3;
        pfVar4->prev = (this->m_allocator).m_next_free;
        (this->m_allocator).m_next_free = pfVar4;
        (this->m_allocator).m_num_freed = (this->m_allocator).m_num_freed + 1;
        (this->m_allocator).m_size = (this->m_allocator).m_size - 1;
        pfVar4 = next3;
      }
      else {
        pfVar4 = pfVar4->next;
      }
      if (pfVar4 == &this->m_end) break;
      pfVar3 = pfVar4[1].prev;
    }
  }
  return;
}

// 0x3a1890 fuz::fixed_list<hamster::CAutoPtr<Life::Actor::Character::MeleeCallBackClass, int>, 5, ri::fuz_container_failure_policy>::remove
void fuz__fixed_list_hamster__CAutoPtr_Life__Actor__Character__MeleeCallBackClass__int___5__ri__fuz_container_failure_policy_::remove(struct CAutoPtr_const_Life__Actor__Character__MeleeCallBackClass_int_ &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_const_Life__Actor__Character__MeleeCallBackClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_node_pointers *ptrs;
	// struct CAutoPtr_const_Life__Actor__Character__MeleeCallBackClass_int_ &rhs;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
  fixed_list_node_pointers *next2;
  fixed_list_node_pointers *next3;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  
  pfVar4 = (this->m_end).next;
  if (pfVar4 != &this->m_end) {
    pfVar3 = pfVar4[1].prev;
    while( true ) {
      if (pfVar3 == (fixed_list_node_pointers *)val.m_pPointer) {
        pfVar3 = pfVar4->prev;
        next2 = pfVar4->next;
        next3 = pfVar4->next;
        pfVar3->next = next2;
        next2->prev = pfVar3;
        pfVar4->prev = (this->m_allocator).m_next_free;
        (this->m_allocator).m_next_free = pfVar4;
        (this->m_allocator).m_num_freed = (this->m_allocator).m_num_freed + 1;
        (this->m_allocator).m_size = (this->m_allocator).m_size - 1;
        pfVar4 = next3;
      }
      else {
        pfVar4 = pfVar4->next;
      }
      if (pfVar4 == &this->m_end) break;
      pfVar3 = pfVar4[1].prev;
    }
  }
  return;
}

// 0x3a1908 fuz::fixed_list<hamster::CAutoPtr<Life::Actor::Character::WeaponDrawnCallBackClass, int>, 5, ri::fuz_container_failure_policy>::remove
void fuz__fixed_list_hamster__CAutoPtr_Life__Actor__Character__WeaponDrawnCallBackClass__int___5__ri__fuz_container_failure_policy_::remove(struct CAutoPtr_const_Life__Actor__Character__WeaponDrawnCallBackClass_int_ &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_const_Life__Actor__Character__WeaponDrawnCallBackClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_node_pointers *ptrs;
	// struct CAutoPtr_const_Life__Actor__Character__WeaponDrawnCallBackClass_int_ &rhs;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
  fixed_list_node_pointers *next2;
  fixed_list_node_pointers *next3;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  
  pfVar4 = (this->m_end).next;
  if (pfVar4 != &this->m_end) {
    pfVar3 = pfVar4[1].prev;
    while( true ) {
      if (pfVar3 == (fixed_list_node_pointers *)val.m_pPointer) {
        pfVar3 = pfVar4->prev;
        next2 = pfVar4->next;
        next3 = pfVar4->next;
        pfVar3->next = next2;
        next2->prev = pfVar3;
        pfVar4->prev = (this->m_allocator).m_next_free;
        (this->m_allocator).m_next_free = pfVar4;
        (this->m_allocator).m_num_freed = (this->m_allocator).m_num_freed + 1;
        (this->m_allocator).m_size = (this->m_allocator).m_size - 1;
        pfVar4 = next3;
      }
      else {
        pfVar4 = pfVar4->next;
      }
      if (pfVar4 == &this->m_end) break;
      pfVar3 = pfVar4[1].prev;
    }
  }
  return;
}

// 0x3a1980 fuz::fixed_list<hamster::CAutoPtr<Life::Actor::Character::VehiclePtrCallBackClass, int>, 5, ri::fuz_container_failure_policy>::remove
void fuz__fixed_list_hamster__CAutoPtr_Life__Actor__Character__VehiclePtrCallBackClass__int___5__ri__fuz_container_failure_policy_::remove(struct CAutoPtr_const_Life__Actor__Character__VehiclePtrCallBackClass_int_ &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_const_Life__Actor__Character__VehiclePtrCallBackClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_node_pointers *ptrs;
	// struct CAutoPtr_const_Life__Actor__Character__VehiclePtrCallBackClass_int_ &rhs;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
  fixed_list_node_pointers *next2;
  fixed_list_node_pointers *next3;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  
  pfVar4 = (this->m_end).next;
  if (pfVar4 != &this->m_end) {
    pfVar3 = pfVar4[1].prev;
    while( true ) {
      if (pfVar3 == (fixed_list_node_pointers *)val.m_pPointer) {
        pfVar3 = pfVar4->prev;
        next2 = pfVar4->next;
        next3 = pfVar4->next;
        pfVar3->next = next2;
        next2->prev = pfVar3;
        pfVar4->prev = (this->m_allocator).m_next_free;
        (this->m_allocator).m_next_free = pfVar4;
        (this->m_allocator).m_num_freed = (this->m_allocator).m_num_freed + 1;
        (this->m_allocator).m_size = (this->m_allocator).m_size - 1;
        pfVar4 = next3;
      }
      else {
        pfVar4 = pfVar4->next;
      }
      if (pfVar4 == &this->m_end) break;
      pfVar3 = pfVar4[1].prev;
    }
  }
  return;
}

// 0x3a19f8 fuz::fixed_list<hamster::CAutoPtr<Life::Actor::Character::VehicleDoorCallBackClass, int>, 5, ri::fuz_container_failure_policy>::remove
void fuz__fixed_list_hamster__CAutoPtr_Life__Actor__Character__VehicleDoorCallBackClass__int___5__ri__fuz_container_failure_policy_::remove(struct CAutoPtr_const_Life__Actor__Character__VehicleDoorCallBackClass_int_ &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_const_Life__Actor__Character__VehicleDoorCallBackClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_node_pointers *ptrs;
	// struct CAutoPtr_const_Life__Actor__Character__VehicleDoorCallBackClass_int_ &rhs;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
  fixed_list_node_pointers *next2;
  fixed_list_node_pointers *next3;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  
  pfVar4 = (this->m_end).next;
  if (pfVar4 != &this->m_end) {
    pfVar3 = pfVar4[1].prev;
    while( true ) {
      if (pfVar3 == (fixed_list_node_pointers *)val.m_pPointer) {
        pfVar3 = pfVar4->prev;
        next2 = pfVar4->next;
        next3 = pfVar4->next;
        pfVar3->next = next2;
        next2->prev = pfVar3;
        pfVar4->prev = (this->m_allocator).m_next_free;
        (this->m_allocator).m_next_free = pfVar4;
        (this->m_allocator).m_num_freed = (this->m_allocator).m_num_freed + 1;
        (this->m_allocator).m_size = (this->m_allocator).m_size - 1;
        pfVar4 = next3;
      }
      else {
        pfVar4 = pfVar4->next;
      }
      if (pfVar4 == &this->m_end) break;
      pfVar3 = pfVar4[1].prev;
    }
  }
  return;
}

// 0x3a1a70 fuz::fixed_list<hamster::CAutoPtr<Life::Actor::Character::TargetPositionCallBackClass, int>, 5, ri::fuz_container_failure_policy>::remove
void fuz__fixed_list_hamster__CAutoPtr_Life__Actor__Character__TargetPositionCallBackClass__int___5__ri__fuz_container_failure_policy_::remove(struct CAutoPtr_const_Life__Actor__Character__TargetPositionCallBackClass_int_ &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_const_Life__Actor__Character__TargetPositionCallBackClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_node_pointers *ptrs;
	// struct CAutoPtr_const_Life__Actor__Character__TargetPositionCallBackClass_int_ &rhs;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
  fixed_list_node_pointers *next2;
  fixed_list_node_pointers *next3;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  
  pfVar4 = (this->m_end).next;
  if (pfVar4 != &this->m_end) {
    pfVar3 = pfVar4[1].prev;
    while( true ) {
      if (pfVar3 == (fixed_list_node_pointers *)val.m_pPointer) {
        pfVar3 = pfVar4->prev;
        next2 = pfVar4->next;
        next3 = pfVar4->next;
        pfVar3->next = next2;
        next2->prev = pfVar3;
        pfVar4->prev = (this->m_allocator).m_next_free;
        (this->m_allocator).m_next_free = pfVar4;
        (this->m_allocator).m_num_freed = (this->m_allocator).m_num_freed + 1;
        (this->m_allocator).m_size = (this->m_allocator).m_size - 1;
        pfVar4 = next3;
      }
      else {
        pfVar4 = pfVar4->next;
      }
      if (pfVar4 == &this->m_end) break;
      pfVar3 = pfVar4[1].prev;
    }
  }
  return;
}

// 0x3a1ae8 fuz::fixed_list<hamster::CAutoPtr<Life::Actor::Character::TargetInaccuracyCallBackClass, int>, 5, ri::fuz_container_failure_policy>::remove
void fuz__fixed_list_hamster__CAutoPtr_Life__Actor__Character__TargetInaccuracyCallBackClass__int___5__ri__fuz_container_failure_policy_::remove(struct CAutoPtr_const_Life__Actor__Character__TargetInaccuracyCallBackClass_int_ &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_hamster__CAutoPtr_const_Life__Actor__Character__TargetInaccuracyCallBackClass_int__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_node_pointers *ptrs;
	// struct CAutoPtr_const_Life__Actor__Character__TargetInaccuracyCallBackClass_int_ &rhs;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
  fixed_list_node_pointers *next2;
  fixed_list_node_pointers *next3;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  
  pfVar4 = (this->m_end).next;
  if (pfVar4 != &this->m_end) {
    pfVar3 = pfVar4[1].prev;
    while( true ) {
      if (pfVar3 == (fixed_list_node_pointers *)val.m_pPointer) {
        pfVar3 = pfVar4->prev;
        next2 = pfVar4->next;
        next3 = pfVar4->next;
        pfVar3->next = next2;
        next2->prev = pfVar3;
        pfVar4->prev = (this->m_allocator).m_next_free;
        (this->m_allocator).m_next_free = pfVar4;
        (this->m_allocator).m_num_freed = (this->m_allocator).m_num_freed + 1;
        (this->m_allocator).m_size = (this->m_allocator).m_size - 1;
        pfVar4 = next3;
      }
      else {
        pfVar4 = pfVar4->next;
      }
      if (pfVar4 == &this->m_end) break;
      pfVar3 = pfVar4[1].prev;
    }
  }
  return;
}

// 0x3a2730 fuz::fixed_list<CLifeActor_Train *, 32, ri::fuz_container_failure_policy>::remove
void fuz__fixed_list_CLifeActor_Train____32__ri__fuz_container_failure_policy_::remove(struct CLifeActor_Train *&val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_const_CLifeActor_Train___32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_node_pointers *ptrs;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
  fixed_list_node_pointers *prev2;
  fixed_list_node_pointers *next2;
  fixed_list_node_pointers *next3;
  CLifeActor_Train *pCVar4;
  fixed_list_node_pointers *pfVar5;
  
  pfVar5 = (this->m_end).next;
  if (pfVar5 != &this->m_end) {
    pCVar4 = (CLifeActor_Train *)pfVar5[1].prev;
    while( true ) {
      if (pCVar4 == val) {
        prev2 = pfVar5->prev;
        next2 = pfVar5->next;
        next3 = pfVar5->next;
        prev2->next = next2;
        next2->prev = prev2;
        pfVar5->prev = (this->m_allocator).m_next_free;
        (this->m_allocator).m_next_free = pfVar5;
        (this->m_allocator).m_num_freed = (this->m_allocator).m_num_freed + 1;
        (this->m_allocator).m_size = (this->m_allocator).m_size - 1;
        pfVar5 = next3;
      }
      else {
        pfVar5 = pfVar5->next;
      }
      if (pfVar5 == &this->m_end) break;
      pCVar4 = (CLifeActor_Train *)pfVar5[1].prev;
    }
  }
  return;
}

// 0x3a8b48 void fuz::fixed_list<life_vehicle_acquisition::SVehicle, 32, ri::fuz_container_failure_policy>::remove_if<LifeAcquirableVehicleManagerFindIfSameVehicleClass>
void void_fuz__fixed_list_life_vehicle_acquisition__SVehicle__32__ri__fuz_container_failure_policy_::remove_if(struct LifeAcquirableVehicleManagerFindIfSameVehicleClass pred) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_life_vehicle_acquisition__SVehicle_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_node_pointers *ptrs;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
	fuz_ool::remove_if(*this, [&](SVehicle__366_13965 &v) { return (IVehicle *)v.piVehicle.m_pPointer == (IVehicle *)pred.m_vehicleAutoPtr.m_pPointer; });
}

// 0x3a8ed0 fuz::fixed_list<SCollectableObject, 96, ri::fuz_container_failure_policy>::push_back
void fuz__fixed_list_SCollectableObject__96__ri__fuz_container_failure_policy_::push_back(struct SCollectableObject &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SCollectableObject &val;
	// struct fixed_node_SCollectableObject_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct SCollectableObject &from;
	// struct fixed_node_SCollectableObject_fuz__fixed_list_node_pointers_ *to;
	// void *place;
	fuz_ool::push_back_copy(*this, val);
}

// 0x3b2450 fuz::fixed_list<AI::Cop::Character::Class, 48, ri::fuz_container_failure_policy>::operator=
struct fuz__fixed_list_AI__Cop__Character__Class__48__ri__fuz_container_failure_policy_ &fuz__fixed_list_AI__Cop__Character__Class__48__ri__fuz_container_failure_policy_::operator=(struct fuz__fixed_list_AI__Cop__Character__Class__48__ri__fuz_container_failure_policy_ &rhs) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Cop__Character__Class_48_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// size_t s;
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Cop__Character__Class_48_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// struct fixed_node_AI__Cop__Character__Class_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_node_AI__Cop__Character__Class_fuz__fixed_list_node_pointers_ *to;
	// void *place;
	fuz_ool::assign(*this, rhs, [](AI__Cop__Character__Class &) { /* PS2: stores the IInterface vtable */ });
	return *this;
}

// 0x3b2590 fuz::fixed_list<AI::Cop::Felon::Anonymous::Class, 4, ri::fuz_container_failure_policy>::clear
void fuz__fixed_list_AI__Cop__Felon__Anonymous__Class__4__ri__fuz_container_failure_policy_::clear() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t s;
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
	fuz_ool::clear(*this, [](AI__Cop__Felon__Anonymous__Class &) {}); // element destructor: nothing on the PS2
}

// 0x3b2600 fuz::fixed_list<AI::Cop::Felon::Anonymous::Class, 4, ri::fuz_container_failure_policy>::push_back
void fuz__fixed_list_AI__Cop__Felon__Anonymous__Class__4__ri__fuz_container_failure_policy_::push_back(struct AI__Cop__Felon__Anonymous__Class &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct AI__Cop__Felon__Anonymous__Class &val;
	// struct fixed_node_AI__Cop__Felon__Anonymous__Class_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct AI__Cop__Felon__Anonymous__Class &from;
	// struct fixed_node_AI__Cop__Felon__Anonymous__Class_fuz__fixed_list_node_pointers_ *to;
	// void *place;
	// struct AI__Cop__Felon__Anonymous__Class &_ctor_arg;
	fuz_ool::push_back_copy(*this, val);
}

// 0x3b26b0 fuz::fixed_list<AI::Cop::Felon::Suspect::Class, 5, ri::fuz_container_failure_policy>::operator=
struct fuz__fixed_list_AI__Cop__Felon__Suspect__Class__5__ri__fuz_container_failure_policy_ &fuz__fixed_list_AI__Cop__Felon__Suspect__Class__5__ri__fuz_container_failure_policy_::operator=(struct fuz__fixed_list_AI__Cop__Felon__Suspect__Class__5__ri__fuz_container_failure_policy_ &rhs) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Cop__Felon__Suspect__Class_5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// size_t s;
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Cop__Felon__Suspect__Class_5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// struct fixed_node_AI__Cop__Felon__Suspect__Class_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_node_AI__Cop__Felon__Suspect__Class_fuz__fixed_list_node_pointers_ *to;
	// void *place;
	// clear: the PS2 calls fixed_node_allocator::deallocate for every node
	uint32 s = (uint32)m_allocator.m_size;
	while (s = s - 1, s != 0xffffffff) {
		fixed_list_node_pointers *back = m_end.prev;
		fixed_list_node_pointers *prev2 = back->prev;
		m_allocator.deallocate(back);
		prev2->next = &m_end;
		m_end.prev = prev2;
	}
	using Node = fuz_inline::node_t<std::remove_reference_t<decltype(*this)>>;
	for (fixed_list_node_pointers *p = rhs.m_end.next; p != &rhs.m_end;) {
		fixed_list_node_pointers *next = p->next;
		fuz_ool::push_back_copy(*this, fuz_inline::value<Node>(p));
		p = next;
	}
	return *this;
}

// 0x3b27d8 fuz::fixed_list<AI::Cop::Felon::Anonymous::Class, 4, ri::fuz_container_failure_policy>::~fixed_list
fuz__fixed_list_AI__Cop__Felon__Anonymous__Class__4__ri__fuz_container_failure_policy_::~fuz__fixed_list_AI__Cop__Felon__Anonymous__Class__4__ri__fuz_container_failure_policy_() {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Cop__Felon__Anonymous__Class_4_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
  fixed_list_node_pointers *pfVar1;
  
  pfVar1 = (this->m_end).next;
  if (pfVar1 != &this->m_end) {
    for (pfVar1 = pfVar1->next; pfVar1 != &this->m_end; pfVar1 = pfVar1->next) {
    }
  }
  return;
}

// 0x3b4b08 fuz::fixed_list<pair<EVehicleDoor, hamster::CAutoPtr<ICharacter, int> >, 4, ri::fuz_container_failure_policy>::operator=
struct fuz__fixed_list_pair_EVehicleDoor__hamster__CAutoPtr_ICharacter__int_____4__ri__fuz_container_failure_policy_ &fuz__fixed_list_pair_EVehicleDoor__hamster__CAutoPtr_ICharacter__int_____4__ri__fuz_container_failure_policy_::operator=(struct fuz__fixed_list_pair_EVehicleDoor__hamster__CAutoPtr_ICharacter__int_____4__ri__fuz_container_failure_policy_ &rhs) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_EVehicleDoor_hamster__CAutoPtr_ICharacter_int____4_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// size_t s;
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
	// struct fixed_list_node_pointers *ptrs;
	// struct fixed_node_pair_const_EVehicleDoor_hamster__CAutoPtr_ICharacter_int____fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_node_pair_const_EVehicleDoor_hamster__CAutoPtr_ICharacter_int____fuz__fixed_list_node_pointers_ *to;
	// void *place;
	fuz_ool::assign(*this, rhs, [](auto &) {});
	return *this;
}

// 0x3b4fa8 fuz::fixed_list<pair<EVehicleDoor, hamster::CAutoPtr<ICharacter, int> >, 4, ri::fuz_container_failure_policy>::fixed_list
fuz__fixed_list_pair_EVehicleDoor__hamster__CAutoPtr_ICharacter__int_____4__ri__fuz_container_failure_policy_::fuz__fixed_list_pair_EVehicleDoor__hamster__CAutoPtr_ICharacter__int_____4__ri__fuz_container_failure_policy_(struct fuz__fixed_list_pair_EVehicleDoor__hamster__CAutoPtr_ICharacter__int_____4__ri__fuz_container_failure_policy_ &rhs) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_EVehicleDoor_hamster__CAutoPtr_ICharacter_int____4_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_node_pointers *ptrs;
	// struct fixed_node_pair_const_EVehicleDoor_hamster__CAutoPtr_ICharacter_int____fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_node_pair_const_EVehicleDoor_hamster__CAutoPtr_ICharacter_int____fuz__fixed_list_node_pointers_ *to;
	// void *place;
  fixed_list_node_pointers *next2;
  fixed_list_node_pointers *pfVar2;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *end;
  
  end = &this->m_end;
  (this->m_allocator).m_num_freed = 0;
  (this->m_allocator).m_size = 0;
  (this->m_allocator).m_next_free = (fixed_list_node_pointers *)this;
  (this->m_end).next = end;
  (this->m_end).prev = end;
  pfVar3 = (rhs.m_end).next;
  while (pfVar3 != &rhs.m_end) {
    next2 = pfVar3->next;
    pfVar2 = (this->m_allocator).m_next_free;
    if ((this->m_allocator).m_num_freed == 0) {
      pfVar2[1] = pfVar3[1];
      (this->m_allocator).m_next_free = pfVar2 + 2;
    }
    else {
      pfVar2[1] = pfVar3[1];
      (this->m_allocator).m_next_free = pfVar2->prev;
      (this->m_allocator).m_num_freed = (this->m_allocator).m_num_freed - 1;
    }
    pfVar3 = (this->m_end).prev;
    (this->m_allocator).m_size = (this->m_allocator).m_size + 1;
    pfVar2->prev = pfVar3;
    pfVar2->next = end;
    ((this->m_end).prev)->next = pfVar2;
    (this->m_end).prev = pfVar2;
    pfVar3 = next2;
  }
}

// 0x3b5be0 fuz::fixed_list<ResidentAreaChangedEventInterface *, 8, ri::fuz_container_failure_policy>::remove
void fuz__fixed_list_ResidentAreaChangedEventInterface____8__ri__fuz_container_failure_policy_::remove(ResidentAreaChangedEventAutoPtrClass &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_ResidentAreaChangedEventInterface___8_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_node_pointers *ptrs;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
  fixed_list_node_pointers *next2;
  fixed_list_node_pointers *next3;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  
  pfVar4 = (this->m_end).next;
  if (pfVar4 != &this->m_end) {
    pfVar3 = pfVar4[1].prev;
    while( true ) {
      if (pfVar3 == (fixed_list_node_pointers *)*(&val)) {
        pfVar3 = pfVar4->prev;
        next2 = pfVar4->next;
        next3 = pfVar4->next;
        pfVar3->next = next2;
        next2->prev = pfVar3;
        pfVar4->prev = (this->m_allocator).m_next_free;
        (this->m_allocator).m_next_free = pfVar4;
        (this->m_allocator).m_num_freed = (this->m_allocator).m_num_freed + 1;
        (this->m_allocator).m_size = (this->m_allocator).m_size - 1;
        pfVar4 = next3;
      }
      else {
        pfVar4 = pfVar4->next;
      }
      if (pfVar4 == &this->m_end) break;
      pfVar3 = pfVar4[1].prev;
    }
  }
  return;
}

// 0x3b7690 fuz::fixed_list<MovingObjectManagerElementClass, 256, ri::fuz_container_failure_policy>::remove
void fuz__fixed_list_MovingObjectManagerElementClass__256__ri__fuz_container_failure_policy_::remove(struct MovingObjectManagerElementClass &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_MovingObjectManagerElementClass_256_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_node_pointers *ptrs;
	// struct MovingObjectManagerElementClass &rhs;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
  fixed_list_node_pointers *next2;
  fixed_list_node_pointers *next3;
  bool bVar3;
  fixed_list_node_pointers *pfVar4;
  fixed_list_node_pointers *pfVar5;
  
  pfVar5 = (this->m_end).next;
  if (pfVar5 != &this->m_end) {
    pfVar4 = pfVar5[1].prev;
    while( true ) {
      bVar3 = false;
      if (pfVar4 == (fixed_list_node_pointers *)val.m_type) {
        bVar3 = pfVar5[1].next == (fixed_list_node_pointers *)(val.m_ptr).m_pPointer;
      }
      next2 = pfVar5->next;
      if (bVar3) {
        pfVar4 = pfVar5->prev;
        next3 = pfVar5->next;
        pfVar4->next = next3;
        next3->prev = pfVar4;
        pfVar5->prev = (this->m_allocator).m_next_free;
        (this->m_allocator).m_next_free = pfVar5;
        (this->m_allocator).m_num_freed = (this->m_allocator).m_num_freed + 1;
        (this->m_allocator).m_size = (this->m_allocator).m_size - 1;
      }
      if (next2 == &this->m_end) break;
      pfVar4 = next2[1].prev;
      pfVar5 = next2;
    }
  }
  return;
}

// 0x3b8ef8 fuz::fixed_list<fragment::NonPhysical, 60, ri::fuz_container_failure_policy>::~fixed_list
fuz__fixed_list_fragment__NonPhysical__60__ri__fuz_container_failure_policy_::~fuz__fixed_list_fragment__NonPhysical__60__ri__fuz_container_failure_policy_() {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_fragment__NonPhysical_60_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// size_t size;
	// the PS2 walks the list running ~NonPhysical (an empty loop); "if (__in_chrg & 1) delete" is C++ delete
	for (fixed_list_node_pointers *p = m_end.next; p != &m_end; p = p->next) {
	}
}

// 0x3b8f80 fuz::fixed_list<fragment::StaticNonPhysical, 20, ri::fuz_container_failure_policy>::~fixed_list
fuz__fixed_list_fragment__StaticNonPhysical__20__ri__fuz_container_failure_policy_::~fuz__fixed_list_fragment__StaticNonPhysical__20__ri__fuz_container_failure_policy_() {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_fragment__StaticNonPhysical_20_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// size_t size;
	// the PS2 walks the list running ~StaticNonPhysical (an empty loop); "if (__in_chrg & 1) delete" is C++ delete
	for (fixed_list_node_pointers *p = m_end.next; p != &m_end; p = p->next) {
	}
}

// 0x3b9008 fuz::fixed_list<fragment::NonPhysical, 60, ri::fuz_container_failure_policy>::clear
void fuz__fixed_list_fragment__NonPhysical__60__ri__fuz_container_failure_policy_::clear() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t s;
	// struct fixed_list_node_pointers *new_back;
	// size_t size;
	// struct fixed_list_node_pointers *p;
	fuz_ool::clear(*this, [](fragment__NonPhysical &) {}); // inlined ~NonPhysical only walks an array of trivial members
}

// 0x3b90a0 fuz::fixed_list<fragment::StaticNonPhysical, 20, ri::fuz_container_failure_policy>::clear
void fuz__fixed_list_fragment__StaticNonPhysical__20__ri__fuz_container_failure_policy_::clear() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t s;
	// struct fixed_list_node_pointers *new_back;
	// size_t size;
	// struct fixed_list_node_pointers *p;
	fuz_ool::clear(*this, [](fragment__StaticNonPhysical &) {}); // inlined element destructor: empty loop
}

// 0x3b9138 fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>::splice
void fuz__fixed_list_fragment__Physical__20__ri__fuz_container_failure_policy_::splice(struct fixed_list_iterator_fuz__fixed_node_allocator_fragment__Physical_20_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ at, struct fuz__fixed_list_fragment__Physical__20__ri__fuz_container_failure_policy_ &from_container, struct fixed_list_iterator_fuz__fixed_node_allocator_fragment__Physical_20_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_node_pointers *at_prev;
	// struct fixed_node_fragment__Physical_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_node_fragment__Physical_fuz__fixed_list_node_pointers_ *to;
	// void *place;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
	using Node = fuz_inline::node_t<std::remove_reference_t<decltype(*this)>>;
	(void)sizeof(Node);
	fuz_ool::splice(*this, at, from_container, from, [&](fixed_list_node_pointers *F) {
		fixed_list_node_pointers *l = fuz_ool::take_node(*this, [&](void *place) { new (place) fragment__Physical(fuz_inline::value<Node>(F)); });
		m_allocator.m_size = (uint32)m_allocator.m_size + 1;
		return l;
	}, [](fragment__Physical &v) { v.fragment__Physical::~fragment__Physical(); });
}

// 0x3b9278 fuz::fixed_list<fragment::StaticNonPhysical, 20, ri::fuz_container_failure_policy>::splice
void fuz__fixed_list_fragment__StaticNonPhysical__20__ri__fuz_container_failure_policy_::splice(struct fixed_list_iterator_fuz__fixed_node_allocator_fragment__StaticNonPhysical_20_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ at, struct fuz__fixed_list_fragment__StaticNonPhysical__20__ri__fuz_container_failure_policy_ &from_container, struct fixed_list_iterator_fuz__fixed_node_allocator_fragment__StaticNonPhysical_20_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_node_pointers *at_prev;
	// struct fixed_list_node_pointers *new_node;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
	// size_t size;
	using Node = fuz_inline::node_t<std::remove_reference_t<decltype(*this)>>;
	(void)sizeof(Node);
	fuz_ool::splice(*this, at, from_container, from, [&](fixed_list_node_pointers *F) { return m_allocator.allocate(fuz_inline::value<Node>(F)); }, [](fragment__StaticNonPhysical &) { /* inlined element destructor: empty loop */ });
}

// 0x3b9388 fuz::fixed_list<fragment::VehiclePanel, 20, ri::fuz_container_failure_policy>::splice
void fuz__fixed_list_fragment__VehiclePanel__20__ri__fuz_container_failure_policy_::splice(struct fixed_list_iterator_fuz__fixed_node_allocator_fragment__VehiclePanel_20_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ at, struct fuz__fixed_list_fragment__VehiclePanel__20__ri__fuz_container_failure_policy_ &from_container, struct fixed_list_iterator_fuz__fixed_node_allocator_fragment__VehiclePanel_20_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_node_pointers *at_prev;
	// struct fixed_list_node_pointers *new_node;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
	using Node = fuz_inline::node_t<std::remove_reference_t<decltype(*this)>>;
	(void)sizeof(Node);
	fuz_ool::splice(*this, at, from_container, from, [&](fixed_list_node_pointers *F) { return m_allocator.allocate(fuz_inline::value<Node>(F)); }, [](fragment__VehiclePanel &v) { v.fragment__Physical::~fragment__Physical(); });
}

// 0x3bea08 fuz::fixed_list<CitySpoolBuffer, 32, ri::fuz_container_failure_policy>::fixed_list
fuz__fixed_list_CitySpoolBuffer__32__ri__fuz_container_failure_policy_::fuz__fixed_list_CitySpoolBuffer__32__ri__fuz_container_failure_policy_(struct fuz__fixed_list_CitySpoolBuffer__32__ri__fuz_container_failure_policy_ &rhs) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_CitySpoolBuffer_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_node_pointers *ptrs;
	// struct fixed_node_CitySpoolBuffer_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_node_CitySpoolBuffer_fuz__fixed_list_node_pointers_ *to;
	// void *place;
	fuz_ool::copy_construct(*this, rhs);
}

// 0x3bf7f8 fuz::fixed_list<int, 20, ri::fuz_container_failure_policy>::fixed_list
fuz__fixed_list_int__20__ri__fuz_container_failure_policy_::fuz__fixed_list_int__20__ri__fuz_container_failure_policy_(struct fuz__fixed_list_int__20__ri__fuz_container_failure_policy_ &rhs) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_int_20_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_node_int_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_node_int_fuz__fixed_list_node_pointers_ *to;
	// void *place;
  fixed_list_node_pointers *next2;
  fixed_list_node_pointers *pfVar2;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *end;
  
  end = &this->m_end;
  (this->m_allocator).m_num_freed = 0;
  (this->m_allocator).m_size = 0;
  (this->m_allocator).m_next_free = (fixed_list_node_pointers *)this;
  (this->m_end).next = end;
  (this->m_end).prev = end;
  pfVar3 = (rhs.m_end).next;
  while (pfVar3 != &rhs.m_end) {
    next2 = pfVar3->next;
    pfVar2 = (this->m_allocator).m_next_free;
    if ((this->m_allocator).m_num_freed == 0) {
      pfVar2[1].prev = pfVar3[1].prev;
      (this->m_allocator).m_next_free = (fixed_list_node_pointers *)&pfVar2[1].next;
    }
    else {
      pfVar2[1].prev = pfVar3[1].prev;
      (this->m_allocator).m_next_free = pfVar2->prev;
      (this->m_allocator).m_num_freed = (this->m_allocator).m_num_freed - 1;
    }
    pfVar3 = (this->m_end).prev;
    (this->m_allocator).m_size = (this->m_allocator).m_size + 1;
    pfVar2->prev = pfVar3;
    pfVar2->next = end;
    ((this->m_end).prev)->next = pfVar2;
    (this->m_end).prev = pfVar2;
    pfVar3 = next2;
  }
}

// 0x3d9b78 fuz::fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass, 16, ri::fuz_container_failure_policy>::operator=
struct fuz__fixed_list_AI__Civilian__Journey__RoadNormalLaneSegmentClass__16__ri__fuz_container_failure_policy_ &fuz__fixed_list_AI__Civilian__Journey__RoadNormalLaneSegmentClass__16__ri__fuz_container_failure_policy_::operator=(struct fuz__fixed_list_AI__Civilian__Journey__RoadNormalLaneSegmentClass__16__ri__fuz_container_failure_policy_ &rhs) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Civilian__Journey__RoadNormalLaneSegmentClass_16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// size_t s;
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Civilian__Journey__RoadNormalLaneSegmentClass_16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// struct fixed_list_node_pointers *new_node;
	auto *rhs__p = &rhs;
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;
  AI__Civilian__Journey__RoadNormalLaneSegmentClass *val;
  int s;
  fixed_list_node_pointers *pfVar4;
  
  s = (this->m_allocator).m_size - 1;
  if (s == -1) {
    pfVar4 = (rhs__p->m_end).next;
  }
  else {
    do {
      pfVar4 = (this->m_end).prev;
      s = s + -1;
      pfVar1 = pfVar4->prev;
      pfVar4->prev = (this->m_allocator).m_next_free;
      (this->m_allocator).m_next_free = pfVar4;
      (this->m_allocator).m_num_freed = (this->m_allocator).m_num_freed + 1;
      (this->m_allocator).m_size = (this->m_allocator).m_size - 1;
      pfVar1->next = &this->m_end;
      (this->m_end).prev = pfVar1;
    } while (s != -1);
    pfVar4 = (rhs__p->m_end).next;
  }
  while (pfVar4 != &rhs__p->m_end) {
    val = (AI__Civilian__Journey__RoadNormalLaneSegmentClass *)(pfVar4 + 1);
    pfVar4 = pfVar4->next;
    pfVar2 = ((fuz__fixed_node_allocator_AI__Civilian__Journey__RoadNormalLaneSegmentClass__16__fuz__fixed_list_node_pointers__ri__fuz_container_failure_policy_ *)(&this->m_allocator))->fuz__fixed_node_allocator_AI__Civilian__Journey__RoadNormalLaneSegmentClass__16__fuz__fixed_list_node_pointers__ri__fuz_container_failure_policy_::allocate(*(val));
    pfVar1 = (this->m_end).prev;
    pfVar2->next = &this->m_end;
    pfVar2->prev = pfVar1;
    ((this->m_end).prev)->next = pfVar2;
    (this->m_end).prev = pfVar2;
  }
  return *(this);
}

// 0x3d9d20 fuz::fixed_list<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass, 16, ri::fuz_container_failure_policy>::operator=
struct fuz__fixed_list_AI__Civilian__Journey__RoadNormalLaneJunctionExitSegmentClass__16__ri__fuz_container_failure_policy_ &fuz__fixed_list_AI__Civilian__Journey__RoadNormalLaneJunctionExitSegmentClass__16__ri__fuz_container_failure_policy_::operator=(struct fuz__fixed_list_AI__Civilian__Journey__RoadNormalLaneJunctionExitSegmentClass__16__ri__fuz_container_failure_policy_ &rhs) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Civilian__Journey__RoadNormalLaneJunctionExitSegmentClass_16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// size_t s;
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Civilian__Journey__RoadNormalLaneJunctionExitSegmentClass_16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// struct fixed_list_node_pointers *new_node;
	auto *rhs__p = &rhs;
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;
  AI__Civilian__Journey__RoadNormalLaneJunctionExitSegmentClass *val;
  int s;
  fixed_list_node_pointers *pfVar4;
  
  s = (this->m_allocator).m_size - 1;
  if (s == -1) {
    pfVar4 = (rhs__p->m_end).next;
  }
  else {
    do {
      pfVar4 = (this->m_end).prev;
      s = s + -1;
      pfVar1 = pfVar4->prev;
      pfVar4->prev = (this->m_allocator).m_next_free;
      (this->m_allocator).m_next_free = pfVar4;
      (this->m_allocator).m_num_freed = (this->m_allocator).m_num_freed + 1;
      (this->m_allocator).m_size = (this->m_allocator).m_size - 1;
      pfVar1->next = &this->m_end;
      (this->m_end).prev = pfVar1;
    } while (s != -1);
    pfVar4 = (rhs__p->m_end).next;
  }
  while (pfVar4 != &rhs__p->m_end) {
    val = (AI__Civilian__Journey__RoadNormalLaneJunctionExitSegmentClass *)(pfVar4 + 1);
    pfVar4 = pfVar4->next;
    pfVar2 = ((fuz__fixed_node_allocator_AI__Civilian__Journey__RoadNormalLaneJunctionExitSegmentClass__16__fuz__fixed_list_node_pointers__ri__fuz_container_failure_policy_ *)(&this->m_allocator))->fuz__fixed_node_allocator_AI__Civilian__Journey__RoadNormalLaneJunctionExitSegmentClass__16__fuz__fixed_list_node_pointers__ri__fuz_container_failure_policy_::allocate(*(val));
    pfVar1 = (this->m_end).prev;
    pfVar2->next = &this->m_end;
    pfVar2->prev = pfVar1;
    ((this->m_end).prev)->next = pfVar2;
    (this->m_end).prev = pfVar2;
  }
  return *(this);
}

// 0x3d9e00 fuz::fixed_list<AI::Civilian::Journey::SegmentTypeEnum, 32, ri::fuz_container_failure_policy>::push_back
void fuz__fixed_list_AI__Civilian__Journey__SegmentTypeEnum__32__ri__fuz_container_failure_policy_::push_back(SegmentTypeEnum &val) {
	// locals in the PS2 build (incl. inlined callees):
	// SegmentTypeEnum &val;
	// struct fixed_node_AI__Civilian__Journey__SegmentTypeEnum_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// SegmentTypeEnum &from;
	// struct fixed_node_AI__Civilian__Journey__SegmentTypeEnum_fuz__fixed_list_node_pointers_ *to;
	// void *place;
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;
  
  if ((this->m_allocator).m_size == 0x20) {
    do {
      __builtin_trap() /* break 1 */;
    } while( true );
  }
  pfVar1 = (this->m_allocator).m_next_free;
  if ((this->m_allocator).m_num_freed == 0) {
    pfVar1[1].prev = (fixed_list_node_pointers *)*(&val);
    (this->m_allocator).m_next_free = (fixed_list_node_pointers *)&pfVar1[1].next;
  }
  else {
    pfVar1[1].prev = (fixed_list_node_pointers *)*(&val);
    (this->m_allocator).m_next_free = pfVar1->prev;
    (this->m_allocator).m_num_freed = (this->m_allocator).m_num_freed - 1;
  }
  pfVar2 = (this->m_end).prev;
  (this->m_allocator).m_size = (this->m_allocator).m_size + 1;
  pfVar1->prev = pfVar2;
  pfVar1->next = &this->m_end;
  ((this->m_end).prev)->next = pfVar1;
  (this->m_end).prev = pfVar1;
  return;
}

// 0x3d9e98 fuz::fixed_list<AI::Civilian::Journey::SegmentTypeEnum, 32, ri::fuz_container_failure_policy>::operator=
struct fuz__fixed_list_AI__Civilian__Journey__SegmentTypeEnum__32__ri__fuz_container_failure_policy_ &fuz__fixed_list_AI__Civilian__Journey__SegmentTypeEnum__32__ri__fuz_container_failure_policy_::operator=(struct fuz__fixed_list_AI__Civilian__Journey__SegmentTypeEnum__32__ri__fuz_container_failure_policy_ &rhs) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Civilian__Journey__SegmentTypeEnum_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// size_t s;
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Civilian__Journey__SegmentTypeEnum_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	auto *rhs__p = &rhs;
  fixed_list_node_pointers *pfVar1;
  int s;
  fixed_list_node_pointers *pfVar3;
  
  s = (this->m_allocator).m_size - 1;
  if (s == -1) {
    pfVar3 = (rhs__p->m_end).next;
  }
  else {
    do {
      pfVar3 = (this->m_end).prev;
      s = s + -1;
      pfVar1 = pfVar3->prev;
      pfVar3->prev = (this->m_allocator).m_next_free;
      (this->m_allocator).m_next_free = pfVar3;
      (this->m_allocator).m_num_freed = (this->m_allocator).m_num_freed + 1;
      (this->m_allocator).m_size = (this->m_allocator).m_size - 1;
      pfVar1->next = &this->m_end;
      (this->m_end).prev = pfVar1;
    } while (s != -1);
    pfVar3 = (rhs__p->m_end).next;
  }
  while (pfVar3 != &rhs__p->m_end) {
    pfVar1 = pfVar3->next;
    this->push_back(*((SegmentTypeEnum *)(pfVar3 + 1)));
    pfVar3 = pfVar1;
  }
  return *(this);
}

// 0x3d9f60 fuz::fixed_list<AI::Civilian::Journey::SegmentClass *, 32, ri::fuz_container_failure_policy>::push_back
void fuz__fixed_list_AI__Civilian__Journey__SegmentClass____32__ri__fuz_container_failure_policy_::push_back(struct SegmentClass *&val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SegmentClass *&val;
	// struct fixed_node_AI__Civilian__Journey__SegmentClass___fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct SegmentClass *&from;
	// struct fixed_node_AI__Civilian__Journey__SegmentClass___fuz__fixed_list_node_pointers_ *to;
	// void *place;
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;
  
  if ((this->m_allocator).m_size == 0x20) {
    do {
      __builtin_trap() /* break 1 */;
    } while( true );
  }
  pfVar1 = (this->m_allocator).m_next_free;
  if ((this->m_allocator).m_num_freed == 0) {
    pfVar1[1].prev = (fixed_list_node_pointers *)*(&val);
    (this->m_allocator).m_next_free = (fixed_list_node_pointers *)&pfVar1[1].next;
  }
  else {
    pfVar1[1].prev = (fixed_list_node_pointers *)*(&val);
    (this->m_allocator).m_next_free = pfVar1->prev;
    (this->m_allocator).m_num_freed = (this->m_allocator).m_num_freed - 1;
  }
  pfVar2 = (this->m_end).prev;
  (this->m_allocator).m_size = (this->m_allocator).m_size + 1;
  pfVar1->prev = pfVar2;
  pfVar1->next = &this->m_end;
  ((this->m_end).prev)->next = pfVar1;
  (this->m_end).prev = pfVar1;
  return;
}

// 0x3da3b8 fuz::fixed_list<AI::Road::Lane::Junction::Exit::ClosestParameter::DataClass, 7, ri::fuz_container_failure_policy>::push_back
void fuz__fixed_list_AI__Road__Lane__Junction__Exit__ClosestParameter__DataClass__7__ri__fuz_container_failure_policy_::push_back(struct DataClass &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct DataClass &val;
	// struct fixed_node_AI__Road__Lane__Junction__Exit__ClosestParameter__DataClass_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct DataClass &from;
	// struct fixed_node_AI__Road__Lane__Junction__Exit__ClosestParameter__DataClass_fuz__fixed_list_node_pointers_ *to;
	// void *place;
	if (m_allocator.m_size == 7) {
		do {
			__builtin_trap(); // break 1
		} while (true);
	}
	fuz_ool::push_back_copy(*this, val);
}

