// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Simulation/Characters/ccharactermanager.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Characters/ccharactermanager.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3b4708 CCharacterManager::CCharEnterExitManager::CCharEnterExitManager
CCharacterManager__CCharEnterExitManager::CCharacterManager__CCharEnterExitManager() {
	auto &list = this->m_enterExitVehicles.m_list;
	list.m_allocator.m_num_freed = 0;
	list.m_allocator.m_size = 0;
	list.m_allocator.m_next_free = (struct fixed_list_node_pointers *)&list;
	list.m_end.prev = &list.m_end;
	list.m_end.next = &list.m_end;
	this->Reset();
}

// 0x3b4748 CCharacterManager::CCharEnterExitManager::Reset
void CCharacterManager__CCharEnterExitManager::Reset() {
	// inlined fixed_map clear(): pop every node from the back, destroying its value
	auto &list = this->m_enterExitVehicles.m_list;
	uint32 count = (uint32)list.m_allocator.m_size;
	while (count-- != 0) {
		struct fixed_list_node_pointers *node = list.m_end.prev;
		struct fixed_list_node_pointers *newBack = node->prev;
		auto *typed = (fixed_list_node_pair_const_hamster__CAutoPtr_IVehicle_int__CCharacterManager__CCharEnterExitManager__SCharEnterExitCharacters__ *)node;
		typed->value.second.~CCharacterManager__CCharEnterExitManager__SCharEnterExitCharacters();
		node->prev = list.m_allocator.m_next_free;
		list.m_allocator.m_next_free = node;
		list.m_allocator.m_num_freed = list.m_allocator.m_num_freed + 1;
		list.m_allocator.m_size = list.m_allocator.m_size - 1;
		newBack->next = &list.m_end;
		list.m_end.prev = newBack;
	}
}

// 0x3b4800 CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters::~SCharEnterExitCharacters
CCharacterManager__CCharEnterExitManager__SCharEnterExitCharacters::~CCharacterManager__CCharEnterExitManager__SCharEnterExitCharacters() {
	this->Reset();
	// PS2: then walks the (now empty) character list destroying trivial elements: nothing observable.
}

// 0x3b4870 CCharacterManager::CCharEnterExitManager::SCharEnterExitCharacters::Reset
void CCharacterManager__CCharEnterExitManager__SCharEnterExitCharacters::Reset() {
	// inlined fixed_map clear(): pop every node from the back (trivial values)
	auto &list = this->m_enterExitCharacters.m_list;
	uint32 count = (uint32)list.m_allocator.m_size;
	while (count-- != 0) {
		struct fixed_list_node_pointers *node = list.m_end.prev;
		struct fixed_list_node_pointers *newBack = node->prev;
		node->prev = list.m_allocator.m_next_free;
		list.m_allocator.m_next_free = node;
		list.m_allocator.m_num_freed = list.m_allocator.m_num_freed + 1;
		list.m_allocator.m_size = list.m_allocator.m_size - 1;
		newBack->next = &list.m_end;
		list.m_end.prev = newBack;
	}
}

