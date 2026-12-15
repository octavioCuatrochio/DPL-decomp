// STATUS: PORTED untested: 0x38d080 0x38d220 0x38db80 (every trial hit a PS2 FPU special value) | all untested asm-reviewed line by line 2026-12-12
// note (retest 2026-12-11, ticked per policy): CreateFragmentImpl Grenade/Rocket diffs = fields of the PS2 stack temporary the original never initialises (port zero-fills); RemoveFragmentsImpl 2/40 = garbage list links
// bucket: header   PS2 file: Projects/Driver4/Simulation/Fragments/FragmentManager.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Fragments/FragmentManager.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

#include <new>
#include <cstring>

// ---- inlined fuz::fixed_list / fixed_node_allocator code (the PS2 compiler pasted it into every function) ----
typedef fixed_node_fragment__Physical_fuz__fixed_list_node_pointers_ NodePhysical;
typedef fixed_node_fragment__NonPhysical_fuz__fixed_list_node_pointers_ NodeNonPhysical;
typedef fixed_node_fragment__StaticNonPhysical_fuz__fixed_list_node_pointers_ NodeStaticNonPhysical;
typedef fixed_node_fragment__VehiclePanel_fuz__fixed_list_node_pointers_ NodeVehiclePanel;
typedef fixed_node_fragment__Grenade_fuz__fixed_list_node_pointers_ NodeGrenade;
typedef fixed_node_fragment__Flash_fuz__fixed_list_node_pointers_ NodeFlash;
typedef fixed_node_fragment__Rocket_fuz__fixed_list_node_pointers_ NodeRocket;

// node -> allocator free list (chained through node->prev)
template <class List>
static void releaseNode(List &c, struct fixed_list_node_pointers *node) {
	node->prev = c.m_allocator.m_next_free;
	c.m_allocator.m_next_free = node;
	c.m_allocator.m_num_freed = c.m_allocator.m_num_freed + 1;
	c.m_allocator.m_size = c.m_allocator.m_size - 1;
}

template <class List>
static void linkFront(List &c, struct fixed_list_node_pointers *node) {
	node->prev = &c.m_end;
	node->next = c.m_end.next;
	c.m_end.next->prev = node;
	c.m_end.next = node;
}

// pop_back(): destroy the last value and free its node
template <class Node, class List, class Destroy>
static void popBack(List &c, Destroy destroy) {
	struct fixed_list_node_pointers *node = c.m_end.prev;
	struct fixed_list_node_pointers *newBack = node->prev;
	destroy(((Node *)node)->value);
	releaseNode(c, node);
	newBack->next = &c.m_end;
	c.m_end.prev = newBack;
}

// pop_front()
template <class Node, class List, class Destroy>
static void popFront(List &c, Destroy destroy) {
	struct fixed_list_node_pointers *node = c.m_end.next;
	struct fixed_list_node_pointers *newFront = node->next;
	destroy(((Node *)node)->value);
	releaseNode(c, node);
	newFront->prev = &c.m_end;
	c.m_end.next = newFront;
}

// for each node: if pred(value) { Delete; erase (destroy + free) }
template <class Node, class List, class Pred, class Del, class Destroy>
static void removeIf(List &c, Pred pred, Del del, Destroy destroy) {
	struct fixed_list_node_pointers *node = c.m_end.next;
	if (node == &c.m_end) {
		return;
	}
	struct fixed_list_node_pointers *next;
	do {
		next = node->next;
		if (pred(((Node *)node)->value)) {
			del(((Node *)node)->value);
			struct fixed_list_node_pointers *prev = node->prev;
			struct fixed_list_node_pointers *after = node->next;
			prev->next = after;
			after->prev = prev;
			destroy(((Node *)node)->value);
			releaseNode(c, node);
		}
		node = next;
	} while (next != &c.m_end);
}

// inlined fixed_node_allocator::allocate(val) + link at the front (copy-constructs val into the node)
template <class Node, class T, class List>
static void allocateFront(List &c, T &val) {
	struct fixed_list_node_pointers *node = c.m_allocator.m_next_free;
	if (c.m_allocator.m_num_freed == 0) {
		new (&((Node *)node)->value) T(val);
		c.m_allocator.m_next_free = (struct fixed_list_node_pointers *)((Node *)node + 1);
	} else {
		struct fixed_list_node_pointers *nextFree = node->prev;
		new (&((Node *)node)->value) T(val);
		c.m_allocator.m_next_free = nextFree;
		c.m_allocator.m_num_freed = c.m_allocator.m_num_freed - 1;
	}
	c.m_allocator.m_size = c.m_allocator.m_size + 1;
	linkFront(c, node);
}

// the model handle's high half is the container id
static uint32 containerIdOf(PI_MODEL_HANDLE &handle) {
	return (uint32)(uint16_t)(handle.handle_m >> 16);
}

static void destroyPhysical(struct fragment__Physical &v) {
	v.~fragment__Physical(); // out-of-line on the PS2 (VehiclePanel / Grenade use the base destructor)
}
template <class T>
static void destroyNothingT(T &) {
	// inlined destructor with no observable effect (empty count-down loop over m_effects)
}
#define destroyNothing [](auto &v) { destroyNothingT(v); }

// 0x38d080 bool FragmentManager::CreateFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>, fragment::SCreatePhysical1>
bool void_FragmentManager::CreateFragmentImpl(struct SCreatePhysical1 &create_parameters, TPhysical &container, struct fragment__Physical **fragment) {
	if (container.m_allocator.m_size == 0x14) {
		((NodePhysical *)container.m_end.prev)->value.Delete();
		popBack<NodePhysical>(container, destroyPhysical);
	}
	if (fragment != nullptr) {
		*fragment = nullptr;
	}
	alignas(16) unsigned char tmpBuf[sizeof(struct fragment__Physical)];
	memset(tmpBuf, 0, sizeof tmpBuf);
	struct fragment__Physical *tmp = new (tmpBuf) fragment__Physical();
	allocateFront<NodePhysical>(container, *tmp);
	tmp->~fragment__Physical();
	struct fragment__Physical *frag = &((NodePhysical *)container.m_end.next)->value;
	if (frag->Create(create_parameters)) {
		if (fragment != nullptr) {
			*fragment = frag;
		}
		return true;
	}
	popFront<NodePhysical>(container, destroyPhysical);
	return false;
}

// 0x38d220 bool FragmentManager::CreateFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy>, fragment::SCreatePhysical3>
bool void_FragmentManager::CreateFragmentImpl(struct SCreatePhysical3 &create_parameters, TPhysical &container, struct fragment__Physical **fragment) {
	if (container.m_allocator.m_size == 0x14) {
		((NodePhysical *)container.m_end.prev)->value.Delete();
		popBack<NodePhysical>(container, destroyPhysical);
	}
	if (fragment != nullptr) {
		*fragment = nullptr;
	}
	alignas(16) unsigned char tmpBuf[sizeof(struct fragment__Physical)];
	memset(tmpBuf, 0, sizeof tmpBuf);
	struct fragment__Physical *tmp = new (tmpBuf) fragment__Physical();
	allocateFront<NodePhysical>(container, *tmp);
	tmp->~fragment__Physical();
	struct fragment__Physical *frag = &((NodePhysical *)container.m_end.next)->value;
	if (frag->Create(create_parameters)) {
		if (fragment != nullptr) {
			*fragment = frag;
		}
		return true;
	}
	popFront<NodePhysical>(container, destroyPhysical);
	return false;
}

// 0x38d4c0 bool FragmentManager::CreateFragmentImpl<fragment::NonPhysical, fuz::fixed_list<fragment::NonPhysical, 60, ri::fuz_container_failure_policy>, fragment::SCreateNonPhysical>
bool void_FragmentManager::CreateFragmentImpl(struct SCreateNonPhysical &create_parameters, TNonPhysical &container, struct fragment__NonPhysical **fragment) {
	if (container.m_allocator.m_size == 0x3c) {
		((NodeNonPhysical *)container.m_end.prev)->value.Delete();
		popBack<NodeNonPhysical>(container, destroyNothing);
	}
	if (fragment != nullptr) {
		*fragment = nullptr;
	}
	// inlined default constructor: only these two fields are set
	alignas(16) unsigned char tmpBuf[sizeof(struct fragment__NonPhysical)];
	memset(tmpBuf, 0, sizeof tmpBuf);
	struct fragment__NonPhysical *tmp = (struct fragment__NonPhysical *)tmpBuf;
	tmp->m_effects.m_size = 0;
	tmp->m_model_handle.handle_m = 0xcccccccc;
	allocateFront<NodeNonPhysical>(container, *tmp);
	struct fragment__NonPhysical *frag = &((NodeNonPhysical *)container.m_end.next)->value;
	if (frag->Create(create_parameters)) {
		if (fragment != nullptr) {
			*fragment = frag;
		}
		return true;
	}
	popFront<NodeNonPhysical>(container, destroyNothing);
	return false;
}

// 0x38d898 bool FragmentManager::CreateFragmentImpl<fragment::StaticNonPhysical, fuz::fixed_list<fragment::StaticNonPhysical, 20, ri::fuz_container_failure_policy>, fragment::SCreateStaticNonPhysical>
bool void_FragmentManager::CreateFragmentImpl(struct SCreateStaticNonPhysical &create_parameters, TStaticNonPhysical &container, struct fragment__StaticNonPhysical **fragment) {
	if (container.m_allocator.m_size == 0x14) {
		((NodeStaticNonPhysical *)container.m_end.prev)->value.Delete();
		popBack<NodeStaticNonPhysical>(container, destroyNothing);
	}
	if (fragment != nullptr) {
		*fragment = nullptr;
	}
	alignas(16) unsigned char tmpBuf[sizeof(struct fragment__StaticNonPhysical)];
	memset(tmpBuf, 0, sizeof tmpBuf);
	struct fragment__StaticNonPhysical *tmp = (struct fragment__StaticNonPhysical *)tmpBuf;
	tmp->m_effects.m_size = 0;
	tmp->m_model_handle.handle_m = 0xcccccccc;
	struct fixed_list_node_pointers *node = container.m_allocator.allocate(*tmp);
	linkFront(container, node);
	struct fragment__StaticNonPhysical *frag = &((NodeStaticNonPhysical *)container.m_end.next)->value;
	if (frag->Create(create_parameters)) {
		if (fragment != nullptr) {
			*fragment = frag;
		}
		return true;
	}
	popFront<NodeStaticNonPhysical>(container, destroyNothing);
	return false;
}

// 0x38db80 bool FragmentManager::CreateFragmentImpl<fragment::VehiclePanel, fuz::fixed_list<fragment::VehiclePanel, 20, ri::fuz_container_failure_policy>, fragment::SCreateVehiclePanel1>
bool void_FragmentManager::CreateFragmentImpl(struct SCreateVehiclePanel1 &create_parameters, TVehiclePanel &container, struct fragment__VehiclePanel **fragment) {
	if (container.m_allocator.m_size == 0x14) {
		static_cast<struct fragment__Physical &>(((NodeVehiclePanel *)container.m_end.prev)->value).Delete();
		popBack<NodeVehiclePanel>(container, destroyPhysical);
	}
	if (fragment != nullptr) {
		*fragment = nullptr;
	}
	alignas(16) unsigned char tmpBuf[sizeof(struct fragment__VehiclePanel)];
	memset(tmpBuf, 0, sizeof tmpBuf);
	new (tmpBuf) fragment__Physical(); // only the base constructor is out-of-line
	struct fragment__VehiclePanel *tmp = (struct fragment__VehiclePanel *)tmpBuf;
	struct fixed_list_node_pointers *node = container.m_allocator.allocate(*tmp);
	linkFront(container, node);
	destroyPhysical(*tmp);
	struct fragment__VehiclePanel *frag = &((NodeVehiclePanel *)container.m_end.next)->value;
	if (frag->Create(create_parameters)) {
		if (fragment != nullptr) {
			*fragment = frag;
		}
		return true;
	}
	popFront<NodeVehiclePanel>(container, destroyPhysical);
	return false;
}

// 0x38ddb8 bool FragmentManager::CreateFragmentImpl<fragment::Grenade, fuz::fixed_list<fragment::Grenade, 5, ri::fuz_container_failure_policy>, fragment::SCreateGrenade>
bool void_FragmentManager::CreateFragmentImpl(struct SCreateGrenade &create_parameters, TGrenade &container, struct fragment__Grenade **fragment) {
	if (container.m_allocator.m_size == 5) {
		((NodeGrenade *)container.m_end.prev)->value.Delete();
		popBack<NodeGrenade>(container, destroyPhysical);
	}
	if (fragment != nullptr) {
		*fragment = nullptr;
	}
	alignas(16) unsigned char tmpBuf[sizeof(struct fragment__Grenade)];
	memset(tmpBuf, 0, sizeof tmpBuf);
	new (tmpBuf) fragment__Physical();
	struct fragment__Grenade *tmp = (struct fragment__Grenade *)tmpBuf;
	tmp->m_smoke_trail.m_pEffect = nullptr;
	tmp->m_smoke_trail.m_uiEffectIssueNum = 0;
	container.push_front(*tmp);
	destroyPhysical(*tmp);
	struct fragment__Grenade *frag = &((NodeGrenade *)container.m_end.next)->value;
	if (frag->Create(create_parameters)) {
		if (fragment != nullptr) {
			*fragment = frag;
		}
		return true;
	}
	popFront<NodeGrenade>(container, destroyPhysical);
	return false;
}

// 0x38dfc0 bool FragmentManager::CreateFragmentImpl<fragment::Flash, fuz::fixed_list<fragment::Flash, 20, ri::fuz_container_failure_policy>, fragment::SCreateFlash>
bool void_FragmentManager::CreateFragmentImpl(struct SCreateFlash &create_parameters, TFlash &container, struct fragment__Flash **fragment) {
	if (container.m_allocator.m_size == 0x14) {
		((NodeFlash *)container.m_end.prev)->value.Delete();
		popBack<NodeFlash>(container, destroyNothing);
	}
	if (fragment != nullptr) {
		*fragment = nullptr;
	}
	alignas(16) unsigned char tmpBuf[sizeof(struct fragment__Flash)];
	memset(tmpBuf, 0, sizeof tmpBuf);
	struct fragment__Flash *tmp = (struct fragment__Flash *)tmpBuf;
	tmp->m_model_handle.handle_m = 0xcccccccc;
	container.push_front(*tmp);
	struct fragment__Flash *frag = &((NodeFlash *)container.m_end.next)->value;
	if (frag->Create(create_parameters)) {
		if (fragment != nullptr) {
			*fragment = frag;
		}
		return true;
	}
	popFront<NodeFlash>(container, destroyNothing);
	return false;
}

// 0x38e190 bool FragmentManager::CreateFragmentImpl<fragment::Rocket, fuz::fixed_list<fragment::Rocket, 10, ri::fuz_container_failure_policy>, fragment::SCreateRocket>
bool void_FragmentManager::CreateFragmentImpl(struct SCreateRocket &create_parameters, TRocket &container, struct fragment__Rocket **fragment) {
	auto destroyRocket = [](struct fragment__Rocket &v) {
		v.m_cSound.~COneTimeSound(); // the only out-of-line part of ~Rocket
	};
	if (container.m_allocator.m_size == 10) {
		((NodeRocket *)container.m_end.prev)->value.Delete();
		popBack<NodeRocket>(container, destroyRocket);
	}
	if (fragment != nullptr) {
		*fragment = nullptr;
	}
	alignas(16) unsigned char tmpBuf[sizeof(struct fragment__Rocket)];
	memset(tmpBuf, 0, sizeof tmpBuf);
	struct fragment__Rocket *tmp = (struct fragment__Rocket *)tmpBuf;
	tmp->m_smoke_trail.m_pEffect = nullptr;
	tmp->m_model_handle.handle_m = 0xcccccccc;
	tmp->m_smoke_trail.m_uiEffectIssueNum = 0;
	tmp->m_light_handle.m_light = nullptr;
	tmp->m_light_handle.m_issue = 0;
	new (&tmp->m_cSound) COneTimeSound();
	container.push_front(*tmp);
	tmp->m_cSound.~COneTimeSound();
	struct fragment__Rocket *frag = &((NodeRocket *)container.m_end.next)->value;
	if (frag->Create(create_parameters)) {
		if (fragment != nullptr) {
			*fragment = frag;
		}
		return true;
	}
	popFront<NodeRocket>(container, destroyRocket);
	return false;
}

// 0x38e2f8 void FragmentManager::RemoveFragmentImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy> >
void void_FragmentManager::RemoveFragmentImpl(struct fragment__Physical *frag, TPhysical &container) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_fragment__Physical_20_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ iter;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_fragment__Physical_20_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *prev2;
  fixed_list_node_pointers *next2;
  
  pfVar1 = (container.m_end).next;
  while( true ) {
    if (pfVar1 == &container.m_end) {
      return;
    }
    if ((&((fixed_node_fragment__Physical_fuz__fixed_list_node_pointers_ *)(pfVar1))->value) == frag) break;
    pfVar1 = pfVar1->next;
  }
  frag->Delete();
  prev2 = pfVar1->prev;
  next2 = pfVar1->next;
  prev2->next = next2;
  next2->prev = prev2;
  frag->~fragment__Physical();
  pfVar1->prev = (container.m_allocator).m_next_free;
  (container.m_allocator).m_next_free = pfVar1;
  (container.m_allocator).m_num_freed = (container.m_allocator).m_num_freed + 1;
  (container.m_allocator).m_size = (container.m_allocator).m_size - 1;
  return;
}

// 0x3b80a0 void FragmentManager::RemoveFragmentsImpl<fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy> >
void void_FragmentManager::RemoveFragmentsImpl(TPhysical &container) {
	// Delete every fragment, then clear() the list
	for (struct fixed_list_node_pointers *node = container.m_end.next; node != &container.m_end; node = node->next) {
		((NodePhysical *)node)->value.Delete();
	}
	uint32 count = (uint32)container.m_allocator.m_size;
	while (count-- != 0) {
		popBack<NodePhysical>(container, destroyPhysical);
	}
}

// 0x3b8180 void FragmentManager::RemoveFragmentsImpl<fuz::fixed_list<fragment::VehiclePanel, 20, ri::fuz_container_failure_policy> >
void void_FragmentManager::RemoveFragmentsImpl(TVehiclePanel &container) {
	// Delete every fragment, then clear() the list
	for (struct fixed_list_node_pointers *node = container.m_end.next; node != &container.m_end; node = node->next) {
		static_cast<struct fragment__Physical &>(((NodeVehiclePanel *)node)->value).Delete();
	}
	uint32 count = (uint32)container.m_allocator.m_size;
	while (count-- != 0) {
		popBack<NodeVehiclePanel>(container, destroyPhysical);
	}
}

// 0x3b8260 void FragmentManager::RemoveFragmentsImpl<fuz::fixed_list<fragment::Grenade, 5, ri::fuz_container_failure_policy> >
void void_FragmentManager::RemoveFragmentsImpl(TGrenade &container) {
	// Delete every fragment, then clear() the list
	for (struct fixed_list_node_pointers *node = container.m_end.next; node != &container.m_end; node = node->next) {
		((NodeGrenade *)node)->value.Delete();
	}
	uint32 count = (uint32)container.m_allocator.m_size;
	while (count-- != 0) {
		popBack<NodeGrenade>(container, destroyPhysical);
	}
}

// 0x3b8340 void FragmentManager::RemoveFragmentsImpl<fuz::fixed_list<fragment::Flash, 20, ri::fuz_container_failure_policy> >
void void_FragmentManager::RemoveFragmentsImpl(TFlash &container) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_fragment__Flash_20_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ iter;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_fragment__Flash_20_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// size_t s;
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
  fixed_list_node_pointers *prev2;
  size_t s2;
  int iVar3;
  fixed_list_node_pointers *pfVar4;
  
  pfVar4 = (container.m_end).next;
  if (pfVar4 == &container.m_end) {
    s2 = (container.m_allocator).m_size;
  }
  else {
    do {
      ((fixed_node_fragment__Flash_fuz__fixed_list_node_pointers_ *)(pfVar4))->value.fragment__Flash::Delete();
      pfVar4 = pfVar4->next;
    } while (pfVar4 != &container.m_end);
    s2 = (container.m_allocator).m_size;
  }
  iVar3 = s2 - 1;
  if (iVar3 != -1) {
    do {
      pfVar4 = (container.m_end).prev;
      iVar3 = iVar3 + -1;
      prev2 = pfVar4->prev;
      pfVar4->prev = (container.m_allocator).m_next_free;
      (container.m_allocator).m_next_free = pfVar4;
      (container.m_allocator).m_num_freed = (container.m_allocator).m_num_freed + 1;
      (container.m_allocator).m_size = (container.m_allocator).m_size - 1;
      prev2->next = &container.m_end;
      (container.m_end).prev = prev2;
    } while (iVar3 != -1);
  }
  return;
}

// 0x3b8400 void FragmentManager::RemoveFragmentsImpl<fuz::fixed_list<fragment::Rocket, 10, ri::fuz_container_failure_policy> >
void void_FragmentManager::RemoveFragmentsImpl(TRocket &container) {
	// Delete every fragment, then clear() the list
	for (struct fixed_list_node_pointers *node = container.m_end.next; node != &container.m_end; node = node->next) {
		((NodeRocket *)node)->value.Delete();
	}
	uint32 count = (uint32)container.m_allocator.m_size;
	while (count-- != 0) {
		popBack<NodeRocket>(container, [](struct fragment__Rocket &v) { v.m_cSound.~COneTimeSound(); });
	}
}

// 0x3b84e0 void FragmentManager::RemoveFragmentsImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy> >
void void_FragmentManager::RemoveFragmentsImpl(uint32_t container_id, TPhysical &container) {
	removeIf<NodePhysical>(container,
		[&](struct fragment__Physical &v) { return containerIdOf(v.m_model_handle) == container_id; },
		[](struct fragment__Physical &v) { v.Delete(); },
		destroyPhysical);
}

// 0x3b85b0 void FragmentManager::RemoveFragmentsImpl<fragment::NonPhysical, fuz::fixed_list<fragment::NonPhysical, 60, ri::fuz_container_failure_policy> >
void void_FragmentManager::RemoveFragmentsImpl(uint32_t container_id, TNonPhysical &container) {
	removeIf<NodeNonPhysical>(container,
		[&](struct fragment__NonPhysical &v) { return containerIdOf(v.m_model_handle) == container_id; },
		[](struct fragment__NonPhysical &v) { v.Delete(); },
		destroyNothing);
}

// 0x3b86b8 void FragmentManager::RemoveFragmentsImpl<fragment::StaticNonPhysical, fuz::fixed_list<fragment::StaticNonPhysical, 20, ri::fuz_container_failure_policy> >
void void_FragmentManager::RemoveFragmentsImpl(uint32_t container_id, TStaticNonPhysical &container) {
	removeIf<NodeStaticNonPhysical>(container,
		[&](struct fragment__StaticNonPhysical &v) { return containerIdOf(v.m_model_handle) == container_id; },
		[](struct fragment__StaticNonPhysical &v) { v.Delete(); },
		destroyNothing);
}

// 0x3b87c0 void FragmentManager::RemoveFragmentsImpl<fragment::VehiclePanel, fuz::fixed_list<fragment::VehiclePanel, 20, ri::fuz_container_failure_policy> >
void void_FragmentManager::RemoveFragmentsImpl(uint32_t container_id, TVehiclePanel &container) {
	removeIf<NodeVehiclePanel>(container,
		[&](struct fragment__VehiclePanel &v) { return containerIdOf(v.m_model_handle) == container_id; },
		[](struct fragment__VehiclePanel &v) { static_cast<struct fragment__Physical &>(v).Delete(); },
		destroyPhysical);
}

// 0x3b8890 void FragmentManager::RemoveFragmentsImpl<fragment::Grenade, fuz::fixed_list<fragment::Grenade, 5, ri::fuz_container_failure_policy> >
void void_FragmentManager::RemoveFragmentsImpl(uint32_t container_id, TGrenade &container) {
	if (container_id == 0x39) {
		removeIf<NodeGrenade>(container,
		[&](struct fragment__Grenade &v) { return containerIdOf(v.m_model_handle) == 0x39; },
		[](struct fragment__Grenade &v) { v.Delete(); },
		destroyPhysical);
	}
}

// 0x3b8968 void FragmentManager::RemoveFragmentsImpl<fragment::Flash, fuz::fixed_list<fragment::Flash, 20, ri::fuz_container_failure_policy> >
void void_FragmentManager::RemoveFragmentsImpl(uint32_t container_id, TFlash &container) {
	if (container_id == 0x39) {
		removeIf<NodeFlash>(container,
		[&](struct fragment__Flash &v) { return containerIdOf(v.m_model_handle) == 0x39; },
		[](struct fragment__Flash &v) { v.Delete(); },
		destroyNothing);
	}
}

// 0x3b8a30 void FragmentManager::RemoveFragmentsImpl<fragment::Rocket, fuz::fixed_list<fragment::Rocket, 10, ri::fuz_container_failure_policy> >
void void_FragmentManager::RemoveFragmentsImpl(uint32_t container_id, TRocket &container) {
	removeIf<NodeRocket>(container,
		[&](struct fragment__Rocket &v) { return containerIdOf(v.m_model_handle) == container_id; },
		[](struct fragment__Rocket &v) { v.Delete(); },
		[](struct fragment__Rocket &v) { v.m_cSound.~COneTimeSound(); });
}

// 0x3b8b08 void FragmentManager::RemoveFragmentsImpl<fragment::Physical, fuz::fixed_list<fragment::Physical, 20, ri::fuz_container_failure_policy> >
void void_FragmentManager::RemoveFragmentsImpl(union RegionId region_id, TPhysical &container) {
	removeIf<NodePhysical>(container,
		[&](struct fragment__Physical &v) { return v.m_region_id.xz == region_id.xz; },
		[](struct fragment__Physical &v) { v.Delete(); },
		destroyPhysical);
}

// 0x3b8bd8 void FragmentManager::RemoveFragmentsImpl<fragment::NonPhysical, fuz::fixed_list<fragment::NonPhysical, 60, ri::fuz_container_failure_policy> >
void void_FragmentManager::RemoveFragmentsImpl(union RegionId region_id, TNonPhysical &container) {
	removeIf<NodeNonPhysical>(container,
		[&](struct fragment__NonPhysical &v) { return v.m_region_id.xz == region_id.xz; },
		[](struct fragment__NonPhysical &v) { v.Delete(); },
		destroyNothing);
}

// 0x3b8cd8 void FragmentManager::RemoveFragmentsImpl<fragment::StaticNonPhysical, fuz::fixed_list<fragment::StaticNonPhysical, 20, ri::fuz_container_failure_policy> >
void void_FragmentManager::RemoveFragmentsImpl(union RegionId region_id, TStaticNonPhysical &container) {
	removeIf<NodeStaticNonPhysical>(container,
		[&](struct fragment__StaticNonPhysical &v) { return v.m_region_id.xz == region_id.xz; },
		[](struct fragment__StaticNonPhysical &v) { v.Delete(); },
		destroyNothing);
}

// 0x3b8dd8 FragmentManager::FragmentManager
void_FragmentManager::void_FragmentManager() {
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  fixed_list_node_pointers *pfVar5;
  fixed_list_node_pointers *pfVar6;
  fixed_list_node_pointers *pfVar7;
  
  pfVar2 = &(this->m_physical).m_end;
  pfVar3 = &(this->m_non_physical).m_end;
  pfVar4 = &(this->m_static_non_physical).m_end;
  pfVar5 = &(this->m_vehicle_panel).m_end;
  pfVar6 = &(this->m_grenade).m_end;
  pfVar7 = &(this->m_flash).m_end;

  (this->m_physical).m_allocator.m_next_free = (fixed_list_node_pointers *)&this->m_physical;
  (this->m_physical).m_end.prev = pfVar2;
  pfVar1 = &(this->m_rocket).m_end;
  (this->m_non_physical).m_allocator.m_next_free = (fixed_list_node_pointers *)&this->m_non_physical
  ;
  (this->m_non_physical).m_end.prev = pfVar3;
  (this->m_static_non_physical).m_allocator.m_next_free =
       (fixed_list_node_pointers *)&this->m_static_non_physical;
  (this->m_static_non_physical).m_end.prev = pfVar4;
  (this->m_vehicle_panel).m_allocator.m_next_free =
       (fixed_list_node_pointers *)&this->m_vehicle_panel;
  (this->m_vehicle_panel).m_end.prev = pfVar5;
  (this->m_grenade).m_allocator.m_next_free = (fixed_list_node_pointers *)&this->m_grenade;
  (this->m_grenade).m_end.prev = pfVar6;
  (this->m_flash).m_allocator.m_next_free = (fixed_list_node_pointers *)&this->m_flash;
  (this->m_flash).m_end.prev = pfVar7;
  (this->m_physical).m_allocator.m_num_freed = 0;
  (this->m_physical).m_allocator.m_size = 0;
  (this->m_physical).m_end.next = pfVar2;
  (this->m_non_physical).m_allocator.m_num_freed = 0;
  (this->m_non_physical).m_allocator.m_size = 0;
  (this->m_non_physical).m_end.next = pfVar3;
  (this->m_static_non_physical).m_allocator.m_num_freed = 0;
  (this->m_static_non_physical).m_allocator.m_size = 0;
  (this->m_static_non_physical).m_end.next = pfVar4;
  (this->m_vehicle_panel).m_allocator.m_num_freed = 0;
  (this->m_vehicle_panel).m_allocator.m_size = 0;
  (this->m_vehicle_panel).m_end.next = pfVar5;
  (this->m_grenade).m_allocator.m_num_freed = 0;
  (this->m_grenade).m_allocator.m_size = 0;
  (this->m_grenade).m_end.next = pfVar6;
  (this->m_flash).m_allocator.m_num_freed = 0;
  (this->m_flash).m_allocator.m_size = 0;
  (this->m_flash).m_end.next = pfVar7;
  (this->m_rocket).m_allocator.m_num_freed = 0;
  (this->m_rocket).m_allocator.m_size = 0;
  (this->m_rocket).m_allocator.m_next_free = (fixed_list_node_pointers *)&this->m_rocket;
  (this->m_rocket).m_end.prev = pfVar1;
  (this->m_rocket).m_end.next = pfVar1;
}

// 0x3b9738 void FragmentManager::RemoveFragmentsImpl<fuz::fixed_list<fragment::NonPhysical, 60, ri::fuz_container_failure_policy> >
void void_FragmentManager::RemoveFragmentsImpl(TNonPhysical &container) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_fragment__NonPhysical_60_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ iter;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_fragment__NonPhysical_60_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
  fixed_list_node_pointers *pfVar1;
  
  for (pfVar1 = (container.m_end).next; pfVar1 != &container.m_end; pfVar1 = pfVar1->next) {
    ((fixed_node_fragment__NonPhysical_fuz__fixed_list_node_pointers_ *)(pfVar1))->value.fragment__NonPhysical::Delete();
  }
  ((fuz__fixed_list_fragment__NonPhysical__60__ri__fuz_container_failure_policy_ *)((&container)))->clear();
  return;
}

// 0x3b9798 void FragmentManager::RemoveFragmentsImpl<fuz::fixed_list<fragment::StaticNonPhysical, 20, ri::fuz_container_failure_policy> >
void void_FragmentManager::RemoveFragmentsImpl(TStaticNonPhysical &container) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_fragment__StaticNonPhysical_20_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ iter;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_fragment__StaticNonPhysical_20_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
  fixed_list_node_pointers *pfVar1;
  
  for (pfVar1 = (container.m_end).next; pfVar1 != &container.m_end; pfVar1 = pfVar1->next) {
    ((fixed_node_fragment__StaticNonPhysical_fuz__fixed_list_node_pointers_ *)(pfVar1))->value.fragment__StaticNonPhysical::Delete();
  }
  ((fuz__fixed_list_fragment__StaticNonPhysical__20__ri__fuz_container_failure_policy_ *)((&container)))->clear()
  ;
  return;
}

