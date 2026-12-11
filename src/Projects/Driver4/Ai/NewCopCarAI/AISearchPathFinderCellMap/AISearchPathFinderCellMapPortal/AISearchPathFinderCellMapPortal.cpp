// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Ai/NewCopCarAI/AISearchPathFinderCellMap/AISearchPathFinderCellMapPortal/AISearchPathFinderCellMapPortal.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/NewCopCarAI/AISearchPathFinderCellMap/AISearchPathFinderCellMapPortal/AISearchPathFinderCellMapPortal.cpp
#include "dpl.h"

// 0x12a290 AISearchPathFinderCellMapPortalClass::AISearchPathFinderCellMapPortalClass
AISearchPathFinderCellMapPortalClass::AISearchPathFinderCellMapPortalClass() {
	// Inlined fuz::fixed_list constructor: empty allocator, free pointer at its own storage, empty circular list.
	m_PortalStateList.m_end.prev = &m_PortalStateList.m_end;
	m_PortalStateList.m_allocator.m_num_freed = 0;
	m_PortalStateList.m_allocator.m_size = 0;
	m_PortalStateList.m_allocator.m_next_free = (struct fixed_list_node_pointers *)&m_PortalStateList;
	m_PortalStateList.m_end.next = &m_PortalStateList.m_end;
}
