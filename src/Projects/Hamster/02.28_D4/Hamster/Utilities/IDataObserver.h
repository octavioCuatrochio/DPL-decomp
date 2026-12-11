// STATUS: PORTED untested: 3x UnregisterObserver (the mocked runtime find() returns a random pointer; the PS2 copy loop then leaves it). note: RegisterObserver ~3% trials: mocked find's end pointer with garbage m_size maps to a different PC element
// bucket: auto   PS2 file: Projects/Hamster/02.28_D4/Hamster/Utilities/IDataObserver.h
// Bodies: python3 -I tools/agent.py body Projects/Hamster/02.28_D4/Hamster/Utilities/IDataObserver.h
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// The PS2 calls find<SObserverData *, SObserverData> (0x3a20d8, out of line) on the observer array with a copy of
// obs: first element equal to it, else the end position.
template <class Vec>
static SObserverData *observer_find(Vec &vec, SObserverData &value) {
	SObserverData copy = value;
	return find_SObserverData____SObserverData_(&vec.m_array[0], &vec.m_array[0] + vec.m_size, copy, (random_access_iterator_tag)0);
}

// 0x3a23f8 DataObservee<30>::UnregisterObserver
void DataObservee_30_::UnregisterObserver(struct CAutoPtr_IDataObserver_int_ observer) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SObserverData obs;
	// size_t index;
	// struct SObserverData *from;
	// size_t size;
	SObserverData obs{};
	obs.m_observer.m_pPointer = observer.m_pPointer;
	obs.m_user_data = nullptr;
	SObserverData *found = observer_find(this->m_observers, obs);
	SObserverData *end = &this->m_observers.m_array[0] + this->m_observers.m_size;
	if (found == end) return;
	size_t index = (size_t)(found - &this->m_observers.m_array[0]);
	size_t size = this->m_observers.m_size;
	for (size_t k = index + 1; k < size; ++k) {
		this->m_observers.m_array[k - 1] = this->m_observers.m_array[k];
	}
	this->m_observers.m_size = this->m_observers.m_size - 1;
}

// 0x3a24a8 DataObservee<33>::UnregisterObserver
void DataObservee_33_::UnregisterObserver(struct CAutoPtr_IDataObserver_int_ observer) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SObserverData obs;
	// size_t index;
	// struct SObserverData *from;
	// size_t size;
	SObserverData obs{};
	obs.m_observer.m_pPointer = observer.m_pPointer;
	obs.m_user_data = nullptr;
	SObserverData *found = observer_find(this->m_observers, obs);
	SObserverData *end = &this->m_observers.m_array[0] + this->m_observers.m_size;
	if (found == end) return;
	size_t index = (size_t)(found - &this->m_observers.m_array[0]);
	size_t size = this->m_observers.m_size;
	for (size_t k = index + 1; k < size; ++k) {
		this->m_observers.m_array[k - 1] = this->m_observers.m_array[k];
	}
	this->m_observers.m_size = this->m_observers.m_size - 1;
}

// 0x3a2580 IDataObserver::~IDataObserver
IDataObserver::~IDataObserver() {

  return;
}

// 0x3b60a8 DataObservee<1>::UnregisterObserver
void DataObservee_1_::UnregisterObserver(struct CAutoPtr_IDataObserver_int_ observer) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SObserverData obs;
	// size_t index;
	// struct SObserverData *from;
	// size_t size;
	SObserverData obs{};
	obs.m_observer.m_pPointer = observer.m_pPointer;
	obs.m_user_data = nullptr;
	SObserverData *found = observer_find(this->m_observers, obs);
	SObserverData *end = &this->m_observers.m_array[0] + this->m_observers.m_size;
	if (found == end) return;
	size_t index = (size_t)(found - &this->m_observers.m_array[0]);
	size_t size = this->m_observers.m_size;
	for (size_t k = index + 1; k < size; ++k) {
		this->m_observers.m_array[k - 1] = this->m_observers.m_array[k];
	}
	this->m_observers.m_size = this->m_observers.m_size - 1;
}

// 0x3b7aa0 DataObservee<1>::RegisterObserver
void DataObservee_1_::RegisterObserver(struct CAutoPtr_IDataObserver_int_ observer) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SObserverData obs;
	// struct SObserverData observer;
	// size_t index;
	SObserverData obs{};
	obs.m_observer.m_pPointer = observer.m_pPointer;
	obs.m_user_data = nullptr;
	SObserverData *found = observer_find(this->m_observers, obs);
	SObserverData *end = &this->m_observers.m_array[0] + this->m_observers.m_size;
	if (found == end) {
		*end = obs;
		this->m_observers.m_size = this->m_observers.m_size + 1;
	} else {
		found->m_user_data = obs.m_user_data;
	}
}

// 0x3bb6b8 DataObservee<33>::RegisterObserver
void DataObservee_33_::RegisterObserver(struct CAutoPtr_IDataObserver_int_ observer) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SObserverData obs;
	// struct SObserverData observer;
	// size_t index;
	SObserverData obs{};
	obs.m_observer.m_pPointer = observer.m_pPointer;
	obs.m_user_data = nullptr;
	SObserverData *found = observer_find(this->m_observers, obs);
	SObserverData *end = &this->m_observers.m_array[0] + this->m_observers.m_size;
	if (found == end) {
		*end = obs;
		this->m_observers.m_size = this->m_observers.m_size + 1;
	} else {
		found->m_user_data = obs.m_user_data;
	}
}
