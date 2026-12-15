// STATUS: PORTED (get/deleter_list_begin first-use guards are function statics: dpl.h has no globals for the PS2 guards 0x461ae0/0x461ae4/0x47a778/...)
// note (retest 2026-12-11, ticked per OOB/PC-size policy): remaining FAILs are tester/PC-layout gaps: tester: (1) typed_node<T>::type raw aligned storage (type__60_2358 x[]) is compared in 8-byte units on PC vs 4-byte on PS2 and holds a PC-layout T: SLifeEventDebugging (char buffer[256] + char *p) FAILs on x[32] (PS2 0, port 8 = PC bytes 0x100..0x107 = p) / x[64] (PS2 120 = p, port 0) in create_node/destroy_node/get 0x39c4f8 0x39c5b8 0x39c628; NHamsterInput::CAllocation (vptr 8 bytes on PC) shows PS2 x[i] == port x[i-1] in 0x3c3818 0x3c3d40 0x3c42f8, every trial. (2) deleter_list_begin 0x39c558 returns &_0_del (dpl.h global, PS2 0x453a28): PS2 0x453a28, port 0x0 (tester cannot map the address of this global back). Port matches asm (guard 0x461ae0 -> function static since dpl.h has no global for it; atexit(delete_all); _0_del=0). 17/23 PASS.
// bucket: manual   PS2 file: Projects/Fundamental/singleton.hpp
// Bodies: python3 -I tools/agent.py body Projects/Fundamental/singleton.hpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <cstdlib>
#include <cstring>
#include <new>

// The static typed_node<T> of each singleton: node (deleter link) then aligned storage for the T.
#define SINGLETON_T_SLifeEventDebugging _Q32rit9singleton1Z19SLifeEventDebugging54create_node__Q22rit9singleton1Z19SLifeEventDebugging_0_t
#define SINGLETON_T_active _Q32rit9singleton1ZQ215shutdown_detail6active59create_node__Q22rit9singleton1ZQ215shutdown_detail6active_0_t
#define SINGLETON_T_CAllocation _Q32rit9singleton1ZQ213NHamsterInput11CAllocation63create_node__Q22rit9singleton1ZQ213NHamsterInput11CAllocation_0_t
#define SINGLETON_T_cage_handler_data _Q32rit9singleton1ZQ37hamster11cage_detail17cage_handler_data75create_node__Q22rit9singleton1ZQ37hamster11cage_detail17cage_handler_data_0_t
#define SINGLETON_T_cage_registration _Q32rit9singleton1ZQ23fuzt12fixed_vector3ZQ37hamster11cage_detail33cage_object_registration_refcountUi128ZQ22ri28fuz_container_failure_policy155create_node__Q22rit9singleton1ZQ23fuzt12fixed_vector3ZQ37hamster11cage_detail33cage_object_registration_refcountUi128ZQ22ri28fuz_container_failure_policy_0_t
#define SINGLETON_T_factory_handler _Q32rit9singleton1ZQ27hamstert23CWrappableObjectHandler3ZQ27hamster12EFactoryTypeQ27hamster12EFactoryType0Ui334_125create_node__Q22rit9singleton1ZQ27hamstert23CWrappableObjectHandler3ZQ27hamster12EFactoryTypeQ27hamster12EFactoryType0Ui334_0_t
#define SINGLETON_T_singleton_handler _Q32rit9singleton1ZQ27hamstert23CWrappableObjectHandler3ZQ27hamster14ESingletonTypeQ27hamster14ESingletonType0Ui199_129create_node__Q22rit9singleton1ZQ27hamstert23CWrappableObjectHandler3ZQ27hamster14ESingletonTypeQ27hamster14ESingletonType0Ui199_0_t

// Inlined tail of every create_node: push the node on the deleter list (deleter_list_begin is called twice).
static inline void link_deleter(struct deleter_node *node, deleter_type del) {
	node->del = del;
	node->next = ri_detail__singleton__deleter_list_begin();
	ri_detail__singleton__deleter_list_begin() = node;
}

// 0x39c4f8 ri::singleton<SLifeEventDebugging>::create_node
struct SLifeEventDebugging *ri__singleton_SLifeEventDebugging___create_node() {
	struct SLifeEventDebugging *p = (struct SLifeEventDebugging *)&SINGLETON_T_SLifeEventDebugging.type;
	// the inlined SLifeEventDebugging constructor: terminate the buffer, then Reset()
	p->buffer[0xff] = 0;
	p->Reset();
	link_deleter(&SINGLETON_T_SLifeEventDebugging.node, ri__singleton_SLifeEventDebugging___destroy_node);
	return p;
}

// 0x39c558 ri_detail::singleton::deleter_list_begin
struct deleter_node *&ri_detail__singleton__deleter_list_begin() {
	static int initialised;   // PS2 guard 0x461ae0 (not in dpl.h)
	if (initialised == 0) {
		atexit(ri_detail__singleton__delete_all);
		_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv_0_del = nullptr;
		initialised = 1;
	}
	return _Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv_0_del;
}

// 0x39c5b8 ri::singleton<SLifeEventDebugging>::destroy_node
void ri__singleton_SLifeEventDebugging___destroy_node() {
  ri__singleton_SLifeEventDebugging___get();
  return;
}

// 0x39c5d8 ri_detail::singleton::delete_all
void ri_detail__singleton__delete_all() {
	// locals in the PS2 build (incl. inlined callees):
	// struct deleter_node *p;
	// deleter_type del;
	struct deleter_node *p = ri_detail__singleton__deleter_list_begin();
	while (p != nullptr) {
		deleter_type del = p->del;
		p = p->next;   // read before the call (delay slot)
		del();
	}
}

// 0x39c628 ri::singleton<SLifeEventDebugging>::get
struct SLifeEventDebugging &ri__singleton_SLifeEventDebugging___get() {
  // PS2: a guard word set together with node (nothing else reads it; the tester keeps guard == (node != 0)):
  // "no node yet" is the same test, and it holds in a replayed world where node is set
  if (_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging_0_node == nullptr) {
    _Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging_0_node =
         ri__singleton_SLifeEventDebugging___create_node();
  }
  return
  *(_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging_0_node);
}

// 0x39c6d8 ri::singleton<shutdown_detail::active>::create_node
struct active *ri__singleton_shutdown_detail__active___create_node() {
	link_deleter(&SINGLETON_T_active.node, ri__singleton_shutdown_detail__active___destroy_node);
	return (struct active *)&SINGLETON_T_active.type;
}

// 0x39c770 ri::singleton<shutdown_detail::active>::get
struct active &ri__singleton_shutdown_detail__active___get() {
  // PS2: a guard word set together with node (nothing else reads it; the tester keeps guard == (node != 0)):
  // "no node yet" is the same test, and it holds in a replayed world where node is set
  if (_Q32rit9singleton1ZQ215shutdown_detail6active51get__Q22rit9singleton1ZQ215shutdown_detail6active_0_node == nullptr) {
    _Q32rit9singleton1ZQ215shutdown_detail6active51get__Q22rit9singleton1ZQ215shutdown_detail6active_0_node = ri__singleton_shutdown_detail__active___create_node();
  }
  return
  *(_Q32rit9singleton1ZQ215shutdown_detail6active51get__Q22rit9singleton1ZQ215shutdown_detail6active_0_node)
  ;
}

// 0x39c858 ri::singleton<shutdown_detail::active>::destroy_node
void ri__singleton_shutdown_detail__active___destroy_node() {
  ri__singleton_shutdown_detail__active___get();
  return;
}

// 0x3c3818 ri::singleton<NHamsterInput::CAllocation>::create_node
struct NHamsterInput__CAllocation *singleton_NHamsterInput__CAllocation_::create_node() {
	// locals in the PS2 build (incl. inlined callees):
	// struct NHamsterInput__CAllocation *result;
	struct NHamsterInput__CAllocation *result = new ((void *)&SINGLETON_T_CAllocation.type) NHamsterInput__CAllocation();
	link_deleter(&SINGLETON_T_CAllocation.node, destroy_node);
	return result;
}

// 0x3c3d40 ri::singleton<NHamsterInput::CAllocation>::destroy_node
void singleton_NHamsterInput__CAllocation_::destroy_node() {
  get();
  return;
}

// 0x3c42f8 ri::singleton<NHamsterInput::CAllocation>::get
struct NHamsterInput__CAllocation &singleton_NHamsterInput__CAllocation_::get() {
  // PS2: a guard word set together with node (nothing else reads it; the tester keeps guard == (node != 0)):
  // "no node yet" is the same test, and it holds in a replayed world where node is set
  if (_Q32rit9singleton1ZQ213NHamsterInput11CAllocation55get__Q22rit9singleton1ZQ213NHamsterInput11CAllocation_0_node == nullptr) {
    _Q32rit9singleton1ZQ213NHamsterInput11CAllocation55get__Q22rit9singleton1ZQ213NHamsterInput11CAllocation_0_node = create_node();
  }
  return
  *(_Q32rit9singleton1ZQ213NHamsterInput11CAllocation55get__Q22rit9singleton1ZQ213NHamsterInput11CAllocation_0_node)
  ;
}

// 0x3c5030 ri::singleton<hamster::cage_detail::cage_handler_data>::create_node
struct cage_handler_data *ri__singleton_hamster__cage_detail__cage_handler_data___create_node() {
	struct cage_handler_data *p = (struct cage_handler_data *)&SINGLETON_T_cage_handler_data.type;
	memset(p, 0, sizeof(struct cage_handler_data));   // value-initialised (PS2: memset 0x480)
	link_deleter(&SINGLETON_T_cage_handler_data.node, ri__singleton_hamster__cage_detail__cage_handler_data___destroy_node);
	return p;
}

// 0x3c5098 ri::singleton<fuz::fixed_vector<hamster::cage_detail::cage_object_registration_refcount, 128, ri::fuz_container_failure_policy> >::create_node
cage_registration_container *ri__singleton_fuz__fixed_vector_hamster__cage_detail__cage_object_registration_refcount__128__ri__fuz_container_failure_policy_____create_node() {
	cage_registration_container *p = (cage_registration_container *)&SINGLETON_T_cage_registration.type;
	p->m_size = 0;   // the inlined fixed_vector constructor
	link_deleter(&SINGLETON_T_cage_registration.node, ri__singleton_fuz__fixed_vector_hamster__cage_detail__cage_object_registration_refcount__128__ri__fuz_container_failure_policy_____destroy_node);
	return p;
}

// 0x3c54c8 ri::singleton<hamster::CWrappableObjectHandler<hamster::EFactoryType, 0, 334> >::create_node
struct CWrappableObjectHandler_hamster__EFactoryType_EFactoryType_File_334_ *ri__singleton_hamster__CWrappableObjectHandler_hamster__EFactoryType__0__334_____create_node() {
	struct CWrappableObjectHandler_hamster__EFactoryType_EFactoryType_File_334_ *p =
		(struct CWrappableObjectHandler_hamster__EFactoryType_EFactoryType_File_334_ *)&SINGLETON_T_factory_handler.type;
	for (int i = 0; i < 334; i++) {   // the inlined creators_type constructors
		p->m_creators[i].wrappers.m_size = 0;
		p->m_creators[i].leaf = nullptr;
	}
	link_deleter(&SINGLETON_T_factory_handler.node, ri__singleton_hamster__CWrappableObjectHandler_hamster__EFactoryType__0__334_____destroy_node);
	return p;
}

// 0x3c5550 ri::singleton<hamster::CWrappableObjectHandler<hamster::ESingletonType, 0, 199> >::create_node
struct CWrappableObjectHandler_hamster__ESingletonType_ESingletonType_Game_199_ *ri__singleton_hamster__CWrappableObjectHandler_hamster__ESingletonType__0__199_____create_node() {
	struct CWrappableObjectHandler_hamster__ESingletonType_ESingletonType_Game_199_ *p =
		(struct CWrappableObjectHandler_hamster__ESingletonType_ESingletonType_Game_199_ *)&SINGLETON_T_singleton_handler.type;
	for (int i = 0; i < 199; i++) {   // the inlined creators_type constructors
		p->m_creators[i].wrappers.m_size = 0;
		p->m_creators[i].leaf = nullptr;
	}
	link_deleter(&SINGLETON_T_singleton_handler.node, ri__singleton_hamster__CWrappableObjectHandler_hamster__ESingletonType__0__199_____destroy_node);
	return p;
}

// 0x3c55d0 ri::singleton<fuz::fixed_vector<hamster::cage_detail::cage_object_registration_refcount, 128, ri::fuz_container_failure_policy> >::get
cage_registration_container &ri__singleton_fuz__fixed_vector_hamster__cage_detail__cage_object_registration_refcount__128__ri__fuz_container_failure_policy_____get() {
	// PS2 guard 0x47a778 (not in dpl.h): node and guard are set together and nothing else reads the guard, so "no node yet" is the same
	// test; it also holds in a replayed world, where the recorded node is set (a private guard was 0 there)
	if (_Q32rit9singleton1ZQ23fuzt12fixed_vector3ZQ37hamster11cage_detail33cage_object_registration_refcountUi128ZQ22ri28fuz_container_failure_policy147get__Q22rit9singleton1ZQ23fuzt12fixed_vector3ZQ37hamster11cage_detail33cage_object_registration_refcountUi128ZQ22ri28fuz_container_failure_policy_0_node == nullptr) {
		_Q32rit9singleton1ZQ23fuzt12fixed_vector3ZQ37hamster11cage_detail33cage_object_registration_refcountUi128ZQ22ri28fuz_container_failure_policy147get__Q22rit9singleton1ZQ23fuzt12fixed_vector3ZQ37hamster11cage_detail33cage_object_registration_refcountUi128ZQ22ri28fuz_container_failure_policy_0_node =
			ri__singleton_fuz__fixed_vector_hamster__cage_detail__cage_object_registration_refcount__128__ri__fuz_container_failure_policy_____create_node();
	}
	return *_Q32rit9singleton1ZQ23fuzt12fixed_vector3ZQ37hamster11cage_detail33cage_object_registration_refcountUi128ZQ22ri28fuz_container_failure_policy147get__Q22rit9singleton1ZQ23fuzt12fixed_vector3ZQ37hamster11cage_detail33cage_object_registration_refcountUi128ZQ22ri28fuz_container_failure_policy_0_node;
}

// 0x3c5630 ri::singleton<hamster::cage_detail::cage_handler_data>::destroy_node
void ri__singleton_hamster__cage_detail__cage_handler_data___destroy_node() {
  ri__singleton_hamster__cage_detail__cage_handler_data___get();
  return;
}

// 0x3c5650 ri::singleton<fuz::fixed_vector<hamster::cage_detail::cage_object_registration_refcount, 128, ri::fuz_container_failure_policy> >::destroy_node
void ri__singleton_fuz__fixed_vector_hamster__cage_detail__cage_object_registration_refcount__128__ri__fuz_container_failure_policy_____destroy_node() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
	// ~fixed_vector: walks the elements doing nothing (trivial destructors)
	ri__singleton_fuz__fixed_vector_hamster__cage_detail__cage_object_registration_refcount__128__ri__fuz_container_failure_policy_____get();
}

// 0x3c56b8 ri::singleton<hamster::CWrappableObjectHandler<hamster::EFactoryType, 0, 334> >::destroy_node
void ri__singleton_hamster__CWrappableObjectHandler_hamster__EFactoryType__0__334_____destroy_node() {
	// the element destructors are trivial: only the get() remains
	ri__singleton_hamster__CWrappableObjectHandler_hamster__EFactoryType__0__334_____get();
}

// 0x3c5718 ri::singleton<hamster::CWrappableObjectHandler<hamster::ESingletonType, 0, 199> >::destroy_node
void ri__singleton_hamster__CWrappableObjectHandler_hamster__ESingletonType__0__199_____destroy_node() {
	// the element destructors are trivial: only the get() remains
	ri__singleton_hamster__CWrappableObjectHandler_hamster__ESingletonType__0__199_____get();
}

// 0x3c5768 ri::singleton<hamster::cage_detail::cage_handler_data>::get
struct cage_handler_data &ri__singleton_hamster__cage_detail__cage_handler_data___get() {
  // PS2: a guard word set together with node (nothing else reads it; the tester keeps guard == (node != 0)):
  // "no node yet" is the same test, and it holds in a replayed world where node is set
  if (_Q32rit9singleton1ZQ37hamster11cage_detail17cage_handler_data67get__Q22rit9singleton1ZQ37hamster11cage_detail17cage_handler_data_0_node == nullptr) {
    _Q32rit9singleton1ZQ37hamster11cage_detail17cage_handler_data67get__Q22rit9singleton1ZQ37hamster11cage_detail17cage_handler_data_0_node = ri__singleton_hamster__cage_detail__cage_handler_data___create_node();
  }
  return
  *(_Q32rit9singleton1ZQ37hamster11cage_detail17cage_handler_data67get__Q22rit9singleton1ZQ37hamster11cage_detail17cage_handler_data_0_node)
  ;
}

// 0x3c5930 ri::singleton<hamster::CWrappableObjectHandler<hamster::EFactoryType, 0, 334> >::get
struct CWrappableObjectHandler_hamster__EFactoryType_EFactoryType_File_334_ &ri__singleton_hamster__CWrappableObjectHandler_hamster__EFactoryType__0__334_____get() {
	// PS2 guard 0x47a77c (not in dpl.h): node and guard are set together and nothing else reads the guard, so "no node yet" is the same
	// test; it also holds in a replayed world, where the recorded node is set (a private guard was 0 there)
	if (_Q32rit9singleton1ZQ27hamstert23CWrappableObjectHandler3ZQ27hamster12EFactoryTypeQ27hamster12EFactoryType0Ui334_117get__Q22rit9singleton1ZQ27hamstert23CWrappableObjectHandler3ZQ27hamster12EFactoryTypeQ27hamster12EFactoryType0Ui334_0_node == nullptr) {
		_Q32rit9singleton1ZQ27hamstert23CWrappableObjectHandler3ZQ27hamster12EFactoryTypeQ27hamster12EFactoryType0Ui334_117get__Q22rit9singleton1ZQ27hamstert23CWrappableObjectHandler3ZQ27hamster12EFactoryTypeQ27hamster12EFactoryType0Ui334_0_node =
			ri__singleton_hamster__CWrappableObjectHandler_hamster__EFactoryType__0__334_____create_node();
	}
	return *_Q32rit9singleton1ZQ27hamstert23CWrappableObjectHandler3ZQ27hamster12EFactoryTypeQ27hamster12EFactoryType0Ui334_117get__Q22rit9singleton1ZQ27hamstert23CWrappableObjectHandler3ZQ27hamster12EFactoryTypeQ27hamster12EFactoryType0Ui334_0_node;
}

// 0x3c5980 ri::singleton<hamster::CWrappableObjectHandler<hamster::ESingletonType, 0, 199> >::get
struct CWrappableObjectHandler_hamster__ESingletonType_ESingletonType_Game_199_ &ri__singleton_hamster__CWrappableObjectHandler_hamster__ESingletonType__0__199_____get() {
	// PS2 first-use guard (not in dpl.h): node and guard are set together and nothing else reads the guard, so "no node yet" is the same
	// test; it also holds in a replayed world, where the recorded node is set (a private guard was 0 there)
	if (_Q32rit9singleton1ZQ27hamstert23CWrappableObjectHandler3ZQ27hamster14ESingletonTypeQ27hamster14ESingletonType0Ui199_121get__Q22rit9singleton1ZQ27hamstert23CWrappableObjectHandler3ZQ27hamster14ESingletonTypeQ27hamster14ESingletonType0Ui199_0_node == nullptr) {
		_Q32rit9singleton1ZQ27hamstert23CWrappableObjectHandler3ZQ27hamster14ESingletonTypeQ27hamster14ESingletonType0Ui199_121get__Q22rit9singleton1ZQ27hamstert23CWrappableObjectHandler3ZQ27hamster14ESingletonTypeQ27hamster14ESingletonType0Ui199_0_node =
			ri__singleton_hamster__CWrappableObjectHandler_hamster__ESingletonType__0__199_____create_node();
	}
	return *_Q32rit9singleton1ZQ27hamstert23CWrappableObjectHandler3ZQ27hamster14ESingletonTypeQ27hamster14ESingletonType0Ui199_121get__Q22rit9singleton1ZQ27hamstert23CWrappableObjectHandler3ZQ27hamster14ESingletonTypeQ27hamster14ESingletonType0Ui199_0_node;
}
