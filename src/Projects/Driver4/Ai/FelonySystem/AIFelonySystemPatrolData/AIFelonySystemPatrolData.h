// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Ai/FelonySystem/AIFelonySystemPatrolData/AIFelonySystemPatrolData.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/FelonySystem/AIFelonySystemPatrolData/AIFelonySystemPatrolData.h
#include "dpl.h"

// Inlined fuz::fixed_list<T,5>::push_back: take a node from the free list (or bump the pointer while
// nothing has ever been freed) and link it before m_end. Fails when the list already holds 5.
template <class Node, class List, class T>
static bool PushBack(List &list, T value) {
	if (4 < list.m_allocator.m_size) {
		return false;
	}
	Node *node = (Node *)list.m_allocator.m_next_free;
	if (list.m_allocator.m_num_freed == 0) {
		node->value = value;
		list.m_allocator.m_next_free = (struct fixed_list_node_pointers *)(node + 1);
	} else {
		struct fixed_list_node_pointers *nextFree = list.m_allocator.m_next_free->prev;
		node->value = value;
		list.m_allocator.m_next_free = nextFree;
		list.m_allocator.m_num_freed = list.m_allocator.m_num_freed - 1;
	}
	struct fixed_list_node_pointers *back = list.m_end.prev;
	list.m_allocator.m_size = list.m_allocator.m_size + 1;
	node->prev = back;
	node->next = &list.m_end;
	list.m_end.prev->next = node;
	list.m_end.prev = node;
	return true;
}

// Inlined fuz::fixed_list::clear (pop_back size() times).
template <class List>
static void ClearList(List &list) {
	int count = (int)list.m_allocator.m_size - 1;
	if (count != -1) {
		do {
			struct fixed_list_node_pointers *node = list.m_end.prev;
			count--;
			struct fixed_list_node_pointers *newBack = node->prev;
			node->prev = list.m_allocator.m_next_free;
			list.m_allocator.m_next_free = node;
			list.m_allocator.m_num_freed = list.m_allocator.m_num_freed + 1;
			list.m_allocator.m_size = list.m_allocator.m_size - 1;
			newBack->next = &list.m_end;
			list.m_end.prev = newBack;
		} while (count != -1);
	}
}

// 0x3953a8 AIFelonySystemPatrolDataClass::~AIFelonySystemPatrolDataClass
AIFelonySystemPatrolDataClass::~AIFelonySystemPatrolDataClass() {
	// empty in original: the PS2 code only walks four lists (trivial element destructors, no effect);
	// the vtable reset and the delete are done by C++.
}

// 0x3954a8 AIFelonySystemPatrolDataClass::AddChaseCarCharacterType
bool AIFelonySystemPatrolDataClass::AddChaseCarCharacterType(ECharacterType inCharacterType) {
	return PushBack<fixed_node_d4__assets__character__type_fuz__fixed_list_node_pointers_>(m_CharacterTypeList, inCharacterType);
}

// 0x395538 AIFelonySystemPatrolDataClass::AddChaseCarVehicleTint
bool AIFelonySystemPatrolDataClass::AddChaseCarVehicleTint(int32 inTint) {
	return PushBack<fixed_node_int_fuz__fixed_list_node_pointers_>(m_VehicleTintList, inTint);
}

// 0x3955c8 AIFelonySystemPatrolDataClass::AddChaseCarWeaponType
bool AIFelonySystemPatrolDataClass::AddChaseCarWeaponType(EWeapons inWeapon) {
	return PushBack<fixed_node_EWeapons_fuz__fixed_list_node_pointers_>(m_WeaponTypeList, inWeapon);
}

// 0x395658 AIFelonySystemPatrolDataClass::AddChaseCarVehicleType
bool AIFelonySystemPatrolDataClass::AddChaseCarVehicleType(tVehicleModelUID inVehicleType, bool inIsSecondaryVehicleType) {
	if (inIsSecondaryVehicleType) {
		return PushBack<fixed_node_tVehicleModelUID_fuz__fixed_list_node_pointers_>(m_CarSecondaryVehicleTypeList, inVehicleType);
	}
	return PushBack<fixed_node_tVehicleModelUID_fuz__fixed_list_node_pointers_>(m_CarVehicleTypeList, inVehicleType);
}

// 0x395730 AIFelonySystemPatrolDataClass::RemoveAllChaseCarVehicleTypes
void AIFelonySystemPatrolDataClass::RemoveAllChaseCarVehicleTypes(bool inIsSecondaryVehicleType) {
	if (inIsSecondaryVehicleType) {
		ClearList(m_CarSecondaryVehicleTypeList);
	} else {
		ClearList(m_CarVehicleTypeList);
	}
}
