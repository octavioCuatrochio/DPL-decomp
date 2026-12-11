// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Fundamental/Container/Segmented_list.hpp
// Bodies: python3 -I tools/agent.py body Projects/Fundamental/Container/Segmented_list.hpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "fuz_inline.h"

// 0x397d78 ri::segmented_list<256, fuz::fixed_list<attractor::dynamic_map::Element, 1000, ri::fuz_container_failure_policy> >::insert
struct fixed_list_iterator_fuz__fixed_node_allocator_attractor__dynamic_map__Element_1000_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ ri__segmented_list_256__fuz__fixed_list_attractor__dynamic_map__Element__1000__ri__fuz_container_failure_policy___::insert(size_t seg, struct fixed_list_iterator_fuz__fixed_node_allocator_attractor__dynamic_map__Element_1000_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ at, struct Element &val) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_attractor__dynamic_map__Element_1000_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ new_iter;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_attractor__dynamic_map__Element_1000_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ at;
	// struct Element &val;
	// struct fixed_list_node_pointers *at_prev;
	// struct fixed_node_attractor__dynamic_map__Element_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_node_attractor__dynamic_map__Element_fuz__fixed_list_node_pointers_ *to;
	// struct Element &from;
	// void *place;
	// size_t seg;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_attractor__dynamic_map__Element_1000_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ &old_iter;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_attractor__dynamic_map__Element_1000_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ &new_iter;
	// ptrdiff_t s;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_attractor__dynamic_map__Element_1000_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ &rhs;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_attractor__dynamic_map__Element_1000_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ &lhs;
	using Node = fuz_inline::node_t<decltype(m_list)>;
	auto &alloc = m_list.m_allocator;
	// take a node (free list through prev, else the next never-used node) and copy val into it
	Node *node = fuz_inline::node_of<Node>(alloc.m_next_free);
	struct fixed_list_node_pointers *nl = fuz_inline::links(node);
	if ((uint32_t)alloc.m_num_freed == 0) {
		node->value = val;
		alloc.m_next_free = fuz_inline::links(node + 1);
	} else {
		struct fixed_list_node_pointers *nextFree = nl->prev;
		node->value = val;
		alloc.m_next_free = nextFree;
		alloc.m_num_freed = (uint32_t)alloc.m_num_freed - 1;
	}
	alloc.m_size = (uint32_t)alloc.m_size + 1;
	// link before `at`
	struct fixed_list_node_pointers *atp = at.debug.ptr;
	struct fixed_list_node_pointers *at_prev = atp->prev;
	nl->next = atp;
	nl->prev = at_prev;
	atp->prev = nl;
	at_prev->next = nl;
	// segment iterators that pointed at `at` now point at the new node
	if ((int)seg >= 0 && m_iter[seg].debug.ptr == atp) {
		m_iter[seg].debug.ptr = nl;
		for (;;) {
			seg = seg - 1;
			if ((int)seg < 0 || m_iter[seg].debug.ptr != atp) break;
			m_iter[seg].debug.ptr = nl;
		}
	}
	fixed_list_iterator_fuz__fixed_node_allocator_attractor__dynamic_map__Element_1000_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ new_iter;
	new_iter.debug.ptr = nl;
	return new_iter;
}

// 0x398180 ri::segmented_list<256, fuz::fixed_list<attractor::dynamic_map::Element, 1000, ri::fuz_container_failure_policy> >::clear
void ri__segmented_list_256__fuz__fixed_list_attractor__dynamic_map__Element__1000__ri__fuz_container_failure_policy___::clear() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t s;
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
	for (uint32_t n = (uint32_t)m_list.m_allocator.m_size; n != 0; n--) {
		struct fixed_list_node_pointers *back = m_list.m_end.prev;
		struct fixed_list_node_pointers *new_back = back->prev;
		back->prev = m_list.m_allocator.m_next_free;
		m_list.m_allocator.m_next_free = back;
		m_list.m_allocator.m_num_freed = (uint32_t)m_list.m_allocator.m_num_freed + 1;
		m_list.m_allocator.m_size = (uint32_t)m_list.m_allocator.m_size - 1;
		new_back->next = &m_list.m_end;
		m_list.m_end.prev = new_back;
	}
	struct fixed_list_node_pointers *first = m_list.m_end.next;
	for (uint32_t i = 0; i < 0x101; i++) m_iter[i].debug.ptr = first;
}

