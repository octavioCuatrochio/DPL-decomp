// STATUS: PORTED untested: 0x3960b8(PS2 crashes on every random input: null/garbage list end pointer)
// bucket: auto   PS2 file: Projects/Driver4/AI/Cop/Felon/AICopFelon.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/AI/Cop/Felon/AICopFelon.h
#include "dpl.h"

// Inlined fuz::fixed_list<T,N> constructor: empty node allocator whose free pointer is the start of
// its own storage, and an empty circular list (m_end points at itself).
static void InitSuspectCharacterDataList(ListClass &list) {
	list.m_allocator.m_num_freed = 0;
	list.m_allocator.m_size = 0;
	list.m_allocator.m_next_free = (struct fixed_list_node_pointers *)&list;
	list.m_end.prev = &list.m_end;
	list.m_end.next = &list.m_end;
}

// 0x3960b8 AI::Cop::Felon::Suspect::Class::Class
AI__Cop__Felon__Suspect__Class::AI__Cop__Felon__Suspect__Class(struct AI__Cop__Felon__Suspect__Class &_ctor_arg) {
	InitSuspectCharacterDataList(this->m_characterDataList);
	this->m_felonySystemChaseStatusPtr = _ctor_arg.m_felonySystemChaseStatusPtr;
	// Each list node has a 16-byte header (prev/next) followed by the element value.
	for (struct fixed_list_node_pointers *node = _ctor_arg.m_characterDataList.m_end.next;
	     node != &_ctor_arg.m_characterDataList.m_end;) {
		struct fixed_list_node_pointers *next = node->next;
		struct AI__Cop__Felon__Suspect__CharacterData__Class &value =
			*(struct AI__Cop__Felon__Suspect__CharacterData__Class *)((char *)node + 16);
		this->m_characterDataList.push_back(value);
		node = next;
	}
	this->m_satelliteInitialAngle = _ctor_arg.m_satelliteInitialAngle;
	this->m_numberOfWarnSteps = _ctor_arg.m_numberOfWarnSteps;
	this->m_everMeleed = _ctor_arg.m_everMeleed;
}
