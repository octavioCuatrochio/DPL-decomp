// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/AI/NewCopCarAI/AISearchPathFinderCellMap/AISearchPathFinderCellMapPortalList/AISearchPathFinderCellMapPortalList.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/AI/NewCopCarAI/AISearchPathFinderCellMap/AISearchPathFinderCellMapPortalList/AISearchPathFinderCellMapPortalList.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x390358 AISearchPathFinderCellMapPortalListClass::RemoveOldestPortal
uint8 AISearchPathFinderCellMapPortalListClass::RemoveOldestPortal() {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_node_pointers *new_front;
	// struct fixed_list_node_pointers *p;
	if ((this->m_thePortalList).m_allocator.m_size != 0) {
		struct fixed_list_node_pointers *oldFront = (this->m_thePortalList).m_end.next;
		struct fixed_list_node_pointers *newFront = oldFront->next;
		(this->m_thePortalList).m_allocator.deallocate(oldFront);
		newFront->prev = &(this->m_thePortalList).m_end;
		(this->m_thePortalList).m_end.next = newFront;
	}
	return this->IncrementLowerPortalIndex();
}

// 0x3903b0 AISearchPathFinderCellMapPortalListClass::IncrementUpperPortalIndex
uint8 AISearchPathFinderCellMapPortalListClass::IncrementUpperPortalIndex() {
	uint8 index = (uint8)(this->m_ui8UpperPortalIndex + 1);
	this->m_ui8UpperPortalIndex = index;
	if (index == 0x80) {
		this->m_ui8UpperPortalIndex = 0;
	}
	return this->m_ui8UpperPortalIndex;
}

// 0x390690 AISearchPathFinderCellMapPortalListClass::IncrementLowerPortalIndex
uint8 AISearchPathFinderCellMapPortalListClass::IncrementLowerPortalIndex() {
	uint8 index = (uint8)(this->m_ui8LowerPortalIndex + 1);
	this->m_ui8LowerPortalIndex = index;
	if (index == 0x80) {
		this->m_ui8LowerPortalIndex = 0;
	}
	return this->m_ui8LowerPortalIndex;
}

