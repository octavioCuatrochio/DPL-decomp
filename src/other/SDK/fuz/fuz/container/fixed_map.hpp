// STATUS: PORTED (intended: PC sizes)
// note (2026-12-11): operator[] FAILs only on the returned reference: it points at value.second inside the node storage (PS2 node 0x10 bytes, PC node with 8-byte links), which the tester cannot map back (port 0x0); equal_range + insert path match the asm
// bucket: manual   PS2 file: other/SDK/fuz/fuz/container/fixed_map.hpp
// Bodies: python3 -I tools/agent.py body other/SDK/fuz/fuz/container/fixed_map.hpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x38eb60 fuz::fixed_map<tVehicleModelUID, float, 16, less<tVehicleModelUID>, ri::fuz_container_failure_policy>::equal_range
struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_tVehicleModelUID_float__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_tVehicleModelUID_float__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ fuz__fixed_map_tVehicleModelUID__float__16__less_tVehicleModelUID___ri__fuz_container_failure_policy_::equal_range(tVehicleModelUID &key) {
	decltype(equal_range(key)) result;
	using Node = std::remove_pointer_t<decltype(result.first.debug.data)>;
	fixed_list_node_pointers *sentinel = &m_list.m_end;
	fixed_list_node_pointers *lower = m_list.m_end.next;
	while (lower != sentinel && static_cast<Node *>(lower)->value.first < key)
		lower = lower->next;
	fixed_list_node_pointers *upper = lower;
	while (upper != sentinel && !(key < static_cast<Node *>(upper)->value.first))
		upper = upper->next;
	result.first.debug.ptr = lower;
	result.second.debug.ptr = upper;
	return result;
}

// 0x38ebf0 fuz::fixed_map<tVehicleModelUID, float, 16, less<tVehicleModelUID>, ri::fuz_container_failure_policy>::operator[]
MAreal &fuz__fixed_map_tVehicleModelUID__float__16__less_tVehicleModelUID___ri__fuz_container_failure_policy_::operator[](tVehicleModelUID &key) {
	auto found = equal_range(key);
	using Node = std::remove_pointer_t<decltype(found.first.debug.data)>;
	Node *node = static_cast<Node *>(found.first.debug.ptr);
	if (found.first.debug.ptr == found.second.debug.ptr) {
		fixed_list_node_pointers *pos = found.first.debug.ptr;
		node = static_cast<Node *>(m_list.m_allocator.m_next_free);
		node->value.first = key;
		node->value.second = {};
		if (m_list.m_allocator.m_num_freed == 0) {
			m_list.m_allocator.m_next_free = node + 1;
		} else {
			m_list.m_allocator.m_next_free = node->prev;
			m_list.m_allocator.m_num_freed--;
		}
		m_list.m_allocator.m_size++;
		node->next = pos;
		node->prev = pos->prev;
		pos->prev->next = node;
		pos->prev = node;
	}
	return node->value.second;
}

// 0x38ecb8 fuz::fixed_map<tVehicleModelUID, bool, 16, less<tVehicleModelUID>, ri::fuz_container_failure_policy>::operator[]
bool &fuz__fixed_map_tVehicleModelUID__bool__16__less_tVehicleModelUID___ri__fuz_container_failure_policy_::operator[](tVehicleModelUID &key) {
	auto found = equal_range(key);
	using Node = std::remove_pointer_t<decltype(found.first.debug.data)>;
	Node *node = static_cast<Node *>(found.first.debug.ptr);
	if (found.first.debug.ptr == found.second.debug.ptr) {
		fixed_list_node_pointers *pos = found.first.debug.ptr;
		node = static_cast<Node *>(m_list.m_allocator.m_next_free);
		node->value.first = key;
		node->value.second = {};
		if (m_list.m_allocator.m_num_freed == 0) {
			m_list.m_allocator.m_next_free = node + 1;
		} else {
			m_list.m_allocator.m_next_free = node->prev;
			m_list.m_allocator.m_num_freed--;
		}
		m_list.m_allocator.m_size++;
		node->next = pos;
		node->prev = pos->prev;
		pos->prev->next = node;
		pos->prev = node;
	}
	return node->value.second;
}

// 0x38f238 fuz::fixed_map<tVehicleModelUID, bool, 16, less<tVehicleModelUID>, ri::fuz_container_failure_policy>::equal_range
struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_tVehicleModelUID_bool__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_tVehicleModelUID_bool__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ fuz__fixed_map_tVehicleModelUID__bool__16__less_tVehicleModelUID___ri__fuz_container_failure_policy_::equal_range(tVehicleModelUID &key) {
	decltype(equal_range(key)) result;
	using Node = std::remove_pointer_t<decltype(result.first.debug.data)>;
	fixed_list_node_pointers *sentinel = &m_list.m_end;
	fixed_list_node_pointers *lower = m_list.m_end.next;
	while (lower != sentinel && static_cast<Node *>(lower)->value.first < key)
		lower = lower->next;
	fixed_list_node_pointers *upper = lower;
	while (upper != sentinel && !(key < static_cast<Node *>(upper)->value.first))
		upper = upper->next;
	result.first.debug.ptr = lower;
	result.second.debug.ptr = upper;
	return result;
}

// 0x38f940 fuz::fixed_map<hamster::CAutoPtr<AIChasePursuerClass, int>, hamster::CAutoPtr<AICopCarAIClass, int>, 5, less<hamster::CAutoPtr<AIChasePursuerClass, int> >, ri::fuz_container_failure_policy>::equal_range
struct pair_fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_AIChasePursuerClass_int__hamster__CAutoPtr_AICopCarAIClass_int____5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_AIChasePursuerClass_int__hamster__CAutoPtr_AICopCarAIClass_int____5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ fuz__fixed_map_hamster__CAutoPtr_AIChasePursuerClass__int___hamster__CAutoPtr_AICopCarAIClass__int___5__less_hamster__CAutoPtr_AIChasePursuerClass__int_____ri__fuz_container_failure_policy_::equal_range(struct CAutoPtr_AIChasePursuerClass_int_ &key) {
	decltype(equal_range(key)) result;
	using Node = std::remove_pointer_t<decltype(result.first.debug.data)>;
	fixed_list_node_pointers *sentinel = &m_list.m_end;
	fixed_list_node_pointers *lower = m_list.m_end.next;
	while (lower != sentinel && (uintptr_t)static_cast<Node *>(lower)->value.first.m_pPointer < (uintptr_t)key.m_pPointer)
		lower = lower->next;
	fixed_list_node_pointers *upper = lower;
	while (upper != sentinel && !((uintptr_t)key.m_pPointer < (uintptr_t)static_cast<Node *>(upper)->value.first.m_pPointer))
		upper = upper->next;
	result.first.debug.ptr = lower;
	result.second.debug.ptr = upper;
	return result;
}

// 0x38f9e0 fuz::fixed_map<hamster::CAutoPtr<AIChaseTargetClass, int>, hamster::CAutoPtr<AICopCarCoordinatorClass, int>, 6, less<hamster::CAutoPtr<AIChaseTargetClass, int> >, ri::fuz_container_failure_policy>::equal_range
struct pair_fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_AIChaseTargetClass_int__hamster__CAutoPtr_AICopCarCoordinatorClass_int____6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_AIChaseTargetClass_int__hamster__CAutoPtr_AICopCarCoordinatorClass_int____6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ fuz__fixed_map_hamster__CAutoPtr_AIChaseTargetClass__int___hamster__CAutoPtr_AICopCarCoordinatorClass__int___6__less_hamster__CAutoPtr_AIChaseTargetClass__int_____ri__fuz_container_failure_policy_::equal_range(struct CAutoPtr_AIChaseTargetClass_int_ &key) {
	decltype(equal_range(key)) result;
	using Node = std::remove_pointer_t<decltype(result.first.debug.data)>;
	fixed_list_node_pointers *sentinel = &m_list.m_end;
	fixed_list_node_pointers *lower = m_list.m_end.next;
	while (lower != sentinel && (uintptr_t)static_cast<Node *>(lower)->value.first.m_pPointer < (uintptr_t)key.m_pPointer)
		lower = lower->next;
	fixed_list_node_pointers *upper = lower;
	while (upper != sentinel && !((uintptr_t)key.m_pPointer < (uintptr_t)static_cast<Node *>(upper)->value.first.m_pPointer))
		upper = upper->next;
	result.first.debug.ptr = lower;
	result.second.debug.ptr = upper;
	return result;
}

// 0x38fc28 fuz::fixed_map<hamster::CAutoPtr<AIChasePursuerClass, int>, hamster::CAutoPtr<AICopCarAIClass, int>, 5, less<hamster::CAutoPtr<AIChasePursuerClass, int> >, ri::fuz_container_failure_policy>::equal_range
struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_AIChasePursuerClass_int__hamster__CAutoPtr_AICopCarAIClass_int____5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_AIChasePursuerClass_int__hamster__CAutoPtr_AICopCarAIClass_int____5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ fuz__fixed_map_hamster__CAutoPtr_AIChasePursuerClass__int___hamster__CAutoPtr_AICopCarAIClass__int___5__less_hamster__CAutoPtr_AIChasePursuerClass__int_____ri__fuz_container_failure_policy_::equal_range__c(struct CAutoPtr_AIChasePursuerClass_int_ &key) {
	decltype(equal_range__c(key)) result;
	using Node = std::remove_pointer_t<decltype(result.first.debug.data)>;
	fixed_list_node_pointers *sentinel = &m_list.m_end;
	fixed_list_node_pointers *lower = m_list.m_end.next;
	while (lower != sentinel && (uintptr_t)static_cast<Node *>(lower)->value.first.m_pPointer < (uintptr_t)key.m_pPointer)
		lower = lower->next;
	fixed_list_node_pointers *upper = lower;
	while (upper != sentinel && !((uintptr_t)key.m_pPointer < (uintptr_t)static_cast<Node *>(upper)->value.first.m_pPointer))
		upper = upper->next;
	result.first.debug.ptr = lower;
	result.second.debug.ptr = upper;
	return result;
}

// 0x38fcc8 fuz::fixed_map<hamster::CAutoPtr<AIChaseTargetClass, int>, hamster::CAutoPtr<AICopCarCoordinatorClass, int>, 6, less<hamster::CAutoPtr<AIChaseTargetClass, int> >, ri::fuz_container_failure_policy>::equal_range
struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_AIChaseTargetClass_int__hamster__CAutoPtr_AICopCarCoordinatorClass_int____6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_AIChaseTargetClass_int__hamster__CAutoPtr_AICopCarCoordinatorClass_int____6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ fuz__fixed_map_hamster__CAutoPtr_AIChaseTargetClass__int___hamster__CAutoPtr_AICopCarCoordinatorClass__int___6__less_hamster__CAutoPtr_AIChaseTargetClass__int_____ri__fuz_container_failure_policy_::equal_range__c(struct CAutoPtr_AIChaseTargetClass_int_ &key) {
	decltype(equal_range__c(key)) result;
	using Node = std::remove_pointer_t<decltype(result.first.debug.data)>;
	fixed_list_node_pointers *sentinel = &m_list.m_end;
	fixed_list_node_pointers *lower = m_list.m_end.next;
	while (lower != sentinel && (uintptr_t)static_cast<Node *>(lower)->value.first.m_pPointer < (uintptr_t)key.m_pPointer)
		lower = lower->next;
	fixed_list_node_pointers *upper = lower;
	while (upper != sentinel && !((uintptr_t)key.m_pPointer < (uintptr_t)static_cast<Node *>(upper)->value.first.m_pPointer))
		upper = upper->next;
	result.first.debug.ptr = lower;
	result.second.debug.ptr = upper;
	return result;
}

// 0x38fe48 fuz::fixed_map<hamster::CAutoPtr<AIChasePursuerClass, int>, hamster::CAutoPtr<AICopCarAIClass, int>, 5, less<hamster::CAutoPtr<AIChasePursuerClass, int> >, ri::fuz_container_failure_policy>::operator[]
struct CAutoPtr_AICopCarAIClass_int_ &fuz__fixed_map_hamster__CAutoPtr_AIChasePursuerClass__int___hamster__CAutoPtr_AICopCarAIClass__int___5__less_hamster__CAutoPtr_AIChasePursuerClass__int_____ri__fuz_container_failure_policy_::operator[](struct CAutoPtr_AIChasePursuerClass_int_ &key) {
	auto found = equal_range__c(key);
	using Node = std::remove_pointer_t<decltype(found.first.debug.data)>;
	Node *node = static_cast<Node *>(found.first.debug.ptr);
	if (found.first.debug.ptr == found.second.debug.ptr) {
		fixed_list_node_pointers *pos = found.first.debug.ptr;
		node = static_cast<Node *>(m_list.m_allocator.m_next_free);
		node->value.first = key;
		node->value.second = {};
		if (m_list.m_allocator.m_num_freed == 0) {
			m_list.m_allocator.m_next_free = node + 1;
		} else {
			m_list.m_allocator.m_next_free = node->prev;
			m_list.m_allocator.m_num_freed--;
		}
		m_list.m_allocator.m_size++;
		node->next = pos;
		node->prev = pos->prev;
		pos->prev->next = node;
		pos->prev = node;
	}
	return node->value.second;
}

// 0x38ff18 fuz::fixed_map<hamster::CAutoPtr<AIChaseTargetClass, int>, hamster::CAutoPtr<AICopCarCoordinatorClass, int>, 6, less<hamster::CAutoPtr<AIChaseTargetClass, int> >, ri::fuz_container_failure_policy>::operator[]
struct CAutoPtr_AICopCarCoordinatorClass_int_ &fuz__fixed_map_hamster__CAutoPtr_AIChaseTargetClass__int___hamster__CAutoPtr_AICopCarCoordinatorClass__int___6__less_hamster__CAutoPtr_AIChaseTargetClass__int_____ri__fuz_container_failure_policy_::operator[](struct CAutoPtr_AIChaseTargetClass_int_ &key) {
	auto found = equal_range__c(key);
	using Node = std::remove_pointer_t<decltype(found.first.debug.data)>;
	Node *node = static_cast<Node *>(found.first.debug.ptr);
	if (found.first.debug.ptr == found.second.debug.ptr) {
		fixed_list_node_pointers *pos = found.first.debug.ptr;
		node = static_cast<Node *>(m_list.m_allocator.m_next_free);
		node->value.first = key;
		node->value.second = {};
		if (m_list.m_allocator.m_num_freed == 0) {
			m_list.m_allocator.m_next_free = node + 1;
		} else {
			m_list.m_allocator.m_next_free = node->prev;
			m_list.m_allocator.m_num_freed--;
		}
		m_list.m_allocator.m_size++;
		node->next = pos;
		node->prev = pos->prev;
		pos->prev->next = node;
		pos->prev = node;
	}
	return node->value.second;
}

// 0x3936c8 fuz::fixed_map<hamster::CAutoPtr<IVehicle, int>, float, 20, less<hamster::CAutoPtr<IVehicle, int> >, ri::fuz_container_failure_policy>::equal_range
struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_IVehicle_int__float__20_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_IVehicle_int__float__20_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ fuz__fixed_map_hamster__CAutoPtr_IVehicle__int___float__20__less_hamster__CAutoPtr_IVehicle__int_____ri__fuz_container_failure_policy_::equal_range(struct CAutoPtr_const_IVehicle_int_ &key) {
	decltype(equal_range(key)) result;
	using Node = std::remove_pointer_t<decltype(result.first.debug.data)>;
	fixed_list_node_pointers *sentinel = &m_list.m_end;
	fixed_list_node_pointers *lower = m_list.m_end.next;
	while (lower != sentinel && (uintptr_t)static_cast<Node *>(lower)->value.first.m_pPointer < (uintptr_t)key.m_pPointer)
		lower = lower->next;
	fixed_list_node_pointers *upper = lower;
	while (upper != sentinel && !((uintptr_t)key.m_pPointer < (uintptr_t)static_cast<Node *>(upper)->value.first.m_pPointer))
		upper = upper->next;
	result.first.debug.ptr = lower;
	result.second.debug.ptr = upper;
	return result;
}

// 0x393950 fuz::fixed_map<hamster::CAutoPtr<ICharacter, int>, AIFelonySystemFelonySuspectClass, 5, less<hamster::CAutoPtr<ICharacter, int> >, ri::fuz_container_failure_policy>::equal_range
struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ fuz__fixed_map_hamster__CAutoPtr_ICharacter__int___AIFelonySystemFelonySuspectClass__5__less_hamster__CAutoPtr_ICharacter__int_____ri__fuz_container_failure_policy_::equal_range(struct CAutoPtr_const_ICharacter_int_ &key) {
	decltype(equal_range(key)) result;
	using Node = std::remove_pointer_t<decltype(result.first.debug.data)>;
	fixed_list_node_pointers *sentinel = &m_list.m_end;
	fixed_list_node_pointers *lower = m_list.m_end.next;
	while (lower != sentinel && (uintptr_t)static_cast<Node *>(lower)->value.first.m_pPointer < (uintptr_t)key.m_pPointer)
		lower = lower->next;
	fixed_list_node_pointers *upper = lower;
	while (upper != sentinel && !((uintptr_t)key.m_pPointer < (uintptr_t)static_cast<Node *>(upper)->value.first.m_pPointer))
		upper = upper->next;
	result.first.debug.ptr = lower;
	result.second.debug.ptr = upper;
	return result;
}

// 0x393fe0 fuz::fixed_map<hamster::CAutoPtr<IVehicle, int>, float, 20, less<hamster::CAutoPtr<IVehicle, int> >, ri::fuz_container_failure_policy>::operator[]
MAreal &fuz__fixed_map_hamster__CAutoPtr_IVehicle__int___float__20__less_hamster__CAutoPtr_IVehicle__int_____ri__fuz_container_failure_policy_::operator[](struct CAutoPtr_const_IVehicle_int_ &key) {
	auto found = equal_range(key);
	using Node = std::remove_pointer_t<decltype(found.first.debug.data)>;
	Node *node = static_cast<Node *>(found.first.debug.ptr);
	if (found.first.debug.ptr == found.second.debug.ptr) {
		fixed_list_node_pointers *pos = found.first.debug.ptr;
		node = static_cast<Node *>(m_list.m_allocator.m_next_free);
		node->value.first = key;
		node->value.second = {};
		if (m_list.m_allocator.m_num_freed == 0) {
			m_list.m_allocator.m_next_free = node + 1;
		} else {
			m_list.m_allocator.m_next_free = node->prev;
			m_list.m_allocator.m_num_freed--;
		}
		m_list.m_allocator.m_size++;
		node->next = pos;
		node->prev = pos->prev;
		pos->prev->next = node;
		pos->prev = node;
	}
	return node->value.second;
}

// 0x3952b8 fuz::fixed_map<hamster::CAutoPtr<ICharacter, int>, AIFelonySystemFelonySuspectClass, 5, less<hamster::CAutoPtr<ICharacter, int> >, ri::fuz_container_failure_policy>::equal_range
struct pair_fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_const_ICharacter_int__AIFelonySystemFelonySuspectClass__5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ fuz__fixed_map_hamster__CAutoPtr_ICharacter__int___AIFelonySystemFelonySuspectClass__5__less_hamster__CAutoPtr_ICharacter__int_____ri__fuz_container_failure_policy_::equal_range__c(struct CAutoPtr_const_ICharacter_int_ &key) {
	decltype(equal_range__c(key)) result;
	using Node = std::remove_pointer_t<decltype(result.first.debug.data)>;
	fixed_list_node_pointers *sentinel = &m_list.m_end;
	fixed_list_node_pointers *lower = m_list.m_end.next;
	while (lower != sentinel && (uintptr_t)static_cast<Node *>(lower)->value.first.m_pPointer < (uintptr_t)key.m_pPointer)
		lower = lower->next;
	fixed_list_node_pointers *upper = lower;
	while (upper != sentinel && !((uintptr_t)key.m_pPointer < (uintptr_t)static_cast<Node *>(upper)->value.first.m_pPointer))
		upper = upper->next;
	result.first.debug.ptr = lower;
	result.second.debug.ptr = upper;
	return result;
}

// 0x397068 fuz::fixed_map<d4::assets::character::type, float, 16, less<d4::assets::character::type>, ri::fuz_container_failure_policy>::operator[]
MAreal &fuz__fixed_map_d4__assets__character__type__float__16__less_d4__assets__character__type___ri__fuz_container_failure_policy_::operator[](ECharacterType &key) {
	auto found = equal_range(key);
	using Node = std::remove_pointer_t<decltype(found.first.debug.data)>;
	Node *node = static_cast<Node *>(found.first.debug.ptr);
	if (found.first.debug.ptr == found.second.debug.ptr) {
		fixed_list_node_pointers *pos = found.first.debug.ptr;
		node = static_cast<Node *>(m_list.m_allocator.m_next_free);
		node->value.first = key;
		node->value.second = {};
		if (m_list.m_allocator.m_num_freed == 0) {
			m_list.m_allocator.m_next_free = node + 1;
		} else {
			m_list.m_allocator.m_next_free = node->prev;
			m_list.m_allocator.m_num_freed--;
		}
		m_list.m_allocator.m_size++;
		node->next = pos;
		node->prev = pos->prev;
		pos->prev->next = node;
		pos->prev = node;
	}
	return node->value.second;
}

// 0x397498 fuz::fixed_map<d4::assets::character::type, float, 16, less<d4::assets::character::type>, ri::fuz_container_failure_policy>::equal_range
struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_d4__assets__character__type_float__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_d4__assets__character__type_float__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ fuz__fixed_map_d4__assets__character__type__float__16__less_d4__assets__character__type___ri__fuz_container_failure_policy_::equal_range(ECharacterType &key) {
	decltype(equal_range(key)) result;
	using Node = std::remove_pointer_t<decltype(result.first.debug.data)>;
	fixed_list_node_pointers *sentinel = &m_list.m_end;
	fixed_list_node_pointers *lower = m_list.m_end.next;
	while (lower != sentinel && static_cast<Node *>(lower)->value.first < key)
		lower = lower->next;
	fixed_list_node_pointers *upper = lower;
	while (upper != sentinel && !(key < static_cast<Node *>(upper)->value.first))
		upper = upper->next;
	result.first.debug.ptr = lower;
	result.second.debug.ptr = upper;
	return result;
}

// 0x3abce8 fuz::fixed_map<EMenu, CMenuManager::SMenuHelper, 6, less<EMenu>, ri::fuz_container_failure_policy>::~fixed_map
fuz__fixed_map_EMenu__CMenuManager__SMenuHelper__6__less_EMenu___ri__fuz_container_failure_policy_::~fuz__fixed_map_EMenu__CMenuManager__SMenuHelper__6__less_EMenu___ri__fuz_container_failure_policy_() {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ to;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
  fixed_list_node_pointers *next2;
  fixed_list_node_pointers *pfVar2;
  
  pfVar2 = (this->m_list).m_end.next;
  while (pfVar2 != &(this->m_list).m_end) {
    next2 = pfVar2->next;
    (((CFileChunker *)&pfVar2[1].next))->~CFileChunker();
    pfVar2 = next2;
  }
  return;
}

// 0x3abda0 fuz::fixed_map<EMenu, CMenuManager::SMenuHelper, 6, less<EMenu>, ri::fuz_container_failure_policy>::equal_range
struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ fuz__fixed_map_EMenu__CMenuManager__SMenuHelper__6__less_EMenu___ri__fuz_container_failure_policy_::equal_range(EMenu &key) {
	decltype(equal_range(key)) result;
	using Node = std::remove_pointer_t<decltype(result.first.debug.data)>;
	fixed_list_node_pointers *sentinel = &m_list.m_end;
	fixed_list_node_pointers *lower = m_list.m_end.next;
	while (lower != sentinel && static_cast<Node *>(lower)->value.first < key)
		lower = lower->next;
	fixed_list_node_pointers *upper = lower;
	while (upper != sentinel && !(key < static_cast<Node *>(upper)->value.first))
		upper = upper->next;
	result.first.debug.ptr = lower;
	result.second.debug.ptr = upper;
	return result;
}

// 0x3abe48 fuz::fixed_map<EMenu, CMenuManager::SMenuHelper, 6, less<EMenu>, ri::fuz_container_failure_policy>::insert
struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____bool_ fuz__fixed_map_EMenu__CMenuManager__SMenuHelper__6__less_EMenu___ri__fuz_container_failure_policy_::insert(struct pair_const_EMenu_CMenuManager__SMenuHelper_ &val) {
	auto found = equal_range(val.first);
	using Node = std::remove_pointer_t<decltype(found.first.debug.data)>;
	decltype(insert(val)) result;
	if (found.first.debug.ptr == found.second.debug.ptr) {
		fixed_list_node_pointers *pos = found.first.debug.ptr;
		Node *node = static_cast<Node *>(m_list.m_allocator.m_next_free);
		::new (&node->value) decltype(node->value)(val);
		if (m_list.m_allocator.m_num_freed == 0) {
			m_list.m_allocator.m_next_free = node + 1;
		} else {
			m_list.m_allocator.m_next_free = node->prev;
			m_list.m_allocator.m_num_freed--;
		}
		m_list.m_allocator.m_size++;
		node->next = pos;
		node->prev = pos->prev;
		pos->prev->next = node;
		pos->prev = node;
		result.first.debug.ptr = node;
		result.second = false;
	} else {
		Node *existing = static_cast<Node *>(found.first.debug.ptr);
		existing->value.second.m_fileChunker = val.second.m_fileChunker;
		existing->value.second.m_piChunkBuffer = val.second.m_piChunkBuffer;
		existing->value.second.m_piMenuGui = val.second.m_piMenuGui;
		existing->value.second.m_piViewer = val.second.m_piViewer;
		existing->value.second.m_textID = val.second.m_textID;
		existing->value.second.m_bLoading = val.second.m_bLoading;
		memcpy(existing->value.second.m_szMenuFilename, val.second.m_szMenuFilename, sizeof existing->value.second.m_szMenuFilename);
		result.first.debug.ptr = existing;
		result.second = true;
	}
	return result;
}

// 0x3abf40 fuz::fixed_map<EMenu, CMenuManager::SMenuHelper, 6, less<EMenu>, ri::fuz_container_failure_policy>::equal_range
struct pair_fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_EMenu_CMenuManager__SMenuHelper__6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ fuz__fixed_map_EMenu__CMenuManager__SMenuHelper__6__less_EMenu___ri__fuz_container_failure_policy_::equal_range__c(EMenu &key) {
	decltype(equal_range__c(key)) result;
	using Node = std::remove_pointer_t<decltype(result.first.debug.data)>;
	fixed_list_node_pointers *sentinel = &m_list.m_end;
	fixed_list_node_pointers *lower = m_list.m_end.next;
	while (lower != sentinel && static_cast<Node *>(lower)->value.first < key)
		lower = lower->next;
	fixed_list_node_pointers *upper = lower;
	while (upper != sentinel && !(key < static_cast<Node *>(upper)->value.first))
		upper = upper->next;
	result.first.debug.ptr = lower;
	result.second.debug.ptr = upper;
	return result;
}

// 0x3b4958 fuz::fixed_map<hamster::CAutoPtr<IVehicle, int>, CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters, 8, less<hamster::CAutoPtr<IVehicle, int> >, ri::fuz_container_failure_policy>::equal_range
struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_IVehicle_int__CCharacterManager__CCharEnterExitManager__SCharEnterExitCharacters__8_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_IVehicle_int__CCharacterManager__CCharEnterExitManager__SCharEnterExitCharacters__8_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ fuz__fixed_map_hamster__CAutoPtr_IVehicle__int___CCharacterManager__CCharEnterExitManager__SCharEnterExitCharacters__8__less_hamster__CAutoPtr_IVehicle__int_____ri__fuz_container_failure_policy_::equal_range(struct CAutoPtr_IVehicle_int_ &key) {
	decltype(equal_range(key)) result;
	using Node = std::remove_pointer_t<decltype(result.first.debug.data)>;
	fixed_list_node_pointers *sentinel = &m_list.m_end;
	fixed_list_node_pointers *lower = m_list.m_end.next;
	while (lower != sentinel && (uintptr_t)static_cast<Node *>(lower)->value.first.m_pPointer < (uintptr_t)key.m_pPointer)
		lower = lower->next;
	fixed_list_node_pointers *upper = lower;
	while (upper != sentinel && !((uintptr_t)key.m_pPointer < (uintptr_t)static_cast<Node *>(upper)->value.first.m_pPointer))
		upper = upper->next;
	result.first.debug.ptr = lower;
	result.second.debug.ptr = upper;
	return result;
}

// 0x3b49f8 fuz::fixed_map<hamster::CAutoPtr<IVehicle, int>, CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters, 8, less<hamster::CAutoPtr<IVehicle, int> >, ri::fuz_container_failure_policy>::operator[]
struct CCharacterManager__CCharEnterExitManager__SCharEnterExitCharacters &fuz__fixed_map_hamster__CAutoPtr_IVehicle__int___CCharacterManager__CCharEnterExitManager__SCharEnterExitCharacters__8__less_hamster__CAutoPtr_IVehicle__int_____ri__fuz_container_failure_policy_::operator[](struct CAutoPtr_IVehicle_int_ &key) {
	auto found = equal_range(key);
	using Node = std::remove_pointer_t<decltype(found.first.debug.data)>;
	Node *node = static_cast<Node *>(found.first.debug.ptr);
	if (found.first.debug.ptr == found.second.debug.ptr) {
		fixed_list_node_pointers *pos = found.first.debug.ptr;
		node = static_cast<Node *>(m_list.m_allocator.m_next_free);
		node->value.first = key;
		auto &chars = node->value.second.m_enterExitCharacters.m_list;
		chars.m_allocator.m_next_free = reinterpret_cast<fixed_list_node_pointers *>(&chars.m_allocator.m_array[0]);
		chars.m_allocator.m_num_freed = 0;
		chars.m_allocator.m_size = 0;
		chars.m_end.prev = &chars.m_end;
		chars.m_end.next = &chars.m_end;
		if (m_list.m_allocator.m_num_freed == 0) {
			m_list.m_allocator.m_next_free = node + 1;
		} else {
			m_list.m_allocator.m_next_free = node->prev;
			m_list.m_allocator.m_num_freed--;
		}
		m_list.m_allocator.m_size++;
		node->next = pos;
		node->prev = pos->prev;
		pos->prev->next = node;
		pos->prev = node;
	}
	return node->value.second;
}

// 0x3b4c10 fuz::fixed_map<hamster::CAutoPtr<IVehicle, int>, CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters, 8, less<hamster::CAutoPtr<IVehicle, int> >, ri::fuz_container_failure_policy>::equal_range
struct pair_fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_IVehicle_int__CCharacterManager__CCharEnterExitManager__SCharEnterExitCharacters__8_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_hamster__CAutoPtr_IVehicle_int__CCharacterManager__CCharEnterExitManager__SCharEnterExitCharacters__8_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ fuz__fixed_map_hamster__CAutoPtr_IVehicle__int___CCharacterManager__CCharEnterExitManager__SCharEnterExitCharacters__8__less_hamster__CAutoPtr_IVehicle__int_____ri__fuz_container_failure_policy_::equal_range__c(struct CAutoPtr_IVehicle_int_ &key) {
	decltype(equal_range__c(key)) result;
	using Node = std::remove_pointer_t<decltype(result.first.debug.data)>;
	fixed_list_node_pointers *sentinel = &m_list.m_end;
	fixed_list_node_pointers *lower = m_list.m_end.next;
	while (lower != sentinel && (uintptr_t)static_cast<Node *>(lower)->value.first.m_pPointer < (uintptr_t)key.m_pPointer)
		lower = lower->next;
	fixed_list_node_pointers *upper = lower;
	while (upper != sentinel && !((uintptr_t)key.m_pPointer < (uintptr_t)static_cast<Node *>(upper)->value.first.m_pPointer))
		upper = upper->next;
	result.first.debug.ptr = lower;
	result.second.debug.ptr = upper;
	return result;
}

// 0x3b4cb0 fuz::fixed_map<EVehicleDoor, hamster::CAutoPtr<ICharacter, int>, 4, less<EVehicleDoor>, ri::fuz_container_failure_policy>::equal_range
struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EVehicleDoor_hamster__CAutoPtr_ICharacter_int____4_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EVehicleDoor_hamster__CAutoPtr_ICharacter_int____4_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ fuz__fixed_map_EVehicleDoor__hamster__CAutoPtr_ICharacter__int___4__less_EVehicleDoor___ri__fuz_container_failure_policy_::equal_range(EVehicleDoor &key) {
	decltype(equal_range(key)) result;
	using Node = std::remove_pointer_t<decltype(result.first.debug.data)>;
	fixed_list_node_pointers *sentinel = &m_list.m_end;
	fixed_list_node_pointers *lower = m_list.m_end.next;
	while (lower != sentinel && static_cast<Node *>(lower)->value.first < key)
		lower = lower->next;
	fixed_list_node_pointers *upper = lower;
	while (upper != sentinel && !(key < static_cast<Node *>(upper)->value.first))
		upper = upper->next;
	result.first.debug.ptr = lower;
	result.second.debug.ptr = upper;
	return result;
}

// 0x3b4d40 fuz::fixed_map<EVehicleDoor, hamster::CAutoPtr<ICharacter, int>, 4, less<EVehicleDoor>, ri::fuz_container_failure_policy>::operator[]
struct CAutoPtr_ICharacter_int_ &fuz__fixed_map_EVehicleDoor__hamster__CAutoPtr_ICharacter__int___4__less_EVehicleDoor___ri__fuz_container_failure_policy_::operator[](EVehicleDoor &key) {
	auto found = equal_range(key);
	using Node = std::remove_pointer_t<decltype(found.first.debug.data)>;
	Node *node = static_cast<Node *>(found.first.debug.ptr);
	if (found.first.debug.ptr == found.second.debug.ptr) {
		fixed_list_node_pointers *pos = found.first.debug.ptr;
		node = static_cast<Node *>(m_list.m_allocator.m_next_free);
		node->value.first = key;
		node->value.second = {};
		if (m_list.m_allocator.m_num_freed == 0) {
			m_list.m_allocator.m_next_free = node + 1;
		} else {
			m_list.m_allocator.m_next_free = node->prev;
			m_list.m_allocator.m_num_freed--;
		}
		m_list.m_allocator.m_size++;
		node->next = pos;
		node->prev = pos->prev;
		pos->prev->next = node;
		pos->prev = node;
	}
	return node->value.second;
}

// 0x3b4e10 fuz::fixed_map<EVehicleDoor, hamster::CAutoPtr<ICharacter, int>, 4, less<EVehicleDoor>, ri::fuz_container_failure_policy>::equal_range
struct pair_fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_EVehicleDoor_hamster__CAutoPtr_ICharacter_int____4_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_EVehicleDoor_hamster__CAutoPtr_ICharacter_int____4_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ fuz__fixed_map_EVehicleDoor__hamster__CAutoPtr_ICharacter__int___4__less_EVehicleDoor___ri__fuz_container_failure_policy_::equal_range__c(EVehicleDoor &key) {
	decltype(equal_range__c(key)) result;
	using Node = std::remove_pointer_t<decltype(result.first.debug.data)>;
	fixed_list_node_pointers *sentinel = &m_list.m_end;
	fixed_list_node_pointers *lower = m_list.m_end.next;
	while (lower != sentinel && static_cast<Node *>(lower)->value.first < key)
		lower = lower->next;
	fixed_list_node_pointers *upper = lower;
	while (upper != sentinel && !(key < static_cast<Node *>(upper)->value.first))
		upper = upper->next;
	result.first.debug.ptr = lower;
	result.second.debug.ptr = upper;
	return result;
}

// 0x3bf5d8 fuz::fixed_map<unsigned short, unsigned short, 256, less<unsigned short>, ri::fuz_container_failure_policy>::equal_range
struct pair_fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__256_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__256_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ fuz__fixed_map_unsigned_short__unsigned_short__256__less_unsigned_short___ri__fuz_container_failure_policy_::equal_range(SpooledEntryID &key) {
	decltype(equal_range(key)) result;
	using Node = std::remove_pointer_t<decltype(result.first.debug.data)>;
	fixed_list_node_pointers *sentinel = &m_list.m_end;
	fixed_list_node_pointers *lower = m_list.m_end.next;
	while (lower != sentinel && static_cast<Node *>(lower)->value.first < key)
		lower = lower->next;
	fixed_list_node_pointers *upper = lower;
	while (upper != sentinel && !(key < static_cast<Node *>(upper)->value.first))
		upper = upper->next;
	result.first.debug.ptr = lower;
	result.second.debug.ptr = upper;
	return result;
}

// 0x3bf678 fuz::fixed_map<unsigned short, unsigned short, 256, less<unsigned short>, ri::fuz_container_failure_policy>::equal_range
struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__256_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__256_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ fuz__fixed_map_unsigned_short__unsigned_short__256__less_unsigned_short___ri__fuz_container_failure_policy_::equal_range__c(SpooledEntryID &key) {
	decltype(equal_range__c(key)) result;
	using Node = std::remove_pointer_t<decltype(result.first.debug.data)>;
	fixed_list_node_pointers *sentinel = &m_list.m_end;
	fixed_list_node_pointers *lower = m_list.m_end.next;
	while (lower != sentinel && static_cast<Node *>(lower)->value.first < key)
		lower = lower->next;
	fixed_list_node_pointers *upper = lower;
	while (upper != sentinel && !(key < static_cast<Node *>(upper)->value.first))
		upper = upper->next;
	result.first.debug.ptr = lower;
	result.second.debug.ptr = upper;
	return result;
}

// 0x3bf718 fuz::fixed_map<unsigned short, unsigned short, 256, less<unsigned short>, ri::fuz_container_failure_policy>::insert
struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__256_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____bool_ fuz__fixed_map_unsigned_short__unsigned_short__256__less_unsigned_short___ri__fuz_container_failure_policy_::insert(struct pair_const_short_unsigned_int_short_unsigned_int_ &val) {
	auto found = equal_range__c(val.first);
	using Node = std::remove_pointer_t<decltype(found.first.debug.data)>;
	decltype(insert(val)) result;
	if (found.first.debug.ptr == found.second.debug.ptr) {
		fixed_list_node_pointers *pos = found.first.debug.ptr;
		Node *node = static_cast<Node *>(m_list.m_allocator.m_next_free);
		::new (&node->value) decltype(node->value)(val);
		if (m_list.m_allocator.m_num_freed == 0) {
			m_list.m_allocator.m_next_free = node + 1;
		} else {
			m_list.m_allocator.m_next_free = node->prev;
			m_list.m_allocator.m_num_freed--;
		}
		m_list.m_allocator.m_size++;
		node->next = pos;
		node->prev = pos->prev;
		pos->prev->next = node;
		pos->prev = node;
		result.first.debug.ptr = node;
		result.second = false;
	} else {
		Node *existing = static_cast<Node *>(found.first.debug.ptr);
		existing->value.second = val.second;
		result.first.debug.ptr = existing;
		result.second = true;
	}
	return result;
}

// 0x3c0de0 fuz::fixed_map<unsigned short, unsigned short, 16, less<unsigned short>, ri::fuz_container_failure_policy>::equal_range
struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ fuz__fixed_map_unsigned_short__unsigned_short__16__less_unsigned_short___ri__fuz_container_failure_policy_::equal_range(SpooledEntryID &key) {
	decltype(equal_range(key)) result;
	using Node = std::remove_pointer_t<decltype(result.first.debug.data)>;
	fixed_list_node_pointers *sentinel = &m_list.m_end;
	fixed_list_node_pointers *lower = m_list.m_end.next;
	while (lower != sentinel && static_cast<Node *>(lower)->value.first < key)
		lower = lower->next;
	fixed_list_node_pointers *upper = lower;
	while (upper != sentinel && !(key < static_cast<Node *>(upper)->value.first))
		upper = upper->next;
	result.first.debug.ptr = lower;
	result.second.debug.ptr = upper;
	return result;
}

// 0x3c0e80 fuz::fixed_map<unsigned short, unsigned short, 16, less<unsigned short>, ri::fuz_container_failure_policy>::insert
struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____bool_ fuz__fixed_map_unsigned_short__unsigned_short__16__less_unsigned_short___ri__fuz_container_failure_policy_::insert(struct pair_const_short_unsigned_int_short_unsigned_int_ &val) {
	auto found = equal_range(val.first);
	using Node = std::remove_pointer_t<decltype(found.first.debug.data)>;
	decltype(insert(val)) result;
	if (found.first.debug.ptr == found.second.debug.ptr) {
		fixed_list_node_pointers *pos = found.first.debug.ptr;
		Node *node = static_cast<Node *>(m_list.m_allocator.m_next_free);
		::new (&node->value) decltype(node->value)(val);
		if (m_list.m_allocator.m_num_freed == 0) {
			m_list.m_allocator.m_next_free = node + 1;
		} else {
			m_list.m_allocator.m_next_free = node->prev;
			m_list.m_allocator.m_num_freed--;
		}
		m_list.m_allocator.m_size++;
		node->next = pos;
		node->prev = pos->prev;
		pos->prev->next = node;
		pos->prev = node;
		result.first.debug.ptr = node;
		result.second = false;
	} else {
		Node *existing = static_cast<Node *>(found.first.debug.ptr);
		existing->value.second = val.second;
		result.first.debug.ptr = existing;
		result.second = true;
	}
	return result;
}

// 0x3c0f60 fuz::fixed_map<unsigned short, unsigned short, 16, less<unsigned short>, ri::fuz_container_failure_policy>::equal_range
struct pair_fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ fuz__fixed_map_unsigned_short__unsigned_short__16__less_unsigned_short___ri__fuz_container_failure_policy_::equal_range__c(SpooledEntryID &key) {
	decltype(equal_range__c(key)) result;
	using Node = std::remove_pointer_t<decltype(result.first.debug.data)>;
	fixed_list_node_pointers *sentinel = &m_list.m_end;
	fixed_list_node_pointers *lower = m_list.m_end.next;
	while (lower != sentinel && static_cast<Node *>(lower)->value.first < key)
		lower = lower->next;
	fixed_list_node_pointers *upper = lower;
	while (upper != sentinel && !(key < static_cast<Node *>(upper)->value.first))
		upper = upper->next;
	result.first.debug.ptr = lower;
	result.second.debug.ptr = upper;
	return result;
}

// 0x3c1000 fuz::fixed_map<unsigned short, unsigned short, 16, less<unsigned short>, ri::fuz_container_failure_policy>::operator[]
SpooledEntryID &fuz__fixed_map_unsigned_short__unsigned_short__16__less_unsigned_short___ri__fuz_container_failure_policy_::operator[](SpooledEntryID &key) {
	auto found = equal_range(key);
	using Node = std::remove_pointer_t<decltype(found.first.debug.data)>;
	Node *node = static_cast<Node *>(found.first.debug.ptr);
	if (found.first.debug.ptr == found.second.debug.ptr) {
		fixed_list_node_pointers *pos = found.first.debug.ptr;
		node = static_cast<Node *>(m_list.m_allocator.m_next_free);
		node->value.first = key;
		node->value.second = {};
		if (m_list.m_allocator.m_num_freed == 0) {
			m_list.m_allocator.m_next_free = node + 1;
		} else {
			m_list.m_allocator.m_next_free = node->prev;
			m_list.m_allocator.m_num_freed--;
		}
		m_list.m_allocator.m_size++;
		node->next = pos;
		node->prev = pos->prev;
		pos->prev->next = node;
		pos->prev = node;
	}
	return node->value.second;
}

// 0x3c10c8 fuz::fixed_map<unsigned short, hamster::CAutoPtr<IChunkBuffer, int>, 16, less<unsigned short>, ri::fuz_container_failure_policy>::equal_range
struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_hamster__CAutoPtr_IChunkBuffer_int____16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_hamster__CAutoPtr_IChunkBuffer_int____16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ fuz__fixed_map_unsigned_short__hamster__CAutoPtr_IChunkBuffer__int___16__less_unsigned_short___ri__fuz_container_failure_policy_::equal_range(SpooledEntryID &key) {
	decltype(equal_range(key)) result;
	using Node = std::remove_pointer_t<decltype(result.first.debug.data)>;
	fixed_list_node_pointers *sentinel = &m_list.m_end;
	fixed_list_node_pointers *lower = m_list.m_end.next;
	while (lower != sentinel && static_cast<Node *>(lower)->value.first < key)
		lower = lower->next;
	fixed_list_node_pointers *upper = lower;
	while (upper != sentinel && !(key < static_cast<Node *>(upper)->value.first))
		upper = upper->next;
	result.first.debug.ptr = lower;
	result.second.debug.ptr = upper;
	return result;
}

// 0x3c1168 fuz::fixed_map<unsigned short, hamster::CAutoPtr<IChunkBuffer, int>, 16, less<unsigned short>, ri::fuz_container_failure_policy>::operator[]
struct CAutoPtr_IChunkBuffer_int_ &fuz__fixed_map_unsigned_short__hamster__CAutoPtr_IChunkBuffer__int___16__less_unsigned_short___ri__fuz_container_failure_policy_::operator[](SpooledEntryID &key) {
	auto found = equal_range(key);
	using Node = std::remove_pointer_t<decltype(found.first.debug.data)>;
	Node *node = static_cast<Node *>(found.first.debug.ptr);
	if (found.first.debug.ptr == found.second.debug.ptr) {
		fixed_list_node_pointers *pos = found.first.debug.ptr;
		node = static_cast<Node *>(m_list.m_allocator.m_next_free);
		node->value.first = key;
		node->value.second = {};
		if (m_list.m_allocator.m_num_freed == 0) {
			m_list.m_allocator.m_next_free = node + 1;
		} else {
			m_list.m_allocator.m_next_free = node->prev;
			m_list.m_allocator.m_num_freed--;
		}
		m_list.m_allocator.m_size++;
		node->next = pos;
		node->prev = pos->prev;
		pos->prev->next = node;
		pos->prev = node;
	}
	return node->value.second;
}

// 0x3c1238 fuz::fixed_map<unsigned short, hamster::CAutoPtr<IChunkBuffer, int>, 16, less<unsigned short>, ri::fuz_container_failure_policy>::equal_range
struct pair_fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_hamster__CAutoPtr_IChunkBuffer_int____16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_hamster__CAutoPtr_IChunkBuffer_int____16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ fuz__fixed_map_unsigned_short__hamster__CAutoPtr_IChunkBuffer__int___16__less_unsigned_short___ri__fuz_container_failure_policy_::equal_range__c(SpooledEntryID &key) {
	decltype(equal_range__c(key)) result;
	using Node = std::remove_pointer_t<decltype(result.first.debug.data)>;
	fixed_list_node_pointers *sentinel = &m_list.m_end;
	fixed_list_node_pointers *lower = m_list.m_end.next;
	while (lower != sentinel && static_cast<Node *>(lower)->value.first < key)
		lower = lower->next;
	fixed_list_node_pointers *upper = lower;
	while (upper != sentinel && !(key < static_cast<Node *>(upper)->value.first))
		upper = upper->next;
	result.first.debug.ptr = lower;
	result.second.debug.ptr = upper;
	return result;
}

// 0x3c12d8 fuz::fixed_map<unsigned short, hamster::CAutoPtr<IChunkBuffer, int>, 16, less<unsigned short>, ri::fuz_container_failure_policy>::insert
struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_hamster__CAutoPtr_IChunkBuffer_int____16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____bool_ fuz__fixed_map_unsigned_short__hamster__CAutoPtr_IChunkBuffer__int___16__less_unsigned_short___ri__fuz_container_failure_policy_::insert(struct pair_const_short_unsigned_int_hamster__CAutoPtr_IChunkBuffer_int___ &val) {
	auto found = equal_range(val.first);
	using Node = std::remove_pointer_t<decltype(found.first.debug.data)>;
	decltype(insert(val)) result;
	if (found.first.debug.ptr == found.second.debug.ptr) {
		fixed_list_node_pointers *pos = found.first.debug.ptr;
		Node *node = static_cast<Node *>(m_list.m_allocator.m_next_free);
		::new (&node->value) decltype(node->value)(val);
		if (m_list.m_allocator.m_num_freed == 0) {
			m_list.m_allocator.m_next_free = node + 1;
		} else {
			m_list.m_allocator.m_next_free = node->prev;
			m_list.m_allocator.m_num_freed--;
		}
		m_list.m_allocator.m_size++;
		node->next = pos;
		node->prev = pos->prev;
		pos->prev->next = node;
		pos->prev = node;
		result.first.debug.ptr = node;
		result.second = false;
	} else {
		Node *existing = static_cast<Node *>(found.first.debug.ptr);
		existing->value.second = val.second;
		result.first.debug.ptr = existing;
		result.second = true;
	}
	return result;
}

// 0x3c1e20 fuz::fixed_map<unsigned short, unsigned short, 10, less<unsigned short>, ri::fuz_container_failure_policy>::equal_range
struct pair_fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__10_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__10_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ fuz__fixed_map_unsigned_short__unsigned_short__10__less_unsigned_short___ri__fuz_container_failure_policy_::equal_range(SpooledEntryID &key) {
	decltype(equal_range(key)) result;
	using Node = std::remove_pointer_t<decltype(result.first.debug.data)>;
	fixed_list_node_pointers *sentinel = &m_list.m_end;
	fixed_list_node_pointers *lower = m_list.m_end.next;
	while (lower != sentinel && static_cast<Node *>(lower)->value.first < key)
		lower = lower->next;
	fixed_list_node_pointers *upper = lower;
	while (upper != sentinel && !(key < static_cast<Node *>(upper)->value.first))
		upper = upper->next;
	result.first.debug.ptr = lower;
	result.second.debug.ptr = upper;
	return result;
}

// 0x3c1ec0 fuz::fixed_map<unsigned short, unsigned short, 10, less<unsigned short>, ri::fuz_container_failure_policy>::equal_range
struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__10_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__10_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ fuz__fixed_map_unsigned_short__unsigned_short__10__less_unsigned_short___ri__fuz_container_failure_policy_::equal_range__c(SpooledEntryID &key) {
	decltype(equal_range__c(key)) result;
	using Node = std::remove_pointer_t<decltype(result.first.debug.data)>;
	fixed_list_node_pointers *sentinel = &m_list.m_end;
	fixed_list_node_pointers *lower = m_list.m_end.next;
	while (lower != sentinel && static_cast<Node *>(lower)->value.first < key)
		lower = lower->next;
	fixed_list_node_pointers *upper = lower;
	while (upper != sentinel && !(key < static_cast<Node *>(upper)->value.first))
		upper = upper->next;
	result.first.debug.ptr = lower;
	result.second.debug.ptr = upper;
	return result;
}

// 0x3c1f60 fuz::fixed_map<unsigned short, unsigned short, 10, less<unsigned short>, ri::fuz_container_failure_policy>::insert
struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__10_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____bool_ fuz__fixed_map_unsigned_short__unsigned_short__10__less_unsigned_short___ri__fuz_container_failure_policy_::insert(struct pair_const_short_unsigned_int_short_unsigned_int_ &val) {
	auto found = equal_range__c(val.first);
	using Node = std::remove_pointer_t<decltype(found.first.debug.data)>;
	decltype(insert(val)) result;
	if (found.first.debug.ptr == found.second.debug.ptr) {
		fixed_list_node_pointers *pos = found.first.debug.ptr;
		Node *node = static_cast<Node *>(m_list.m_allocator.m_next_free);
		::new (&node->value) decltype(node->value)(val);
		if (m_list.m_allocator.m_num_freed == 0) {
			m_list.m_allocator.m_next_free = node + 1;
		} else {
			m_list.m_allocator.m_next_free = node->prev;
			m_list.m_allocator.m_num_freed--;
		}
		m_list.m_allocator.m_size++;
		node->next = pos;
		node->prev = pos->prev;
		pos->prev->next = node;
		pos->prev = node;
		result.first.debug.ptr = node;
		result.second = false;
	} else {
		Node *existing = static_cast<Node *>(found.first.debug.ptr);
		existing->value.second = val.second;
		result.first.debug.ptr = existing;
		result.second = true;
	}
	return result;
}

// 0x3c20e8 fuz::fixed_map<unsigned short, unsigned short, 64, less<unsigned short>, ri::fuz_container_failure_policy>::~fixed_map
fuz__fixed_map_unsigned_short__unsigned_short__64__less_unsigned_short___ri__fuz_container_failure_policy_::~fuz__fixed_map_unsigned_short__unsigned_short__64__less_unsigned_short___ri__fuz_container_failure_policy_() {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__64_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;
  
  pfVar2 = &(this->m_list).m_end;
  pfVar1 = (this->m_list).m_end.next;
  if (pfVar1 != pfVar2) {
    for (pfVar1 = pfVar1->next; pfVar1 != pfVar2; pfVar1 = pfVar1->next) {
    }
  }
  return;
}

// 0x3c2140 fuz::fixed_map<unsigned short, unsigned short, 64, less<unsigned short>, ri::fuz_container_failure_policy>::equal_range
struct pair_fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__64_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__64_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ fuz__fixed_map_unsigned_short__unsigned_short__64__less_unsigned_short___ri__fuz_container_failure_policy_::equal_range(SpooledEntryID &key) {
	decltype(equal_range(key)) result;
	using Node = std::remove_pointer_t<decltype(result.first.debug.data)>;
	fixed_list_node_pointers *sentinel = &m_list.m_end;
	fixed_list_node_pointers *lower = m_list.m_end.next;
	while (lower != sentinel && static_cast<Node *>(lower)->value.first < key)
		lower = lower->next;
	fixed_list_node_pointers *upper = lower;
	while (upper != sentinel && !(key < static_cast<Node *>(upper)->value.first))
		upper = upper->next;
	result.first.debug.ptr = lower;
	result.second.debug.ptr = upper;
	return result;
}

// 0x3c21e0 fuz::fixed_map<unsigned short, unsigned short, 64, less<unsigned short>, ri::fuz_container_failure_policy>::insert
struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__64_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____bool_ fuz__fixed_map_unsigned_short__unsigned_short__64__less_unsigned_short___ri__fuz_container_failure_policy_::insert(struct pair_const_short_unsigned_int_short_unsigned_int_ &val) {
	auto found = equal_range__c(val.first);
	using Node = std::remove_pointer_t<decltype(found.first.debug.data)>;
	decltype(insert(val)) result;
	if (found.first.debug.ptr == found.second.debug.ptr) {
		fixed_list_node_pointers *pos = found.first.debug.ptr;
		Node *node = static_cast<Node *>(m_list.m_allocator.m_next_free);
		::new (&node->value) decltype(node->value)(val);
		if (m_list.m_allocator.m_num_freed == 0) {
			m_list.m_allocator.m_next_free = node + 1;
		} else {
			m_list.m_allocator.m_next_free = node->prev;
			m_list.m_allocator.m_num_freed--;
		}
		m_list.m_allocator.m_size++;
		node->next = pos;
		node->prev = pos->prev;
		pos->prev->next = node;
		pos->prev = node;
		result.first.debug.ptr = node;
		result.second = false;
	} else {
		Node *existing = static_cast<Node *>(found.first.debug.ptr);
		existing->value.second = val.second;
		result.first.debug.ptr = existing;
		result.second = true;
	}
	return result;
}

// 0x3c25e8 fuz::fixed_map<unsigned short, unsigned short, 64, less<unsigned short>, ri::fuz_container_failure_policy>::equal_range
struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__64_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__64_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ fuz__fixed_map_unsigned_short__unsigned_short__64__less_unsigned_short___ri__fuz_container_failure_policy_::equal_range__c(SpooledEntryID &key) {
	decltype(equal_range__c(key)) result;
	using Node = std::remove_pointer_t<decltype(result.first.debug.data)>;
	fixed_list_node_pointers *sentinel = &m_list.m_end;
	fixed_list_node_pointers *lower = m_list.m_end.next;
	while (lower != sentinel && static_cast<Node *>(lower)->value.first < key)
		lower = lower->next;
	fixed_list_node_pointers *upper = lower;
	while (upper != sentinel && !(key < static_cast<Node *>(upper)->value.first))
		upper = upper->next;
	result.first.debug.ptr = lower;
	result.second.debug.ptr = upper;
	return result;
}

// 0x3c7400 fuz::fixed_map<unsigned int, chunk_buffer::SManagerAndModule, 16, less<unsigned int>, ri::fuz_container_failure_policy>::equal_range
struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_unsigned_int_chunk_buffer__SManagerAndModule__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_unsigned_int_chunk_buffer__SManagerAndModule__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ fuz__fixed_map_unsigned_int__chunk_buffer__SManagerAndModule__16__less_unsigned_int___ri__fuz_container_failure_policy_::equal_range(uint32 &key) {
	decltype(equal_range(key)) result;
	using Node = std::remove_pointer_t<decltype(result.first.debug.data)>;
	fixed_list_node_pointers *sentinel = &m_list.m_end;
	fixed_list_node_pointers *lower = m_list.m_end.next;
	while (lower != sentinel && static_cast<Node *>(lower)->value.first < key)
		lower = lower->next;
	fixed_list_node_pointers *upper = lower;
	while (upper != sentinel && !(key < static_cast<Node *>(upper)->value.first))
		upper = upper->next;
	result.first.debug.ptr = lower;
	result.second.debug.ptr = upper;
	return result;
}

// 0x3c76d0 fuz::fixed_map<unsigned int, chunk_buffer::SManagerAndModule, 16, less<unsigned int>, ri::fuz_container_failure_policy>::operator[]
struct SManagerAndModule &fuz__fixed_map_unsigned_int__chunk_buffer__SManagerAndModule__16__less_unsigned_int___ri__fuz_container_failure_policy_::operator[](uint32 &key) {
	auto found = equal_range(key);
	using Node = std::remove_pointer_t<decltype(found.first.debug.data)>;
	Node *node = static_cast<Node *>(found.first.debug.ptr);
	if (found.first.debug.ptr == found.second.debug.ptr) {
		fixed_list_node_pointers *pos = found.first.debug.ptr;
		node = static_cast<Node *>(m_list.m_allocator.m_next_free);
		node->value.first = key;
		node->value.second = {};
		if (m_list.m_allocator.m_num_freed == 0) {
			m_list.m_allocator.m_next_free = node + 1;
		} else {
			m_list.m_allocator.m_next_free = node->prev;
			m_list.m_allocator.m_num_freed--;
		}
		m_list.m_allocator.m_size++;
		node->next = pos;
		node->prev = pos->prev;
		pos->prev->next = node;
		pos->prev = node;
	}
	return node->value.second;
}

// 0x3c9d60 fuz::fixed_map<EInputAction, CInputMap::SButton, 16, less<EInputAction>, ri::fuz_container_failure_policy>::equal_range
struct pair_fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_EInputAction_CInputMap__SButton__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_EInputAction_CInputMap__SButton__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ fuz__fixed_map_EInputAction__CInputMap__SButton__16__less_EInputAction___ri__fuz_container_failure_policy_::equal_range(EInputAction &key) {
	decltype(equal_range(key)) result;
	using Node = std::remove_pointer_t<decltype(result.first.debug.data)>;
	fixed_list_node_pointers *sentinel = &m_list.m_end;
	fixed_list_node_pointers *lower = m_list.m_end.next;
	while (lower != sentinel && static_cast<Node *>(lower)->value.first < key)
		lower = lower->next;
	fixed_list_node_pointers *upper = lower;
	while (upper != sentinel && !(key < static_cast<Node *>(upper)->value.first))
		upper = upper->next;
	result.first.debug.ptr = lower;
	result.second.debug.ptr = upper;
	return result;
}

// 0x3c9df0 fuz::fixed_map<EInputAction, hamster::CAutoPtr<IInput, int>, 16, less<EInputAction>, ri::fuz_container_failure_policy>::equal_range
struct pair_fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_EInputAction_hamster__CAutoPtr_IInput_int____16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_EInputAction_hamster__CAutoPtr_IInput_int____16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ fuz__fixed_map_EInputAction__hamster__CAutoPtr_IInput__int___16__less_EInputAction___ri__fuz_container_failure_policy_::equal_range(EInputAction &key) {
	decltype(equal_range(key)) result;
	using Node = std::remove_pointer_t<decltype(result.first.debug.data)>;
	fixed_list_node_pointers *sentinel = &m_list.m_end;
	fixed_list_node_pointers *lower = m_list.m_end.next;
	while (lower != sentinel && static_cast<Node *>(lower)->value.first < key)
		lower = lower->next;
	fixed_list_node_pointers *upper = lower;
	while (upper != sentinel && !(key < static_cast<Node *>(upper)->value.first))
		upper = upper->next;
	result.first.debug.ptr = lower;
	result.second.debug.ptr = upper;
	return result;
}

// 0x3c9e80 fuz::fixed_map<EInputAction, hamster::CAutoPtr<IStickInput, int>, 16, less<EInputAction>, ri::fuz_container_failure_policy>::equal_range
struct pair_fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_EInputAction_hamster__CAutoPtr_IStickInput_int____16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_EInputAction_hamster__CAutoPtr_IStickInput_int____16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ fuz__fixed_map_EInputAction__hamster__CAutoPtr_IStickInput__int___16__less_EInputAction___ri__fuz_container_failure_policy_::equal_range(EInputAction &key) {
	decltype(equal_range(key)) result;
	using Node = std::remove_pointer_t<decltype(result.first.debug.data)>;
	fixed_list_node_pointers *sentinel = &m_list.m_end;
	fixed_list_node_pointers *lower = m_list.m_end.next;
	while (lower != sentinel && static_cast<Node *>(lower)->value.first < key)
		lower = lower->next;
	fixed_list_node_pointers *upper = lower;
	while (upper != sentinel && !(key < static_cast<Node *>(upper)->value.first))
		upper = upper->next;
	result.first.debug.ptr = lower;
	result.second.debug.ptr = upper;
	return result;
}

// 0x3ca040 fuz::fixed_map<EInputAction, CInputMap::SButton, 16, less<EInputAction>, ri::fuz_container_failure_policy>::operator[]
struct SButton &fuz__fixed_map_EInputAction__CInputMap__SButton__16__less_EInputAction___ri__fuz_container_failure_policy_::operator[](EInputAction &key) {
	auto found = equal_range__c(key);
	using Node = std::remove_pointer_t<decltype(found.first.debug.data)>;
	Node *node = static_cast<Node *>(found.first.debug.ptr);
	if (found.first.debug.ptr == found.second.debug.ptr) {
		fixed_list_node_pointers *pos = found.first.debug.ptr;
		node = static_cast<Node *>(m_list.m_allocator.m_next_free);
		node->value.first = key;
		node->value.second = {};
		if (m_list.m_allocator.m_num_freed == 0) {
			m_list.m_allocator.m_next_free = node + 1;
		} else {
			m_list.m_allocator.m_next_free = node->prev;
			m_list.m_allocator.m_num_freed--;
		}
		m_list.m_allocator.m_size++;
		node->next = pos;
		node->prev = pos->prev;
		pos->prev->next = node;
		pos->prev = node;
	}
	return node->value.second;
}

// 0x3ca1a8 fuz::fixed_map<EInputAction, hamster::CAutoPtr<IStickInput, int>, 16, less<EInputAction>, ri::fuz_container_failure_policy>::operator[]
struct CAutoPtr_IStickInput_int_ &fuz__fixed_map_EInputAction__hamster__CAutoPtr_IStickInput__int___16__less_EInputAction___ri__fuz_container_failure_policy_::operator[](EInputAction &key) {
	auto found = equal_range__c(key);
	using Node = std::remove_pointer_t<decltype(found.first.debug.data)>;
	Node *node = static_cast<Node *>(found.first.debug.ptr);
	if (found.first.debug.ptr == found.second.debug.ptr) {
		fixed_list_node_pointers *pos = found.first.debug.ptr;
		node = static_cast<Node *>(m_list.m_allocator.m_next_free);
		node->value.first = key;
		node->value.second = {};
		if (m_list.m_allocator.m_num_freed == 0) {
			m_list.m_allocator.m_next_free = node + 1;
		} else {
			m_list.m_allocator.m_next_free = node->prev;
			m_list.m_allocator.m_num_freed--;
		}
		m_list.m_allocator.m_size++;
		node->next = pos;
		node->prev = pos->prev;
		pos->prev->next = node;
		pos->prev = node;
	}
	return node->value.second;
}

// 0x3ca278 fuz::fixed_map<EInputAction, hamster::CAutoPtr<IInput, int>, 16, less<EInputAction>, ri::fuz_container_failure_policy>::operator[]
struct CAutoPtr_IInput_int_ &fuz__fixed_map_EInputAction__hamster__CAutoPtr_IInput__int___16__less_EInputAction___ri__fuz_container_failure_policy_::operator[](EInputAction &key) {
	auto found = equal_range__c(key);
	using Node = std::remove_pointer_t<decltype(found.first.debug.data)>;
	Node *node = static_cast<Node *>(found.first.debug.ptr);
	if (found.first.debug.ptr == found.second.debug.ptr) {
		fixed_list_node_pointers *pos = found.first.debug.ptr;
		node = static_cast<Node *>(m_list.m_allocator.m_next_free);
		node->value.first = key;
		node->value.second = {};
		if (m_list.m_allocator.m_num_freed == 0) {
			m_list.m_allocator.m_next_free = node + 1;
		} else {
			m_list.m_allocator.m_next_free = node->prev;
			m_list.m_allocator.m_num_freed--;
		}
		m_list.m_allocator.m_size++;
		node->next = pos;
		node->prev = pos->prev;
		pos->prev->next = node;
		pos->prev = node;
	}
	return node->value.second;
}

// 0x3ca5a8 fuz::fixed_map<EInputAction, CInputMap::SButton, 16, less<EInputAction>, ri::fuz_container_failure_policy>::equal_range
struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EInputAction_CInputMap__SButton__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EInputAction_CInputMap__SButton__16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ fuz__fixed_map_EInputAction__CInputMap__SButton__16__less_EInputAction___ri__fuz_container_failure_policy_::equal_range__c(EInputAction &key) {
	decltype(equal_range__c(key)) result;
	using Node = std::remove_pointer_t<decltype(result.first.debug.data)>;
	fixed_list_node_pointers *sentinel = &m_list.m_end;
	fixed_list_node_pointers *lower = m_list.m_end.next;
	while (lower != sentinel && static_cast<Node *>(lower)->value.first < key)
		lower = lower->next;
	fixed_list_node_pointers *upper = lower;
	while (upper != sentinel && !(key < static_cast<Node *>(upper)->value.first))
		upper = upper->next;
	result.first.debug.ptr = lower;
	result.second.debug.ptr = upper;
	return result;
}

// 0x3ca680 fuz::fixed_map<EInputAction, hamster::CAutoPtr<IStickInput, int>, 16, less<EInputAction>, ri::fuz_container_failure_policy>::equal_range
struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EInputAction_hamster__CAutoPtr_IStickInput_int____16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EInputAction_hamster__CAutoPtr_IStickInput_int____16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ fuz__fixed_map_EInputAction__hamster__CAutoPtr_IStickInput__int___16__less_EInputAction___ri__fuz_container_failure_policy_::equal_range__c(EInputAction &key) {
	decltype(equal_range__c(key)) result;
	using Node = std::remove_pointer_t<decltype(result.first.debug.data)>;
	fixed_list_node_pointers *sentinel = &m_list.m_end;
	fixed_list_node_pointers *lower = m_list.m_end.next;
	while (lower != sentinel && static_cast<Node *>(lower)->value.first < key)
		lower = lower->next;
	fixed_list_node_pointers *upper = lower;
	while (upper != sentinel && !(key < static_cast<Node *>(upper)->value.first))
		upper = upper->next;
	result.first.debug.ptr = lower;
	result.second.debug.ptr = upper;
	return result;
}

// 0x3ca710 fuz::fixed_map<EInputAction, hamster::CAutoPtr<IInput, int>, 16, less<EInputAction>, ri::fuz_container_failure_policy>::equal_range
struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EInputAction_hamster__CAutoPtr_IInput_int____16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_EInputAction_hamster__CAutoPtr_IInput_int____16_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ fuz__fixed_map_EInputAction__hamster__CAutoPtr_IInput__int___16__less_EInputAction___ri__fuz_container_failure_policy_::equal_range__c(EInputAction &key) {
	decltype(equal_range__c(key)) result;
	using Node = std::remove_pointer_t<decltype(result.first.debug.data)>;
	fixed_list_node_pointers *sentinel = &m_list.m_end;
	fixed_list_node_pointers *lower = m_list.m_end.next;
	while (lower != sentinel && static_cast<Node *>(lower)->value.first < key)
		lower = lower->next;
	fixed_list_node_pointers *upper = lower;
	while (upper != sentinel && !(key < static_cast<Node *>(upper)->value.first))
		upper = upper->next;
	result.first.debug.ptr = lower;
	result.second.debug.ptr = upper;
	return result;
}

// 0x3cf268 fuz::fixed_map<tVehicleModelUID, void *, 12, less<tVehicleModelUID>, ri::fuz_container_failure_policy>::equal_range
struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_tVehicleModelUID_void____12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_tVehicleModelUID_void____12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ fuz__fixed_map_tVehicleModelUID__void____12__less_tVehicleModelUID___ri__fuz_container_failure_policy_::equal_range(tVehicleModelUID &key) {
	decltype(equal_range(key)) result;
	using Node = std::remove_pointer_t<decltype(result.first.debug.data)>;
	fixed_list_node_pointers *sentinel = &m_list.m_end;
	fixed_list_node_pointers *lower = m_list.m_end.next;
	while (lower != sentinel && static_cast<Node *>(lower)->value.first < key)
		lower = lower->next;
	fixed_list_node_pointers *upper = lower;
	while (upper != sentinel && !(key < static_cast<Node *>(upper)->value.first))
		upper = upper->next;
	result.first.debug.ptr = lower;
	result.second.debug.ptr = upper;
	return result;
}

// 0x3cf2f8 fuz::fixed_map<tVehicleModelUID, void *, 12, less<tVehicleModelUID>, ri::fuz_container_failure_policy>::operator[]
void *&fuz__fixed_map_tVehicleModelUID__void____12__less_tVehicleModelUID___ri__fuz_container_failure_policy_::operator[](tVehicleModelUID &key) {
	auto found = equal_range(key);
	using Node = std::remove_pointer_t<decltype(found.first.debug.data)>;
	Node *node = static_cast<Node *>(found.first.debug.ptr);
	if (found.first.debug.ptr == found.second.debug.ptr) {
		fixed_list_node_pointers *pos = found.first.debug.ptr;
		node = static_cast<Node *>(m_list.m_allocator.m_next_free);
		node->value.first = key;
		node->value.second = {};
		if (m_list.m_allocator.m_num_freed == 0) {
			m_list.m_allocator.m_next_free = node + 1;
		} else {
			m_list.m_allocator.m_next_free = node->prev;
			m_list.m_allocator.m_num_freed--;
		}
		m_list.m_allocator.m_size++;
		node->next = pos;
		node->prev = pos->prev;
		pos->prev->next = node;
		pos->prev = node;
	}
	return node->value.second;
}

// 0x3cf3c0 fuz::fixed_map<tVehicleModelUID, void *, 12, less<tVehicleModelUID>, ri::fuz_container_failure_policy>::equal_range
struct pair_fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_tVehicleModelUID_void____12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_tVehicleModelUID_void____12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ fuz__fixed_map_tVehicleModelUID__void____12__less_tVehicleModelUID___ri__fuz_container_failure_policy_::equal_range__c(tVehicleModelUID &key) {
	decltype(equal_range__c(key)) result;
	using Node = std::remove_pointer_t<decltype(result.first.debug.data)>;
	fixed_list_node_pointers *sentinel = &m_list.m_end;
	fixed_list_node_pointers *lower = m_list.m_end.next;
	while (lower != sentinel && static_cast<Node *>(lower)->value.first < key)
		lower = lower->next;
	fixed_list_node_pointers *upper = lower;
	while (upper != sentinel && !(key < static_cast<Node *>(upper)->value.first))
		upper = upper->next;
	result.first.debug.ptr = lower;
	result.second.debug.ptr = upper;
	return result;
}

// 0x3d0128 fuz::fixed_map<tVehicleModelUID, CVehicleSpecificationManager_Proper::sSpecificationInfo, 12, less<tVehicleModelUID>, ri::fuz_container_failure_policy>::equal_range
struct pair_fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_tVehicleModelUID_CVehicleSpecificationManager_Proper__sSpecificationInfo__12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_tVehicleModelUID_CVehicleSpecificationManager_Proper__sSpecificationInfo__12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ fuz__fixed_map_tVehicleModelUID__CVehicleSpecificationManager_Proper__sSpecificationInfo__12__less_tVehicleModelUID___ri__fuz_container_failure_policy_::equal_range(tVehicleModelUID &key) {
	decltype(equal_range(key)) result;
	using Node = std::remove_pointer_t<decltype(result.first.debug.data)>;
	fixed_list_node_pointers *sentinel = &m_list.m_end;
	fixed_list_node_pointers *lower = m_list.m_end.next;
	while (lower != sentinel && static_cast<Node *>(lower)->value.first < key)
		lower = lower->next;
	fixed_list_node_pointers *upper = lower;
	while (upper != sentinel && !(key < static_cast<Node *>(upper)->value.first))
		upper = upper->next;
	result.first.debug.ptr = lower;
	result.second.debug.ptr = upper;
	return result;
}

// 0x3d01b8 fuz::fixed_map<tVehicleModelUID, CVehicleSpecificationManager_Proper::sSpecificationInfo, 12, less<tVehicleModelUID>, ri::fuz_container_failure_policy>::equal_range
struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_tVehicleModelUID_CVehicleSpecificationManager_Proper__sSpecificationInfo__12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_tVehicleModelUID_CVehicleSpecificationManager_Proper__sSpecificationInfo__12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ fuz__fixed_map_tVehicleModelUID__CVehicleSpecificationManager_Proper__sSpecificationInfo__12__less_tVehicleModelUID___ri__fuz_container_failure_policy_::equal_range__c(tVehicleModelUID &key) {
	decltype(equal_range__c(key)) result;
	using Node = std::remove_pointer_t<decltype(result.first.debug.data)>;
	fixed_list_node_pointers *sentinel = &m_list.m_end;
	fixed_list_node_pointers *lower = m_list.m_end.next;
	while (lower != sentinel && static_cast<Node *>(lower)->value.first < key)
		lower = lower->next;
	fixed_list_node_pointers *upper = lower;
	while (upper != sentinel && !(key < static_cast<Node *>(upper)->value.first))
		upper = upper->next;
	result.first.debug.ptr = lower;
	result.second.debug.ptr = upper;
	return result;
}

// 0x3d0248 fuz::fixed_map<tVehicleModelUID, CVehicleSpecificationManager_Proper::sSpecificationInfo, 12, less<tVehicleModelUID>, ri::fuz_container_failure_policy>::operator[]
struct sSpecificationInfo &fuz__fixed_map_tVehicleModelUID__CVehicleSpecificationManager_Proper__sSpecificationInfo__12__less_tVehicleModelUID___ri__fuz_container_failure_policy_::operator[](tVehicleModelUID &key) {
	auto found = equal_range__c(key);
	using Node = std::remove_pointer_t<decltype(found.first.debug.data)>;
	Node *node = static_cast<Node *>(found.first.debug.ptr);
	if (found.first.debug.ptr == found.second.debug.ptr) {
		fixed_list_node_pointers *pos = found.first.debug.ptr;
		node = static_cast<Node *>(m_list.m_allocator.m_next_free);
		node->value.first = key;
		node->value.second = {};
		node->value.second.available = true;   // inlined sSpecificationInfo() (asm: sb 1, 0x29($sp)); the rest zero
		if (m_list.m_allocator.m_num_freed == 0) {
			m_list.m_allocator.m_next_free = node + 1;
		} else {
			m_list.m_allocator.m_next_free = node->prev;
			m_list.m_allocator.m_num_freed--;
		}
		m_list.m_allocator.m_size++;
		node->next = pos;
		node->prev = pos->prev;
		pos->prev->next = node;
		pos->prev = node;
	}
	return node->value.second;
}

