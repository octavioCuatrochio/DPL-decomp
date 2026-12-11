// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Hamster/02.28_D4/Hamster/Utilities/set_facade.h
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/Utilities/set_facade.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "fuz_inline.h"

// 0x3be830 set_facade::set_facade<CitySpoolBuffer, CitySpoolBuffer::policy, fuz::fixed_list<CitySpoolBuffer, 32, ri::fuz_container_failure_policy> >::iterator set_facade::find<set_facade::set_facade<CitySpoolBuffer, CitySpoolBuffer::policy, fuz::fixed_list<CitySpoolBuffer, 32, ri::fuz_container_failure_policy> >, hamster::CAutoPtr<CitySpoolBuffer, int> >
struct fixed_list_iterator_fuz__fixed_node_allocator_CitySpoolBuffer_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ set_facade__set_facade_CitySpoolBuffer__CitySpoolBuffer__policy__fuz__fixed_list_CitySpoolBuffer__32__ri__fuz_container_failure_policy_____iterator_set_facade__find_set_facade__set_facade_CitySpoolBuffer__CitySpoolBuffer__policy__fuz__fixed_list_CitySpoolBuffer__32__ri__fuz_container_failure_policy_____hamster__CAutoPtr_CitySpoolBuffer__int___(struct void_set_facade__set_facade_CitySpoolBuffer__CitySpoolBuffer__policy__fuz__fixed_list_CitySpoolBuffer__32__ri__fuz_container_failure_policy___ &f, struct CAutoPtr_CitySpoolBuffer_int_ &t) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_CitySpoolBuffer_int_ &t;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_CitySpoolBuffer_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ __first;
	// struct CitySpoolBuffer *p;
	// struct CitySpoolBuffer *from;
	// linear walk from m_end.next; stops at the node whose value is t.m_pPointer, else returns the last position reached (m_end)
	struct fixed_list_node_pointers *p = f.c_.m_end.next;
	struct fixed_list_node_pointers *end = &f.c_.m_end;
	if (p != end) {
		do {
			using Node = fixed_list_node_CitySpoolBuffer_;
			if (t.m_pPointer == &fuz_inline::value<Node>(p)) break;
			p = p->next;
		} while (p != end);
	}
	fixed_list_iterator_fuz__fixed_node_allocator_CitySpoolBuffer_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result{};
	result.debug.ptr = p;
	return result;
}

// 0x3bece0 void set_facade::set_facade<CitySpoolBuffer, CitySpoolBuffer::policy, fuz::fixed_list<CitySpoolBuffer, 32, ri::fuz_container_failure_policy> >::insert<CitySpoolBuffer>
void void_set_facade__set_facade_CitySpoolBuffer__CitySpoolBuffer__policy__fuz__fixed_list_CitySpoolBuffer__32__ri__fuz_container_failure_policy___::insert(struct CitySpoolBuffer &t) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_CitySpoolBuffer_32_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// struct fixed_list_node_pointers *at_prev;
	// struct fixed_node_CitySpoolBuffer_fuz__fixed_list_node_pointers_ *new_node;
	// struct fixed_list_node_pointers *next_next_free;
	// struct fixed_node_CitySpoolBuffer_fuz__fixed_list_node_pointers_ *to;
	// void *place;
	// The PS2 copies the element bitwise (no copy constructor is called): the fields are read first (the temporary),
	// then written into the new node. Node goes at the back of the list: push_back.
	auto &list = this->c_;
	using Node = fixed_list_node_CitySpoolBuffer_;
	struct fixed_list_node_pointers *pfVar5 = &list.m_end;
	// temporary copy of the element
	struct CAutoPtr_IChunkBuffer_int_ piChunk = t.m_piChunkBuffer;
	auto eSpool = t.m_eSpoolType;
	auto nSize = t.m_nSize;
	struct CAutoPtr_CitySpoolLoader_int_ loader = t.m_pCitySpoolLoader;
	auto nContainer = t.m_nContainerID;
	auto eBusy = t.m_eBusy;
	auto locked = t.m_lockedBuffer;

	// the new node is the next free one
	struct fixed_list_node_pointers *pfVar2 = list.m_allocator.m_next_free;
	Node *node = fuz_inline::node_of<Node>(pfVar2);
	CitySpoolBuffer &d = node->value;
	d.m_piChunkBuffer.m_pPointer = piChunk.m_pPointer;
	d.m_eSpoolType = eSpool;
	d.m_nSize = nSize;
	d.m_pCitySpoolLoader.m_pPointer = loader.m_pPointer;
	d.m_nContainerID = nContainer;
	d.m_eBusy = eBusy;
	d.m_lockedBuffer = locked;
	if (list.m_allocator.m_num_freed == 0) {
		// never-used node: the free list moves to the next node
		list.m_allocator.m_next_free = fuz_inline::links(node + 1);
	} else {
		// a freed node: its prev link chains the free list
		list.m_allocator.m_next_free = pfVar2->prev;
		list.m_allocator.m_num_freed = list.m_allocator.m_num_freed - 1;
	}
	list.m_allocator.m_size = list.m_allocator.m_size + 1;

	struct fixed_list_node_pointers *pfVar1 = pfVar5->prev;
	pfVar2->next = pfVar5;
	pfVar2->prev = pfVar1;
	pfVar5->prev = pfVar2;
	pfVar1->next = pfVar2;
}

// 0x3c7a28 void set_facade::set_facade<chunk_buffer::registration, chunk_buffer::registration_policy, fuz::fixed_vector<chunk_buffer::registration, 16, ri::fuz_container_failure_policy> >::erase<chunk_buffer::registration>
void void_set_facade__set_facade_chunk_buffer__registration__chunk_buffer__registration_policy__fuz__fixed_vector_chunk_buffer__registration__16__ri__fuz_container_failure_policy___::erase(struct registration &t) {
	// locals in the PS2 build (incl. inlined callees):
	// struct registration *i;
	// struct registration *remove;
	// size_t index;
	// struct registration *from;
	// size_t size;
	// struct registration &r;
	auto &vec = this->c_;
	registration *first = &vec.m_array[0];
	size_t size = vec.m_size;
	registration *end = first + size;
	registration *pos = set_facade__set_facade_chunk_buffer__registration__chunk_buffer__registration_policy__fuz__fixed_vector_chunk_buffer__registration__16__ri__fuz_container_failure_policy_____iterator_set_facade__find_set_facade__set_facade_chunk_buffer__registration__chunk_buffer__registration_policy__fuz__fixed_vector_chunk_buffer__registration__16__ri__fuz_container_failure_policy_____chunk_buffer__registration_(*this, t);
	registration *tAfterFind = &t; // $17 = t (callee-saved), unchanged by find
	if (pos != end) {
		ptrdiff_t index = pos - first;
		for (size_t k = (size_t)index + 1; k < size; ++k) {
			first[k - 1] = first[k];
		}
	}
	vec.m_size = vec.m_size - 1;
	IChunkDataModule *aVar2 = tAfterFind->pManagerAndModule->piModule.m_pPointer;
	aVar2->UnRegisterData();
	TCompletionVector *pTVar3 = tAfterFind->are_you_done_yet;
	pTVar3->m_array[pTVar3->m_size].m_pPointer = aVar2;
	pTVar3->m_size = pTVar3->m_size + 1;
}

// 0x3c7b18 set_facade::set_facade<chunk_buffer::registration, chunk_buffer::registration_policy, fuz::fixed_vector<chunk_buffer::registration, 16, ri::fuz_container_failure_policy> >::iterator set_facade::find<set_facade::set_facade<chunk_buffer::registration, chunk_buffer::registration_policy, fuz::fixed_vector<chunk_buffer::registration, 16, ri::fuz_container_failure_policy> >, chunk_buffer::registration>
struct registration *set_facade__set_facade_chunk_buffer__registration__chunk_buffer__registration_policy__fuz__fixed_vector_chunk_buffer__registration__16__ri__fuz_container_failure_policy_____iterator_set_facade__find_set_facade__set_facade_chunk_buffer__registration__chunk_buffer__registration_policy__fuz__fixed_vector_chunk_buffer__registration__16__ri__fuz_container_failure_policy_____chunk_buffer__registration_(struct void_set_facade__set_facade_chunk_buffer__registration__chunk_buffer__registration_policy__fuz__fixed_vector_chunk_buffer__registration__16__ri__fuz_container_failure_policy___ &f, struct registration &t) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
	// struct registration &t;
	// find_if(first, last, find_predicate(t), random_access_iterator_tag): out-of-line call 0x3c7250
	registration *first = &f.c_.m_array[0];
	registration *last = first + (size_t)f.c_.m_size;
	struct find_predicate_chunk_buffer__registration_policy_chunk_buffer__registration_ pred{t};
	random_access_iterator_tag tag{};
	return find_if_chunk_buffer__registration____set_facade__find_predicate_chunk_buffer__registration_policy__chunk_buffer__registration___(first, last, pred, tag);
}
