// fuz_list_ool.h: the out-of-line fuz::fixed_list instances (fixed_list.hpp). Same node bookkeeping as
// fuz_inline.h, but without a capacity check (the PS2 push_front/push_back instances have none, except where the
// asm says so: then the caller checks). `place(void *element)` constructs the copy of the argument.
#pragma once
#include "fuz_inline.h"
#include <new>

namespace fuz_ool {
using fuz_inline::links;
using fuz_inline::node_of;
using fuz_inline::node_t;

// Take the next node from the allocator; the element is built in it by place(). Returns its links.
template <class List, class Place> static inline struct fixed_list_node_pointers *take_node(List &list, Place &&place) {
	using Node = node_t<List>;
	Node *node = node_of<Node>(list.m_allocator.m_next_free);
	struct fixed_list_node_pointers *l = links(node);
	if (list.m_allocator.m_num_freed == 0) {
		place((void *)&node->value);
		list.m_allocator.m_next_free = links(node + 1);
	} else {
		struct fixed_list_node_pointers *nextFree = l->prev;
		place((void *)&node->value);
		list.m_allocator.m_next_free = nextFree;
		list.m_allocator.m_num_freed = list.m_allocator.m_num_freed - 1;
	}
	return l;
}

template <class List, class Place> static inline void push_front(List &list, Place &&place) {
	struct fixed_list_node_pointers *l = take_node(list, place);
	list.m_allocator.m_size = list.m_allocator.m_size + 1;
	l->prev = &list.m_end;
	l->next = list.m_end.next;
	list.m_end.next->prev = l;
	list.m_end.next = l;
}

template <class List, class Place> static inline void push_back(List &list, Place &&place) {
	struct fixed_list_node_pointers *l = take_node(list, place);
	list.m_allocator.m_size = list.m_allocator.m_size + 1;
	l->prev = list.m_end.prev;
	l->next = &list.m_end;
	list.m_end.prev->next = l;
	list.m_end.prev = l;
}

// copy-construct the element type from val
template <class List, class V> static inline void push_front_copy(List &list, V &val) {
	using T = std::remove_reference_t<decltype(std::declval<node_t<List> &>().value)>;
	push_front(list, [&](void *p) { new (p) T(val); });
}
template <class List, class V> static inline void push_back_copy(List &list, V &val) {
	using T = std::remove_reference_t<decltype(std::declval<node_t<List> &>().value)>;
	push_back(list, [&](void *p) { new (p) T(val); });
}

// std::remove_if-style loop of fixed_list::remove / remove_if instances: the next position is read before the
// element goes, matching nodes are unlinked and put on the free list (fuz_inline::erase).
template <class List, class Pred> static inline void remove_if(List &list, Pred &&pred) {
	using Node = node_t<List>;
	struct fixed_list_node_pointers *p = list.m_end.next;
	while (p != &list.m_end) {
		struct fixed_list_node_pointers *next = p->next;
		if (pred(fuz_inline::value<Node>(p))) fuz_inline::erase(list, p);
		p = next;
	}
}

// fixed_list::clear: size_t is 32 bits on the PS2, so the count and the updates wrap at 32 bits. dtor(element) is
// whatever the PS2 inlined for the element's destructor (often nothing observable).
template <class List, class Dtor> static inline void clear(List &list, Dtor &&dtor) {
	using Node = node_t<List>;
	uint32 s = (uint32)list.m_allocator.m_size;
	while (s = s - 1, s != 0xffffffff) {
		struct fixed_list_node_pointers *back = list.m_end.prev;
		dtor(fuz_inline::value<Node>(back));
		struct fixed_list_node_pointers *prev2 = back->prev;
		back->prev = list.m_allocator.m_next_free;
		list.m_allocator.m_next_free = back;
		list.m_allocator.m_num_freed = (uint32)list.m_allocator.m_num_freed + 1;
		list.m_allocator.m_size = (uint32)list.m_allocator.m_size - 1;
		prev2->next = &list.m_end;
		list.m_end.prev = prev2;
	}
}

// operator=: clear self, then push_back a copy of every element of rhs
template <class List, class Dtor> static inline void assign(List &self, List &rhs, Dtor &&dtor) {
	using Node = node_t<List>;
	clear(self, dtor);
	struct fixed_list_node_pointers *p = rhs.m_end.next;
	while (p != &rhs.m_end) {
		struct fixed_list_node_pointers *next = p->next;
		push_back_copy(self, fuz_inline::value<Node>(p));
		p = next;
	}
}

// copy constructor: empty list, then push_back a copy of every element of rhs
template <class List> static inline void copy_construct(List &self, List &rhs) {
	using Node = node_t<List>;
	fuz_inline::init(self);
	struct fixed_list_node_pointers *p = rhs.m_end.next;
	while (p != &rhs.m_end) {
		struct fixed_list_node_pointers *next = p->next;
		push_back_copy(self, fuz_inline::value<Node>(p));
		p = next;
	}
}

// fixed_list::splice(at, from_container, from): move *from in front of *at. Same list: relink. Other list: a copy
// of the element is allocated here (allocNode(fromPos) returns its links, size already counted), linked before
// at, then the source node is unlinked, the element destroyed (dtor) and the node freed in from_container.
template <class List, class It, class AllocNode, class Dtor>
static inline void splice(List &self, It at, List &from_container, It from, AllocNode &&allocNode, Dtor &&dtor) {
	using Node = node_t<List>;
	struct fixed_list_node_pointers *A = at.debug.ptr;
	struct fixed_list_node_pointers *F = from.debug.ptr;
	if (&from_container == &self) {
		if (F != A) {
			struct fixed_list_node_pointers *Fn = F->next;
			if (Fn != A) {
				struct fixed_list_node_pointers *Fp = F->prev;
				Fp->next = Fn;
				Fn->prev = Fp;
				struct fixed_list_node_pointers *Ap = A->prev;
				F->next = A;
				F->prev = Ap;
				A->prev->next = F;
				A->prev = F;
			}
		}
		return;
	}
	struct fixed_list_node_pointers *l = allocNode(F);
	struct fixed_list_node_pointers *Ap = A->prev;
	l->next = A;
	l->prev = Ap;
	A->prev = l;
	Ap->next = l;
	struct fixed_list_node_pointers *P = F->prev;
	struct fixed_list_node_pointers *N = F->next;
	P->next = N;
	N->prev = P;
	dtor(fuz_inline::value<Node>(F));
	F->prev = from_container.m_allocator.m_next_free;
	from_container.m_allocator.m_next_free = F;
	from_container.m_allocator.m_num_freed = (uint32)from_container.m_allocator.m_num_freed + 1;
	from_container.m_allocator.m_size = (uint32)from_container.m_allocator.m_size - 1;
}
}  // namespace fuz_ool
