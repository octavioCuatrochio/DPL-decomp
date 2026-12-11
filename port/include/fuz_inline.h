// fuz_inline.h: the fuz container and HamsterRandom code the PS2 compiler inlined into its callers.
//
// AGENTS.md: inlined code stays inline in the port (a call to the real function adds a call the behaviour test
// sees). These helpers are that inlined code, written once; they make no calls of their own except the ones the
// PS2 code makes (the predicate, the element's constructors). Use them instead of re-deriving the pattern per file.
//
// Container shapes (dpl.h, flattened names):
//   fixed_list<T, N>       : m_allocator { dpl_raw_array<Node, N> m_array; fixed_list_node_pointers *m_next_free;
//                            size_t m_num_freed; size_t m_size; }  m_end (the sentinel; m_end.next = first)
//   Node                   : fixed_node_<T>_fuz__fixed_list_node_pointers_ (derives fixed_list_node_pointers,
//                            member `value`), or fixed_list_node_<T> (members `pointers`, `value`)
//   fixed_vector<T, N>     : dpl_raw_array<T, N> m_array; size_t m_size;
// The free list: a freed node goes on m_next_free through its `prev` link (m_num_freed counts them); with none freed,
// m_next_free is the first never-used node and moves to the next one.
//
// Before relying on one of these, check the function's asm does the same thing: GCC sometimes calls the
// out-of-line instance (fixed_list::push_front at its own address) instead of inlining it. Then call that method.
#pragma once
#include <new>
#include <type_traits>
#include <utility>

namespace fuz_inline {

// ---- nodes ---------------------------------------------------------------------------------------------
template <class N, class = void> struct has_pointers : std::false_type {};
template <class N> struct has_pointers<N, std::void_t<decltype(std::declval<N &>().pointers)>> : std::true_type {};

template <class Node> static inline struct fixed_list_node_pointers *links(Node *n) {
	if constexpr (has_pointers<Node>::value) return &n->pointers;
	else return static_cast<struct fixed_list_node_pointers *>(n);
}
template <class Node> static inline Node *node_of(struct fixed_list_node_pointers *p) {
	if constexpr (has_pointers<Node>::value) return reinterpret_cast<Node *>(p);   // `pointers` is the first member
	else return static_cast<Node *>(p);
}
// The element a list position holds. Node: the list's node type (decltype(list.m_allocator.m_array[0])).
template <class Node> static inline auto &value(struct fixed_list_node_pointers *p) { return node_of<Node>(p)->value; }

template <class List> using node_t = std::remove_reference_t<decltype(std::declval<List &>().m_allocator.m_array[0])>;

// ---- fixed_list ----------------------------------------------------------------------------------------
// std::find_if over [first, &list.m_end): the first position whose element satisfies pred, else &list.m_end.
// pred is called exactly as the PS2 calls it (a real call when the PS2 makes one: a functor's operator()).
template <class List, class Pred> static inline struct fixed_list_node_pointers *find_if(List &list, Pred &&pred) {
	using Node = node_t<List>;
	struct fixed_list_node_pointers *p = list.m_end.next;
	while (p != &list.m_end && !pred(value<Node>(p))) p = p->next;
	return p;
}

// fixed_list::push_front(x) when inlined: take a node from the allocator, copy-construct x into it (the element's
// copy constructor: the PS2 calls it), link it first. `copy` places the copy: copy(void *place) must do
// `new (place) T(x)` (or whatever the PS2 does). Returns the element, or nullptr when the list is full (size >= cap,
// unsigned compare): then nothing happens. The caller makes the temporary first, as the PS2 does.
template <class List, class Copy> static inline auto *push_front(List &list, unsigned cap, Copy &&copy) {
	using Node = node_t<List>;
	using T = std::remove_reference_t<decltype(std::declval<Node &>().value)>;
	if (!((uint32)list.m_allocator.m_size < cap)) return (T *)nullptr;
	Node *node = node_of<Node>(list.m_allocator.m_next_free);
	struct fixed_list_node_pointers *l = links(node);
	if ((uint32)list.m_allocator.m_num_freed != 0) {
		struct fixed_list_node_pointers *nextFree = l->prev;
		copy((void *)&node->value);
		list.m_allocator.m_next_free = nextFree;
		list.m_allocator.m_num_freed = (uint32)list.m_allocator.m_num_freed - 1;
	} else {
		copy((void *)&node->value);
		list.m_allocator.m_next_free = links(node + 1);
	}
	list.m_allocator.m_size = (uint32)list.m_allocator.m_size + 1;
	l->prev = &list.m_end;
	l->next = list.m_end.next;
	list.m_end.next->prev = l;
	list.m_end.next = l;
	return &node->value;
}

// fixed_list::erase(position) when inlined: unlink, then the node goes on the free list. The element's destructor
// is the caller's to run first (the PS2 inlines it too, often only a vtable store with no PC equivalent).
template <class List> static inline void erase(List &list, struct fixed_list_node_pointers *p) {
	struct fixed_list_node_pointers *prev = p->prev;
	struct fixed_list_node_pointers *next = p->next;
	prev->next = next;
	next->prev = prev;
	p->prev = list.m_allocator.m_next_free;
	list.m_allocator.m_next_free = p;
	list.m_allocator.m_num_freed = (uint32)list.m_allocator.m_num_freed + 1;
	list.m_allocator.m_size = (uint32)list.m_allocator.m_size - 1;
}

// The inlined fixed_list constructor: empty, every node unused.
template <class List> static inline void init(List &list) {
	list.m_allocator.m_next_free = links(&list.m_allocator.m_array[0]);
	list.m_allocator.m_num_freed = 0;
	list.m_allocator.m_size = 0;
	list.m_end.prev = &list.m_end;
	list.m_end.next = &list.m_end;
}

// ---- fixed_vector ----------------------------------------------------------------------------------------
// fixed_vector::push_back(x) when inlined: copy into the next element, no capacity check (the PS2 inline has none;
// check the asm). `copy(void *place)` places it, as for push_front.
template <class Vec, class Copy> static inline void push_back(Vec &vec, Copy &&copy) {
	copy((void *)&vec.m_array[(uint32)vec.m_size]);
	vec.m_size = (uint32)vec.m_size + 1;
}

// ---- HamsterRandomClass ------------------------------------------------------------------------------------
// HamsterRandomClass::asUint32 when inlined (lagged Fibonacci, 17 words): index steps down (0 -> 16), the word at
// the new index gains the one 5 above it (mod 17). asInt32 is the same value as int.
static inline uint32 hamster_uint32(struct HamsterRandomClass &r) {
	int index = r.m_index;
	index = index != 0 ? index - 1 : 16;
	r.m_index = index;
	r.m_state[index] = r.m_state[index] + r.m_state[(index + 5) % 17];
	return (uint32)r.m_state[r.m_index];
}

}  // namespace fuz_inline
