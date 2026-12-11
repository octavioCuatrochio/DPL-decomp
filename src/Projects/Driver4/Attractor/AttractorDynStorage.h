// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Attractor/AttractorDynStorage.h
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Attractor/AttractorDynStorage.h
#include "dpl.h"
#include <string.h>

// 0x397920 attractor::Store<SAttractorCollectable, 200>::Clear
void attractor__Store_SAttractorCollectable__200_::Clear() {
	int remaining = (int)this->m_store.m_allocator.m_size - 1;
	if (remaining != -1) {
		do {
			struct fixed_list_node_pointers *node = this->m_store.m_end.prev;
			remaining = remaining - 1;
			struct fixed_list_node_pointers *prev = node->prev;
			node->prev = this->m_store.m_allocator.m_next_free;
			this->m_store.m_allocator.m_next_free = node;
			size_t size = this->m_store.m_allocator.m_size;
			this->m_store.m_allocator.m_num_freed = this->m_store.m_allocator.m_num_freed + 1;
			this->m_store.m_allocator.m_size = size - 1;
			prev->next = &this->m_store.m_end;
			this->m_store.m_end.prev = prev;
		} while (remaining != -1);
	}
}

// 0x397a48 attractor::Store<SAttractorNone, 0>::~Store
attractor__Store_SAttractorNone__0_::~attractor__Store_SAttractorNone__0_() {
	// empty in original: the PS2 code only resets the vtable and frees `this` when (__in_chrg & 1),
	// which the C++ compiler emits for a virtual destructor.
}

// 0x397a78 attractor::Store<SAttractorParkedVehicle, 0>::~Store
attractor__Store_SAttractorParkedVehicle__0_::~attractor__Store_SAttractorParkedVehicle__0_() {
	// empty in original: vtable reset + conditional delete(this) emitted by C++.
}

// 0x397aa8 attractor::Store<SAttractorAntiParking, 0>::~Store
attractor__Store_SAttractorAntiParking__0_::~attractor__Store_SAttractorAntiParking__0_() {
	// empty in original: vtable reset + conditional delete(this) emitted by C++.
}

// 0x397ad8 attractor::Store<SAttractorTree, 0>::~Store
attractor__Store_SAttractorTree__0_::~attractor__Store_SAttractorTree__0_() {
	// empty in original: vtable reset + conditional delete(this) emitted by C++.
}

// 0x397b08 attractor::Store<SAttractorStreetLight, 0>::~Store
attractor__Store_SAttractorStreetLight__0_::~attractor__Store_SAttractorStreetLight__0_() {
	// empty in original: vtable reset + conditional delete(this) emitted by C++.
}

// 0x397b38 attractor::Store<SAttractorTrafficLight, 0>::~Store
attractor__Store_SAttractorTrafficLight__0_::~attractor__Store_SAttractorTrafficLight__0_() {
	// empty in original: vtable reset + conditional delete(this) emitted by C++.
}

// 0x397b68 attractor::Store<SAttractorSound, 0>::~Store
attractor__Store_SAttractorSound__0_::~attractor__Store_SAttractorSound__0_() {
	// empty in original: vtable reset + conditional delete(this) emitted by C++.
}

// 0x397b98 attractor::Store<SAttractorParticleEffect, 0>::~Store
attractor__Store_SAttractorParticleEffect__0_::~attractor__Store_SAttractorParticleEffect__0_() {
	// empty in original: vtable reset + conditional delete(this) emitted by C++.
}

// 0x397bc8 attractor::Store<SAttractorVolumeParticleEffect, 0>::~Store
attractor__Store_SAttractorVolumeParticleEffect__0_::~attractor__Store_SAttractorVolumeParticleEffect__0_() {
	// empty in original: vtable reset + conditional delete(this) emitted by C++.
}

// 0x397bf8 attractor::Store<SAttractorCollectable, 200>::~Store
attractor__Store_SAttractorCollectable__200_::~attractor__Store_SAttractorCollectable__200_() {
	// empty in original: the PS2 code only walks the (empty-body) element-destruction loop over
	// m_end.next..m_end, then resets the vtable and frees `this` when (__in_chrg & 1).
}

// 0x397c58 attractor::Store<SAttractorCharacterSnapToLocation, 0>::~Store
attractor__Store_SAttractorCharacterSnapToLocation__0_::~attractor__Store_SAttractorCharacterSnapToLocation__0_() {
	// empty in original: vtable reset + conditional delete(this) emitted by C++.
}

// 0x397c88 attractor::Store<SAttractorGunEffect, 0>::~Store
attractor__Store_SAttractorGunEffect__0_::~attractor__Store_SAttractorGunEffect__0_() {
	// empty in original: vtable reset + conditional delete(this) emitted by C++.
}

// 0x397cb8 attractor::Store<SAttractorGarageDisplayPosition, 0>::~Store
attractor__Store_SAttractorGarageDisplayPosition__0_::~attractor__Store_SAttractorGarageDisplayPosition__0_() {
	// empty in original: vtable reset + conditional delete(this) emitted by C++.
}

// 0x397ce8 attractor::Store<SAttractorSoundVolume, 0>::~Store
attractor__Store_SAttractorSoundVolume__0_::~attractor__Store_SAttractorSoundVolume__0_() {
	// empty in original: vtable reset + conditional delete(this) emitted by C++.
}

// 0x397d18 attractor::Store<SAttractorEnvironmentLight, 0>::~Store
attractor__Store_SAttractorEnvironmentLight__0_::~attractor__Store_SAttractorEnvironmentLight__0_() {
	// empty in original: vtable reset + conditional delete(this) emitted by C++.
}

// 0x397d48 attractor::Store<SAttractorParkedPed, 0>::~Store
attractor__Store_SAttractorParkedPed__0_::~attractor__Store_SAttractorParkedPed__0_() {
	// empty in original: vtable reset + conditional delete(this) emitted by C++.
}

// 0x397ed0 attractor::Store<SAttractorParkedPed, 0>::Clear
void attractor__Store_SAttractorParkedPed__0_::Clear() {
	// empty in original
}

// 0x397ed8 attractor::Store<SAttractorParkedPed, 0>::Add
StorageHandle attractor__Store_SAttractorParkedPed__0_::Add(struct attractor__Base *unused0) {
	return (StorageHandle)0;
}

// 0x397ee0 attractor::Store<SAttractorParkedPed, 0>::Get
struct attractor__Base &attractor__Store_SAttractorParkedPed__0_::Get(void *unused0) {
	return *(struct attractor__Base *)0;
}

// 0x397ee8 attractor::Store<SAttractorParkedPed, 0>::Delete
void attractor__Store_SAttractorParkedPed__0_::Delete(void *unused0) {
	// empty in original
}

// 0x397ef0 attractor::Store<SAttractorEnvironmentLight, 0>::Clear
void attractor__Store_SAttractorEnvironmentLight__0_::Clear() {
	// empty in original
}

// 0x397ef8 attractor::Store<SAttractorEnvironmentLight, 0>::Add
StorageHandle attractor__Store_SAttractorEnvironmentLight__0_::Add(struct attractor__Base *unused0) {
	return (StorageHandle)0;
}

// 0x397f00 attractor::Store<SAttractorEnvironmentLight, 0>::Get
struct attractor__Base &attractor__Store_SAttractorEnvironmentLight__0_::Get(void *unused0) {
	return *(struct attractor__Base *)0;
}

// 0x397f08 attractor::Store<SAttractorEnvironmentLight, 0>::Delete
void attractor__Store_SAttractorEnvironmentLight__0_::Delete(void *unused0) {
	// empty in original
}

// 0x397f10 attractor::Store<SAttractorSoundVolume, 0>::Clear
void attractor__Store_SAttractorSoundVolume__0_::Clear() {
	// empty in original
}

// 0x397f18 attractor::Store<SAttractorSoundVolume, 0>::Add
StorageHandle attractor__Store_SAttractorSoundVolume__0_::Add(struct attractor__Base *unused0) {
	return (StorageHandle)0;
}

// 0x397f20 attractor::Store<SAttractorSoundVolume, 0>::Get
struct attractor__Base &attractor__Store_SAttractorSoundVolume__0_::Get(void *unused0) {
	return *(struct attractor__Base *)0;
}

// 0x397f28 attractor::Store<SAttractorSoundVolume, 0>::Delete
void attractor__Store_SAttractorSoundVolume__0_::Delete(void *unused0) {
	// empty in original
}

// 0x397f30 attractor::Store<SAttractorGarageDisplayPosition, 0>::Clear
void attractor__Store_SAttractorGarageDisplayPosition__0_::Clear() {
	// empty in original
}

// 0x397f38 attractor::Store<SAttractorGarageDisplayPosition, 0>::Add
StorageHandle attractor__Store_SAttractorGarageDisplayPosition__0_::Add(struct attractor__Base *unused0) {
	return (StorageHandle)0;
}

// 0x397f40 attractor::Store<SAttractorGarageDisplayPosition, 0>::Get
struct attractor__Base &attractor__Store_SAttractorGarageDisplayPosition__0_::Get(void *unused0) {
	return *(struct attractor__Base *)0;
}

// 0x397f48 attractor::Store<SAttractorGarageDisplayPosition, 0>::Delete
void attractor__Store_SAttractorGarageDisplayPosition__0_::Delete(void *unused0) {
	// empty in original
}

// 0x397f50 attractor::Store<SAttractorGunEffect, 0>::Clear
void attractor__Store_SAttractorGunEffect__0_::Clear() {
	// empty in original
}

// 0x397f58 attractor::Store<SAttractorGunEffect, 0>::Add
StorageHandle attractor__Store_SAttractorGunEffect__0_::Add(struct attractor__Base *unused0) {
	return (StorageHandle)0;
}

// 0x397f60 attractor::Store<SAttractorGunEffect, 0>::Get
struct attractor__Base &attractor__Store_SAttractorGunEffect__0_::Get(void *unused0) {
	return *(struct attractor__Base *)0;
}

// 0x397f68 attractor::Store<SAttractorGunEffect, 0>::Delete
void attractor__Store_SAttractorGunEffect__0_::Delete(void *unused0) {
	// empty in original
}

// 0x397f70 attractor::Store<SAttractorCharacterSnapToLocation, 0>::Clear
void attractor__Store_SAttractorCharacterSnapToLocation__0_::Clear() {
	// empty in original
}

// 0x397f78 attractor::Store<SAttractorCharacterSnapToLocation, 0>::Add
StorageHandle attractor__Store_SAttractorCharacterSnapToLocation__0_::Add(struct attractor__Base *unused0) {
	return (StorageHandle)0;
}

// 0x397f80 attractor::Store<SAttractorCharacterSnapToLocation, 0>::Get
struct attractor__Base &attractor__Store_SAttractorCharacterSnapToLocation__0_::Get(void *unused0) {
	return *(struct attractor__Base *)0;
}

// 0x397f88 attractor::Store<SAttractorCharacterSnapToLocation, 0>::Delete
void attractor__Store_SAttractorCharacterSnapToLocation__0_::Delete(void *unused0) {
	// empty in original
}

// 0x397f90 attractor::Store<SAttractorCollectable, 200>::Add
StorageHandle attractor__Store_SAttractorCollectable__200_::Add(struct attractor__Base *base) {
	if (this->m_store.m_allocator.m_size == 200) {
		return (StorageHandle)0;
	}
	struct Element__79_12791 element;
	memset(&element, 0, sizeof(element));
	this->m_store.push_front(element);
	struct fixed_node_attractor__Store_SAttractorCollectable_200___Element_fuz__fixed_list_node_pointers_ *node =
		(struct fixed_node_attractor__Store_SAttractorCollectable_200___Element_fuz__fixed_list_node_pointers_ *)this->m_store.m_end.next;
	node->value.m_attractor.m_base = *base;
	StorageHandle result = (StorageHandle)&node->value.m_attractor.m_base;
	memcpy(&node->value.m_iter, &node, sizeof(node->value.m_iter));
	return result;
}

// 0x398018 attractor::Store<SAttractorCollectable, 200>::Get
struct attractor__Base &attractor__Store_SAttractorCollectable__200_::Get(StorageHandle handle) {
	return *(struct attractor__Base *)handle;
}

// 0x398020 attractor::Store<SAttractorCollectable, 200>::Delete
void attractor__Store_SAttractorCollectable__200_::Delete(StorageHandle handle) {
	struct Element__79_12791 *element = (struct Element__79_12791 *)handle;
	uint32_t rawIter;
	memcpy(&rawIter, &element->m_iter, sizeof(rawIter));
	struct fixed_list_node_pointers *node = (struct fixed_list_node_pointers *)(uintptr_t)rawIter;
	struct fixed_list_node_pointers *prev = node->prev;
	struct fixed_list_node_pointers *next = node->next;
	prev->next = next;
	next->prev = prev;
	node->prev = this->m_store.m_allocator.m_next_free;
	this->m_store.m_allocator.m_next_free = node;
	size_t size = this->m_store.m_allocator.m_size;
	this->m_store.m_allocator.m_num_freed = this->m_store.m_allocator.m_num_freed + 1;
	this->m_store.m_allocator.m_size = size - 1;
}

// 0x398060 attractor::Store<SAttractorVolumeParticleEffect, 0>::Clear
void attractor__Store_SAttractorVolumeParticleEffect__0_::Clear() {
	// empty in original
}

// 0x398068 attractor::Store<SAttractorVolumeParticleEffect, 0>::Add
StorageHandle attractor__Store_SAttractorVolumeParticleEffect__0_::Add(struct attractor__Base *unused0) {
	return (StorageHandle)0;
}

// 0x398070 attractor::Store<SAttractorVolumeParticleEffect, 0>::Get
struct attractor__Base &attractor__Store_SAttractorVolumeParticleEffect__0_::Get(void *unused0) {
	return *(struct attractor__Base *)0;
}

// 0x398078 attractor::Store<SAttractorVolumeParticleEffect, 0>::Delete
void attractor__Store_SAttractorVolumeParticleEffect__0_::Delete(void *unused0) {
	// empty in original
}

// 0x398080 attractor::Store<SAttractorParticleEffect, 0>::Clear
void attractor__Store_SAttractorParticleEffect__0_::Clear() {
	// empty in original
}

// 0x398088 attractor::Store<SAttractorParticleEffect, 0>::Add
StorageHandle attractor__Store_SAttractorParticleEffect__0_::Add(struct attractor__Base *unused0) {
	return (StorageHandle)0;
}

// 0x398090 attractor::Store<SAttractorParticleEffect, 0>::Get
struct attractor__Base &attractor__Store_SAttractorParticleEffect__0_::Get(void *unused0) {
	return *(struct attractor__Base *)0;
}

// 0x398098 attractor::Store<SAttractorParticleEffect, 0>::Delete
void attractor__Store_SAttractorParticleEffect__0_::Delete(void *unused0) {
	// empty in original
}

// 0x3980a0 attractor::Store<SAttractorSound, 0>::Clear
void attractor__Store_SAttractorSound__0_::Clear() {
	// empty in original
}

// 0x3980a8 attractor::Store<SAttractorSound, 0>::Add
StorageHandle attractor__Store_SAttractorSound__0_::Add(struct attractor__Base *unused0) {
	return (StorageHandle)0;
}

// 0x3980b0 attractor::Store<SAttractorSound, 0>::Get
struct attractor__Base &attractor__Store_SAttractorSound__0_::Get(void *unused0) {
	return *(struct attractor__Base *)0;
}

// 0x3980b8 attractor::Store<SAttractorSound, 0>::Delete
void attractor__Store_SAttractorSound__0_::Delete(void *unused0) {
	// empty in original
}

// 0x3980c0 attractor::Store<SAttractorTrafficLight, 0>::Clear
void attractor__Store_SAttractorTrafficLight__0_::Clear() {
	// empty in original
}

// 0x3980c8 attractor::Store<SAttractorTrafficLight, 0>::Add
StorageHandle attractor__Store_SAttractorTrafficLight__0_::Add(struct attractor__Base *unused0) {
	return (StorageHandle)0;
}

// 0x3980d0 attractor::Store<SAttractorTrafficLight, 0>::Get
struct attractor__Base &attractor__Store_SAttractorTrafficLight__0_::Get(void *unused0) {
	return *(struct attractor__Base *)0;
}

// 0x3980d8 attractor::Store<SAttractorTrafficLight, 0>::Delete
void attractor__Store_SAttractorTrafficLight__0_::Delete(void *unused0) {
	// empty in original
}

// 0x3980e0 attractor::Store<SAttractorStreetLight, 0>::Clear
void attractor__Store_SAttractorStreetLight__0_::Clear() {
	// empty in original
}

// 0x3980e8 attractor::Store<SAttractorStreetLight, 0>::Add
StorageHandle attractor__Store_SAttractorStreetLight__0_::Add(struct attractor__Base *unused0) {
	return (StorageHandle)0;
}

// 0x3980f0 attractor::Store<SAttractorStreetLight, 0>::Get
struct attractor__Base &attractor__Store_SAttractorStreetLight__0_::Get(void *unused0) {
	return *(struct attractor__Base *)0;
}

// 0x3980f8 attractor::Store<SAttractorStreetLight, 0>::Delete
void attractor__Store_SAttractorStreetLight__0_::Delete(void *unused0) {
	// empty in original
}

// 0x398100 attractor::Store<SAttractorTree, 0>::Clear
void attractor__Store_SAttractorTree__0_::Clear() {
	// empty in original
}

// 0x398108 attractor::Store<SAttractorTree, 0>::Add
StorageHandle attractor__Store_SAttractorTree__0_::Add(struct attractor__Base *unused0) {
	return (StorageHandle)0;
}

// 0x398110 attractor::Store<SAttractorTree, 0>::Get
struct attractor__Base &attractor__Store_SAttractorTree__0_::Get(void *unused0) {
	return *(struct attractor__Base *)0;
}

// 0x398118 attractor::Store<SAttractorTree, 0>::Delete
void attractor__Store_SAttractorTree__0_::Delete(void *unused0) {
	// empty in original
}

// 0x398120 attractor::Store<SAttractorAntiParking, 0>::Clear
void attractor__Store_SAttractorAntiParking__0_::Clear() {
	// empty in original
}

// 0x398128 attractor::Store<SAttractorAntiParking, 0>::Add
StorageHandle attractor__Store_SAttractorAntiParking__0_::Add(struct attractor__Base *unused0) {
	return (StorageHandle)0;
}

// 0x398130 attractor::Store<SAttractorAntiParking, 0>::Get
struct attractor__Base &attractor__Store_SAttractorAntiParking__0_::Get(void *unused0) {
	return *(struct attractor__Base *)0;
}

// 0x398138 attractor::Store<SAttractorAntiParking, 0>::Delete
void attractor__Store_SAttractorAntiParking__0_::Delete(void *unused0) {
	// empty in original
}

// 0x398140 attractor::Store<SAttractorParkedVehicle, 0>::Clear
void attractor__Store_SAttractorParkedVehicle__0_::Clear() {
	// empty in original
}

// 0x398148 attractor::Store<SAttractorParkedVehicle, 0>::Add
StorageHandle attractor__Store_SAttractorParkedVehicle__0_::Add(struct attractor__Base *unused0) {
	return (StorageHandle)0;
}

// 0x398150 attractor::Store<SAttractorParkedVehicle, 0>::Get
struct attractor__Base &attractor__Store_SAttractorParkedVehicle__0_::Get(void *unused0) {
	return *(struct attractor__Base *)0;
}

// 0x398158 attractor::Store<SAttractorParkedVehicle, 0>::Delete
void attractor__Store_SAttractorParkedVehicle__0_::Delete(void *unused0) {
	// empty in original
}

// 0x398160 attractor::Store<SAttractorNone, 0>::Clear
void attractor__Store_SAttractorNone__0_::Clear() {
	// empty in original
}

// 0x398168 attractor::Store<SAttractorNone, 0>::Add
StorageHandle attractor__Store_SAttractorNone__0_::Add(struct attractor__Base *unused0) {
	return (StorageHandle)0;
}

// 0x398170 attractor::Store<SAttractorNone, 0>::Get
struct attractor__Base &attractor__Store_SAttractorNone__0_::Get(void *unused0) {
	return *(struct attractor__Base *)0;
}

// 0x398178 attractor::Store<SAttractorNone, 0>::Delete
void attractor__Store_SAttractorNone__0_::Delete(void *unused0) {
	// empty in original
}
