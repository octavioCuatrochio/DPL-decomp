// STATUS: PORTED
// note (retest 2026-12-14, classified): RemoveFragments 0x27d770 = random list links shared between the three lists (RemoveFragmentsImpl<NonPhysical> alone passes 300/300); MakeInstanceToWorld fixed by two-rounding rsqrt
// bucket: broken   PS2 file: Projects/Driver4/Simulation/Fragments/FragmentManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Simulation/Fragments/FragmentManager.cpp
#include "dpl.h"
#include "vu0_vec.h"
#include <string.h>
#include "fuz_inline.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"


// for_each(list.begin(), list.end(), Delete()): the PS2 calls the for_each instantiation.
template <class It>
static void fm_for_each_delete(struct Delete (*fn)(It, It, struct Delete), struct fixed_list_node_pointers *first, struct fixed_list_node_pointers *last) {
	It a = {};
	It b = {};
	a.debug.ptr = first;
	b.debug.ptr = last;
	struct Delete d = {};
	fn(a, b, d);
}

// The inlined fixed_list::clear(): pop_back size times; destroy(node value) runs the element destructor the PS2 inlines.
template <class List, class Destroy>
static void fm_clear(List &list, Destroy destroy) {
	using Node = fuz_inline::node_t<List>;
	size_t n = list.m_allocator.m_size;
	while (n-- != 0) {
		struct fixed_list_node_pointers *last = list.m_end.prev;
		struct fixed_list_node_pointers *prev = last->prev;
		destroy(fuz_inline::value<Node>(last));
		last->prev = list.m_allocator.m_next_free;
		list.m_allocator.m_next_free = last;
		list.m_allocator.m_num_freed = list.m_allocator.m_num_freed + 1;
		list.m_allocator.m_size = list.m_allocator.m_size - 1;
		prev->next = &list.m_end;
		list.m_end.prev = prev;
	}
}

// The inlined DataObservee<N>::RegisterObserver.
template <class Observee>
static void fm_register(Observee *observee, struct IDataObserver *self, void *user_data) {
	struct SObserverData observer;
	observer.m_observer.m_pPointer = self;
	observer.m_user_data = user_data;
	struct SObserverData *begin = &observee->m_observers.m_array[0];
	struct SObserverData *end = begin + observee->m_observers.m_size;
	random_access_iterator_tag tag = {};
	struct SObserverData *found = find_SObserverData____SObserverData_(begin, end, observer, tag);
	if (found == &observee->m_observers.m_array[0] + observee->m_observers.m_size) {
		*found = observer;
		observee->m_observers.m_size = observee->m_observers.m_size + 1;
	} else {
		found->m_user_data = observer.m_user_data;
	}
}

// Destroy every element of a list in place (the inlined fixed_list destructor's element loop).
template <class List, class Destroy>
static void fm_destroy_all(List &list, Destroy destroy) {
	using Node = fuz_inline::node_t<List>;
	struct fixed_list_node_pointers *p = list.m_end.next;
	while (p != &list.m_end) {
		struct fixed_list_node_pointers *next = p->next;
		destroy(fuz_inline::value<Node>(p));
		p = next;
	}
}

// 0x27c148 MakeInstanceToWorld
struct MAm4 MakeInstanceToWorld(struct MAv4 forward, MAv4ref position, struct MAv4 direction) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 axis;
	// struct MAq orientation;
	// MAreal result;
	// long long dummy;
	// struct MAm4 result;
	struct MAm4 __ret;
	struct MAm4 *__return_storage_ptr__ = &__ret;
  float fVar1;
  float fVar2;
  float fVar3;
  MAv3 v;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  MAm4 result;
  MAq orientation;
  
  fVar1 = AP_F4(forward.m_Vector)[0];
  fVar2 = AP_F4(forward.m_Vector)[1];
  fVar3 = AP_F4(forward.m_Vector)[2];
  fVar4 = AP_F4(direction.m_Vector)[0];
  fVar5 = AP_F4(direction.m_Vector)[1];
  fVar6 = AP_F4(direction.m_Vector)[2];
  fVar7 = vu0_rsqrt(1.0f, fVar4 * fVar4 + fVar5 * fVar5 + fVar6 * fVar6);
  fVar4 = fVar4 * fVar7;
  fVar5 = fVar5 * fVar7;
  fVar6 = fVar6 * fVar7;
  fVar7 = vu0_rsqrt(1.0f, fVar1 * fVar1 + fVar2 * fVar2 + fVar3 * fVar3);
  fVar1 = fVar1 * fVar7;
  fVar2 = fVar2 * fVar7;
  fVar3 = fVar3 * fVar7;
  fVar7 = fVar1 * fVar4 + fVar2 * fVar5 + fVar3 * fVar6 + 1.0f;
  AP_F4(v.m_Vector)[1] = AP_F4(position.m_Vector)[1] + 0.0f;
  AP_F4(v.m_Vector)[0] = AP_F4(position.m_Vector)[0] + 0.0f;
  AP_F4(v.m_Vector)[2] = AP_F4(position.m_Vector)[2] + 0.0f;
  AP_F4(v.m_Vector)[3] = 0.0f;
  fVar7 = SQRT(fVar7 + fVar7);
  AP_F4(orientation.m_Quaternion)[0] = (fVar2 * fVar6 - fVar5 * fVar3) / fVar7;
  AP_F4(orientation.m_Quaternion)[1] = (fVar3 * fVar4 - fVar6 * fVar1) / fVar7 + 0.0f;
  AP_F4(orientation.m_Quaternion)[2] = (fVar1 * fVar5 - fVar4 * fVar2) / fVar7 + 0.0f;
  AP_F4(orientation.m_Quaternion)[3] = fVar7 * 0.5f * 1.0f;
  ((MAm4 *)(&result))->MAm4::initFromQandV3(orientation, v);
  AP_F4((__return_storage_ptr__->m_Matrix).col[0])[0] = AP_F4(result.m_Matrix.col[0])[0];
  AP_F4((__return_storage_ptr__->m_Matrix).col[0])[1] = AP_F4(result.m_Matrix.col[0])[1];
  AP_F4((__return_storage_ptr__->m_Matrix).col[0])[2] = AP_F4(result.m_Matrix.col[0])[2];
  AP_F4((__return_storage_ptr__->m_Matrix).col[0])[3] = AP_F4(result.m_Matrix.col[0])[3];
  AP_F4((__return_storage_ptr__->m_Matrix).col[1])[0] = AP_F4(result.m_Matrix.col[1])[0];
  AP_F4((__return_storage_ptr__->m_Matrix).col[1])[1] = AP_F4(result.m_Matrix.col[1])[1];
  AP_F4((__return_storage_ptr__->m_Matrix).col[1])[2] = AP_F4(result.m_Matrix.col[1])[2];
  AP_F4((__return_storage_ptr__->m_Matrix).col[1])[3] = AP_F4(result.m_Matrix.col[1])[3];
  AP_F4((__return_storage_ptr__->m_Matrix).col[2])[0] = AP_F4(result.m_Matrix.col[2])[0];
  AP_F4((__return_storage_ptr__->m_Matrix).col[2])[1] = AP_F4(result.m_Matrix.col[2])[1];
  AP_F4((__return_storage_ptr__->m_Matrix).col[2])[2] = AP_F4(result.m_Matrix.col[2])[2];
  AP_F4((__return_storage_ptr__->m_Matrix).col[2])[3] = AP_F4(result.m_Matrix.col[2])[3];
  AP_F4((__return_storage_ptr__->m_Matrix).col[3])[0] = AP_F4(result.m_Matrix.col[3])[0];
  AP_F4((__return_storage_ptr__->m_Matrix).col[3])[1] = AP_F4(result.m_Matrix.col[3])[1];
  AP_F4((__return_storage_ptr__->m_Matrix).col[3])[2] = AP_F4(result.m_Matrix.col[3])[2];
  AP_F4((__return_storage_ptr__->m_Matrix).col[3])[3] = AP_F4(result.m_Matrix.col[3])[3];
  return __ret;
}

// ---- FragmentManager::Step helpers (the fixed_list code the PS2 inlined there) ----
static inline void fm_unlink(struct fixed_list_node_pointers *p) {
	struct fixed_list_node_pointers *prev = p->prev;
	struct fixed_list_node_pointers *next = p->next;
	prev->next = next;
	next->prev = prev;
}
template <class List>
static inline void fm_free_node(List &list, struct fixed_list_node_pointers *p) {
	p->prev = list.m_allocator.m_next_free;
	list.m_allocator.m_next_free = p;
	list.m_allocator.m_num_freed = list.m_allocator.m_num_freed + 1;
	list.m_allocator.m_size = list.m_allocator.m_size - 1;
}
// The fragment is outside the spool circle: !(|pos.xz - centre|^2 < radiusSq).
static inline bool fm_outside(struct MAm4 &m, const float centre[2], float radiusSq) {
	const float *pos = AP_F4(m.m_Matrix.col[3]);
	float dx = pos[0] - centre[0];
	float dz = pos[2] - centre[1];
	return !(dx * dx + dz * dz < radiusSq);
}
template <class L, class I> static I fm_iter_type(void (L::*)(I, L &, I));
// if (iter != begin && iter->m_visible && !prev->m_visible) list.splice(prev, list, iter)
template <class List, class Visible>
static inline void fm_sort_visible(List &list, struct fixed_list_node_pointers *p, Visible visible) {
	using Node = fuz_inline::node_t<List>;
	using It = decltype(fm_iter_type(&List::splice));
	bool v = false;
	if (p != list.m_end.next) v = visible(fuz_inline::value<Node>(p));
	if (!v) return;
	struct fixed_list_node_pointers *prev = p->prev;
	if (visible(fuz_inline::value<Node>(prev))) return;
	It at = {};
	It from = {};
	at.debug.ptr = prev;
	from.debug.ptr = p;
	list.splice(at, list, from);
}
// The Physical / VehiclePanel walk: outside the spool -> Delete + erase (with ~Physical), else Step + visibility sort.
template <class List>
static void fm_step_physical(List &list, const float centre[2], float radiusSq) {
	using Node = fuz_inline::node_t<List>;
	struct fixed_list_node_pointers *p = list.m_end.next;
	struct fixed_list_node_pointers *end = &list.m_end;
	if (p == end) return;
	while (true) {
		struct fixed_list_node_pointers *next = p->next;
		struct fragment__Physical &frag = fuz_inline::value<Node>(p);
		if (fm_outside(frag.m_prev_instance_to_world, centre, radiusSq)) {
			frag.fragment__Physical::Delete();
			fm_unlink(p);
			frag.fragment__Physical::~fragment__Physical();
			fm_free_node(list, p);
		} else {
			frag.fragment__Physical::Step();
			fm_sort_visible(list, p, [](struct fragment__Physical &f) { return f.m_visible; });
		}
		if (next == end) break;
		p = next;
	}
}

// 0x27c2a0 FragmentManager::~FragmentManager
void_FragmentManager::~void_FragmentManager() {
	// locals in the PS2 build (incl. inlined callees):
	// struct void_FragmentManager *pToCopy;
	// struct void_FragmentManager *from;
	// struct void_FragmentManager *p;
	// struct IDataObserver *from;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_fragment__Rocket_10_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ to;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_fragment__Rocket_10_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_fragment__Flash_20_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_fragment__Grenade_5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ to;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_fragment__Grenade_5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_fragment__VehiclePanel_20_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ to;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_fragment__VehiclePanel_20_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_fragment__Physical_20_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ to;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_fragment__Physical_20_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// int __in_chrg;
	// Hand-written from the asm (0x27c2a0). PS2 vtable stores have no PC equivalent.
	// The PS2 destroys m_physical's elements after the ~fixed_list calls of m_static_non_physical and
	// m_non_physical; in C++ those member destructors run after this body, so that order can't be kept.
	this->RemoveAllFragments();
	struct CVehicleSpecificationManager_Proper *spec = (struct CVehicleSpecificationManager_Proper *)_7hamster_g_aSingletons[ESingletonType_VehicleSpecificationManager];
	struct CAutoPtr_IDataObserver_int_ self;
	self.m_pPointer = this;
	static_cast<struct DataObservee_1_ *>((struct SuperRegionPhysicsDataManager *)_7hamster_g_aSingletons[ESingletonType_SuperRegionPhysicsDataManager])->UnregisterObserver(self);
	static_cast<struct DataObservee_30_ *>((struct InstanceDataManager *)_7hamster_g_aSingletons[ESingletonType_InstanceDataManager])->UnregisterObserver(self);
	static_cast<struct DataObservee_1_ *>(spec)->UnregisterObserver(self);
	fm_destroy_all(this->m_rocket, [](struct fragment__Rocket &v) { v.m_cSound.~COneTimeSound(); });
	fm_destroy_all(this->m_grenade, [](struct fragment__Grenade &v) { v.fragment__Physical::~fragment__Physical(); });
	fm_destroy_all(this->m_vehicle_panel, [](struct fragment__VehiclePanel &v) { v.fragment__Physical::~fragment__Physical(); });
	fm_destroy_all(this->m_physical, [](struct fragment__Physical &v) { v.fragment__Physical::~fragment__Physical(); });
}

// 0x27c480 FragmentManager::Initialise
void void_FragmentManager::Initialise() {
	// locals in the PS2 build (incl. inlined callees):
	// struct SObserverData obs;
	// size_t s;
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
	// struct void_FragmentManager *rhs;
	// struct void_FragmentManager *from;
	// struct void_FragmentManager *p;
	// struct IDataObserver *from;
	// struct SObserverData observer;
	// size_t index;
	// Hand-written from the asm (0x27c480).
	fm_for_each_delete(for_each_fuz__fixed_list_iterator_fuz__fixed_node_allocator_fragment__Physical__20__fuz__fixed_list_node_pointers__ri__fuz_container_failure_policy_____Delete_, this->m_physical.m_end.next, &this->m_physical.m_end);
	fm_clear(this->m_physical, [](struct fragment__Physical &v) { v.fragment__Physical::~fragment__Physical(); });
	fm_for_each_delete(for_each_fuz__fixed_list_iterator_fuz__fixed_node_allocator_fragment__NonPhysical__60__fuz__fixed_list_node_pointers__ri__fuz_container_failure_policy_____Delete_, this->m_non_physical.m_end.next, &this->m_non_physical.m_end);
	this->m_non_physical.clear();
	fm_for_each_delete(for_each_fuz__fixed_list_iterator_fuz__fixed_node_allocator_fragment__StaticNonPhysical__20__fuz__fixed_list_node_pointers__ri__fuz_container_failure_policy_____Delete_, this->m_static_non_physical.m_end.next, &this->m_static_non_physical.m_end);
	this->m_static_non_physical.clear();
	fm_for_each_delete(for_each_fuz__fixed_list_iterator_fuz__fixed_node_allocator_fragment__VehiclePanel__20__fuz__fixed_list_node_pointers__ri__fuz_container_failure_policy_____Delete_, this->m_vehicle_panel.m_end.next, &this->m_vehicle_panel.m_end);
	fm_clear(this->m_vehicle_panel, [](struct fragment__VehiclePanel &v) { v.fragment__Physical::~fragment__Physical(); });
	fm_for_each_delete(for_each_fuz__fixed_list_iterator_fuz__fixed_node_allocator_fragment__Grenade__5__fuz__fixed_list_node_pointers__ri__fuz_container_failure_policy_____Delete_, this->m_grenade.m_end.next, &this->m_grenade.m_end);
	fm_clear(this->m_grenade, [](struct fragment__Grenade &v) { v.fragment__Physical::~fragment__Physical(); });
	fm_for_each_delete(for_each_fuz__fixed_list_iterator_fuz__fixed_node_allocator_fragment__Flash__20__fuz__fixed_list_node_pointers__ri__fuz_container_failure_policy_____Delete_, this->m_flash.m_end.next, &this->m_flash.m_end);
	fm_clear(this->m_flash, [](struct fragment__Flash &) {});
	fm_for_each_delete(for_each_fuz__fixed_list_iterator_fuz__fixed_node_allocator_fragment__Rocket__10__fuz__fixed_list_node_pointers__ri__fuz_container_failure_policy_____Delete_, this->m_rocket.m_end.next, &this->m_rocket.m_end);
	fm_clear(this->m_rocket, [](struct fragment__Rocket &v) { v.m_cSound.~COneTimeSound(); });
	this->m_step_counter = 0;
	fm_register(static_cast<struct DataObservee_1_ *>((struct SuperRegionPhysicsDataManager *)_7hamster_g_aSingletons[ESingletonType_SuperRegionPhysicsDataManager]), this, (void *)0);
	fm_register(static_cast<struct DataObservee_30_ *>((struct InstanceDataManager *)_7hamster_g_aSingletons[ESingletonType_InstanceDataManager]), this, (void *)1);
	fm_register(static_cast<struct DataObservee_1_ *>((struct CVehicleSpecificationManager_Proper *)_7hamster_g_aSingletons[ESingletonType_VehicleSpecificationManager]), this, (void *)2);
}

// 0x27c938 FragmentManager::Draw
void void_FragmentManager::Draw(MAm4ref camera_to_world, struct CAutoPtr_IViewport_Draw_int_ viewport) {
	// locals in the PS2 build (incl. inlined callees):
	// float step_fraction;
	// float adj_step_fraction;
	// struct SDrawHelper draw_helper;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_fragment__Physical_20_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ iter;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_fragment__Physical_20_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_fragment__NonPhysical_60_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ iter;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_fragment__NonPhysical_60_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_fragment__StaticNonPhysical_20_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ iter;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_fragment__StaticNonPhysical_20_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_fragment__VehiclePanel_20_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ iter;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_fragment__VehiclePanel_20_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_fragment__Grenade_5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ iter;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_fragment__Grenade_5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_fragment__Flash_20_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ iter;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_fragment__Flash_20_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_fragment__Rocket_10_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ iter;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_fragment__Rocket_10_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
  uint32_t uVar1;
  fixed_list_node_pointers *pfVar2;
  fixed_list_node_pointers *pfVar3;
  fixed_list_node_pointers *pfVar4;
  fixed_list_node_pointers *pfVar5;
  fixed_list_node_pointers *pfVar6;
  fixed_list_node_pointers *pfVar7;
  fixed_list_node_pointers *pfVar8;
  float adj_step_fraction;
  float step_fraction;
  SDrawHelper draw_helper;
  
  pfVar3 = &(this->m_physical).m_end;
  step_fraction = *(float *)_7hamster_g_aSingletons[0x25];
  new ((void *)(&draw_helper)) SDrawHelper(camera_to_world, CAutoPtr_IViewport_int_{(decltype(CAutoPtr_IViewport_int_::m_pPointer))(viewport.m_pPointer)});
  adj_step_fraction = fragment__Physical::CalculateStepFraction(this->m_step_counter,step_fraction);
  pfVar2 = (this->m_physical).m_end.next;
  if (pfVar2 != pfVar3) {
    do {
      fuz_inline::value<fuz_inline::node_t<decltype(this->m_physical)>>(pfVar2).fragment__Physical::Draw(draw_helper, adj_step_fraction);
      pfVar2 = pfVar2->next;
    } while (pfVar2 != pfVar3);
  }
  pfVar3 = &(this->m_non_physical).m_end;
  pfVar4 = &(this->m_static_non_physical).m_end;
  adj_step_fraction = fragment__NonPhysical::CalculateStepFraction(this->m_step_counter,step_fraction);
  pfVar5 = &(this->m_vehicle_panel).m_end;
  pfVar2 = (this->m_non_physical).m_end.next;
  pfVar6 = &(this->m_grenade).m_end;
  pfVar7 = &(this->m_flash).m_end;
  pfVar8 = &(this->m_rocket).m_end;
  if (pfVar2 != pfVar3) {
    do {
      fuz_inline::value<fuz_inline::node_t<decltype(this->m_non_physical)>>(pfVar2).fragment__NonPhysical::Draw(draw_helper, adj_step_fraction);
      pfVar2 = pfVar2->next;
    } while (pfVar2 != pfVar3);
  }
  pfVar2 = (this->m_static_non_physical).m_end.next;
  if (pfVar2 == pfVar4) {
    uVar1 = this->m_step_counter;
  }
  else {
    do {
      fuz_inline::value<fuz_inline::node_t<decltype(this->m_static_non_physical)>>(pfVar2).fragment__StaticNonPhysical::Draw(draw_helper);
      pfVar2 = pfVar2->next;
    } while (pfVar2 != pfVar4);
    uVar1 = this->m_step_counter;
  }
  adj_step_fraction = fragment__Physical::CalculateStepFraction(uVar1,step_fraction);
  pfVar2 = (this->m_vehicle_panel).m_end.next;
  if (pfVar2 != pfVar5) {
    do {
      fuz_inline::value<fuz_inline::node_t<decltype(this->m_vehicle_panel)>>(pfVar2).fragment__VehiclePanel::Draw(draw_helper, adj_step_fraction);
      pfVar2 = pfVar2->next;
    } while (pfVar2 != pfVar5);
  }
  adj_step_fraction = fragment__Physical::CalculateStepFraction(this->m_step_counter,step_fraction);
  pfVar2 = (this->m_grenade).m_end.next;
  if (pfVar2 != pfVar6) {
    do {
      fuz_inline::value<fuz_inline::node_t<decltype(this->m_grenade)>>(pfVar2).fragment__Physical::Draw(draw_helper, adj_step_fraction);
      pfVar2 = pfVar2->next;
    } while (pfVar2 != pfVar6);
  }
  pfVar2 = (this->m_flash).m_end.next;
  if (pfVar2 == pfVar7) {
    uVar1 = this->m_step_counter;
  }
  else {
    do {
      fuz_inline::value<fuz_inline::node_t<decltype(this->m_flash)>>(pfVar2).fragment__Flash::Draw(draw_helper, adj_step_fraction);
      pfVar2 = pfVar2->next;
    } while (pfVar2 != pfVar7);
    uVar1 = this->m_step_counter;
  }
  adj_step_fraction = fragment__NonPhysical::CalculateStepFraction(uVar1,step_fraction);
  pfVar2 = (this->m_rocket).m_end.next;
  if (pfVar2 != pfVar8) {
    do {
      fuz_inline::value<fuz_inline::node_t<decltype(this->m_rocket)>>(pfVar2).fragment__Rocket::Draw(draw_helper, adj_step_fraction);
      pfVar2 = pfVar2->next;
    } while (pfVar2 != pfVar8);
  }
  return;
}

// 0x27cb48 FragmentManager::Step
void void_FragmentManager::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv2 spool_centre;
	// float spool_radiusSq;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_fragment__Physical_20_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ iter;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_fragment__Physical_20_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// MAv2ref centre;
	// MAreal radiusSq;
	// struct MAv2 dist;
	// struct MAv2 result;
	// struct fixed_list_node_pointers *next;
	// struct fixed_list_node_pointers *prev;
	// bool have_bounced_a_fragment;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_fragment__NonPhysical_60_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ iter;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_fragment__NonPhysical_60_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// size_t size;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_fragment__StaticNonPhysical_20_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ iter;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_fragment__StaticNonPhysical_20_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_fragment__VehiclePanel_20_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ iter;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_fragment__VehiclePanel_20_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_fragment__Grenade_5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ iter;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_fragment__Grenade_5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_fragment__Flash_20_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ iter;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_fragment__Flash_20_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_fragment__Rocket_10_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ iter;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_fragment__Rocket_10_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ result;
	// Hand-written from the asm (0x27cb48).
	this->m_step_counter = this->m_step_counter + 1;
	SpoolManager *spool_manager = (SpoolManager *)_7hamster_g_aSingletons[ESingletonType_SpoolManager];
	struct MAv2 spool_centre = spool_manager->spoolManagerPrimarySpoolCentre().m_pPointer->GetSpoolCentre();
	float spool_radius = spool_manager->spoolManagerPrimarySpoolCentre().m_pPointer->GetSpoolRadius();
	float spool_radiusSq = spool_radius * spool_radius;
	const float centre[2] = {spool_centre.m_Vector.v[0], spool_centre.m_Vector.v[1]};
	if ((this->m_step_counter & 3) == 0) fm_step_physical(this->m_physical, centre, spool_radiusSq);
	if ((this->m_step_counter & 1) == 0) {
		using Node = fuz_inline::node_t<decltype(this->m_non_physical)>;
		bool have_bounced_a_fragment = false;
		struct fixed_list_node_pointers *end = &this->m_non_physical.m_end;
		for (struct fixed_list_node_pointers *p = this->m_non_physical.m_end.next; p != end;) {
			struct fixed_list_node_pointers *next = p->next;
			struct fragment__NonPhysical &frag = fuz_inline::value<Node>(p);
			bool remove;
			if (fm_outside(frag.m_instance_to_world, centre, spool_radiusSq)) remove = true;
			else remove = frag.Step(have_bounced_a_fragment) == Inactive;
			if (remove) {
				frag.Delete();
				fm_unlink(p);
				// ~NonPhysical: only an empty loop over m_effects
				fm_free_node(this->m_non_physical, p);
			}
			p = next;
		}
	}
	if (this->m_step_counter % 12u == 0) {
		using Node = fuz_inline::node_t<decltype(this->m_static_non_physical)>;
		struct fixed_list_node_pointers *end = &this->m_static_non_physical.m_end;
		for (struct fixed_list_node_pointers *p = this->m_static_non_physical.m_end.next; p != end;) {
			struct fixed_list_node_pointers *next = p->next;
			struct fragment__StaticNonPhysical &frag = fuz_inline::value<Node>(p);
			if (fm_outside(frag.m_instance_to_world, centre, spool_radiusSq) || frag.m_active == Inactive) {
				frag.Delete();
				fm_unlink(p);
				// ~StaticNonPhysical: only an empty loop over m_effects
				fm_free_node(this->m_static_non_physical, p);
			} else {
				fm_sort_visible(this->m_static_non_physical, p, [](struct fragment__StaticNonPhysical &f) { return f.m_visible; });
			}
			p = next;
		}
	}
	if ((this->m_step_counter & 3) == 0) {
		fm_step_physical(this->m_vehicle_panel, centre, spool_radiusSq);
		if ((this->m_step_counter & 3) == 0) {
			using Node = fuz_inline::node_t<decltype(this->m_grenade)>;
			struct fixed_list_node_pointers *end = &this->m_grenade.m_end;
			for (struct fixed_list_node_pointers *p = this->m_grenade.m_end.next; p != end;) {
				struct fixed_list_node_pointers *next = p->next;
				struct fragment__Grenade &frag = fuz_inline::value<Node>(p);
				bool remove;
				if (fm_outside(frag.m_prev_instance_to_world, centre, spool_radiusSq)) remove = true;
				else remove = frag.Step() == Inactive;
				if (remove) {
					frag.Delete();
					fm_unlink(p);
					frag.fragment__Physical::~fragment__Physical();
					fm_free_node(this->m_grenade, p);
				}
				p = next;
			}
		}
	}
	{
		using Node = fuz_inline::node_t<decltype(this->m_flash)>;
		struct fixed_list_node_pointers *end = &this->m_flash.m_end;
		for (struct fixed_list_node_pointers *p = this->m_flash.m_end.next; p != end;) {
			struct fixed_list_node_pointers *next = p->next;
			struct fragment__Flash &frag = fuz_inline::value<Node>(p);
			if (frag.Step() == Inactive) {
				frag.Delete();
				fm_unlink(p);
				fm_free_node(this->m_flash, p);
			}
			p = next;
		}
	}
	if ((this->m_step_counter & 1) == 0) {
		using Node = fuz_inline::node_t<decltype(this->m_rocket)>;
		struct fixed_list_node_pointers *end = &this->m_rocket.m_end;
		for (struct fixed_list_node_pointers *p = this->m_rocket.m_end.next; p != end;) {
			struct fixed_list_node_pointers *next = p->next;
			struct fragment__Rocket &frag = fuz_inline::value<Node>(p);
			if (frag.Step() == Inactive) {
				frag.Delete();
				fm_unlink(p);
				frag.m_cSound.~COneTimeSound();
				fm_free_node(this->m_rocket, p);
			}
			p = next;
		}
	}
}

// 0x27d490 FragmentManager::OnDataEvent
void void_FragmentManager::OnDataEvent(void *event_data, void *user_data) {
	// locals in the PS2 build (incl. inlined callees):
	// struct IChunkDataModule *p;
	// Hand-written from the asm (0x27d490). user_data is the id given at registration (Initialise):
	// 0 = SuperRegionPhysicsDataManager, 1 = InstanceDataManager, 2 = VehicleSpecificationManager.
	// event_data = {int type; payload}; type 1 = data being unloaded.
	if (user_data == (void *)1) {
		if (*(int *)event_data == 1) {
			void *payload = (void *)((struct SpoolEvent *)event_data)->m_module.m_pPointer;   // SpoolEvent (PS2 +4, PC +8)
			struct InstanceDataModule *module = static_cast<struct InstanceDataModule *>((struct IChunkDataModule *)payload);
			this->RemoveFragments(module->m_instance_data->m_region_id);
		}
	} else if ((intptr_t)user_data < 2) {
		if (user_data == nullptr && *(int *)event_data == 1) {
			void *payload = (void *)((struct SpoolEvent *)event_data)->m_module.m_pPointer;   // SpoolEvent (PS2 +4, PC +8)
			struct SuperRegionPhysicsDataModule *module = static_cast<struct SuperRegionPhysicsDataModule *>((struct IChunkDataModule *)payload);
			this->RemoveFragments((uint32_t)module->m_physics->_anon0.m_super_region_index);
		}
	} else if (user_data == (void *)2 && *(int *)event_data == 1) {
		// the 32-bit word at +4 on the PS2 is the event's module pointer (PC: +8)
		this->RemoveFragments((uint32_t)(uintptr_t)((struct SpoolEvent *)event_data)->m_module.m_pPointer);
	}
}

// 0x27d530 FragmentManager::DevirtualisingObject
bool void_FragmentManager::DevirtualisingObject(struct DevirtObject &object, struct DevirtObjContext &context) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_fragment__Grenade_5_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ &lhs;
	// struct fixed_list_node_pointers *ptrs;
	// MAreal dummy;
	// Hand-written from the asm (0x27d530).
	using GrenadeNode = fuz_inline::node_t<TGrenade>;
	using RocketNode = fuz_inline::node_t<TRocket>;
	if (context.m_first) {
		context.m_grenade.debug.ptr = this->m_grenade.m_end.next;
		context.m_first = false;
		context.m_rocket.debug.ptr = this->m_rocket.m_end.next;
	}
	if (context.m_grenade.debug.ptr != &this->m_grenade.m_end) {
		struct fragment__Grenade &grenade = fuz_inline::value<GrenadeNode>(context.m_grenade.debug.ptr);
		PHobject *obj = grenade.m_physics_object;
		object.m_fragment_type = EType_Grenade;
		float *transform = phObjectTransform((PHbaseObj *)obj);
		memcpy(&object.m_position, transform + 12, 16); // translation row
		float *velocity = phObjectVelocity(obj);
		float v[4];
		for (int lane = 0; lane < 4; lane++) v[lane] = velocity[lane] * 1.0f; // vmulw by vf0.w
		v[3] = 0.0f; // vsub.w vf0 - vf0
		memcpy(&object.m_velocity, v, 16);
		context.m_grenade.debug.ptr = context.m_grenade.debug.ptr->next;
		return true;
	}
	if (context.m_rocket.debug.ptr == &this->m_rocket.m_end) {
		return false;
	}
	object.m_fragment_type = EType_Rocket;
	struct fragment__Rocket &rocket = fuz_inline::value<RocketNode>(context.m_rocket.debug.ptr);
	memcpy(&object.m_position, &rocket.m_instance_to_world.m_Matrix.col[3], 16);
	float direction[4];
	memcpy(direction, &rocket.m_direction, 16);
	float speed = rocket.m_velocity;
	float v[4];
	for (int lane = 0; lane < 4; lane++) v[lane] = direction[lane] * speed;
	memcpy(&object.m_velocity, v, 16);
	context.m_rocket.debug.ptr = context.m_rocket.debug.ptr->next;
	return true;
}

// 0x27d660 FragmentManager::RemoveAllFragments
void void_FragmentManager::RemoveAllFragments() {
	this->RemoveFragmentsImpl(this->m_physical);
	this->RemoveFragmentsImpl(this->m_non_physical);
	this->RemoveFragmentsImpl(this->m_static_non_physical);
	this->RemoveFragmentsImpl(this->m_vehicle_panel);
	this->RemoveFragmentsImpl(this->m_grenade);
	this->RemoveFragmentsImpl(this->m_flash);
	this->RemoveFragmentsImpl(this->m_rocket);
}

// 0x27d6d0 FragmentManager::RemoveFragments
void void_FragmentManager::RemoveFragments(uint32_t container_id) {
	this->RemoveFragmentsImpl(container_id, this->m_physical);
	this->RemoveFragmentsImpl(container_id, this->m_non_physical);
	this->RemoveFragmentsImpl(container_id, this->m_static_non_physical);
	this->RemoveFragmentsImpl(container_id, this->m_vehicle_panel);
	this->RemoveFragmentsImpl(container_id, this->m_grenade);
	this->RemoveFragmentsImpl(container_id, this->m_flash);
	this->RemoveFragmentsImpl(container_id, this->m_rocket);
}

// 0x27d770 FragmentManager::RemoveFragments
void void_FragmentManager::RemoveFragments(union RegionId region_id) {
	this->RemoveFragmentsImpl(region_id, this->m_physical);
	this->RemoveFragmentsImpl(region_id, this->m_non_physical);
	this->RemoveFragmentsImpl(region_id, this->m_static_non_physical);
}

// 0x27d7c8 FragmentManager::RemoveFragments
void void_FragmentManager::RemoveFragments(EType type) {
	// Hand-written from the asm (0x27d7c8): jump table at 0x4424d0, one case per EType; >= 7 does nothing.
	switch ((uint32_t)type) {
	case EType_Physical: this->RemoveFragmentsImpl(this->m_physical); break;
	case EType_NonPhysical: this->RemoveFragmentsImpl(this->m_non_physical); break;
	case EType_StaticNonPhysical: this->RemoveFragmentsImpl(this->m_static_non_physical); break;
	case EType_VehiclePanel: this->RemoveFragmentsImpl(this->m_vehicle_panel); break;
	case EType_Grenade: this->RemoveFragmentsImpl(this->m_grenade); break;
	case EType_Flash: this->RemoveFragmentsImpl(this->m_flash); break;
	case EType_Rocket: this->RemoveFragmentsImpl(this->m_rocket); break;
	default: break;
	}
}

