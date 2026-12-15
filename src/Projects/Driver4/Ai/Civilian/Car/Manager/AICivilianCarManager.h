// STATUS: PORTED untested: 0x38bda0(PS2 crashed on every random trial: list walk through garbage nodes; reviewed by hand against asm)
// bucket: auto   PS2 file: Projects/Driver4/Ai/Civilian/Car/Manager/AICivilianCarManager.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/Civilian/Car/Manager/AICivilianCarManager.h
#include "dpl.h"

// 0x38bda0 AICivilianCarManagerClass::~AICivilianCarManagerClass
AICivilianCarManagerClass::~AICivilianCarManagerClass() {
	// PS2: walk m_AICivilianCarList from m_end.next up to m_end, destroying the journey of each car.
	// The list node is {prev, next, value}; the car value sits 0x10 bytes into the node
	// (PS2 offset 0x10, so its m_journey is at node + 0x14, as in the PS2 call).
	// The next pointer is read before the destructor runs (PS2 order).
	// The `__in_chrg & 1 -> delete` tail is dropped: C++ delete does it for us.
	struct fixed_list_node_pointers *node = m_AICivilianCarList.m_end.next;
	while (node != &m_AICivilianCarList.m_end) {
		struct fixed_list_node_pointers *nextNode = node->next;
		AICivilianCarClass *car = &((struct fixed_node_AICivilianCarClass_fuz__fixed_list_node_pointers_ *)node)->value;
		car->m_journey.~AI__Civilian__Journey__Class();
		node = nextNode;
	}
}

