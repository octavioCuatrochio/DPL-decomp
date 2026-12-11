// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Ai/NewCopCarAI/AISearchRoutePathTemplate/AISearchRoutePathTemplate.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/NewCopCarAI/AISearchRoutePathTemplate/AISearchRoutePathTemplate.h
#include "dpl.h"

#include <new>

// Inlined fuz::fixed_list pop_front, keeping m_pRouteCurrentState valid.
template <class Path>
static void DeleteStart(Path &path) {
	if (path.m_theRoute.m_allocator.m_size == 0) {
		return;
	}
	if (path.m_pRouteCurrentState.debug.ptr == path.m_theRoute.m_end.next) {
		path.m_pRouteCurrentState.debug.ptr = path.m_pRouteCurrentState.debug.ptr->next;
	}
	struct fixed_list_node_pointers *front = path.m_theRoute.m_end.next;
	struct fixed_list_node_pointers *end = &path.m_theRoute.m_end;
	struct fixed_list_node_pointers *newFront = front->next;
	front->prev = path.m_theRoute.m_allocator.m_next_free;
	path.m_theRoute.m_allocator.m_next_free = front;
	size_t size = path.m_theRoute.m_allocator.m_size;
	path.m_theRoute.m_allocator.m_num_freed = path.m_theRoute.m_allocator.m_num_freed + 1;
	path.m_theRoute.m_allocator.m_size = size - 1;
	newFront->prev = end;
	path.m_theRoute.m_end.next = newFront;
	if (path.m_theRoute.m_allocator.m_size == 0) {
		path.m_pRouteCurrentState.debug.ptr = end;
	}
}

// Inlined fuz::fixed_list pop_back, keeping m_pRouteCurrentState valid.
template <class Path>
static void DeleteGoal(Path &path) {
	if (path.m_theRoute.m_allocator.m_size == 0) {
		return;
	}
	struct fixed_list_node_pointers *back = path.m_theRoute.m_end.prev;
	struct fixed_list_node_pointers *current = path.m_pRouteCurrentState.debug.ptr;
	struct fixed_list_node_pointers *end = &path.m_theRoute.m_end;
	if (current == back) {
		path.m_pRouteCurrentState.debug.ptr = current->prev;
		back = path.m_theRoute.m_end.prev;
	}
	struct fixed_list_node_pointers *newBack = back->prev;
	back->prev = path.m_theRoute.m_allocator.m_next_free;
	path.m_theRoute.m_allocator.m_next_free = back;
	size_t size = path.m_theRoute.m_allocator.m_size;
	path.m_theRoute.m_allocator.m_num_freed = path.m_theRoute.m_allocator.m_num_freed + 1;
	path.m_theRoute.m_allocator.m_size = size - 1;
	newBack->next = end;
	path.m_theRoute.m_end.prev = newBack;
	if (path.m_theRoute.m_allocator.m_size == 0) {
		path.m_pRouteCurrentState.debug.ptr = end;
	}
}

// 0x390918 AISearchRoutePathTemplateClass<AISearchPathFinderStateClass>::DeleteStartState
void AISearchRoutePathTemplateClass_AISearchPathFinderStateClass_::DeleteStartState() {
	DeleteStart(*this);
}

// 0x390fb8 AISearchRoutePathTemplateClass<AISearchPathFinderStateClass>::DeleteGoalState
void AISearchRoutePathTemplateClass_AISearchPathFinderStateClass_::DeleteGoalState() {
	DeleteGoal(*this);
}

// 0x392198 AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass>::DeleteStartState
void AISearchRoutePathTemplateClass_AISearchRouteFinderStateClass_::DeleteStartState() {
	DeleteStart(*this);
}

// 0x392210 AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass>::AppendGoalState
void AISearchRoutePathTemplateClass_AISearchRouteFinderStateClass_::AppendGoalState(struct AISearchRouteFinderStateClass &stateToAppend) {
	if (m_theRoute.m_allocator.m_size < 200) {
		struct fixed_node_AISearchRouteFinderStateClass_fuz__fixed_list_node_pointers_ *node = (struct fixed_node_AISearchRouteFinderStateClass_fuz__fixed_list_node_pointers_ *)m_theRoute.m_allocator.m_next_free;
		if (m_theRoute.m_allocator.m_num_freed == 0) {
			new (&node->value) AISearchRouteFinderStateClass(stateToAppend);
			m_theRoute.m_allocator.m_next_free = (struct fixed_list_node_pointers *)(node + 1);
		} else {
			struct fixed_list_node_pointers *nextFree = node->prev;
			new (&node->value) AISearchRouteFinderStateClass(stateToAppend);
			size_t numFreed = m_theRoute.m_allocator.m_num_freed;
			m_theRoute.m_allocator.m_next_free = nextFree;
			m_theRoute.m_allocator.m_num_freed = numFreed - 1;
		}
		struct fixed_list_node_pointers *back = m_theRoute.m_end.prev;
		m_theRoute.m_allocator.m_size = m_theRoute.m_allocator.m_size + 1;
		node->prev = back;
		node->next = &m_theRoute.m_end;
		m_theRoute.m_end.prev->next = node;
		m_theRoute.m_end.prev = node;
		if (m_theRoute.m_allocator.m_size == 1) {
			m_pRouteCurrentState.debug.ptr = m_theRoute.m_end.next;
		}
	}
}

// 0x3922c8 AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass>::DeleteGoalState
void AISearchRoutePathTemplateClass_AISearchRouteFinderStateClass_::DeleteGoalState() {
	DeleteGoal(*this);
}
