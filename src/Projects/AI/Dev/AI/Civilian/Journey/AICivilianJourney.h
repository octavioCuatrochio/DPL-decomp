// STATUS: PORTED
// bucket: auto   PS2 file: Projects/AI/Dev/AI/Civilian/Journey/AICivilianJourney.h
// Bodies: python3 -I tools/agent.py body Projects/AI/Dev/AI/Civilian/Journey/AICivilianJourney.h
#include "dpl.h"

// Inlined fuz::fixed_list<T,N> constructor: empty node allocator whose free pointer is the start of
// its own storage, and an empty circular list (m_end points at itself).
template <class List>
static void InitFixedList(List &list) {
	list.m_allocator.m_num_freed = 0;
	list.m_allocator.m_size = 0;
	list.m_allocator.m_next_free = (struct fixed_list_node_pointers *)&list;
	list.m_end.prev = &list.m_end;
	list.m_end.next = &list.m_end;
}

// 0x38bd20 AI::Civilian::Journey::Class::Class
AI__Civilian__Journey__Class::AI__Civilian__Journey__Class() {
	InitFixedList(m_roadNormalLaneSegmentList);
	InitFixedList(m_roadNormalLaneJunctionExitSegmentList);
	InitFixedList(m_segmentTypeList);
	InitFixedList(m_segmentPtrList);
	m_length = 0.0f;
	m_reciprocalLength = 0.0f;
}

// 0x38c670 AI::Civilian::Journey::Class::~Class
AI__Civilian__Journey__Class::~AI__Civilian__Journey__Class() {
	// empty in original: the PS2 code only walks both segment lists (element destructors are
	// trivial) and frees `this` when (__in_chrg & 1), which C++ `delete` does for us.
}

// 0x38cd98 AI::Civilian::Journey::Class::Class
AI__Civilian__Journey__Class::AI__Civilian__Journey__Class(struct AI__Civilian__Journey__Class &rhs) {
	InitFixedList(m_roadNormalLaneSegmentList);
	InitFixedList(m_roadNormalLaneJunctionExitSegmentList);
	InitFixedList(m_segmentTypeList);
	InitFixedList(m_segmentPtrList);
	// m_length / m_reciprocalLength are not initialised here on the PS2; swap() fills them.
	swap(rhs);   // PS2 behaviour: the "copy" constructor swaps, leaving rhs empty
}
