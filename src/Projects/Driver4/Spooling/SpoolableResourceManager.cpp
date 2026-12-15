// STATUS: PORTED fails: (tester gaps) every SpoolLoader-indexing function with package=7 (SpooledPackageType_Uninitialised, m_spoolLoaders[7] out of range, PC stride differs) 0x28cbc0(m_nChunkID at PS2 0x0 is the vtable slot; virtual base at 0x17708 not in dpl.h; SpoolLoader(1) arg shown as PS2 $6) 0x28d058/0x28ee90(garbage delayed-release package -> unmapped loader ptr) 0x28e0b0(garbage m_num_priorities > 20 reads past m_preferred) 0x28e818/0x28f838(m_delayed_releases.m_size=0xffffffff writes into m_entity_requests[5], PC layout differs) 0x28f5b0(null+4 pointer) untested: 0x28cd28(PS2 crash on garbage vtable; reviewed by hand)
// note (retest 2026-12-11, ticked per policy): all FAILs = out-of-range garbage indices (package type >= 7, picked_type 12) with PC strides, vbase ctor artefact; dtor 3/40 port crash on garbage
// bucket: broken   PS2 file: Projects/Driver4/Spooling/SpoolableResourceManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Spooling/SpoolableResourceManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include <cstddef>

// SpoolableResourceManager::ReleaseInfo is opaque in dpl.h (24 bytes, stored in the a8 storage of
// m_delayed_releases). Layout recovered from the asm of ReleaseEntityInternal / ProcessDelayedReleases.
struct SRM_ReleaseInfo {
	struct MAv2 position;        // 0x0
	SpooledPackageType package;  // 0x8
	ESpoolPriority priority;     // 0xc
	SpooledEntryID entryID;      // 0x10
	bool has_position;           // 0x12
	unsigned char pad[5];        // 0x13
};
static_assert(sizeof(SRM_ReleaseInfo) == 24, "ReleaseInfo is 24 bytes on the PS2");
static_assert(offsetof(SRM_ReleaseInfo, package) == 0x8, "layout");
static_assert(offsetof(SRM_ReleaseInfo, priority) == 0xc, "layout");
static_assert(offsetof(SRM_ReleaseInfo, entryID) == 0x10, "layout");
static_assert(offsetof(SRM_ReleaseInfo, has_position) == 0x12, "layout");

typedef fixed_node_pair_const_short_unsigned_int_short_unsigned_int__fuz__fixed_list_node_pointers_ SRM_RequestNode;
typedef fixed_node_int_fuz__fixed_list_node_pointers_ SRM_ExcludedNode;

static SRM_ReleaseInfo *SRM_DelayedArray(SpoolableResourceManager *srm) {
	return reinterpret_cast<SRM_ReleaseInfo *>(&srm->m_delayed_releases.m_array[0]);
}

// Inlined loop: is any busy entity of `package` with entry `entryID` scheduled?
static bool SRM_IsEntityScheduled(SpoolableResourceManager *srm, SpooledPackageType package, SpooledEntryID entryID) {
	for (int i = 0; i < 0x100; i++) {
		SpoolableEntity *entity = &srm->m_entities[i];
		if (entity->GetBusyStatus() && entity->GetSpooledPackageType() == package && entity->GetEntryID() == entryID) {
			return true;
		}
	}
	return false;
}

// Inlined std::find over the excluded list (compares the int values with `value`).
static bool SRM_IsExcluded(fuz__fixed_list_int__20__ri__fuz_container_failure_policy_ &excluded, int value) {
	fixed_list_node_pointers *end = &excluded.m_end;
	fixed_list_node_pointers *node = excluded.m_end.next;
	while (node != end && static_cast<SRM_ExcludedNode *>(node)->value != value) {
		node = node->next;
	}
	return node != end;
}

// 0x28cbc0 SpoolableResourceManager::SpoolableResourceManager
SpoolableResourceManager::SpoolableResourceManager(int unused0) {
	// unused0 is the compiler's "in charge" flag: it sets up the virtual CChunkDataReceiver base.
	// asm: the virtual base is set up when __in_chrg ($5) != 0; unused0 ($6) is never read. Built most-derived only (PC callers and the PS2 ones): always in charge.
	_vb9619 = static_cast<CChunkDataReceiver *>(this);
	_vb9619->m_nChunkID = 0x4452524d;
	for (int i = 0; i < 6; i++) {
		fixed_list_pair_const_short_unsigned_int_short_unsigned_int__256_ri__fuz_container_failure_policy_ &list = m_entity_requests[i].m_list;
		list.m_allocator.m_next_free = &list.m_allocator.m_array[0].pointers;
		list.m_allocator.m_num_freed = 0;
		list.m_allocator.m_size = 0;
		list.m_end.next = &list.m_end;
		list.m_end.prev = &list.m_end;
	}
	m_delayed_releases.m_size = 0;
	for (int i = 0; i < 6; i++) {
		::new (&m_spoolLoaders[i]) SpoolLoader(1);
	}
	m_rRandom.seed(0x1e22b);
	for (int i = 0; i < 0x100; i++) {
		::new (&m_entities[i]) SpoolableEntity();
	}
	m_step_count = 0;
	m_state = State_Uninitialised;
	m_preferred_populate_delay[1] = true;
	m_ready_for_preferred[0] = false;
	m_ready_for_preferred[1] = false;
	m_num_priorities[0] = 0;
	m_num_priorities[1] = 0;
	m_preferred_populated[0] = false;
	m_preferred_populated[1] = false;
	m_preferred_populate_delay[0] = true;
	m_preferred_wait_count[0] = 0;
	m_preferred_wait_count[1] = 0;
	m_canceled_preferred[0] = false;
	m_canceled_preferred[1] = false;
}

// 0x28cd28 SpoolableResourceManager::~SpoolableResourceManager
SpoolableResourceManager::~SpoolableResourceManager() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
	// struct fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__256_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ from;
	((SpoolManager *)_7hamster_g_aSingletons[ESingletonType_SpoolManager])->Release();
	void_hamster__DeleteSingletonObjectVar_SpoolManager_(ESingletonType_SpoolManager);
	void_hamster__DeleteSingletonObjectVar_SpoolDataFactory_(ESingletonType_SpoolDataFactory);
	// The PS2 then destroys m_spoolLoaders[5..0] (virtual ~SpoolLoader); the C++ member destructors
	// do that after this body. The m_delayed_releases / m_entity_requests destructor loops are empty.
}

// 0x28cec0 SpoolableResourceManager::Initialise
void SpoolableResourceManager::Initialise() {
	// locals in the PS2 build (incl. inlined callees):
	// creator_function_return_type p;
	IInitialisationData *initData = (IInitialisationData *)_7hamster_g_aSingletons[ESingletonType_InitialisationData];
	_7hamster_g_aSingletons[ESingletonType_SpoolDataFactory] = hamster__CreateObject(ESingletonType_SpoolDataFactory);
	m_spoolDataFactory = ((SpoolDataFactory *)_7hamster_g_aSingletons[ESingletonType_SpoolDataFactory])->Initialise();
	quick_fixed_string_64_ filename;
	filename = initData->GetCharactersFilename();
	m_spoolLoaders[SpooledPackageType_CharacterSkins].Initialise(filename.m_str, SpooledPackageType_CharacterSkins);
	filename = initData->GetCharacterAnimationsFilename();
	m_spoolLoaders[SpooledPackageType_CharacterAnimations].Initialise(filename.m_str, SpooledPackageType_CharacterAnimations);
	filename = initData->GetSpooledVehicleFilename();
	m_spoolLoaders[SpooledPackageType_Vehicles].Initialise(filename.m_str, SpooledPackageType_Vehicles);
	m_spoolLoaders[SpooledPackageType_Audio].Initialise((char *)"AUDIO:SOUNDS\\SOUND.SP", SpooledPackageType_Audio);
	m_spoolLoaders[SpooledPackageType_Localisation].Initialise(initData->GetMissionTextPackageFilename(), SpooledPackageType_Localisation);
	m_state = State_InProcessOfPackagesLoading;
	SpoolManager *spoolManager = (SpoolManager *)hamster__CreateObject(ESingletonType_SpoolManager);
	_7hamster_g_aSingletons[ESingletonType_SpoolManager] = spoolManager;
	m_spoolManager.m_pPointer = spoolManager;
	filename = initData->GetCityFilename();
	spoolManager->Initialise(filename.m_str);
}

// 0x28d058 SpoolableResourceManager::Step
void SpoolableResourceManager::Step(bool reduced_step) {
	// locals in the PS2 build (incl. inlined callees):
	// bool need_preferred_reset_check;
	// size_t loader;
	// bool all_ready;
	// size_t slot_type;
  unsigned char uVar1;
  float step_gap;
  bool doneYet;
  char this3;
  bool this2;
  SpoolStatus step;
  unsigned int this5;
  SRM_State SVar7;
  size_t this4;
  SpoolLoader *pSVar9;
  int iVar10;
  
  pSVar9 = this->m_spoolLoaders;
  iVar10 = 0;
  do {
    iVar10 = iVar10 + 1;
    pSVar9->Step();
    pSVar9 = pSVar9 + 1;
  } while (iVar10 != 6);
  switch(this->m_state) {
  case State_InProcessOfPackagesLoading:
    this2 = true;
    iVar10 = 0;
    pSVar9 = this->m_spoolLoaders;
    do {
      iVar10 = iVar10 + 1;
      doneYet = pSVar9->DoneYet();
      pSVar9 = pSVar9 + 1;
      if (!doneYet) {
        this2 = false;
      }
    } while (iVar10 != 6);
    if (this2) {
      SVar7 = State_ReadyForSpoolRequests;
      goto LAB_0028d150;
    }
    break;
  case State_ShuttingDown:
    iVar10 = 0;
    pSVar9 = this->m_spoolLoaders;
    do {
      iVar10 = iVar10 + 1;
      pSVar9->Release();
      pSVar9 = pSVar9 + 1;
    } while (iVar10 != 6);
    SVar7 = State_ShuttingDownSpoolLoaders;
LAB_0028d150:
    this->m_state = SVar7;
  default:
switchD_0028d0d4_caseD_2:
    break;
  case State_ShuttingDownSpoolLoaders:
    pSVar9 = this->m_spoolLoaders;
    for (iVar10 = 0; iVar10 != 6; iVar10 = iVar10 + 1) {
      this2 = pSVar9->DoneYet();
      if (!this2) goto switchD_0028d0d4_caseD_2;
      this->m_state = State_ReadyForDestruction;
      pSVar9 = pSVar9 + 1;
    }
  }
  this2 = false;
  if ((this->m_spool_schedule_status == SpoolStatus_RequiredDataNotPresent) || (!reduced_step)) {
    step_gap = 0.0084f;
LAB_0028d1dc:
    this2 = true;
    step = ((SpoolManager *)((this->m_spoolManager).m_pPointer))->Step(step_gap, true);
    this->m_spool_schedule_status = step;
  }
  else {
    if (this->m_step_count == 0) {
      step_gap = 0.0583f;
      goto LAB_0028d1dc;
    }
    ((SpoolManager *)((this->m_spoolManager).m_pPointer))->Step(0.0f, false);
  }
  this4 = (uint32_t)(this->m_step_count + 1); // size_t is 32-bit on the PS2
  this->m_step_count = this4;
  if (this4 == 8) {
    this->m_step_count = 0;
  }
  if (this2) {
    if (this->m_canceled_preferred[0] != false) {
      ((SpoolManager *)((this->m_spoolManager).m_pPointer))->CancelAnyPreferredSwaps(SpooledPackageType_CharacterSkins);
      this->m_canceled_preferred[0] = false;
      this->m_ready_for_preferred[0] = false;
    }
    if (this->m_canceled_preferred[1] != false) {
      ((SpoolManager *)((this->m_spoolManager).m_pPointer))->CancelAnyPreferredSwaps(SpooledPackageType_Vehicles);
      this->m_canceled_preferred[1] = false;
      this->m_ready_for_preferred[1] = false;
    }
    this3 = this->m_preferred_populated[0];
  }
  else {
    this3 = this->m_preferred_populated[0];
  }
  if (this3 == '\0') {
    if (this->m_preferred_populate_delay[0] != false) {
      this2 = ((SpoolManager *)((this->m_spoolManager).m_pPointer))->IsLoadInProgress();
      if ((!this2) && (this->m_spool_schedule_status != SpoolStatus_RequiredDataNotPresent)) {
        this3 = this->m_preferred_populated[1];
        goto LAB_0028d2dc;
      }
      this->m_preferred_wait_count[0] = 0;
    }
    this3 = this->m_preferred_populated[1];
  }
  else {
    this3 = this->m_preferred_populated[1];
  }
LAB_0028d2dc:
  if (((this3 == '\0') && (this->m_preferred_populate_delay[1] != false)) && ((this2 = ((SpoolManager *)((this->m_spoolManager).m_pPointer))->IsLoadInProgress(), this2 || (this->m_spool_schedule_status == SpoolStatus_RequiredDataNotPresent)))) {
    this->m_preferred_wait_count[1] = 0;
  }
  if (this->m_state != State_ReadyForSpoolRequests) {
    this4 = (this->m_delayed_releases).m_size;
    goto LAB_0028d568;
  }
  if (this->m_preferred_populated[0] == false) {
    if (this->m_num_priorities[0] == '\0') {
      this3 = this->m_preferred_populated[1];
      goto LAB_0028d450;
    }
    if (0xf0 < this->m_preferred_wait_count[0]) {
      this->m_preferred_populate_delay[0] = false;
    }
    this4 = ((SpoolLoader *)(this->m_spoolLoaders + 2))->GetNumAvailableSlots(1);
    if (this4 == 0) {
      this->m_preferred_populated[0] = true;
    }
    else {
      this2 = this->AreAnyRequestsInProgress(SpooledPackageType_CharacterSkins, ESpoolPriority_Preferred);
      if (this2) {
        this5 = this->m_preferred_wait_count[0];
      }
      else {
        this2 = this->CreatePreferredRequest(0, true);
        if (this2) {
          this->m_preferred_wait_count[0] = 0;
          goto LAB_0028d44c;
        }
        this5 = this->m_preferred_wait_count[0];
      }
      this->m_preferred_wait_count[0] = this5 + 1;
    }
    goto LAB_0028d44c;
  }
  if (this->m_step_count == 7) {
    this4 = ((SpoolLoader *)(this->m_spoolLoaders + 2))->GetNumAvailableSlots(1);
    if (this4 == 0) {
LAB_0028d40c:
      uVar1 = this->m_num_priorities[0];
    }
    else {
      this2 = this->AreAnyRequestsInProgress(SpooledPackageType_CharacterSkins, ESpoolPriority_Preferred);
      if (!this2) {
        this->CreatePreferredRequest(0, true);
        goto LAB_0028d40c;
      }
      uVar1 = this->m_num_priorities[0];
    }
    if (uVar1 == '\0') {
      this3 = this->m_preferred_populated[1];
    }
    else {
      if (this->m_ready_for_preferred[0] != false) {
        this2 = this->AreAnyRequestsInProgress(SpooledPackageType_CharacterSkins, ESpoolPriority_Preferred);
        if (this2) {
          this3 = this->m_preferred_populated[1];
          goto LAB_0028d450;
        }
        this->CreatePreferredRequest(0, false);
        this->m_ready_for_preferred[0] = false;
      }
LAB_0028d44c:
      this3 = this->m_preferred_populated[1];
    }
  }
  else {
    this3 = this->m_preferred_populated[1];
  }
LAB_0028d450:
  if (this3 == '\0') {
    if (this->m_num_priorities[1] == '\0') {
      this4 = (this->m_delayed_releases).m_size;
      goto LAB_0028d568;
    }
    if (0xf0 < this->m_preferred_wait_count[1]) {
      this->m_preferred_populate_delay[1] = false;
    }
    this4 = ((SpoolLoader *)(this->m_spoolLoaders))->GetNumAvailableSlots(0);
    if (this4 == 0) {
      this->m_preferred_populated[1] = true;
    }
    else {
      this2 = this->AreAnyRequestsInProgress(SpooledPackageType_Vehicles, ESpoolPriority_Preferred);
      if (this2) {
        this5 = this->m_preferred_wait_count[1];
      }
      else {
        this2 = this->CreatePreferredRequest(1, true);
        if (this2) {
          this->m_preferred_wait_count[1] = 0;
          goto LAB_0028d564;
        }
        this5 = this->m_preferred_wait_count[1];
      }
      this->m_preferred_wait_count[1] = this5 + 1;
    }
  }
  else {
    if (this->m_step_count != 7) {
      this4 = (this->m_delayed_releases).m_size;
      goto LAB_0028d568;
    }
    this4 = ((SpoolLoader *)(this->m_spoolLoaders))->GetNumAvailableSlots(0);
    if (this4 == 0) {
LAB_0028d524:
      uVar1 = this->m_num_priorities[1];
    }
    else {
      this2 = this->AreAnyRequestsInProgress(SpooledPackageType_Vehicles, ESpoolPriority_Preferred);
      if (!this2) {
        this->CreatePreferredRequest(1, true);
        goto LAB_0028d524;
      }
      uVar1 = this->m_num_priorities[1];
    }
    if (uVar1 == '\0') {
      this4 = (this->m_delayed_releases).m_size;
      goto LAB_0028d568;
    }
    if (this->m_ready_for_preferred[1] != false) {
      this2 = this->AreAnyRequestsInProgress(SpooledPackageType_Vehicles, ESpoolPriority_Preferred);
      if (this2) {
        this4 = (this->m_delayed_releases).m_size;
        goto LAB_0028d568;
      }
      this->CreatePreferredRequest(1, false);
      this->m_ready_for_preferred[1] = false;
    }
  }
LAB_0028d564:
  this4 = (this->m_delayed_releases).m_size;
LAB_0028d568:
  if ((this4 != 0) && (this->m_state == State_ReadyForSpoolRequests)) {
    this->ProcessDelayedReleases();
  }
  return;
}

// 0x28d5b8 SpoolableResourceManager::RequestEntityInternal
void SpoolableResourceManager::RequestEntityInternal(SpooledPackageType package, SpooledEntryID entryID, struct MAv2 *position, ESpoolPriority priority, bool nomination_swap) {
	SpoolLoader *loader = &m_spoolLoaders[package];
	if (!loader->IsValidEntryID(entryID)) {
		return;
	}
	bool isLoadedEntryID = this->IsEntityLoaded(package, entryID);
	if (package == SpooledPackageType_Missions && priority == ESpoolPriority_Required) {
		pair_fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__256_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__256_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er = m_entity_requests[SpooledPackageType_Missions].equal_range(entryID);
		if (er.first.debug.ptr != er.second.debug.ptr) {
			MAv2 pos;
			pos.m_Vector.v[1] = 0.0f;
			pos.m_Vector.v[0] = 0.0f;
			if (this->GetEntityPosition(SpooledPackageType_Missions, entryID, pos)) {
				return;
			}
		}
	}
	if (package == SpooledPackageType_Localisation) {
		pair_fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__256_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__256_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er = m_entity_requests[SpooledPackageType_Localisation].equal_range(entryID);
		if (er.first.debug.ptr != er.second.debug.ptr) {
			MAv2 pos;
			pos.m_Vector.v[1] = 0.0f;
			pos.m_Vector.v[0] = 0.0f;
			if (this->GetEntityPosition(SpooledPackageType_Localisation, entryID, pos)) {
				return;
			}
		}
	}
	bool entity_being_released = false;
	bool schedule_resident_entity = false;
	bool requiredSwap = m_spoolManager.m_pPointer->IsNominatedRequiredSwap(package, entryID);
	bool loaderLoaded = loader->IsEntityLoaded(entryID);
	if (priority == ESpoolPriority_Required && loaderLoaded && !requiredSwap) {
		for (int i = 0; i < 0x100; i++) {
			SpoolableEntity *entity = &m_entities[i];
			if (!entity->GetBusyStatus()) {
				continue;
			}
			if (entity->GetSpooledPackageType() != package) {
				continue;
			}
			SpooledEntryID *swapOutEntryID = entity->GetEntryIDBeingSpooledOut();
			if (swapOutEntryID == nullptr || *swapOutEntryID != entryID) {
				continue;
			}
			// (a Preferred-priority branch here in the PS2 code is unreachable: priority is Required)
			bool unregistering = entity->IsUnregisteringBuffer();
			bool readyToLoad = entity->ReadyToLoad();
			bool loading = entity->IsLoading();
			bool finished = entity->IsFinishedLoading();
			if (unregistering || readyToLoad || loading || finished) {
				entity_being_released = true;
			} else {
				entity->ReleaseBuffer(false);
				schedule_resident_entity = true;
				loader->GetChunkDataCoordinator().m_pPointer->SetEntityPriority(entryID, ESpoolPriority_Required);
			}
		}
	}
	bool isLoadingEntryID = loader->IsEntityLoading(entryID);
	if (priority == ESpoolPriority_Required) {
		fuz__fixed_map_unsigned_short__unsigned_short__256__less_unsigned_short___ri__fuz_container_failure_policy_ &requests = m_entity_requests[package];
		pair_fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__256_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__256_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er = requests.equal_range(entryID);
		if (er.first.debug.ptr == er.second.debug.ptr) {
			if ((uint32_t)requests.m_list.m_allocator.m_size == 0x100) {
				return;
			}
			pair_const_short_unsigned_int_short_unsigned_int_ val;
			val.first = entryID;
			val.second = (SpooledEntryID)priority;
			requests.insert(val);
		} else {
			// inlined fuz::fixed_list find: bump the reference count
			for (fixed_list_node_pointers *node = requests.m_list.m_end.next; node != &requests.m_list.m_end; node = node->next) {
				SRM_RequestNode *ref = static_cast<SRM_RequestNode *>(node);
				if (ref->value.first == entryID) {
					ref->value.second = (SpooledEntryID)(ref->value.second + 1);
					break;
				}
			}
		}
		if (isLoadingEntryID) {
			for (int i = 0; i < 0x100; i++) {
				SpoolableEntity *entity = &m_entities[i];
				if (!entity->GetBusyStatus() || !entity->IsLoading()) {
					continue;
				}
				if (entity->GetPriority() != ESpoolPriority_Preferred) {
					schedule_resident_entity = true;
					continue;
				}
				SpooledPackageType otherPackage = entity->GetSpooledPackageType();
				SpooledEntryID otherEntryID = entity->GetEntryID();
				if (package != otherPackage || entryID != otherEntryID) {
					continue;
				}
				m_spoolManager.m_pPointer->UnScheduleEntity(entity);
				entity->SetPriority(ESpoolPriority_Required);
				entity->SetPosition(position);
				m_spoolManager.m_pPointer->ScheduleEntity(entity);
				if (entity->GetInitialNominate()) {
					entity->SetInitialNominate(false);
					loader->GetChunkDataCoordinator().m_pPointer->ResetPreferredCycle();
				}
				return;
			}
		} else if (isLoadedEntryID && !entity_being_released) {
			schedule_resident_entity = true;
			loader->GetChunkDataCoordinator().m_pPointer->SetEntityPriority(entryID, priority);
		}
	} else if (!entity_being_released) {
		if (isLoadedEntryID || isLoadingEntryID) {
			return;
		}
	}
	SpoolableEntity *newEntity = nullptr;
	for (int i = 0; i < 0x100; i++) {
		if (!m_entities[i].GetBusyStatus()) {
			m_entities[i].SetBusy(true);
			newEntity = &m_entities[i];
			break;
		}
	}
	if (newEntity == nullptr) {
		return;
	}
	uint8_t slotType = loader->GetSlotType(entryID);
	float ttl = loader->GetTTL(1, slotType);
	if (package == SpooledPackageType_Missions) {
		ttl = ((SpoolableResourceManager *)_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager])->GetMissionRequirementsTTL(entryID);
	}
	float courtesy_zone = 0.0f;
	if ((package == SpooledPackageType_Vehicles || package == SpooledPackageType_CharacterSkins) && priority == ESpoolPriority_Required) {
		courtesy_zone = 2.0f;
	}
	newEntity->SetCourtesyZone(courtesy_zone);
	newEntity->SetPriority(priority);
	newEntity->SetEntryID(entryID);
	CAutoPtr_SpoolLoader_int_ loaderPtr;
	loaderPtr.m_pPointer = loader;
	newEntity->SetSpooLoader(loaderPtr);
	newEntity->SetSpooledPackageType(package);
	newEntity->SetTTL(ttl);
	newEntity->SetInitialNominate(nomination_swap);
	newEntity->SetSlotType(slotType);
	if (position != nullptr) {
		newEntity->SetPosition(position);
	}
	if (schedule_resident_entity) {
		newEntity->SetResident();
	}
	m_spoolManager.m_pPointer->ScheduleEntity(newEntity);
}

// 0x28dca8 SpoolableResourceManager::UnScheduleEntity
int SpoolableResourceManager::UnScheduleEntity(SpooledPackageType package, SpooledEntryID entryID, struct MAv2 *position, ESpoolPriority priority) {
	// locals in the PS2 build (incl. inlined callees):
	// int matchingEntryID;
	// size_t i;
	// SpooledPackageType otherPackageType;
	// ESpoolPriority otherPriority;
	// struct MAv2 *entityPosition;
  bool bVar1;
  bool isFinishedLoading;
  SpooledEntryID entryID2;
  SpooledPackageType spooledPackageType;
  ESpoolPriority priority2;
  MAv2 *entityPosition;
  SpoolableEntity *pSVar7;
  int iVar8;
  int iVar9;
  int matchingEntryID;
  
  pSVar7 = this->m_entities;
  iVar8 = 0;
  iVar9 = 0;
  matchingEntryID = -1;
  do {
    bVar1 = pSVar7->GetBusyStatus();
    if (bVar1) {
      entryID2 = pSVar7->GetEntryID();
      spooledPackageType = pSVar7->GetSpooledPackageType();
      priority2 = pSVar7->GetPriority();
      if ((((long)entryID2 == (ulong)(ushort)entryID) && (spooledPackageType == package)) && (priority2 == priority)) {
        if (position == nullptr) {
          entityPosition = pSVar7->GetPosition();
          if (entityPosition == nullptr) {
            matchingEntryID = iVar8;
            goto LAB_0028ddcc;
          }
        }
        else {
          entityPosition = pSVar7->GetPosition();
          if (entityPosition != nullptr) {
            bVar1 = false;
            if (((position->m_Vector).v[0] == (entityPosition->m_Vector).v[0]) && ((position->m_Vector).v[1] == (entityPosition->m_Vector).v[1])) {
              bVar1 = true;
            }
            if (bVar1) {
              matchingEntryID = iVar9;
              goto LAB_0028ddcc;
            }
          }
        }
      }
    }
    iVar9 = iVar9 + 1;
    iVar8 = iVar8 + 1;
    pSVar7 = pSVar7 + 1;
    if (iVar8 == 0x100) {
LAB_0028ddcc:
      if (matchingEntryID != -1) {
        pSVar7 = this->m_entities + matchingEntryID;
        bVar1 = pSVar7->IsLoading();
        isFinishedLoading = pSVar7->IsFinishedLoading();
        ((SpoolLoader *)(this->m_spoolLoaders + package))->IsEntityLoading(entryID);
        if (bVar1) {
          return -1;
        }
        if (isFinishedLoading) {
          return -1;
        }
        ((SpoolManager *)((this->m_spoolManager).m_pPointer))->UnScheduleEntity(pSVar7);
        pSVar7->Release(false);
        pSVar7->Reset();
      }
      return 0;
    }
  } while( true );
}

// 0x28dea8 SpoolableResourceManager::GetMissionRequirementsTTL
float SpoolableResourceManager::GetMissionRequirementsTTL(SpooledEntryID entryID) {
	// locals in the PS2 build (incl. inlined callees):
	// float TTL_Mission;
	// float TTL_vehicles;
	// float TTL_characters;
	// float TTL_animations;
	// float TTL_audio;
  float tTL;
  float tTL2;
  float tTL3;
  float tTL4;
  float tTL5;
  float fVar6;
  
  if (((this->m_mission_header == nullptr) || (this->m_mission_entries == nullptr)) || ((ushort)this->m_mission_header->m_numMissions <= (ushort)entryID)) {
    fVar6 = 0.0f;
  }
  else {
    tTL = ((SpoolLoader *)(this->m_spoolLoaders + 1))->GetTTL('\x01', 0);
    tTL2 = ((SpoolLoader *)(this->m_spoolLoaders))->GetTTL(this->m_mission_entries[(ushort)entryID].m_numVehicleSlots, 0);
    tTL3 = ((SpoolLoader *)(this->m_spoolLoaders + 2))->GetTTL(this->m_mission_entries[(ushort)entryID].m_numCharacterSlots, 1);
    tTL4 = ((SpoolLoader *)(this->m_spoolLoaders + 3))->GetTTL(this->m_mission_entries[(ushort)entryID].m_numAnimSlots, 0);
    tTL5 = ((SpoolLoader *)(this->m_spoolLoaders + 4))->GetTTL(this->m_mission_entries[(ushort)entryID].m_numAudioSlots, 0);
    fVar6 = ((SpoolLoader *)(this->m_spoolLoaders + 5))->GetTTL('\x01', 0);
    fVar6 = tTL + tTL2 + tTL3 + tTL4 + tTL5 + fVar6;
  }
  return fVar6;
}

// 0x28dff8 SpoolableResourceManager::IsRequiredEntity
size_t SpoolableResourceManager::IsRequiredEntity(SpooledPackageType package, SpooledEntryID entryID) {
	fuz__fixed_map_unsigned_short__unsigned_short__256__less_unsigned_short___ri__fuz_container_failure_policy_ &requests = m_entity_requests[package];
	pair_fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__256_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_const_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__256_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er = requests.equal_range(entryID);
	if (er.first.debug.ptr == er.second.debug.ptr) {
		return 0;
	}
	pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__256_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__256_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er2 = requests.equal_range__c(entryID);
	fixed_list_node_pointers *found = er2.first.debug.ptr;
	if (er2.first.debug.ptr == er2.second.debug.ptr) {
		found = &requests.m_list.m_end;
	}
	if (found == &requests.m_list.m_end) {
		return 0;
	}
	return static_cast<SRM_RequestNode *>(found)->value.second;
}

// 0x28e0b0 SpoolableResourceManager::CreatePreferredRequest
bool SpoolableResourceManager::CreatePreferredRequest(size_t picked_type, bool srm_populate) {
	if (m_num_priorities[picked_type] == 0) {
		return false;
	}
	SpooledPackageType package = (picked_type == 1) ? SpooledPackageType_Vehicles : SpooledPackageType_CharacterSkins;
	size_t num_mission_slots = m_spoolManager.m_pPointer->GetNumResidentEntities(package);
	size_t total_slots = this->GetNumSlots(package, 0);
	if (package != SpooledPackageType_Vehicles) {
		total_slots = total_slots + this->GetNumSlots(SpooledPackageType_CharacterSkins, 1);
	}
	fuz__fixed_list_int__20__ri__fuz_container_failure_policy_ &rhs = ((CLifeSystem *)_7hamster_g_aSingletons[ESingletonType_LifeSystem])->GetCivilianVehicleExclusionList();
	fuz__fixed_list_int__20__ri__fuz_container_failure_policy_ excluded(rhs);
	// size_t is 32-bit on the PS2: unsigned 32-bit subtract and compare
	bool no_rare_load = !(3u < (uint32_t)((uint32_t)total_slots - (uint32_t)num_mission_slots));
	SpoolLoader *loader = &m_spoolLoaders[package];
	if (!no_rare_load && picked_type == 1 && m_num_priorities[1] != 0) {
		uint32_t i = 0;
		do {
			if (m_preferred_priorities[1][i] < 3) {
				if (loader->IsValidEntryID(m_preferred[1][i])) {
					bool already_loaded = loader->IsEntityLoaded(m_preferred[1][i]);
					bool already_loading = loader->IsEntityLoading(m_preferred[1][i]);
					bool already_scheduled = SRM_IsEntityScheduled(this, package, m_preferred[1][i]);
					if (already_loaded || already_loading || already_scheduled) {
						no_rare_load = true;
						break;
					}
				}
			}
			i++;
		} while (i != m_num_priorities[1]);
	}
	uint32_t max_range = 0;
	if (m_num_priorities[picked_type] != 0) {
		uint32_t i = 0;
		do {
			if (loader->IsValidEntryID(m_preferred[picked_type][i])) {
				bool already_loaded = loader->IsEntityLoaded(m_preferred[picked_type][i]);
				bool already_loading = loader->IsEntityLoading(m_preferred[picked_type][i]);
				bool already_scheduled = SRM_IsEntityScheduled(this, package, m_preferred[picked_type][i]);
				bool excluded_type = false;
				if (package == SpooledPackageType_Vehicles) {
					// the PS2 searches the exclusion list for the density value, not the entry ID
					excluded_type = SRM_IsExcluded(excluded, m_preferred_priorities[picked_type][i]);
				}
				if (!already_loaded && !already_loading && !already_scheduled && !excluded_type &&
				    (!no_rare_load || !(m_preferred_priorities[picked_type][i] < 3))) {
					max_range = max_range + m_preferred_priorities[picked_type][i];
				}
			}
			i++;
		} while (i != m_num_priorities[picked_type]);
	}
	if (max_range == 0) {
		return false;
	}
	// inlined HamsterRandomClass::asInt32
	int index = (m_rRandom.m_index != 0) ? m_rRandom.m_index - 1 : 0x10;
	m_rRandom.m_index = index;
	m_rRandom.m_state[index] = m_rRandom.m_state[index] + m_rRandom.m_state[(index + 5) % 0x11];
	uint32_t lower_range = (uint32_t)m_rRandom.m_state[m_rRandom.m_index] % max_range;
	uint32_t range = 0;
	if (m_num_priorities[picked_type] != 0) {
		uint32_t i = 0;
		do {
			if (loader->IsValidEntryID(m_preferred[picked_type][i])) {
				bool already_loaded = loader->IsEntityLoaded(m_preferred[picked_type][i]);
				bool already_loading = loader->IsEntityLoading(m_preferred[picked_type][i]);
				bool already_scheduled = SRM_IsEntityScheduled(this, package, m_preferred[picked_type][i]);
				bool excluded_type = false;
				if (package == SpooledPackageType_Vehicles) {
					excluded_type = SRM_IsExcluded(excluded, m_preferred_priorities[picked_type][i]);
				}
				if (!already_loaded && !already_loading && !already_scheduled && !excluded_type &&
				    (!no_rare_load || !(m_preferred_priorities[picked_type][i] < 3))) {
					uint32_t previous = range;
					range = range + m_preferred_priorities[picked_type][i];
					if (!(lower_range < previous) && lower_range < range) {
						if (srm_populate) {
							this->RequestEntityInternal(package, m_preferred[picked_type][i], nullptr, ESpoolPriority_Preferred, false);
						} else {
							this->RequestEntityInternal(package, m_preferred[picked_type][i], nullptr, ESpoolPriority_Preferred, true);
						}
						return true;
					}
				}
			}
			i++;
		} while (i != m_num_priorities[picked_type]);
	}
	return false;
}

// 0x28e818 SpoolableResourceManager::ReleaseEntityInternal
void SpoolableResourceManager::ReleaseEntityInternal(SpooledPackageType package, SpooledEntryID entryID, struct MAv2 *position, ESpoolPriority priority, bool delayed) {
	if (priority == ESpoolPriority_Required && !this->IsScheduledAtPosition(package, entryID, position, ESpoolPriority_Required)) {
		return;
	}
	SpoolLoader *loader = &m_spoolLoaders[package];
	if (!loader->IsValidEntryID(entryID)) {
		return;
	}
	bool isEntityLoaded = loader->IsEntityLoaded(entryID);
	bool isEntityLoading = loader->IsEntityLoading(entryID);
	bool requiredSwapInProgress = m_spoolManager.m_pPointer->IsNominatedRequiredSwap(package, entryID);
	bool spoolLoaderReleaseInProgress = loader->IsEntityPendingRelease(entryID);
	bool isBeingSwapped = this->IsBeingSwapped(package, entryID);
	bool isUnregisteringSwap = loader->IsUnregistering(entryID);
	bool loadingRequired = !isEntityLoaded && isEntityLoading && priority == ESpoolPriority_Required;
	if (loadingRequired || requiredSwapInProgress || spoolLoaderReleaseInProgress || isBeingSwapped || isUnregisteringSwap) {
		// can't release now: queue it (inlined fixed_vector::resize(size + 1) + element fill)
		if (delayed) {
			return;
		}
		uint32_t size = (uint32_t)m_delayed_releases.m_size;
		if (size == 0x40) {
			return;
		}
		SRM_ReleaseInfo *array = SRM_DelayedArray(this);
		// the default-constructed element copied by resize: first 8 bytes zero, the rest is
		// uninitialised PS2 stack (written as zero here)
		SRM_ReleaseInfo blank;
		__builtin_memset(&blank, 0, sizeof(blank));
		if (size < size + 1) {
			__builtin_memcpy(&array[(int32_t)size], &blank, sizeof(blank)); // grow path only (size + 1 wraps for 0xffffffff)
		}
		m_delayed_releases.m_size = size + 1;
		SRM_ReleaseInfo &val = array[(int32_t)size];
		val.package = package;
		val.entryID = entryID;
		val.priority = priority;
		if (position != nullptr) {
			val.has_position = true;
			val.position = *position;
		} else {
			val.has_position = false;
		}
		return;
	}
	bool release_entity = true;
	if (priority == ESpoolPriority_Required) {
		fixed_list_pair_const_short_unsigned_int_short_unsigned_int__256_ri__fuz_container_failure_policy_ &list = m_entity_requests[package].m_list;
		for (fixed_list_node_pointers *node = list.m_end.next; node != &list.m_end; node = node->next) {
			SRM_RequestNode *ref = static_cast<SRM_RequestNode *>(node);
			if (ref->value.first == entryID) {
				if (ref->value.second >= 2) {
					ref->value.second = (SpooledEntryID)(ref->value.second - 1);
					release_entity = false;
				}
				break;
			}
		}
	}
	if (isEntityLoaded) {
		if (priority == ESpoolPriority_Required) {
			this->UnScheduleEntity(package, entryID, position, ESpoolPriority_Required);
		}
		if (release_entity) {
			if (package == SpooledPackageType_Vehicles || package == SpooledPackageType_CharacterSkins) {
				m_spoolLoaders[package].GetChunkDataCoordinator().m_pPointer->SetEntityPriority(entryID, ESpoolPriority_Preferred);
			} else {
				m_spoolLoaders[package].GetChunkDataCoordinator().m_pPointer->NowUnregisteringData(entryID);
				m_spoolLoaders[package].ReleaseBuffer(entryID);
			}
		}
	} else if (!isEntityLoading) {
		this->UnScheduleEntity(package, entryID, position, priority);
	}
	if (priority != ESpoolPriority_Required || !release_entity) {
		return;
	}
	fuz__fixed_map_unsigned_short__unsigned_short__256__less_unsigned_short___ri__fuz_container_failure_policy_ &requests = m_entity_requests[package];
	pair_fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__256_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy____fuz__fixed_list_iterator_fuz__fixed_node_allocator_pair_const_short_unsigned_int_short_unsigned_int__256_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy_____ er = requests.equal_range__c(entryID);
	if (er.first.debug.ptr == er.second.debug.ptr) {
		return;
	}
	// inlined fixed_list::erase(er.first)
	fixed_list_node_pointers *node = er.first.debug.ptr;
	fixed_list_node_pointers *prev = node->prev;
	fixed_list_node_pointers *next = node->next;
	prev->next = next;
	next->prev = prev;
	node->prev = requests.m_list.m_allocator.m_next_free;
	requests.m_list.m_allocator.m_next_free = node;
	requests.m_list.m_allocator.m_num_freed = (uint32_t)(requests.m_list.m_allocator.m_num_freed + 1);
	requests.m_list.m_allocator.m_size = (uint32_t)(requests.m_list.m_allocator.m_size - 1);
}

// 0x28ec60 SpoolableResourceManager::ReleaseAllEntities
void SpoolableResourceManager::ReleaseAllEntities(SpooledPackageType package) {
  bool isInitialised;
  CAutoPtr_IChunkDataCoordinator_int_ CVar2;
  
  isInitialised = ((SpoolLoader *)(this->m_spoolLoaders + package))->IsInitialised();
  if (isInitialised) {
    if (package == SpooledPackageType_CharacterSkins) {
      this->m_ready_for_preferred[0] = false;
      CVar2 = ((SpoolLoader *)(this->m_spoolLoaders + 2))->GetChunkDataCoordinator();
      ((CVar2.m_pPointer))->ResetPreferredCycle();
    }
    if (package == SpooledPackageType_Vehicles) {
      this->m_ready_for_preferred[1] = false;
      CVar2 = ((SpoolLoader *)(this->m_spoolLoaders))->GetChunkDataCoordinator();
      if (CVar2.m_pPointer != nullptr) {
        CVar2 = ((SpoolLoader *)(this->m_spoolLoaders))->GetChunkDataCoordinator();
        ((CVar2.m_pPointer))->ResetPreferredCycle();
      }
    }
    ((SpoolLoader *)(this->m_spoolLoaders + package))->ReleaseAllEntities();
  }
  return;
}

// 0x28ed30 SpoolableResourceManager::RequestPreferredReadyForLoad
void SpoolableResourceManager::RequestPreferredReadyForLoad(SpooledPackageType package) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t i;
  bool bVar1;
  SpooledPackageType SVar2;
  ESpoolPriority EVar3;
  SpoolableEntity *pSVar4;
  int i;
  
  if (package == SpooledPackageType_Vehicles) {
    i = 0;
    pSVar4 = this->m_entities;
    do {
      bVar1 = pSVar4->GetBusyStatus();
      if ((((bVar1) && (SVar2 = pSVar4->GetSpooledPackageType(), SVar2 == SpooledPackageType_Vehicles)) && (EVar3 = pSVar4->GetPriority(), EVar3 == ESpoolPriority_Preferred)) && (bVar1 = pSVar4->GetInitialNominate(), bVar1)) {
        bVar1 = true;
        goto LAB_0028ee5c;
      }
      i = i + 1;
      pSVar4 = pSVar4 + 1;
    } while (i != 0x100);
    bVar1 = false;
LAB_0028ee5c:
    if (!bVar1) {
      this->m_ready_for_preferred[1] = true;
    }
  }
  else if (package == SpooledPackageType_CharacterSkins) {
    i = 0;
    pSVar4 = this->m_entities;
    do {
      bVar1 = pSVar4->GetBusyStatus();
      if (((bVar1) && (SVar2 = pSVar4->GetSpooledPackageType(), SVar2 == SpooledPackageType_CharacterSkins)) && ((EVar3 = pSVar4->GetPriority(), EVar3 == ESpoolPriority_Preferred && (bVar1 = pSVar4->GetInitialNominate(), bVar1)))) {
        bVar1 = true;
        goto LAB_0028edcc;
      }
      i = i + 1;
      pSVar4 = pSVar4 + 1;
    } while (i != 0x100);
    bVar1 = false;
LAB_0028edcc:
    if (!bVar1) {
      this->m_ready_for_preferred[0] = true;
    }
  }
  return;
}

// 0x28ee90 SpoolableResourceManager::ProcessDelayedReleases
void SpoolableResourceManager::ProcessDelayedReleases() {
	SRM_ReleaseInfo *array = SRM_DelayedArray(this);
	SRM_ReleaseInfo *pending_releases[64];
	uint32_t pending_releases_size = 0;
	SRM_ReleaseInfo *delayed = array;
	if (delayed != array + (int32_t)m_delayed_releases.m_size) {
		for (;;) {
			SpooledEntryID entryID = delayed->entryID;
			SpooledPackageType package = delayed->package;
			bool has_position = delayed->has_position;
			bool requiredSwapInProgress = m_spoolManager.m_pPointer->IsNominatedRequiredSwap(package, entryID);
			bool spoolLoaderReleaseInProgress = m_spoolLoaders[package].IsEntityPendingRelease(entryID);
			bool is_loading = m_spoolLoaders[package].IsEntityLoading(entryID);
			bool being_swapped = false;
			for (int i = 0; i < 0x100; i++) {
				SpoolableEntity *entity = &m_entities[i];
				if (!entity->GetBusyStatus()) {
					continue;
				}
				SpooledEntryID *outgoingEntryID = entity->GetEntryIDBeingSpooledOut();
				if (outgoingEntryID == nullptr || *outgoingEntryID != entryID) {
					continue;
				}
				if (entity->GetSpooledPackageType() == package) {
					being_swapped = true;
					break;
				}
			}
			bool unregistering = m_spoolLoaders[package].IsUnregistering(entryID);
			if (!is_loading && !spoolLoaderReleaseInProgress && !being_swapped && !requiredSwapInProgress) {
				bool remove = true;
				if (unregistering) {
					// already being unregistered: drop the request unless the entity is (re)loaded/scheduled
					bool is_loaded = m_spoolLoaders[package].IsEntityLoaded(entryID);
					bool scheduled = SRM_IsEntityScheduled(this, package, entryID);
					if (is_loaded || scheduled) {
						remove = false;
					} else if (pending_releases_size == 0x40) {
						break;
					}
				} else {
					if (pending_releases_size == 0x40) {
						break;
					}
					this->ReleaseEntityInternal(package, entryID, has_position ? &delayed->position : nullptr, delayed->priority, true);
				}
				if (remove) {
					pending_releases[pending_releases_size] = delayed;
					pending_releases_size = pending_releases_size + 1;
				}
			}
			delayed = delayed + 1;
			if (delayed == array + (int32_t)m_delayed_releases.m_size) {
				break;
			}
			if (pending_releases_size == 0x40) {
				break;
			}
		}
	}
	// std::sort(pending_releases, ..., greater<ReleaseInfo *>()): descending addresses, so the
	// removals below never move an element that is still to be removed. Pointers are distinct,
	// so any correct sort gives the PS2 order.
	for (uint32_t i = 1; i < pending_releases_size; i++) {
		SRM_ReleaseInfo *value = pending_releases[i];
		uint32_t j = i;
		while (j > 0 && pending_releases[j - 1] < value) {
			pending_releases[j] = pending_releases[j - 1];
			j--;
		}
		pending_releases[j] = value;
	}
	for (uint32_t i = 0; i < pending_releases_size; i++) {
		SRM_ReleaseInfo *remove = pending_releases[i];
		uint32_t size = (uint32_t)m_delayed_releases.m_size;
		if (remove != array + (int32_t)size) {
			// inlined fixed_vector::erase: move the tail down by one element
			int index = (int)(remove - array);
			int count = (int)size - index - 1;
			SRM_ReleaseInfo *to = remove;
			SRM_ReleaseInfo *from = remove + 1;
			while (count != 0) {
				__builtin_memcpy(to, from, sizeof(SRM_ReleaseInfo));
				to++;
				from++;
				count--;
			}
		}
		m_delayed_releases.m_size = (uint32_t)m_delayed_releases.m_size - 1;
	}
}

// 0x28f250 SpoolableResourceManager::IsScheduledAtPosition
bool SpoolableResourceManager::IsScheduledAtPosition(SpooledPackageType package, SpooledEntryID entryID, struct MAv2 *position, ESpoolPriority priority) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t i;
	// SpooledPackageType otherPackageType;
	// ESpoolPriority otherPriority;
	// struct MAv2 *entityPosition;
  bool bVar1;
  SpooledEntryID entryID2;
  SpooledPackageType spooledPackageType;
  ESpoolPriority priority2;
  MAv2 *entityPosition;
  SpoolableEntity *this_00;
  int i;
  
  this_00 = this->m_entities;
  i = 0;
  do {
    bVar1 = this_00->GetBusyStatus();
    if (bVar1) {
      entryID2 = this_00->GetEntryID();
      spooledPackageType = this_00->GetSpooledPackageType();
      priority2 = this_00->GetPriority();
      if ((((long)entryID2 == (ulong)(ushort)entryID) && (spooledPackageType == package)) && (priority2 == priority)) {
        if (position == nullptr) {
          entityPosition = this_00->GetPosition();
          if (entityPosition == nullptr) {
            return true;
          }
        }
        else {
          entityPosition = this_00->GetPosition();
          if (entityPosition != nullptr) {
            bVar1 = false;
            if (((position->m_Vector).v[0] == (entityPosition->m_Vector).v[0]) && ((position->m_Vector).v[1] == (entityPosition->m_Vector).v[1])) {
              bVar1 = true;
            }
            if (bVar1) {
              return true;
            }
          }
        }
      }
    }
    i = i + 1;
    this_00 = this_00 + 1;
    if (i == 0x100) {
      return false;
    }
  } while( true );
}

// 0x28f4c8 SpoolableResourceManager::Release
void SpoolableResourceManager::Release() {
                    /* end of inlined section */
  this->m_state = State_ShuttingDown;
  ((SpoolManager *)((this->m_spoolManager).m_pPointer))->DiscardAllBuffers();
  return;
}

// 0x28f500 SpoolableResourceManager::GetStatus
SpoolStatus SpoolableResourceManager::GetStatus() {
  SRM_State state;
  char cVar2;
  
  state = this->m_state;
  if (state == State_InProcessOfPackagesLoading) {
    return SpoolStatus_RequiredDataNotPresent;
  }
  if (((0 < (int)state) && ((int)state < 5)) && (2 < (int)state)) {
    return SpoolStatus_ShuttingDown;
  }
  if (this->m_spool_schedule_status == SpoolStatus_Idle) {
    if (this->m_preferred_populated[0] == false) {
      if (this->m_num_priorities[0] == '\0') {
        cVar2 = this->m_preferred_populated[1];
      }
      else {
        if (this->m_preferred_populate_delay[0] == true) {
          return SpoolStatus_RequiredDataNotPresent;
        }
        cVar2 = this->m_preferred_populated[1];
      }
    }
    else {
      cVar2 = this->m_preferred_populated[1];
    }
    if (((cVar2 == '\0') && (this->m_num_priorities[1] != '\0')) && (this->m_preferred_populate_delay[1] == true)) {
      return SpoolStatus_RequiredDataNotPresent;
    }
  }
  return this->m_spool_schedule_status;
}

// 0x28f5b0 SpoolableResourceManager::RegisterData
void SpoolableResourceManager::RegisterData(struct CFileChunker *pFileChunker, uint32 nChunk) {
	// locals in the PS2 build (incl. inlined callees):
	// uint8_t *data;
  MMRD_Header *pMVar1;
  
  pMVar1 = (MMRD_Header *)(((CFileChunker *)(pFileChunker))->CFileChunker::GetChunkData(nChunk));
  this->m_mission_entries = (MMRD_Entry *)(pMVar1 + 1);
  this->m_mission_header = pMVar1;
  return;
}

// 0x28f5f0 SpoolableResourceManager::UnRegisterData
void SpoolableResourceManager::UnRegisterData() {
  return;
}

// 0x28f5f8 SpoolableResourceManager::InitialiseSpooledPackage
void SpoolableResourceManager::InitialiseSpooledPackage(SpooledPackageType package, char *filename) {
  ((SpoolLoader *)(this->m_spoolLoaders + package))->Initialise(filename, package);
  return;
}

// 0x28f630 SpoolableResourceManager::SetChunkDataCoordinator
void SpoolableResourceManager::SetChunkDataCoordinator(SpooledPackageType package, struct CAutoPtr_IChunkDataCoordinator_int_ coordinator) {
  ((SpoolLoader *)(this->m_spoolLoaders + package))->SetChunkDataCoordinator(coordinator);
  return;
}

// 0x28f660 SpoolableResourceManager::RequestEntity
void SpoolableResourceManager::RequestEntity(SpooledPackageType package, SpooledEntryID entryID, struct MAv2 *position, ESpoolPriority priority) {
  this->RequestEntityInternal(package, entryID, position, priority, false);
  return;
}

// 0x28f680 SpoolableResourceManager::AreAnyRequestsInProgress
bool SpoolableResourceManager::AreAnyRequestsInProgress(SpooledPackageType package, ESpoolPriority priority) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t i;
  bool bVar1;
  SpooledPackageType SVar2;
  ESpoolPriority EVar3;
  SpoolableEntity *this_00;
  int i;
  
                    /* end of inlined section */
  this_00 = this->m_entities;
  i = 0;
  while (((bVar1 = this_00->GetBusyStatus(), !bVar1 || (SVar2 = this_00->GetSpooledPackageType(), SVar2 != package)) || (EVar3 = this_00->GetPriority(), EVar3 != priority))) {
    i = i + 1;
    this_00 = this_00 + 1;
    if (i == 0x100) {
      return false;
    }
  }
  return true;
}

// 0x28f720 SpoolableResourceManager::IsAScheduledRequest
bool SpoolableResourceManager::IsAScheduledRequest(SpooledPackageType package, SpooledEntryID entryID) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t i;
  bool bVar1;
  SpooledEntryID SVar2;
  SpooledPackageType SVar3;
  SpoolableEntity *this_00;
  int i;
  
  this_00 = this->m_entities;
  i = 0;
  while (((bVar1 = this_00->GetBusyStatus(), !bVar1 || (SVar3 = this_00->GetSpooledPackageType(), SVar3 != package)) || (SVar2 = this_00->GetEntryID(), (long)SVar2 != (ulong)(ushort)entryID))) {
    i = i + 1;
    this_00 = this_00 + 1;
    if (i == 0x100) {
      return false;
    }
  }
  return true;
}

// 0x28f7c0 SpoolableResourceManager::GetMissionRequiredRadius
float SpoolableResourceManager::GetMissionRequiredRadius(SpooledEntryID entryID) {
  float missionRequirementsTTL;
  
  missionRequirementsTTL = this->GetMissionRequirementsTTL(entryID);
  return missionRequirementsTTL * 63.0f + 210.0f;
}

// 0x28f808 SpoolableResourceManager::ResetPreferredCycleInternal
void SpoolableResourceManager::ResetPreferredCycleInternal(SpooledPackageType package) {
  if (package == SpooledPackageType_Vehicles) {
    this->m_ready_for_preferred[1] = false;
    this->m_canceled_preferred[1] = true;
  }
  else if (package == SpooledPackageType_CharacterSkins) {
    this->m_ready_for_preferred[0] = false;
    this->m_canceled_preferred[0] = true;
    return;
  }
  return;
}

// 0x28f838 SpoolableResourceManager::ReleaseEntity
void SpoolableResourceManager::ReleaseEntity(SpooledPackageType package, SpooledEntryID entryID, struct MAv2 *position, ESpoolPriority priority) {
                    /* end of inlined section */
  this->ReleaseEntityInternal(package, entryID, position, priority, false);
  return;
}

// 0x28f858 SpoolableResourceManager::SetEntityPriority
void SpoolableResourceManager::SetEntityPriority(SpooledPackageType package, SpooledEntryID entryID, ESpoolPriority priority) {
	// locals in the PS2 build (incl. inlined callees):
	// SpooledPackageType package;
	// SpooledEntryID entryID;
  if (priority == ESpoolPriority_Required) {
    this->RequestEntityInternal(package, entryID, (MAv2 *)0x0, ESpoolPriority_Required, false);
  }
  else {
    this->ReleaseEntityInternal(package, entryID, (MAv2 *)0x0, ESpoolPriority_Required, false);
  }
  return;
}

// 0x28f8a0 SpoolableResourceManager::IsEntityLoaded
bool SpoolableResourceManager::IsEntityLoaded(SpooledPackageType package, SpooledEntryID entryID) {
	// locals in the PS2 build (incl. inlined callees):
	// bool is_loaded;
  bool isEntityLoaded;
  bool this2;
  bool this3;
  
  isEntityLoaded = ((SpoolLoader *)(this->m_spoolLoaders + package))->IsEntityLoaded(entryID);
  this2 = isEntityLoaded;
  if (isEntityLoaded) {
    this2 = ((SpoolLoader *)(this->m_spoolLoaders + package))->IsSlotUnregistering(entryID);
    if (this2) {
      this2 = false;
    }
    else {
      this3 = ((SpoolManager *)((this->m_spoolManager).m_pPointer))->IsNominatedRequiredSwap(package, entryID);
      this2 = false;
      if (!this3) {
        this2 = isEntityLoaded;
      }
    }
  }
  return this2;
}

// 0x28f958 SpoolableResourceManager::IsEntityUnLoading
bool SpoolableResourceManager::IsEntityUnLoading(SpooledPackageType package, SpooledEntryID entryID) {
  bool isSlotUnregistering;
  
  isSlotUnregistering = ((SpoolLoader *)(this->m_spoolLoaders + package))->IsSlotUnregistering(entryID);
  return isSlotUnregistering;
}

// 0x28f988 SpoolableResourceManager::IsEntityLoading
bool SpoolableResourceManager::IsEntityLoading(SpooledPackageType package, SpooledEntryID entryID) {
  bool isEntityLoading;
  
  isEntityLoading = ((SpoolLoader *)(this->m_spoolLoaders + package))->IsEntityLoading(entryID);
  return isEntityLoading;
}

// 0x28f9b8 SpoolableResourceManager::IsPackageReadyForRequests
bool SpoolableResourceManager::IsPackageReadyForRequests(SpooledPackageType package) {
  bool isReadyForRequests;
  
  isReadyForRequests = ((SpoolLoader *)(this->m_spoolLoaders + package))->IsReadyForRequests();
  return isReadyForRequests;
}

// 0x28f9e0 SpoolableResourceManager::GetEntityPosition
bool SpoolableResourceManager::GetEntityPosition(SpooledPackageType package, SpooledEntryID entryID, struct MAv2 &position) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t i;
	// SpooledPackageType otherPackage;
	// struct MAv2 *pos;
  bool busyStatus;
  SpooledEntryID entryID2;
  SpooledPackageType spooledPackageType;
  MAv2 *pos;
  SpoolableEntity *this_00;
  int i;
  
  this_00 = this->m_entities;
  i = 0;
  do {
    busyStatus = this_00->GetBusyStatus();
    if (busyStatus) {
      spooledPackageType = this_00->GetSpooledPackageType();
      entryID2 = this_00->GetEntryID();
      if (((spooledPackageType == package) && ((long)entryID2 == (ulong)(ushort)entryID)) && (pos = this_00->GetPosition(), pos != nullptr)) {
        position = *pos;
        return true;
      }
    }
    i = i + 1;
    this_00 = this_00 + 1;
    if (i == 0x100) {
      return false;
    }
  } while( true );
}

// 0x28fab0 SpoolableResourceManager::GetPreferredEntities
SpooledEntryID *SpoolableResourceManager::GetPreferredEntities(SpooledPackageType package, uint8_t &numEntries) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
  numEntries = this->m_num_priorities[package == SpooledPackageType_Vehicles];
  return this->m_preferred[package == SpooledPackageType_Vehicles];
}

// 0x28fad8 SpoolableResourceManager::GetPreferredDensities
uint8_t *SpoolableResourceManager::GetPreferredDensities(SpooledPackageType package) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
  return this->m_preferred_priorities[package == SpooledPackageType_Vehicles];
}

// 0x28faf0 SpoolableResourceManager::NewPreferedEntities
void SpoolableResourceManager::NewPreferedEntities(SpooledPackageType package, SpooledEntryID *entryIDs, uint8_t *densityPerCents, uint8_t numEntries) {
	// locals in the PS2 build (incl. inlined callees):
	// uint8_t index;
	// uint8_t i;
  bool bVar1;
  unsigned char *puVar2;
  unsigned char *puVar3;
  uint uVar4;
  
  bVar1 = package == SpooledPackageType_Vehicles;
  uVar4 = 0;
  if (numEntries != 0) {
    do {
      ((SpoolLoader *)(this->m_spoolLoaders + package))->IsValidEntryID(entryIDs[uVar4]);
      this->m_preferred[bVar1][uVar4] = entryIDs[uVar4];
      puVar3 = densityPerCents + uVar4;
      puVar2 = this->m_preferred_priorities[bVar1] + uVar4;
      uVar4 = uVar4 + 1 & 0xff;
      *puVar2 = *puVar3;
    } while (uVar4 != numEntries);
  }
  this->m_num_priorities[bVar1] = numEntries;
  return;
}

// 0x28fc08 SpoolableResourceManager::GetNumSlots
size_t SpoolableResourceManager::GetNumSlots(SpooledPackageType package, size_t slotType) {
  size_t sVar1;
  
  if (this->m_state == State_ReadyForSpoolRequests) {
    sVar1 = ((SpoolLoader *)(this->m_spoolLoaders + package))->GetNumSlots(slotType);
  }
  else {
    sVar1 = 0;
  }
  return sVar1;
}

// 0x28fc58 SpoolableResourceManager::GetNumAvailableSlots
size_t SpoolableResourceManager::GetNumAvailableSlots(SpooledPackageType package, size_t slotType) {
  size_t sVar1;
  
  if (this->m_state == State_ReadyForSpoolRequests) {
    sVar1 = ((SpoolLoader *)(this->m_spoolLoaders + package))->GetNumAvailableSlots(slotType);
  }
  else {
    sVar1 = 0;
  }
  return sVar1;
}

// 0x28fca8 SpoolableResourceManager::IsEntityPresent
bool SpoolableResourceManager::IsEntityPresent(SpooledPackageType package, SpooledEntryID entryID) {
  bool isValidEntryID;
  
  isValidEntryID = ((SpoolLoader *)(this->m_spoolLoaders + package))->IsValidEntryID(entryID);
  return isValidEntryID;
}

// 0x28fcd8 SpoolableResourceManager::IsBeingSwapped
bool SpoolableResourceManager::IsBeingSwapped(SpooledPackageType package, SpooledEntryID entryID) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t i;
	// SpooledEntryID *outgoingEntryID;
  bool bVar1;
  SpooledEntryID *outgoingEntryID;
  SpooledPackageType SVar3;
  SpoolableEntity *this_00;
  int i;
  
  this_00 = this->m_entities;
  i = 0;
  while ((((bVar1 = this_00->GetBusyStatus(), !bVar1 || (outgoingEntryID = this_00->GetEntryIDBeingSpooledOut(), outgoingEntryID == nullptr)) || (*outgoingEntryID != entryID)) || (SVar3 = this_00->GetSpooledPackageType(), SVar3 != package))) {
    i = i + 1;
    this_00 = this_00 + 1;
    if (i == 0x100) {
      return false;
    }
  }
  return true;
}

