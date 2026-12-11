// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Ai/NewCopCarAI/AICopCarCoordinator/AICopCarCoordinatorBehaviours/AICopCarCoordinatorBehaviourScript/AICopCarCoordinatorBehaviourScript.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/NewCopCarAI/AICopCarCoordinator/AICopCarCoordinatorBehaviours/AICopCarCoordinatorBehaviourScript/AICopCarCoordinatorBehaviourScript.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3906b8 AICopCarCoordinatorBehaviourScriptClass::AICopCarCoordinatorBehaviourScriptClass
AICopCarCoordinatorBehaviourScriptClass::AICopCarCoordinatorBehaviourScriptClass(struct AICopCarCoordinatorBehaviourScriptClass &_ctor_arg) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fuz__fixed_list_AICopCarCoordinatorBehaviourStepClass__6__ri__fuz_container_failure_policy_ &rhs;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AICopCarCoordinatorBehaviourStepClass_6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AICopCarCoordinatorBehaviourStepClass_6_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// inlined fuz::fixed_list copy constructor: empty list, then push_back every element of rhs
	struct fuz__fixed_list_AICopCarCoordinatorBehaviourStepClass__6__ri__fuz_container_failure_policy_ &list = this->m_BehaviourStepList;
	list.m_allocator.m_num_freed = 0;
	list.m_end.prev = &list.m_end;
	list.m_allocator.m_size = 0;
	list.m_allocator.m_next_free = &list.m_allocator.m_array[0].pointers;
	list.m_end.next = &list.m_end;
	struct fixed_list_node_pointers *end = &_ctor_arg.m_BehaviourStepList.m_end;
	struct fixed_list_node_pointers *node = _ctor_arg.m_BehaviourStepList.m_end.next;
	while (node != end) {
		struct fixed_list_node_pointers *next = node->next;
		list.push_back(reinterpret_cast<struct fixed_list_node_AICopCarCoordinatorBehaviourStepClass_ *>(node)->value);
		node = next;
	}
	this->m_uiRepeatCounter = _ctor_arg.m_uiRepeatCounter;
}

