// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Ai/NewCopCarAI/AICopCarCoordinator/AICopCarCoordinatorBehaviours/AICopCarCoordinatorBehaviourScript/AICopCarCoordinatorBehaviourScript.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/NewCopCarAI/AICopCarCoordinator/AICopCarCoordinatorBehaviours/AICopCarCoordinatorBehaviourScript/AICopCarCoordinatorBehaviourScript.cpp
#include "dpl.h"

// 0x123010 AICopCarCoordinatorBehaviourScriptClass::AICopCarCoordinatorBehaviourScriptClass
AICopCarCoordinatorBehaviourScriptClass::AICopCarCoordinatorBehaviourScriptClass() {
	// Inlined fuz::fixed_list constructor: empty allocator, free pointer at its own storage, empty circular list.
	m_BehaviourStepList.m_end.prev = &m_BehaviourStepList.m_end;
	m_BehaviourStepList.m_allocator.m_num_freed = 0;
	m_BehaviourStepList.m_allocator.m_size = 0;
	m_BehaviourStepList.m_allocator.m_next_free = (struct fixed_list_node_pointers *)&m_BehaviourStepList;
	m_BehaviourStepList.m_end.next = &m_BehaviourStepList.m_end;
	m_uiRepeatCounter = 0;
}
