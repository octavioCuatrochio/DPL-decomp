// STATUS: PORTED
// bucket: header   PS2 file: Projects/Driver4/Ai/Cop/AICop.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/Cop/AICop.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x3b1658 AI::Cop::Class::~Class
AI__Cop__Class::~AI__Cop__Class() {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_AI__Cop__Character__Class_48_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	{
		fixed_list_iterator_fuz__fixed_node_allocator_AI__Cop__Felon__Suspect__Class_5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ first;
		fixed_list_iterator_fuz__fixed_node_allocator_AI__Cop__Felon__Suspect__Class_5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ last;
		first.debug.ptr = this->m_felonSuspectList.m_end.next;
		last.debug.ptr = &this->m_felonSuspectList.m_end;
		void_fuz__memory_op__resolve_trivial_false___destruct_iterator_range_fuz__fixed_list_iterator_fuz__fixed_node_allocator_AI__Cop__Felon__Suspect__Class__5__fuz__fixed_list_node_pointers__ri__fuz_container_failure_policy_____(first, last);
	}
	// m_felonAnonymousList's destructor (PS2: explicit call with __in_chrg 2) runs implicitly after this body.
	// PS2: the inlined AI::Cop::Character::Class destructors then walk m_characterList and reset each
	// m_weapon vtable pointer to IInterface_virtual_table; vtable pointer stores have no PC equivalent.
	// The deleting-destructor `__in_chrg & 1 -> __builtin_delete` is C++ delete's job.
}

// 0x3b16e0 AI::Cop::Class::operator=
struct AI__Cop__Class &AI__Cop__Class::operator=(struct AI__Cop__Class &_ctor_arg) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Cop__Felon__Anonymous__Class_4_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Cop__Felon__Anonymous__Class_4_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	this->m_characterList = _ctor_arg.m_characterList;
	this->m_felonAnonymousList.clear();
	struct fixed_list_node_pointers *end = &_ctor_arg.m_felonAnonymousList.m_end;
	struct fixed_list_node_pointers *node = _ctor_arg.m_felonAnonymousList.m_end.next;
	while (node != end) {
		struct fixed_list_node_pointers *next = node->next;
		this->m_felonAnonymousList.push_back(
			static_cast<struct fixed_node_AI__Cop__Felon__Anonymous__Class_fuz__fixed_list_node_pointers_ *>(node)->value);
		node = next;
	}
	this->m_felonSuspectList = _ctor_arg.m_felonSuspectList;
	this->m_hamsterRandom = _ctor_arg.m_hamsterRandom; // PS2: inlined 0x48-byte block copy
	this->m_numberOfStepsUntilSound = _ctor_arg.m_numberOfStepsUntilSound;
	return *this;
}

