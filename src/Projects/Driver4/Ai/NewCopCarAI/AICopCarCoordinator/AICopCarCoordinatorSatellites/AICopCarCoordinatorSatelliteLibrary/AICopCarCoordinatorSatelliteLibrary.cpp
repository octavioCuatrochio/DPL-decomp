// STATUS: PORTED note: 0x123ef8 FAILs only on garbage fixed_list state (m_num_freed holds a pointer, the free chain walks into the list header: PS2-layout aliasing); push_back matches asm
// bucket: auto   PS2 file: Projects/Driver4/Ai/NewCopCarAI/AICopCarCoordinator/AICopCarCoordinatorSatellites/AICopCarCoordinatorSatelliteLibrary/AICopCarCoordinatorSatelliteLibrary.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/NewCopCarAI/AICopCarCoordinator/AICopCarCoordinatorSatellites/AICopCarCoordinatorSatelliteLibrary/AICopCarCoordinatorSatelliteLibrary.cpp
#include "dpl.h"

// Inlined fuz::fixed_list<SatelliteEnum,6>::push_back (no capacity check in the PS2 code).
static void PushBackSatellite(fixed_list_AICopCarCoordinatorSatelliteEnum_6_ri__fuz_container_failure_policy_ &list, int value) {
	fixed_list_node_AICopCarCoordinatorSatelliteEnum_ *node = (fixed_list_node_AICopCarCoordinatorSatelliteEnum_ *)list.m_allocator.m_next_free;
	if (list.m_allocator.m_num_freed == 0) {
		node->value = (AICopCarCoordinatorSatelliteEnum)value;
		list.m_allocator.m_next_free = (struct fixed_list_node_pointers *)(node + 1);
	} else {
		node->value = (AICopCarCoordinatorSatelliteEnum)value;
		list.m_allocator.m_next_free = node->pointers.prev;
		list.m_allocator.m_num_freed = list.m_allocator.m_num_freed - 1;
	}
	struct fixed_list_node_pointers *back = list.m_end.prev;
	list.m_allocator.m_size = list.m_allocator.m_size + 1;
	node->pointers.prev = back;
	node->pointers.next = &list.m_end;
	list.m_end.prev->next = &node->pointers;
	list.m_end.prev = &node->pointers;
}

// 0x123ef8 AICopCarCoordinatorSatelliteLibraryClass::GenerateSatelliteManouvreList
void AICopCarCoordinatorSatelliteLibraryClass::GenerateSatelliteManouvreList(AICopCarCoordinatorSatelliteEnum startSatelliteEnum, AICopCarCoordinatorSatelliteEnum endSatelliteEnum, struct fixed_list_AICopCarCoordinatorSatelliteEnum_6_ri__fuz_container_failure_policy_ &outSatelliteList) {
	const AICopCarCoordinatorSatelliteClass &start = AICopCarCoordinatorSatelliteLibraryArray[startSatelliteEnum];
	const AICopCarCoordinatorSatelliteClass &end = AICopCarCoordinatorSatelliteLibraryArray[endSatelliteEnum];
	int level = (int)start.m_eSatelliteLevel;
	int offset = (int)start.m_eSatelliteOffset;
	if (offset != (int)end.m_eSatelliteOffset && offset != 1) {
		level -= 1;
		int count = level;
		if (count != 0) {
			int value = count * 3 + offset;
			do {
				PushBackSatellite(outSatelliteList, value);
				count--;
				value -= 3;
			} while (count != 0);
		}
		level = 0;
	}
	if ((int)end.m_eSatelliteOffset == 1) {
		PushBackSatellite(outSatelliteList, (int)endSatelliteEnum);
		return;
	}
	if (!((int)start.m_eSatelliteOffset == (int)end.m_eSatelliteOffset || (int)start.m_eSatelliteOffset == 1)) {
		PushBackSatellite(outSatelliteList, 1);
		level = 0;
		offset = (int)end.m_eSatelliteOffset;
	}
	if ((int)start.m_eSatelliteOffset == 1) {
		level = 0;
		offset = (int)end.m_eSatelliteOffset;
	}
	int value = level * 3 + offset;
	int endLevel = (int)end.m_eSatelliteLevel;
	while (level != endLevel) {
		if (level < endLevel) {
			value += 3;
			level++;
		} else {
			value -= 3;
			level--;
		}
		PushBackSatellite(outSatelliteList, value);
	}
}

// 0x1242f0 AICopCarCoordinatorSatelliteLibraryClass::AICopCarCoordinatorSatelliteLibraryClass
AICopCarCoordinatorSatelliteLibraryClass::AICopCarCoordinatorSatelliteLibraryClass() {
	// empty in original
}

// 0x1242f8 AICopCarCoordinatorSatelliteLibraryClass::GetSatelliteFromSatelliteLevelAndOffset
AICopCarCoordinatorSatelliteEnum AICopCarCoordinatorSatelliteLibraryClass::GetSatelliteFromSatelliteLevelAndOffset(AICopCarCoordinatorSatelliteLevelEnum satelliteLevelEnum, AICopCarCoordinatorSatelliteOffsetEnum satelliteOffsetEnum) {
	return (AICopCarCoordinatorSatelliteEnum)((int)satelliteLevelEnum * 3 + (int)satelliteOffsetEnum);
}
