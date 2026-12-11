// STATUS: PORTED untested: 0x2cc320 IsVehicleLoaded 0x2cc3b0 UnDeprecateSpoolableVehicle 0x2cc500 GetVehicleSpecification 0x2cc7a0 DeprecateSpoolableVehicle (random list nodes crash the PS2; reviewed vs asm)
// bucket: auto   PS2 file: Projects/Vehicles/Dev/Vehicles/Data/CVehicleSpecificationManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Vehicles/Dev/Vehicles/Data/CVehicleSpecificationManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x2cc148 CVehicleSpecificationManager_Proper::RemoveVehicleType
void CVehicleSpecificationManager_Proper::RemoveVehicleType(struct SOldVehicleHierarchyHeader *pHeader) {
	// locals in the PS2 build (incl. inlined callees):
	// tVehicleModelUID VMUID;
	// struct VehicleSpecificationDataEvent event;
	// tVehicleModelUID &key;
	// struct pair_fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_tVehicleModelUID_CVehicleSpecificationManager_Proper__sSpecificationInfo__12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_tVehicleModelUID_CVehicleSpecificationManager_Proper__sSpecificationInfo__12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	// uint vehicle_UID;
	// void *event;
	// struct SObserverData *iter;
	// size_t index;
	// struct IVehicleSpecification *p;
	// struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_tVehicleModelUID_CVehicleSpecificationManager_Proper__sSpecificationInfo__12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_tVehicleModelUID_CVehicleSpecificationManager_Proper__sSpecificationInfo__12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	// struct fixed_list_node_pointers *prev;
	// struct fixed_list_node_pointers *next;
	tVehicleModelUID VMUID = (tVehicleModelUID)pHeader->m_nVehicleType;
	auto found = m_mVehicleSpecifications.equal_range(VMUID);
	if (found.first.debug.ptr == found.second.debug.ptr) return;
	sSpecificationInfo &info0 = m_mVehicleSpecifications.operator[](VMUID);
	if (pHeader != ((CVehicleSpecification *)info0.piSpec.m_pPointer)->GetHierarchy()) return;
	found = m_mVehicleSpecifications.equal_range(VMUID);
	if (found.first.debug.ptr == found.second.debug.ptr) return;
	VehicleSpecificationDataEvent event;
	event.m_event = EVehicleSpecificationDataEvent_Unregistered;
	event.m_container_id = (pHeader->m_nVehicleType & 0xfff) * 0x7c + 0x2001 + (pHeader->m_nVehicleType >> 0xc & 0xf);
	size_t observerCount = m_observers.m_size;
	for (size_t i = 0; i < observerCount; i++) {
		SObserverData &obs = m_observers.m_array[i];
		obs.m_observer.m_pPointer->OnDataEvent(&event, obs.m_user_data);
	}
	IVehicleSpecification *pObj = m_mVehicleSpecifications.operator[](VMUID).piSpec.m_pPointer;
	static_cast<CVehicleSpecification *>(pObj)->~CVehicleSpecification();  // PS2: virtual destructor, flag 2 (destroy, no delete)
	ReleaseVehicleFactoryObjectFromBuffer(pObj);
	m_mVehicleSpecifications.operator[](VMUID).piSpec.m_pPointer = nullptr;
	auto er = m_mVehicleSpecifications.equal_range__c(VMUID);
	if (er.first.debug.ptr != er.second.debug.ptr) {
		// the inlined erase: unlink the node, push it on the allocator's free list
		fixed_list_node_pointers *node = er.first.debug.ptr;
		fixed_list_node_pointers *prev = node->prev;
		fixed_list_node_pointers *next = node->next;
		prev->next = next;
		next->prev = prev;
		node->prev = m_mVehicleSpecifications.m_list.m_allocator.m_next_free;
		m_mVehicleSpecifications.m_list.m_allocator.m_next_free = node;
		size_t size = m_mVehicleSpecifications.m_list.m_allocator.m_size;
		m_mVehicleSpecifications.m_list.m_allocator.m_num_freed = m_mVehicleSpecifications.m_list.m_allocator.m_num_freed + 1;
		m_mVehicleSpecifications.m_list.m_allocator.m_size = size - 1;
	}
}

// 0x2cc320 CVehicleSpecificationManager_Proper::IsVehicleLoaded
bool CVehicleSpecificationManager_Proper::IsVehicleLoaded(tVehicleModelUID type) {
	// locals in the PS2 build (incl. inlined callees):
	// tVehicleModelUID &key;
	// struct pair_fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_tVehicleModelUID_CVehicleSpecificationManager_Proper__sSpecificationInfo__12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_tVehicleModelUID_CVehicleSpecificationManager_Proper__sSpecificationInfo__12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	auto er = m_mVehicleSpecifications.equal_range(type);
	if (er.first.debug.ptr == er.second.debug.ptr) return false;
	er = m_mVehicleSpecifications.equal_range(type);
	fixed_list_node_pointers *node = er.first.debug.ptr;
	if (er.first.debug.ptr == er.second.debug.ptr) node = &m_mVehicleSpecifications.m_list.m_end;
	return ((fixed_list_node_pair_const_tVehicleModelUID_CVehicleSpecificationManager_Proper__sSpecificationInfo__ *)node)->value.second.outgoing < 1;
}

// 0x2cc3b0 CVehicleSpecificationManager_Proper::UnDeprecateSpoolableVehicle
void CVehicleSpecificationManager_Proper::UnDeprecateSpoolableVehicle(tVehicleModelUID type) {
	// locals in the PS2 build (incl. inlined callees):
	// tVehicleModelUID &key;
	// struct pair_fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_tVehicleModelUID_CVehicleSpecificationManager_Proper__sSpecificationInfo__12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_tVehicleModelUID_CVehicleSpecificationManager_Proper__sSpecificationInfo__12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	// struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_tVehicleModelUID_CVehicleSpecificationManager_Proper__sSpecificationInfo__12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_tVehicleModelUID_CVehicleSpecificationManager_Proper__sSpecificationInfo__12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	auto er = m_mVehicleSpecifications.equal_range(type);
	if (er.first.debug.ptr == er.second.debug.ptr) return;
	auto er2 = m_mVehicleSpecifications.equal_range__c(type);
	fixed_list_node_pointers *node = er2.first.debug.ptr;
	if (er2.first.debug.ptr == er2.second.debug.ptr) node = &m_mVehicleSpecifications.m_list.m_end;
	sSpecificationInfo &info = ((fixed_list_node_pair_const_tVehicleModelUID_CVehicleSpecificationManager_Proper__sSpecificationInfo__ *)node)->value.second;
	info.outgoing = info.outgoing - 1;
	if (info.outgoing < 0) info.outgoing = 0;
}

// 0x2cc440 CVehicleSpecificationManager_Proper::GetLoadedVehiclesList
uint CVehicleSpecificationManager_Proper::GetLoadedVehiclesList(tVehicleModelUID *pList, uint maxListSize) {
	// locals in the PS2 build (incl. inlined callees):
	// uint temp;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_tVehicleModelUID_CVehicleSpecificationManager_Proper__sSpecificationInfo__12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// tVehicleModelUID vID;
	uint remaining = maxListSize;
	if (m_mVehicleSpecifications.m_list.m_allocator.m_size != 0) {
		for (fixed_list_node_pointers *i = m_mVehicleSpecifications.m_list.m_end.next; i != &m_mVehicleSpecifications.m_list.m_end; i = i->next) {
			tVehicleModelUID vID = ((CVehicleSpecification *)((fixed_list_node_pair_const_tVehicleModelUID_CVehicleSpecificationManager_Proper__sSpecificationInfo__ *)i)->value.second.piSpec.m_pPointer)->GetVehicleType();
			if (IsVehicleLoaded(vID)) {
				if (remaining == 0) break;
				*pList = vID;
				remaining = remaining - 1;
				pList = pList + 1;
			}
		}
	}
	return maxListSize - remaining;
}

// 0x2cc500 CVehicleSpecificationManager_Proper::GetVehicleSpecification
struct CAutoPtr_const_IVehicleSpecification_int_ CVehicleSpecificationManager_Proper::GetVehicleSpecification(tVehicleModelUID tVehicleModelUID) {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_tVehicleModelUID_CVehicleSpecificationManager_Proper__sSpecificationInfo__12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ i;
	// struct fixed_list_node_pointers *ptrs;
	// struct pair_fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_tVehicleModelUID_CVehicleSpecificationManager_Proper__sSpecificationInfo__12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_tVehicleModelUID_CVehicleSpecificationManager_Proper__sSpecificationInfo__12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	CAutoPtr_const_IVehicleSpecification_int_ result;
	result.m_pPointer = nullptr;
	if (IsVehicleLoaded(tVehicleModelUID)) {
		auto er = m_mVehicleSpecifications.equal_range(tVehicleModelUID);
		// (the not-found branch is unreachable: IsVehicleLoaded was true)
		if (er.first.debug.ptr != er.second.debug.ptr) result.m_pPointer = ((fixed_list_node_pair_const_tVehicleModelUID_CVehicleSpecificationManager_Proper__sSpecificationInfo__ *)er.first.debug.ptr)->value.second.piSpec.m_pPointer;
		return result;
	}
	if (m_mVehicleSpecifications.m_list.m_allocator.m_size != 0) {
		for (fixed_list_node_pointers *i = m_mVehicleSpecifications.m_list.m_end.next; i != &m_mVehicleSpecifications.m_list.m_end; i = i->next) {
			IVehicleSpecification *spec = ((fixed_list_node_pair_const_tVehicleModelUID_CVehicleSpecificationManager_Proper__sSpecificationInfo__ *)i)->value.second.piSpec.m_pPointer;
			if (IsVehicleLoaded(((CVehicleSpecification *)spec)->GetVehicleType())) {
				result.m_pPointer = spec;
				return result;
			}
		}
	}
	return result;
}

// 0x2cc5f8 CVehicleSpecificationManager_Proper::RegisterSpoolableVehicleSet
void CVehicleSpecificationManager_Proper::RegisterSpoolableVehicleSet(struct CFileChunker *pChunkSet) {
  this->m_pSpoolableChunkSet = pChunkSet;
  return;
}

// 0x2cc600 CVehicleSpecificationManager_Proper::AddVehicleType
void CVehicleSpecificationManager_Proper::AddVehicleType(struct SOldVehicleHierarchyHeader *pHeader) {
	// locals in the PS2 build (incl. inlined callees):
	// tVehicleModelUID VMUID;
	// struct pair_fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_tVehicleModelUID_CVehicleSpecificationManager_Proper__sSpecificationInfo__12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_tVehicleModelUID_CVehicleSpecificationManager_Proper__sSpecificationInfo__12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	tVehicleModelUID id = (tVehicleModelUID)pHeader->m_nVehicleType;
	auto er = m_mVehicleSpecifications.equal_range(id);
	if (er.first.debug.ptr == er.second.debug.ptr) CoreAddVehicleType(id, pHeader, 0xffffffff);
}

// 0x2cc670 CVehicleSpecificationManager_Proper::AddVehicleType
void CVehicleSpecificationManager_Proper::AddVehicleType(struct SOldVehicleHierarchyHeader *pHeader, uint nContainerID) {
	// locals in the PS2 build (incl. inlined callees):
	// tVehicleModelUID VMUID;
	// struct pair_fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_tVehicleModelUID_CVehicleSpecificationManager_Proper__sSpecificationInfo__12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_tVehicleModelUID_CVehicleSpecificationManager_Proper__sSpecificationInfo__12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	tVehicleModelUID id = (tVehicleModelUID)pHeader->m_nVehicleType;
	auto er = m_mVehicleSpecifications.equal_range(id);
	if (er.first.debug.ptr == er.second.debug.ptr) CoreAddVehicleType(id, pHeader, nContainerID);
}

// 0x2cc6e8 CVehicleSpecificationManager_Proper::CoreAddVehicleType
void CVehicleSpecificationManager_Proper::CoreAddVehicleType(tVehicleModelUID tVehicleModelUID, struct SOldVehicleHierarchyHeader *pHeader, uint nContainerID) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CVehicleSpecificationManager_Proper *pToCopy;
	// struct CVehicleSpecificationManager_Proper *from;
	// struct CVehicleSpecificationManager_Proper *p;
	// struct IVehicleSpecificationManager *from;
	// uint nContainerID;
	CVehicleSpecification *spec = (CVehicleSpecification *)MakeVehicleFactoryObjectFromBuffer(EFactoryType_VehicleSpecification);
	if (spec != nullptr) {
		CAutoPtr_IVehicleSpecificationManager_int_ mgr;
		mgr.m_pPointer = static_cast<IVehicleSpecificationManager *>(this);
		spec->Initialise(pHeader, mgr, nContainerID);
		sSpecificationInfo &info = m_mVehicleSpecifications.operator[](tVehicleModelUID);
		info.piSpec.m_pPointer = (IVehicleSpecification *)spec;
		info.outgoing = 0;
		info.spooled = nContainerID != 0xffffffff;
		info.available = true;
	}
}

// 0x2cc790 CVehicleSpecificationManager_Proper::NumSpoolableVehicles
uint CVehicleSpecificationManager_Proper::NumSpoolableVehicles() {
  return 0;
}

// 0x2cc798 CVehicleSpecificationManager_Proper::GetSpoolableVehiclesList
uint CVehicleSpecificationManager_Proper::GetSpoolableVehiclesList(tVehicleModelUID *pList, uint maxnum) {
  return 0;
}

// 0x2cc7a0 CVehicleSpecificationManager_Proper::DeprecateSpoolableVehicle
void CVehicleSpecificationManager_Proper::DeprecateSpoolableVehicle(tVehicleModelUID type) {
	// locals in the PS2 build (incl. inlined callees):
	// tVehicleModelUID &key;
	// struct pair_fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_tVehicleModelUID_CVehicleSpecificationManager_Proper__sSpecificationInfo__12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_tVehicleModelUID_CVehicleSpecificationManager_Proper__sSpecificationInfo__12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	// struct pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_tVehicleModelUID_CVehicleSpecificationManager_Proper__sSpecificationInfo__12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_tVehicleModelUID_CVehicleSpecificationManager_Proper__sSpecificationInfo__12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er;
	auto er = m_mVehicleSpecifications.equal_range(type);
	if (er.first.debug.ptr == er.second.debug.ptr) return;
	auto er2 = m_mVehicleSpecifications.equal_range__c(type);
	fixed_list_node_pointers *node = er2.first.debug.ptr;
	if (er2.first.debug.ptr == er2.second.debug.ptr) node = &m_mVehicleSpecifications.m_list.m_end;
	((fixed_list_node_pair_const_tVehicleModelUID_CVehicleSpecificationManager_Proper__sSpecificationInfo__ *)node)->value.second.outgoing = ((fixed_list_node_pair_const_tVehicleModelUID_CVehicleSpecificationManager_Proper__sSpecificationInfo__ *)node)->value.second.outgoing + 1;
}

// 0x2cc828 CVehicleSpecificationManager_Proper::FindSpoolableVehicleChunk
int CVehicleSpecificationManager_Proper::FindSpoolableVehicleChunk(tVehicleModelUID type) {
  return -1;
}

// 0x2cc830 CVehicleSpecificationManager_Proper::SwapSpoolableVehicle
float CVehicleSpecificationManager_Proper::SwapSpoolableVehicle(tVehicleModelUID out, tVehicleModelUID in, bool &berror, bool bhurryitup) {
  berror = true;
  return 0.0f;
}

// 0x2cc840 CVehicleSpecificationManager_Proper::StartupSpoolVehicleIn
float CVehicleSpecificationManager_Proper::StartupSpoolVehicleIn(tVehicleModelUID in, bool &berror) {
  berror = true;
  return 0.0f;
}

// 0x2cc850 CVehicleSpecificationManager_Proper::ShutdownSpoolVehicleOut
void CVehicleSpecificationManager_Proper::ShutdownSpoolVehicleOut(tVehicleModelUID out, bool &berror) {
  berror = true;
  return;
}

// 0x2cc860 CVehicleSpecificationManager_Proper::BlockIfNotLoaded
void CVehicleSpecificationManager_Proper::BlockIfNotLoaded(tVehicleModelUID in, bool &berror) {
  berror = true;
  return;
}

// 0x2cc870 CVehicleSpecificationManager_Proper::UpdateSpoolingList
void CVehicleSpecificationManager_Proper::UpdateSpoolingList() {
  return;
}

// 0x2cc878 CVehicleSpecificationManager_Proper::GetVehicleType
tVehicleModelUID CVehicleSpecificationManager_Proper::GetVehicleType(struct CAutoPtr_const_IVehicleSpecification_int_ piSpecification) {
  tVehicleModelUID tVar1;
  
  tVar1 = (((CVehicleSpecification *)piSpecification.m_pPointer))->CVehicleSpecification::GetVehicleType()
  ;
  return tVar1;
}

// 0x2cc898 CVehicleSpecificationManager_Proper::FillConfigValues
void CVehicleSpecificationManager_Proper::FillConfigValues(tVehicleModelUID vehicle, struct cVehicleProperties *pParams) {
  return;
}

// 0x3cfff8 CVehicleSpecificationManager_Proper::CVehicleSpecificationManager_Proper
CVehicleSpecificationManager_Proper::CVehicleSpecificationManager_Proper() {
  fixed_list_node_pointers *pfVar1;
  fixed_list_node_pointers *pfVar2;
  
  pfVar1 = &(this->m_lModules).m_end;
  pfVar2 = &(this->m_mVehicleSpecifications).m_list.m_end;
  (this->m_observers).m_size = 0;
  (this->m_lModules).m_allocator.m_num_freed = 0;
  (this->m_lModules).m_allocator.m_size = 0;
  this->m_pSpoolableChunkSet = nullptr;
  (this->m_mVehicleSpecifications).m_list.m_allocator.m_num_freed = 0;
  (this->m_mVehicleSpecifications).m_list.m_allocator.m_size = 0;
  (this->m_lModules).m_allocator.m_next_free = (fixed_list_node_pointers *)&this->m_lModules;
  (this->m_lModules).m_end.prev = pfVar1;
  this->m_eModuleType = EFactoryType_VehicleSpecificationModule;
  this->m_eSpoolType = ESpoolType_Vehicle;

  (this->m_mVehicleSpecifications).m_list.m_allocator.m_next_free =
       (fixed_list_node_pointers *)&this->m_mVehicleSpecifications;
  (this->m_mVehicleSpecifications).m_list.m_end.prev = pfVar2;
  (this->m_lModules).m_end.next = pfVar1;
  (this->m_mVehicleSpecifications).m_list.m_end.next = pfVar2;
  SetUpVehicleFactoryObjectBuffers();
}

// 0x3d0080 CVehicleSpecificationManager_Proper::~CVehicleSpecificationManager_Proper
CVehicleSpecificationManager_Proper::~CVehicleSpecificationManager_Proper() {
	// locals in the PS2 build (incl. inlined callees):
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_tVehicleModelUID_CVehicleSpecificationManager_Proper__sSpecificationInfo__12_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	// PS2: vtable store of this class
	ShutdownVehicleFactoryObjectBuffers();
	// the (empty) loop over the specification list is the inlined fixed_map destructor
	// the base class destructor VehicleDataManagerBase runs after this body
}

// 0x3d00f8 CVehicleSpecificationManager_Proper::IsVehicleSpoolable
bool CVehicleSpecificationManager_Proper::IsVehicleSpoolable(tVehicleModelUID type) {
  int findSpoolableVehicleChunk;
  
  findSpoolableVehicleChunk = (this)->FindSpoolableVehicleChunk(type);
  return findSpoolableVehicleChunk != -1;
}

