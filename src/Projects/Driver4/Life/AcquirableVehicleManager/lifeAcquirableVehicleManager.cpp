// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/AcquirableVehicleManager/lifeAcquirableVehicleManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/AcquirableVehicleManager/lifeAcquirableVehicleManager.cpp
#include "dpl.h"

// 0x1d18d8 lifeAcquirableVehicleManagerGetSingleton
LifeAcquirableVehicleManagerAutoPtrClass lifeAcquirableVehicleManagerGetSingleton() {
	return (LifeAcquirableVehicleManagerAutoPtrClass)_7hamster_g_aSingletons[0xaa];
}

// 0x1d18e8 lifeAcquirableVehicleManagerNew
LifeAcquirableVehicleManagerAutoPtrClass lifeAcquirableVehicleManagerNew() {
	_7hamster_g_aSingletons[0xaa] = hamster__CreateObject(ESingletonType_lifeAcquirableVehicleManager);
	return (LifeAcquirableVehicleManagerAutoPtrClass)_7hamster_g_aSingletons[0xaa];
}

// 0x1d1910 lifeAcquirableVehicleManagerDelete
void lifeAcquirableVehicleManagerDelete(LifeAcquirableVehicleManagerAutoPtrClass &lifeAcquirableVehicleManagerAutoPtr) {
	lifeAcquirableVehicleManagerAutoPtr = (LifeAcquirableVehicleManagerAutoPtrClass)0;
	void_hamster__DeleteSingletonObjectVar_LifeAcquirableVehicleManagerClass_(ESingletonType_lifeAcquirableVehicleManager);
}

// 0x3a8758 LifeAcquirableVehicleManagerClass::~LifeAcquirableVehicleManagerClass
LifeAcquirableVehicleManagerClass::~LifeAcquirableVehicleManagerClass() {
	// empty in original: the PS2 list walk only iterates (POD nodes), then resets the vtable and
	// frees `this` when (__in_chrg & 1); C++ emits the latter.
}

// 0x3a87b8 LifeAcquirableVehicleManagerClass::lifeAcquirableVehicleManagerAddVehicle
void LifeAcquirableVehicleManagerClass::lifeAcquirableVehicleManagerAddVehicle(struct CAutoPtr_IVehicle_int_ vehicleAutoPtr, struct CAutoPtr_ILifeInstance_Vehicle_int_ instanceAutoPtr) {
	// m_lVehicles.push_back(SVehicle{vehicle, instance}) when not full (inlined)
	auto &list = this->m_lVehicles;
	if (!((uint32)list.m_allocator.m_size < 0x20)) return;
	struct fixed_list_node_SVehicle__366_13965_ *node = (struct fixed_list_node_SVehicle__366_13965_ *)list.m_allocator.m_next_free;
	if (list.m_allocator.m_num_freed == 0) {
		node->value.piVehicle = vehicleAutoPtr;
		node->value.piInstance = instanceAutoPtr;
		list.m_allocator.m_next_free = &(node + 1)->pointers;
	} else {
		struct fixed_list_node_pointers *nextFree = node->pointers.prev;
		node->value.piVehicle = vehicleAutoPtr;
		node->value.piInstance = instanceAutoPtr;
		list.m_allocator.m_next_free = nextFree;
		list.m_allocator.m_num_freed = list.m_allocator.m_num_freed - 1;
	}
	list.m_allocator.m_size = list.m_allocator.m_size + 1;
	node->pointers.prev = list.m_end.prev;
	node->pointers.next = &list.m_end;
	list.m_end.prev->next = &node->pointers;
	list.m_end.prev = &node->pointers;
}

// 0x3a8858 LifeAcquirableVehicleManagerClass::lifeAcquirableVehicleManagerRemoveVehicle
void LifeAcquirableVehicleManagerClass::lifeAcquirableVehicleManagerRemoveVehicle(struct CAutoPtr_IVehicle_int_ vehicleAutoPtr) {
	struct LifeAcquirableVehicleManagerFindIfSameVehicleClass pred;
	pred.m_vehicleAutoPtr.m_pPointer = vehicleAutoPtr.m_pPointer;
	this->m_lVehicles.remove_if(pred);
}

// 0x3a8878 LifeAcquirableVehicleManagerClass::acquirableVehicleManagerNumberOfVehicles
unsigned int LifeAcquirableVehicleManagerClass::acquirableVehicleManagerNumberOfVehicles() {
	return (unsigned int)this->m_lVehicles.m_allocator.m_size;
}

// 0x3a8880 LifeAcquirableVehicleManagerClass::acquirableVehicleManagerVehicle
struct CAutoPtr_IVehicle_int_ LifeAcquirableVehicleManagerClass::acquirableVehicleManagerVehicle(unsigned int index) {
	// advance(begin(), index): walks index links
	struct fixed_list_node_pointers *it = this->m_lVehicles.m_end.next;
	for (unsigned int i = index; i != 0; i--) it = it->next;
	return ((struct fixed_list_node_SVehicle__366_13965_ *)it)->value.piVehicle;
}

// 0x3a88c8 LifeAcquirableVehicleManagerClass::acquirableVehicleManagerMaximumHeight
float LifeAcquirableVehicleManagerClass::acquirableVehicleManagerMaximumHeight() {
	return AcquirableVehicleManager__defaultMaximumHeight();
}

// 0x3a88e8 LifeAcquirableVehicleManagerClass::acquirableVehicleManagerMaximumDistance
float LifeAcquirableVehicleManagerClass::acquirableVehicleManagerMaximumDistance() {
	return AcquirableVehicleManager__defaultMaximumDistance();
}

// 0x3a8908 LifeAcquirableVehicleManagerClass::acquirableVehicleManagerClosestVehicle
struct CAutoPtr_IVehicle_int_ LifeAcquirableVehicleManagerClass::acquirableVehicleManagerClosestVehicle(struct CAutoPtr_const_ICharacter_int_ piCharacter, float maximumDistance, float maximumSpeed) {
	float maximumHeight = this->acquirableVehicleManagerMaximumHeight();   // virtual
	return AcquirableVehicleManager__closestVehicle(*this, piCharacter, maximumDistance, maximumSpeed, maximumHeight);
}

// 0x3a8978 LifeAcquirableVehicleManagerClass::acquirableVehicleManagerBorrowVehicle
void LifeAcquirableVehicleManagerClass::acquirableVehicleManagerBorrowVehicle(struct CAutoPtr_IVehicle_int_ vehicleAutoPtr) {
	// empty in original
}

// 0x3a8980 LifeAcquirableVehicleManagerClass::acquirableVehicleManagerReturnVehicle
void LifeAcquirableVehicleManagerClass::acquirableVehicleManagerReturnVehicle(struct CAutoPtr_IVehicle_int_ &unused0) {
	// empty in original
}

// 0x3a8988 LifeAcquirableVehicleManagerClass::GetMissionVehicle
struct CAutoPtr_ILifeInstance_Vehicle_int_ LifeAcquirableVehicleManagerClass::GetMissionVehicle(struct CAutoPtr_IVehicle_int_ piVehicle) {
	struct fixed_list_node_pointers *it = this->m_lVehicles.m_end.next;
	while (it != &this->m_lVehicles.m_end && ((struct fixed_list_node_SVehicle__366_13965_ *)it)->value.piVehicle.m_pPointer != piVehicle.m_pPointer) it = it->next;
	struct CAutoPtr_ILifeInstance_Vehicle_int_ result;
	result.m_pPointer = (it == &this->m_lVehicles.m_end) ? nullptr : ((struct fixed_list_node_SVehicle__366_13965_ *)it)->value.piInstance.m_pPointer;
	return result;
}

// 0x3a89d0 LifeAcquirableVehicleManagerClass::GetMissionVehicle
struct CAutoPtr_ILifeInstance_Vehicle_int_ LifeAcquirableVehicleManagerClass::GetMissionVehicle(struct CAutoPtr_const_IVehicle_int_ piVehicle) {
	struct fixed_list_node_pointers *it = this->m_lVehicles.m_end.next;
	while (it != &this->m_lVehicles.m_end && ((struct fixed_list_node_SVehicle__366_13965_ *)it)->value.piVehicle.m_pPointer != piVehicle.m_pPointer) it = it->next;
	struct CAutoPtr_ILifeInstance_Vehicle_int_ result;
	result.m_pPointer = (it == &this->m_lVehicles.m_end) ? nullptr : ((struct fixed_list_node_SVehicle__366_13965_ *)it)->value.piInstance.m_pPointer;
	return result;
}

// 0x3a8a18 LifeAcquirableVehicleManagerClass::clearVehicleList
void LifeAcquirableVehicleManagerClass::clearVehicleList() {
	// pop_back m_size times (inlined): the last node goes on the free list
	auto &list = this->m_lVehicles;
	for (int count = (int)list.m_allocator.m_size - 1; count != -1; count--) {
		struct fixed_list_node_pointers *last = list.m_end.prev;
		struct fixed_list_node_pointers *prev = last->prev;
		last->prev = list.m_allocator.m_next_free;
		list.m_allocator.m_next_free = last;
		list.m_allocator.m_num_freed = list.m_allocator.m_num_freed + 1;
		list.m_allocator.m_size = list.m_allocator.m_size - 1;
		prev->next = &list.m_end;
		list.m_end.prev = prev;
	}
}
