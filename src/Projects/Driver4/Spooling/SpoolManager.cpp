// STATUS: PORTED (2026-12-11: find/count called out of line as the PS2; RESULT OK)
// bucket: broken   PS2 file: Projects/Driver4/Spooling/SpoolManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Spooling/SpoolManager.cpp
#include "dpl.h"
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// PS2 end pointer = begin + 4 * size computed in 32 bits: the same element offset, wrapped like the PS2.
static int se_idx(size_t size) {
	return (int)((uint32_t)size << 2) >> 2;
}

// std::__lower_bound<SpoolableEntity**, SpoolableEntity*, bool(*)(SpoolableEntity*, SpoolableEntity*), int>
// (0x3c22c0) with sort_by_SE_TTN: not declared in dpl.h, reproduced here (same comparator calls, same order).
static SpoolableEntity **se_lower_bound(SpoolableEntity **first, SpoolableEntity **last, SpoolableEntity *const &val) {
	int len = (int)(last - first);
	while (0 < len) {
		int half = len >> 1;
		SpoolableEntity **middle = first + half;
		if (sort_by_SE_TTN(*middle, val)) {
			first = middle + 1;
			len = len - half - 1;
		} else {
			len = half;
		}
	}
	return first;
}

// std::find<SpoolableEntity**, SpoolableEntity*> (0x3c2358)
static SpoolableEntity **se_find(SpoolableEntity **first, SpoolableEntity **last, SpoolableEntity *&val) {
	// the PS2 calls the out-of-line std::find instance (0x3c2358); iterator tag passed as 0
	return find_SpoolableEntity_____SpoolableEntity___(first, last, val, (random_access_iterator_tag)0);
}

// std::count<SpoolableEntity**, SpoolableEntity*>: the PS2 calls the out-of-line instance (0x3c24e0)
static int se_count(SpoolableEntity **first, SpoolableEntity **last, SpoolableEntity *&val) {
	return (int)count_SpoolableEntity_____SpoolableEntity___(first, last, val);
}

// Inlined fixed_vector::erase(it): shift the tail down by one, then --size.
static void se_erase(SpoolableEntity **it, SpoolableEntity **end, size_t &size) {
	for (SpoolableEntity **p = it; p + 1 < end; ++p) {
		p[0] = p[1];
	}
	size = size - 1;
}

// SGI STL heap helpers used by __partial_sort (depth-limit fallback of __introsort_loop).
static void se_push_heap(SpoolableEntity **first, int holeIndex, int topIndex, SpoolableEntity *value) {
	int parent = (holeIndex - 1) / 2;
	while (holeIndex > topIndex && sort_by_SE_TTN(first[parent], value)) {
		first[holeIndex] = first[parent];
		holeIndex = parent;
		parent = (holeIndex - 1) / 2;
	}
	first[holeIndex] = value;
}

static void se_adjust_heap(SpoolableEntity **first, int holeIndex, int len, SpoolableEntity *value) {
	int topIndex = holeIndex;
	int secondChild = 2 * holeIndex + 2;
	while (secondChild < len) {
		if (sort_by_SE_TTN(first[secondChild], first[secondChild - 1])) {
			secondChild--;
		}
		first[holeIndex] = first[secondChild];
		holeIndex = secondChild;
		secondChild = 2 * (secondChild + 1);
	}
	if (secondChild == len) {
		first[holeIndex] = first[secondChild - 1];
		holeIndex = secondChild - 1;
	}
	se_push_heap(first, holeIndex, topIndex, value);
}

// std::__partial_sort(first, last, last, comp) (0x3c1690): make_heap + sort_heap.
static void se_partial_sort(SpoolableEntity **first, SpoolableEntity **last) {
	int len = (int)(last - first);
	if (len >= 2) {
		int parent = (len - 2) / 2;
		while (true) {
			se_adjust_heap(first, parent, len, first[parent]);
			if (parent == 0) {
				break;
			}
			parent--;
		}
	}
	while (last - first > 1) {
		--last;
		SpoolableEntity *value = *last;
		*last = *first;
		se_adjust_heap(first, 0, (int)(last - first), value);
	}
}

// std::__introsort_loop<SpoolableEntity**, ..., sort_by_SE_TTN> (0x3c1888).
static void se_introsort_loop(SpoolableEntity **first, SpoolableEntity **last, int depth_limit) {
	while (last - first > 16) {
		if (depth_limit == 0) {
			se_partial_sort(first, last);
			return;
		}
		depth_limit--;
		SpoolableEntity **mid = first + (last - first) / 2;
		SpoolableEntity *a = *first;
		SpoolableEntity *b = *mid;
		SpoolableEntity *c = last[-1];
		SpoolableEntity *pivot;
		if (sort_by_SE_TTN(a, b)) {
			if (sort_by_SE_TTN(b, c)) {
				pivot = b;
			} else if (sort_by_SE_TTN(a, c)) {
				pivot = c;
			} else {
				pivot = a;
			}
		} else if (sort_by_SE_TTN(a, c)) {
			pivot = a;
		} else if (sort_by_SE_TTN(b, c)) {
			pivot = c;
		} else {
			pivot = b;
		}
		SpoolableEntity **lo = first;
		SpoolableEntity **hi = last;
		while (true) {
			while (sort_by_SE_TTN(*lo, pivot)) {
				++lo;
			}
			--hi;
			while (sort_by_SE_TTN(pivot, *hi)) {
				--hi;
			}
			if (!(lo < hi)) {
				break;
			}
			SpoolableEntity *tmp = *lo;
			*lo = *hi;
			*hi = tmp;
			++lo;
		}
		se_introsort_loop(lo, last, depth_limit);
		last = lo;
	}
}

static void se_unguarded_linear_insert(SpoolableEntity **last, SpoolableEntity *val) {
	SpoolableEntity **next = last - 1;
	while (sort_by_SE_TTN(val, *next)) {
		*last = *next;
		last = next;
		--next;
	}
	*last = val;
}

static void se_insertion_sort(SpoolableEntity **first, SpoolableEntity **last) {
	if (first == last) {
		return;
	}
	for (SpoolableEntity **i = first + 1; i != last; ++i) {
		SpoolableEntity *val = *i;
		if (sort_by_SE_TTN(val, *first)) {
			memmove(first + 1, first, (size_t)(i - first) * sizeof(SpoolableEntity *));
			*first = val;
		} else {
			se_unguarded_linear_insert(i, val);
		}
	}
}

// std::__final_insertion_sort<SpoolableEntity**, sort_by_SE_TTN> (0x3c1a58).
static void se_final_insertion_sort(SpoolableEntity **first, SpoolableEntity **last) {
	if (last - first > 16) {
		se_insertion_sort(first, first + 16);
		for (SpoolableEntity **i = first + 16; i != last; ++i) {
			se_unguarded_linear_insert(i, *i);
		}
	} else {
		se_insertion_sort(first, last);
	}
}

// 0x292d10 SpoolManager::SpoolManager
SpoolManager::SpoolManager() {
	// The SpoolableEntity members (m_regionSEmap, m_permanentRegionSE, m_superRegionSE, m_interiorExtSE,
	// m_interiorIntSE) are default-constructed by C++ in declaration order, as the PS2 loops do.
	(this->m_scheduled).m_size = 0;
	(this->m_scheduled_preferred).m_size = 0;
	(this->m_resident).m_size = 0;
	for (int i = 0; i < 6; i++) {
		fixed_list_pair_const_short_unsigned_int_short_unsigned_int__10_ri__fuz_container_failure_policy_ &list = this->m_resident_nominations[i].m_list;
		list.m_allocator.m_next_free = (fixed_list_node_pointers *)&list.m_allocator.m_array[0];
		list.m_allocator.m_num_freed = 0;
		list.m_allocator.m_size = 0;
		list.m_end.next = &list.m_end;
		list.m_end.prev = &list.m_end;
	}
	(this->m_city_schedule).m_size = 0;
	this->m_newSpoolingEntity = nullptr;
	(this->m_spoolCentreList).m_length = 0;
	this->m_primarySpoolCentrePtr = nullptr;
	this->m_state = SpoolState_Uninitialised;
	this->m_bShuttingDown = false;
	this->m_pCityBufferForRequestedLoad = nullptr;
	this->m_pCityThingToLoadNext = nullptr;
	this->m_pSuperRegionIndexData = nullptr;
	this->m_bInteriorInnerPresent = false;
	this->m_bInteriorOuterPresent = false;
	this->m_eCurrentInterior = EInterior_None;
	(this->m_mapCorner).m_Vector.v[1] = 0.0f;
	(this->m_mapCorner).m_Vector.v[0] = 0.0f;
	this->m_residentAreaAutoPtr = nullptr;
	this->m_spoolAllocationModule = SpoolAllocationModule_None;
	this->m_heapBufferBase = nullptr;
	this->m_heapSuperRegionStatus = SRLock_Uninitialised;
	this->m_heapAllocCount = -1;
	this->m_nCurrentInteriorIndex = -1;
	this->m_heapSuperRegion = -1;
	this->m_permanentRegionSE.SetPermenantRegion(1);
}

// 0x292f40 SpoolManager::Initialise
void SpoolManager::Initialise(char *city_filename) {
	this->m_state = SpoolState_Idle;
	CitySpoolLoader *loader = (CitySpoolLoader *)hamster__CreateObject(ESingletonType_CitySpoolLoader);
	_7hamster_g_aSingletons[ESingletonType_CitySpoolLoader] = loader;
	(this->m_citySpoolLoader).m_pPointer = loader;
	loader->Initialise(city_filename, &this->m_pSuperRegionIndexData);
	this->m_permanentRegionSE.SetCityEntityType(CityEntityType_PermanentRegion);
	for (uint32 i = 0; i != this->m_pSuperRegionIndexData->nNumSuperRegions; i++) {
		this->m_superRegionSE[i].SetCityEntityType(CityEntityType_SuperRegion);
	}
	for (int x = 0; x != 15; x++) {
		for (int y = 0; y != 15; y++) {
			this->m_regionSEmap[x][y].SetCityEntityType(CityEntityType_Region);
		}
	}
	for (int i = 0; i != 16; i++) {
		this->m_interiorExtSE[i].SetCityEntityType(CityEntityType_ExternalInterior);
	}
	for (int i = 0; i != 16; i++) {
		this->m_interiorIntSE[i].SetCityEntityType(CityEntityType_InternalInterior);
		this->m_interiorIntSE[i].SetPermenantRegion(2);
	}
	uint permanentRegionSize = (this->m_citySpoolLoader).m_pPointer->GetGlobalRegionSize();
	uint superRegionSize = (this->m_citySpoolLoader).m_pPointer->GetSuperRegionSize();
	uint regionSize = (this->m_citySpoolLoader).m_pPointer->GetRegionSize();
	uint extInteriorSize = (this->m_citySpoolLoader).m_pPointer->GetExternalRoomSize();
	this->m_nPermanentRegionBufferSize = permanentRegionSize;
	this->m_nSuperRegionBufferSize = superRegionSize;
	this->m_nRegionBufferSize = regionSize;
	this->m_nExtInteriorBufferSize = extInteriorSize;
	memorylogging_opentag((char *)"Spool Buffer: Permanent Region");
	this->m_PermanentRegionBuffer.Initialise(ESpoolType_SuperRegion, (int)this->m_nPermanentRegionBufferSize);
	memorylogging_closetag();
	memorylogging_opentag((char *)"Spool Buffer: External Interior");
	this->m_InteriorBuffer.Initialise(ESpoolType_Interior, (int)this->m_nExtInteriorBufferSize);
	memorylogging_closetag();
	memorylogging_opentag((char *)"Spool Buffer: SuperRegion");
	for (uint i = 0; i < 3; i++) {
		this->m_SRBuffers[i].Initialise(ESpoolType_SuperRegion, (int)this->m_nSuperRegionBufferSize);
	}
	memorylogging_closetag();
	memorylogging_opentag((char *)"Spool Buffer: Region");
	for (uint i = 0; i < 6; i++) {
		this->m_RegionBuffers[i].Initialise(ESpoolType_Region, (int)this->m_nRegionBufferSize);
	}
	memorylogging_closetag();
	int IndexDataWidth = (int)floorf(sqrtf((float)(int)(this->m_citySpoolLoader).m_pPointer->m_pIndexLookupHeader->nNumRegionsPresent_m) + 0.1f);
	uint8 *pSRMap = dpl_ptr32<uint8>(this->m_pSuperRegionIndexData->_anon12.pRegionData);
	for (uint x = 0; x < 15; x++) {
		uint chunk = x;
		for (uint y = 0; y < 15; y++) {
			if ((int)x < IndexDataWidth && (int)y < IndexDataWidth) {
				this->m_superRegionIndex[x][y] = (signed char)pSRMap[x + y * IndexDataWidth];
				this->m_regionSEmap[x][y].SetChunkID((int)chunk);
				this->m_regionSEmap[x][y].SetBufferSizeRequired((int)this->m_nRegionBufferSize);
			} else {
				this->m_superRegionIndex[x][y] = 0;
			}
			chunk = chunk + IndexDataWidth;
		}
	}
	(this->m_mapCorner).m_Vector.v[0] = (float)(-IndexDataWidth) * 384.0f;
	(this->m_mapCorner).m_Vector.v[1] = (float)IndexDataWidth * 384.0f;
	this->m_superRegionSE[0].SetChunkID(-1);
	for (uint i = 1; i < this->m_pSuperRegionIndexData->nNumSuperRegions; i++) {
		this->m_superRegionSE[i].SetChunkID((int)i);
		this->m_superRegionSE[i].SetBufferSizeRequired((int)this->m_nSuperRegionBufferSize);
	}
	for (uint i = 0; i < 16; i++) {
		this->m_interiorExtSE[i].SetChunkID((int)i);
		this->m_interiorExtSE[i].SetBufferSizeRequired((int)this->m_nExtInteriorBufferSize);
		this->m_interiorIntSE[i].SetChunkID((int)(0x80 + i));
		this->m_interiorIntSE[i].SetBufferSizeRequired((int)this->m_nSuperRegionBufferSize);
		this->m_interiorID[i] = EInterior_None;
	}
	size_t numInteriors = this->GetNumInteriors();
	for (size_t i = 0; i < numInteriors; i++) {
		float *map = this->GetInteriorMap((int)i);
		if (12000.0f <= map[0] || map[0] <= -12000.0f) {
			map[2] = 40.0f;
			map[1] = -12000.0f;
			map[0] = -12000.0f;
		}
	}
	this->m_permanentRegionSE.SetChunkID(0);
	this->m_permanentRegionSE.SetBufferSizeRequired((int)this->m_nPermanentRegionBufferSize);
	this->m_residentAreaAutoPtr = residentAreaNew();
	this->m_nCurrentInteriorIndex = -1;
	this->m_eCurrentInterior = EInterior_None;
}

// 0x293490 SpoolManager::~SpoolManager
SpoolManager::~SpoolManager() {
	residentAreaDelete(this->m_residentAreaAutoPtr);
	// The PS2 then runs the inlined fixed_map destructors of m_resident_nominations[5..0]: they only walk
	// each node list (no writes, no calls), so nothing observable remains.
}

// 0x293548 SpoolManager::Step
SpoolStatus SpoolManager::Step(float step_gap, bool full_step) {
	if (*(unsigned char *)&this->m_bShuttingDown != 0) {
		return this->ShutdownStatus();
	}
	if ((int)this->m_state < 4 && 0 < (int)this->m_state) {
		this->m_current_load_time = this->m_current_load_time + 0.008333334f;
	}
	this->ManageInProgressLoad();
	if (!full_step) {
		return SpoolStatus_Idle;
	}
	this->BuildCitySchedule();
	fuz__fixed_vector_SpoolableEntity____352__ri__fuz_container_failure_policy_ combined_schedule;
	combined_schedule.m_size = 0;
	if (this->m_primarySpoolCentrePtr != nullptr) {
		this->CalcScheduledEntityTTNs();
	}
	{
		SpoolableEntity **first = (this->m_scheduled).m_array;
		SpoolableEntity **last = first + (this->m_scheduled).m_size;
		if (first != last) {
			int k = 0;
			for (int n = (int)(last - first); n != 1; n = n >> 1) {
				k++;
			}
			se_introsort_loop(first, last, k * 2);
			se_final_insertion_sort(first, last);
		}
	}
	this->InsertEntitiesIntoCombined(combined_schedule);
	size_t combined_schedule_size = combined_schedule.m_size;
	this->m_rule_n_index = -1;
	float preferred_load_available_time = 100.0f;
	this->m_rule_n_activated = false;
	float time_available = step_gap;
	float cumulativeLoadTime = step_gap;
	if (1 < combined_schedule_size) {
		for (size_t i = 0; i != combined_schedule_size; i++) {
			cumulativeLoadTime = cumulativeLoadTime + combined_schedule.m_array[i]->TTL();
			float ttn = combined_schedule.m_array[i]->TTN();
			if (ttn < cumulativeLoadTime) {
				this->m_rule_n_activated = true;
				time_available = cumulativeLoadTime;
				this->m_rule_n_index = (int)i;
			}
			if (*(unsigned char *)&this->m_rule_n_activated == 0 && this->m_state == SpoolState_Idle) {
				float diff = ttn - cumulativeLoadTime;
				if (diff < preferred_load_available_time) {
					preferred_load_available_time = diff;
				}
			}
		}
		if (*(unsigned char *)&this->m_rule_n_activated == 1) {
			preferred_load_available_time = 0.0f;
		}
	}
	if ((int)this->m_state < 4 && 0 < (int)this->m_state) {
		time_available = time_available - this->m_current_load_time;
	}
	for (size_t i = 0; i != combined_schedule_size; i++) {
		SpoolableEntity *e = combined_schedule.m_array[i];
		bool count_ttl;
		if (e->IsCitySpool()) {
			if ((int)i <= this->m_rule_n_index && this->m_state == SpoolState_Idle) {
				this->TryStartCityLoad(combined_schedule.m_array[i]);
			}
			count_ttl = true;
		} else {
			float adjusted_ttl = time_available;
			if (!(0.0f < time_available)) {
				adjusted_ttl = combined_schedule.m_array[i]->TTL();
			}
			float ttn = combined_schedule.m_array[i]->TTN();
			TTNZone zone = TTNZone_LoadNow;
			if (!(ttn <= adjusted_ttl)) {
				float courtesy = combined_schedule.m_array[i]->GetCourtesyZone();
				zone = TTNZone_NotNeeded;
				if (ttn < adjusted_ttl + courtesy) {
					zone = TTNZone_CourtesyNotification;
				}
			}
			if (combined_schedule.m_array[i] != this->m_newSpoolingEntity) {
				combined_schedule.m_array[i]->Step(zone);
			}
			bool readyToLoad = combined_schedule.m_array[i]->ReadyToLoad();
			if (readyToLoad == true && this->m_state == SpoolState_Idle && (int)i <= this->m_rule_n_index) {
				this->StartNewSpoolingLoad(combined_schedule.m_array[i]);
			}
			bool loading = combined_schedule.m_array[i]->IsLoading();
			bool finished = combined_schedule.m_array[i]->IsFinishedLoading();
			count_ttl = readyToLoad || loading || finished;
		}
		if (count_ttl) {
			time_available = time_available - combined_schedule.m_array[i]->TTL();
		}
	}
	if (this->m_state == SpoolState_Idle && combined_schedule_size != 0) {
		if (combined_schedule.m_array[0]->IsCitySpool() == true) {
			this->TryStartCityLoad(combined_schedule.m_array[0]);
		} else if (combined_schedule.m_array[0]->ReadyToLoad() == true) {
			this->StartNewSpoolingLoad(combined_schedule.m_array[0]);
		}
		if (this->m_state == SpoolState_Idle && !(preferred_load_available_time == 0.0f)) {
			float top_ttn = combined_schedule.m_array[0]->TTN();
			float diff = top_ttn - combined_schedule.m_array[0]->TTL();
			if (0.0f < diff) {
				if (diff < preferred_load_available_time) {
					preferred_load_available_time = diff;
				}
			}
		}
	}
	size_t m_scheduled_preferred_size = (this->m_scheduled_preferred).m_size;
	if (m_scheduled_preferred_size != 0) {
		this->PreferredEntitiesStep();
	}
	if (this->CheckRequiredDataNotPresent() == true) {
		return SpoolStatus_RequiredDataNotPresent;
	}
	if (this->m_state != SpoolState_Idle) {
		return SpoolStatus_Idle;
	}
	for (size_t i = 0; i != m_scheduled_preferred_size; i++) {
		if ((this->m_scheduled_preferred).m_array[i]->GetSpooledPackageType() == SpooledPackageType_Audio &&
		    (this->m_scheduled_preferred).m_array[i]->ReadyToLoad() == true) {
			this->StartNewSpoolingLoad((this->m_scheduled_preferred).m_array[i]);
			return SpoolStatus_Idle;
		}
	}
	SpoolableResourceManager *rm = (SpoolableResourceManager *)_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager];
	size_t num_available_vehicle_slots = rm->GetNumAvailableSlots(SpooledPackageType_Vehicles, 0);
	size_t num_available_character_slots = rm->GetNumAvailableSlots(SpooledPackageType_CharacterSkins, 1);
	for (size_t i = 0; i != m_scheduled_preferred_size; i++) {
		SpooledPackageType package = (this->m_scheduled_preferred).m_array[i]->GetSpooledPackageType();
		bool repopulate = false;
		if (package == SpooledPackageType_CharacterSkins) {
			repopulate = !(num_available_character_slots < 2);
		}
		if (package == SpooledPackageType_Vehicles) {
			repopulate = (num_available_vehicle_slots < 2) ? repopulate : true;
		}
		float ttl = (this->m_scheduled_preferred).m_array[i]->TTL();
		if (ttl < preferred_load_available_time || repopulate) {
			if (repopulate && !(this->m_scheduled_preferred).m_array[i]->GetInitialNominate()) {
				(this->m_scheduled_preferred).m_array[i]->Step(TTNZone_LoadNow);
			}
			if ((this->m_scheduled_preferred).m_array[i]->ReadyToLoad() == true) {
				this->StartNewSpoolingLoad((this->m_scheduled_preferred).m_array[i]);
				return SpoolStatus_Idle;
			}
		}
	}
	return SpoolStatus_Idle;
}

// 0x293b18 SpoolManager::UpdateInteriorStatus
void SpoolManager::UpdateInteriorStatus() {
	// locals in the PS2 build (incl. inlined callees):
	// int numInteriors;
	// int interiorIndex;
  EInterior EVar1;
  size_t numInteriors2;
  ESrStatus EVar3;
  SpoolableEntity *this_00;
  SpoolableEntity *this_01;
  int iVar4;
  EInterior *pEVar5;
  float fVar6;
  float fVar7;
  
  iVar4 = 0;
  this->m_bInteriorInnerPresent = false;
  this->m_bInteriorOuterPresent = false;
  this->m_eCurrentInterior = EInterior_None;
  this->m_nCurrentInteriorIndex = -1;
  numInteriors2 = this->GetNumInteriors();
  if (0 < (int)numInteriors2) {
    fVar7 = 0.0f;
    this_01 = this->m_interiorIntSE;
    this_00 = this->m_interiorExtSE;
    pEVar5 = this->m_interiorID;
    do {
      fVar6 = this_00->TTN();
      if ((fVar6 == fVar7) && (EVar3 = this_00->GetStatus(), EVar3 == ESrStatusResident)) {
        this->m_bInteriorOuterPresent = true;
        EVar1 = *pEVar5;
        this->m_nCurrentInteriorIndex = iVar4;
        this->m_eCurrentInterior = EVar1;
        fVar6 = this_01->TTN();
        if ((fVar6 < 0.01f) && (EVar3 = this_01->GetStatus(), EVar3 == ESrStatusResident)) {
          this->m_bInteriorInnerPresent = true;
        }
      }
      iVar4 = iVar4 + 1;
      this_01 = this_01 + 1;
      pEVar5 = pEVar5 + 1;
      this_00 = this_00 + 1;
    } while (iVar4 < (int)numInteriors2);
  }
  return;
}

// 0x293c50 SpoolManager::StartNewSpoolingLoad
void SpoolManager::StartNewSpoolingLoad(struct SpoolableEntity *e) {
	fixed_vector_SpoolableEntity___64_ri__fuz_container_failure_policy_ pending_removals;
	pending_removals.m_size = 0;
	SpooledEntryID entryID = e->GetEntryID();
	bool upgrade_to_required = false;
	SpooledPackageType package = e->GetSpooledPackageType();
	ESpoolPriority priority = e->GetPriority();
	this->m_current_load_time = 0.0f;
	this->m_newSpoolingEntity = e;
	e->StartLoading();
	for (size_t index = 0; index != (this->m_scheduled).m_size; index++) {
		SpoolableEntity *&entity = (this->m_scheduled).m_array[index];
		if (this->m_newSpoolingEntity == entity) {
			continue;
		}
		SpooledEntryID otherID = entity->GetEntryID();
		SpooledPackageType otherPackage = entity->GetSpooledPackageType();
		entity->GetPriority();
		entity->IsLoading();
		if (otherID == entryID && otherPackage == package) {
			if (priority == ESpoolPriority_Preferred) {
				upgrade_to_required = true;
			}
			entity->MakeResident();
			SpoolableEntity **at = se_lower_bound((this->m_resident).m_array, (this->m_resident).m_array + se_idx((this->m_resident).m_size), entity);
			(this->m_resident).insert(at, entity);
			pending_removals.m_array[pending_removals.m_size] = entity;
			pending_removals.m_size = pending_removals.m_size + 1;
		}
	}
	size_t pending_removals_size = pending_removals.m_size;
	for (size_t i = 0; i != pending_removals_size; i++) {
		SpoolableEntity **end = (this->m_scheduled).m_array + se_idx((this->m_scheduled).m_size);
		SpoolableEntity **from = se_find((this->m_scheduled).m_array, end, pending_removals.m_array[i]);
		if (from != end) {
			se_erase(from, end, (this->m_scheduled).m_size);
		}
	}
	if (upgrade_to_required) {
		e->SetPriority(ESpoolPriority_Required);
	}
	fuz__fixed_vector_SpoolableEntity____20__ri__fuz_container_failure_policy_ pending_preferred_removals;
	pending_preferred_removals.m_size = 0;
	for (size_t index = 0; index != (this->m_scheduled_preferred).m_size; index++) {
		SpoolableEntity *&preferred_entity = (this->m_scheduled_preferred).m_array[index];
		if (this->m_newSpoolingEntity == preferred_entity) {
			continue;
		}
		SpooledEntryID otherID = preferred_entity->GetEntryID();
		SpooledPackageType otherPackage = preferred_entity->GetSpooledPackageType();
		preferred_entity->IsLoading();
		if (otherID == entryID && otherPackage == package) {
			preferred_entity->Release(false);
			pending_preferred_removals.m_array[pending_preferred_removals.m_size] = preferred_entity;
			pending_preferred_removals.m_size = pending_preferred_removals.m_size + 1;
		}
	}
	size_t pending_preferred_removals_size = pending_preferred_removals.m_size;
	for (size_t i = 0; i != pending_preferred_removals_size; i++) {
		SpoolableEntity **end = (this->m_scheduled_preferred).m_array + se_idx((this->m_scheduled_preferred).m_size);
		SpoolableEntity **from = se_find((this->m_scheduled_preferred).m_array, end, pending_preferred_removals.m_array[i]);
		if (from != end) {
			se_erase(from, end, (this->m_scheduled_preferred).m_size);
		}
	}
	this->m_state = SpoolState_StandardLoadInProgress;
}

// 0x294018 SpoolManager::ShutdownStatus
SpoolStatus SpoolManager::ShutdownStatus() {
	// locals in the PS2 build (incl. inlined callees):
	// bool bReadyToRelease;
	// size_t i;
	// size_t j;
  bool bVar1;
  bool bVar2;
  SpoolStatus SVar3;
  SpoolManagerBufferHandler *this_00;
  uint uVar4;
  
  this_00 = this->m_SRBuffers;
  bVar1 = true;
  for (uVar4 = 0; uVar4 < this->m_pSuperRegionIndexData->nSuperRegionSlots; uVar4 = uVar4 + 1) {
    bVar2 = this_00->IsFree();
    this_00 = this_00 + 1;
    if (!bVar2) {
      bVar1 = false;
      break;
    }
  }
  uVar4 = 0;
  do {
    if (5 < uVar4) goto LAB_002940a4;
    bVar2 = ((SpoolManagerBufferHandler *)(this->m_RegionBuffers + uVar4))->IsFree();
    uVar4 = uVar4 + 1;
  } while (bVar2);
  bVar1 = false;
LAB_002940a4:
  bVar2 = ((SpoolManagerBufferHandler *)(&this->m_PermanentRegionBuffer))->IsFree();
  if (!bVar2) {
    bVar1 = false;
  }
  bVar2 = ((SpoolManagerBufferHandler *)(&this->m_InteriorBuffer))->IsFree();
  if (!bVar2) {
    bVar1 = false;
  }
  bVar2 = false;
  if (this->m_heapSuperRegionStatus == SRLock_Uninitialised) {
    bVar2 = bVar1;
  }
  if (this->m_heapSuperRegionStatus != SRLock_Unlocked) {
    bVar1 = bVar2;
  }
  SVar3 = SpoolStatus_OKToRelease;
  if (!bVar1) {
    SVar3 = SpoolStatus_ShuttingDown;
  }
  return SVar3;
}

// 0x294100 SpoolManager::ScheduleEntity
void SpoolManager::ScheduleEntity(struct SpoolableEntity *entity) {
	SpoolableEntity *val = entity;
	if (val->GetPriority() == ESpoolPriority_Required) {
		if (val->IsResident()) {
			if ((this->m_resident).m_size == 0x100) {
				return;
			}
			this->CalcTTN(val);
			SpoolableEntity **at = se_lower_bound((this->m_resident).m_array, (this->m_resident).m_array + se_idx((this->m_resident).m_size), val);
			(this->m_resident).insert(at, val);
		} else {
			if ((this->m_scheduled).m_size == 0x100) {
				return;
			}
			this->CalcTTN(val);
			SpoolableEntity **at = se_lower_bound((this->m_scheduled).m_array, (this->m_scheduled).m_array + se_idx((this->m_scheduled).m_size), val);
			(this->m_scheduled).insert(at, val);
		}
	} else if ((this->m_scheduled_preferred).m_size != 0x14) {
		this->CalcTTN(val);
		SpoolableEntity **at = se_lower_bound((this->m_scheduled_preferred).m_array, (this->m_scheduled_preferred).m_array + se_idx((this->m_scheduled_preferred).m_size), val);
		(this->m_scheduled_preferred).insert(at, val);
	}
}

// 0x294238 SpoolManager::UnScheduleEntity
void SpoolManager::UnScheduleEntity(struct SpoolableEntity *entity) {
	SpoolableEntity *val = entity;
	if (val->GetPriority() == ESpoolPriority_Required) {
		if (val->IsResident()) {
			SpoolableEntity **end = (this->m_resident).m_array + se_idx((this->m_resident).m_size);
			SpoolableEntity **from = se_find((this->m_resident).m_array, end, val);
			if (from != end) {
				se_erase(from, end, (this->m_resident).m_size);
			}
		} else {
			int inScheduled = se_count((this->m_scheduled).m_array, (this->m_scheduled).m_array + se_idx((this->m_scheduled).m_size), val);
			int inPreferred = se_count((this->m_scheduled_preferred).m_array, (this->m_scheduled_preferred).m_array + se_idx((this->m_scheduled_preferred).m_size), val);
			if (inScheduled == 1) {
				SpoolableEntity **end = (this->m_scheduled).m_array + se_idx((this->m_scheduled).m_size);
				SpoolableEntity **from = se_find((this->m_scheduled).m_array, end, val);
				if (from != end) {
					se_erase(from, end, (this->m_scheduled).m_size);
				}
			} else if (inPreferred == 1) {
				SpoolableEntity **end = (this->m_scheduled_preferred).m_array + se_idx((this->m_scheduled_preferred).m_size);
				SpoolableEntity **from = se_find((this->m_scheduled_preferred).m_array, end, val);
				if (from != end) {
					se_erase(from, end, (this->m_scheduled_preferred).m_size);
				}
			}
		}
	} else {
		SpoolableEntity **end = (this->m_scheduled_preferred).m_array + se_idx((this->m_scheduled_preferred).m_size);
		SpoolableEntity **from = se_find((this->m_scheduled_preferred).m_array, end, val);
		if (from != end) {
			se_erase(from, end, (this->m_scheduled_preferred).m_size);
		}
	}
}

// 0x294518 SpoolManager::SelectRequiredSwap
SpooledEntryID SpoolManager::SelectRequiredSwap(SpooledPackageType package, SpooledEntryID pendingLoadEntryID, float pendingLoadTTN) {
	SpoolableResourceManager *rm = (SpoolableResourceManager *)_7hamster_g_aSingletons[ESingletonType_SpoolableResourceManager];
	size_t m_resident_size = (this->m_resident).m_size;
	bool found_suitable_required = false;
	float suitable_ttn_difference = 0.0f;
	size_t suitable_required = 0;
	for (size_t i = 0; i != m_resident_size; i++) {
		SpoolableEntity *&entity = (this->m_resident).m_array[i];
		SpooledEntryID otherEntryID = entity->GetEntryID();
		SpooledPackageType otherPackage = entity->GetSpooledPackageType();
		if (otherPackage == package) {
			rm->IsEntityLoaded(package, otherEntryID);
			bool loading = rm->IsEntityLoading(package, otherEntryID);
			bool unloading = rm->IsEntityUnLoading(package, otherEntryID);
			if (loading == true) {
				continue;
			}
			auto er = this->m_resident_nominations[package].equal_range(otherEntryID);
			if (er.first.debug.ptr != er.second.debug.ptr) {
				continue;
			}
			if (unloading == true) {
				continue;
			}
		}
		SpooledPackageType secondPackage = entity->GetSpooledPackageType();
		if (secondPackage != package) {
			continue;
		}
		if (entity->GetPosition() == nullptr) {
			continue;
		}
		float otherTTN = entity->TTN();
		if (otherTTN == 0.0f) {
			continue;
		}
		bool other_occurance = false;
		for (size_t j = 0; j != m_resident_size; j++) {
			if (i == j) {
				continue;
			}
			SpoolableEntity *other = (this->m_resident).m_array[j];
			SpooledEntryID id = other->GetEntryID();
			SpooledPackageType pkg = other->GetSpooledPackageType();
			if (id != otherEntryID || pkg != secondPackage) {
				continue;
			}
			if ((this->m_resident).m_array[j]->GetPosition() == nullptr) {
				other_occurance = true;
				break;
			}
			if ((this->m_resident).m_array[j]->TTN() < otherTTN) {
				other_occurance = true;
				break;
			}
		}
		if (other_occurance) {
			continue;
		}
		float difference = otherTTN - pendingLoadTTN;
		if (!(0.1f < difference)) {
			continue;
		}
		if (!found_suitable_required) {
			suitable_required = i;
			found_suitable_required = true;
			suitable_ttn_difference = difference;
		} else if (suitable_ttn_difference < difference) {
			suitable_ttn_difference = difference;
			suitable_required = i;
		}
	}
	if (!found_suitable_required) {
		return 0xffff;
	}
	SpooledEntryID otherEntryID = (this->m_resident).m_array[suitable_required]->GetEntryID();
	pair_const_short_unsigned_int_short_unsigned_int_ val;
	val.first = otherEntryID;
	val.second = 0;
	this->m_resident_nominations[package].insert(val);
	return otherEntryID;
}

// 0x294828 SpoolManager::SetRequiredNonResident
void SpoolManager::SetRequiredNonResident(SpooledPackageType package, SpooledEntryID pendingReleaseEntryID) {
	fuz__fixed_map_unsigned_short__unsigned_short__10__less_unsigned_short___ri__fuz_container_failure_policy_ &nominations = this->m_resident_nominations[package];
	auto er = nominations.equal_range__c(pendingReleaseEntryID);
	if (er.first.debug.ptr != er.second.debug.ptr) {
		// inlined fixed_map::erase(er.first)
		fixed_list_node_pointers *node = er.first.debug.ptr;
		fixed_list_node_pointers *prev = node->prev;
		fixed_list_node_pointers *next = node->next;
		prev->next = next;
		next->prev = prev;
		node->prev = nominations.m_list.m_allocator.m_next_free;
		nominations.m_list.m_allocator.m_next_free = node;
		nominations.m_list.m_allocator.m_num_freed = nominations.m_list.m_allocator.m_num_freed + 1;
		nominations.m_list.m_allocator.m_size = nominations.m_list.m_allocator.m_size - 1;
	}
	fixed_vector_SpoolableEntity___64_ri__fuz_container_failure_policy_ pending_removals;
	pending_removals.m_size = 0;
	size_t m_resident_size = (this->m_resident).m_size;
	for (size_t i = 0; i != m_resident_size; i++) {
		SpoolableEntity *&entity = (this->m_resident).m_array[i];
		if (entity->GetSpooledPackageType() == package && entity->GetEntryID() == pendingReleaseEntryID) {
			entity->SetNonResident();
			SpoolableEntity **at = se_lower_bound((this->m_scheduled).m_array, (this->m_scheduled).m_array + se_idx((this->m_scheduled).m_size), entity);
			(this->m_scheduled).insert(at, entity);
			pending_removals.m_array[pending_removals.m_size] = entity;
			pending_removals.m_size = pending_removals.m_size + 1;
		}
	}
	size_t pending_removals_size = pending_removals.m_size;
	for (size_t i = 0; i != pending_removals_size; i++) {
		SpoolableEntity **end = (this->m_resident).m_array + se_idx((this->m_resident).m_size);
		SpoolableEntity **from = se_find((this->m_resident).m_array, end, pending_removals.m_array[i]);
		if (from != end) {
			se_erase(from, end, (this->m_resident).m_size);
		}
	}
}

// 0x294a50 SpoolManager::SuperRegionBufferLock
int SpoolManager::SuperRegionBufferLock(SpoolAllocationModule mode) {
	// locals in the PS2 build (incl. inlined callees):
	// int bufferToUse;
	// float leastUrgentTTN;
	// size_t bufferIndex;
	// float ttn;
  bool bVar1;
  void *data;
  int iVar3;
  SpoolManagerBufferHandler *this_00;
  uint uVar4;
  uint uVar5;
  float tTN;
  float fVar7;
  float fVar8;
  
  switch(this->m_heapSuperRegionStatus) {
  case SRLock_Uninitialised:
  case SRLock_Unlocked:
    fVar8 = 0.0f;
    uVar5 = 0xffffffff;
    this->m_spoolAllocationModule = mode;
    fVar7 = 0.0f;
    this_00 = this->m_SRBuffers;
    for (uVar4 = 0; uVar4 < 3; uVar4 = uVar4 + 1) {
      if (this->m_pCityBufferForRequestedLoad == this_00) {
      }
      else {
        bVar1 = this_00->IsFree();
        if (bVar1) {
          uVar5 = uVar4;
          break;
        }
        tTN = this_00->TTN();
        if ((fVar7 < tTN) && (fVar8 < tTN)) {
          fVar8 = tTN;
          uVar5 = uVar4;
        }
      }
      this_00 = this_00 + 1;
    }
    if (uVar5 == 0xffffffff) {
      return 1;
    }
    ((SpoolManagerBufferHandler *)(this->m_SRBuffers + uVar5))->LockBuffer();
    this->m_heapSuperRegion = uVar5;
    bVar1 = ((SpoolManagerBufferHandler *)(this->m_SRBuffers + uVar5))->IsFree();
    iVar3 = this->m_heapSuperRegion;
    if (!bVar1) {
      ((SpoolManagerBufferHandler *)(this->m_SRBuffers + iVar3))->DitchContents();
      this->m_heapSuperRegionStatus = SRLock_PreparingBuffer;
      return 1;
    }
    break;
  case SRLock_PreparingBuffer:
    iVar3 = this->m_heapSuperRegion;
    break;
  default:
    goto switchD_00294a94_caseD_2;
  case SRLock_ShuttingDown:
    return 1;
  }
  bVar1 = ((SpoolManagerBufferHandler *)(this->m_SRBuffers + iVar3))->IsFree();
  iVar3 = 1;
  if (bVar1) {
    data = ((SpoolManagerBufferHandler *)(this->m_SRBuffers + this->m_heapSuperRegion))->GetData();
    this->m_heapBufferBase = data;
    this->m_heapSuperRegionStatus = SRLock_Locked;
    this->m_heapAllocCount = 0;
switchD_00294a94_caseD_2:
    iVar3 = 0;
  }
  return iVar3;
}

// 0x294be0 SpoolManager::GetFreeBuffer
struct SpoolManagerBufferHandler *SpoolManager::GetFreeBuffer(CityEntityType entity, float minTTN, bool bNeedToDoTheInteriorCheck, float &otherBufferTTN) {
	SpoolManagerBufferHandler *result = nullptr;
	SpoolManagerBufferHandler *bufferStart = nullptr;
	int bufferCount = 0;
	// jump table at 0x443470 (entry 0 = 0x294c50 read from the asm note; the others follow the buffer
	// each entity type is sized for in Initialise)
	switch (entity) {
	case CityEntityType_PermanentRegion:
		bufferStart = &this->m_PermanentRegionBuffer;
		bufferCount = 1;
		break;
	case CityEntityType_ExternalInterior:
		bufferStart = &this->m_InteriorBuffer;
		bufferCount = 1;
		break;
	case CityEntityType_SuperRegion:
	case CityEntityType_InternalInterior:
		bufferStart = this->m_SRBuffers;
		bufferCount = 3;
		break;
	case CityEntityType_Region:
		bufferStart = this->m_RegionBuffers;
		bufferCount = 6;
		break;
	default:
		break;
	}
	float leastUrgentTTN = 0.0f;
	bool gotAnInteriorLoadedSoShouldntGrabAnother = false;
	if (bNeedToDoTheInteriorCheck) {
		for (int i = 0; i < bufferCount; i++) {
			SpoolManagerBufferHandler *candidate = bufferStart + i;
			if (!candidate->ContainsAnInteriorInt()) {
				continue;
			}
			gotAnInteriorLoadedSoShouldntGrabAnother = true;
			if (candidate->IsBufferLocked()) {
				continue;
			}
			if (candidate->IsFree()) {
				result = candidate;
				break;
			}
			float ttn = candidate->TTN();
			if (0.0f < ttn && leastUrgentTTN < ttn) {
				result = candidate;
				leastUrgentTTN = ttn;
			}
		}
	}
	if (result == nullptr) {
		if (gotAnInteriorLoadedSoShouldntGrabAnother) {
			return nullptr;
		}
		for (int i = 0; i < bufferCount; i++) {
			SpoolManagerBufferHandler *candidate = bufferStart + i;
			if (candidate->IsBufferLocked()) {
				continue;
			}
			if (candidate->IsFree()) {
				result = candidate;
				break;
			}
			float ttn = candidate->TTN();
			if (0.0f < ttn && leastUrgentTTN < ttn) {
				result = candidate;
				leastUrgentTTN = ttn;
			}
		}
		if (result == nullptr) {
			return nullptr;
		}
	}
	if (!result->IsFree()) {
		float ttn = result->TTN();
		otherBufferTTN = ttn;
		if (ttn <= minTTN) {
			result = nullptr;
		} else {
			result->DitchContents();
		}
	}
	return result;
}

// 0x294e10 SpoolManager::ManageInProgressLoad
void SpoolManager::ManageInProgressLoad() {
	switch (this->m_state) {
	case SpoolState_PendingCityLoad:
		if (this->m_pCityBufferForRequestedLoad->IsFree() != true) {
			return;
		}
		this->m_pCityBufferForRequestedLoad->StartLoading(this->m_pCityThingToLoadNext);
		this->m_state = SpoolState_CityLoadInProgress;
		break;
	case SpoolState_CityLoadInProgress:
		if ((this->m_citySpoolLoader).m_pPointer->AreYouDoneYet() != true) {
			return;
		}
		this->m_pCityThingToLoadNext->SetStatus(ESrStatusResident);
		this->m_pCityBufferForRequestedLoad = nullptr;
		this->m_state = SpoolState_Idle;
		this->m_current_load_time = 0.0f;
		this->m_pCityThingToLoadNext = nullptr;
		break;
	case SpoolState_StandardLoadInProgress: {
		if (!this->m_newSpoolingEntity->GetBusyStatus()) {
			this->m_state = SpoolState_Idle;
			return;
		}
		bool loading = this->m_newSpoolingEntity->IsLoading();
		bool finished = this->m_newSpoolingEntity->IsFinishedLoading();
		if (!loading && !finished) {
			this->m_state = SpoolState_Idle;
			return;
		}
		this->m_newSpoolingEntity->Step(TTNZone_LoadNow);
		if (this->m_newSpoolingEntity->DoneYet() != true) {
			return;
		}
		ESpoolPriority priority = this->m_newSpoolingEntity->GetPriority();
		SpooledEntryID entryID = this->m_newSpoolingEntity->GetEntryID();
		this->m_newSpoolingEntity->GetSpooledPackageType();
		CAutoPtr_SpoolLoader_int_ spoolLoader = this->m_newSpoolingEntity->GetSpoolLoader();
		bool initial_nominate = this->m_newSpoolingEntity->GetInitialNominate();
		this->m_newSpoolingEntity->FinishLoading();
		bool upgraded_preferred = true;
		if (priority == ESpoolPriority_Required) {
			SpoolableEntity **pend = (this->m_scheduled_preferred).m_array + se_idx((this->m_scheduled_preferred).m_size);
			upgraded_preferred = se_find((this->m_scheduled_preferred).m_array, pend, this->m_newSpoolingEntity) != pend;
			if (!upgraded_preferred && (this->m_resident).m_size != 0x100) {
				this->m_newSpoolingEntity->SetResident();
				SpoolableEntity **at = se_lower_bound((this->m_resident).m_array, (this->m_resident).m_array + se_idx((this->m_resident).m_size), this->m_newSpoolingEntity);
				(this->m_resident).insert(at, this->m_newSpoolingEntity);
				SpoolableEntity **end = (this->m_scheduled).m_array + se_idx((this->m_scheduled).m_size);
				SpoolableEntity **from = se_find((this->m_scheduled).m_array, end, this->m_newSpoolingEntity);
				if (from != end) {
					se_erase(from, end, (this->m_scheduled).m_size);
				}
			}
		}
		if (upgraded_preferred) {
			SpoolableEntity **end = (this->m_scheduled_preferred).m_array + se_idx((this->m_scheduled_preferred).m_size);
			SpoolableEntity **from = se_find((this->m_scheduled_preferred).m_array, end, this->m_newSpoolingEntity);
			if (from != end) {
				se_erase(from, end, (this->m_scheduled_preferred).m_size);
				this->m_newSpoolingEntity->Reset();
				if (initial_nominate) {
					spoolLoader.m_pPointer->GetChunkDataCoordinator().m_pPointer->ResetPreferredCycle();
				}
			}
		}
		spoolLoader.m_pPointer->GetChunkDataCoordinator().m_pPointer->RegistrationCompleted(entryID, priority);
		this->m_current_load_time = 0.0f;
		this->m_state = SpoolState_Idle;
		this->m_newSpoolingEntity = nullptr;
		break;
	}
	default:
		break;
	}
}

// 0x295198 SpoolManager::CalcScheduledEntityTTNs
// Inlined CalcTTN-like distance -> time-until-needed (same maths as CalcTTN).
static float calc_entity_ttn(SpoolableEntity *e, const MAv2 &spoolCentre, float maxVelocity, float defaultTTN) {
	float ttn = defaultTTN;
	MAv2 *position = e->GetPosition();
	if (position != nullptr) {
		float dx = spoolCentre.m_Vector.v[0] - (position->m_Vector).v[0];
		float dy = spoolCentre.m_Vector.v[1] - (position->m_Vector).v[1];
		float distanceToCentre = sqrtf(dx * dx + dy * dy) - 210.0f;
		if (0.0f <= distanceToCentre) {
			float t = distanceToCentre / maxVelocity;
			ttn = (0.0f < t) ? t : 0.0f; // max.s 0, t
		}
	}
	if (ttn < 0.0f) {
		ttn = 0.0f;
	}
	return ttn;
}

void SpoolManager::CalcScheduledEntityTTNs() {
	MAv2 spoolCentre = this->m_primarySpoolCentrePtr->GetSpoolCentre();
	float maxVelocity = this->m_primarySpoolCentrePtr->GetMaxVelocity();
	size_t m_scheduled_size = (this->m_scheduled).m_size;
	for (size_t i = 0; i != m_scheduled_size; i++) {
		float ttn = calc_entity_ttn((this->m_scheduled).m_array[i], spoolCentre, maxVelocity, 0.0f);
		(this->m_scheduled).m_array[i]->SetTTN(ttn);
	}
	size_t m_scheduled_preferred_size = (this->m_scheduled_preferred).m_size;
	for (size_t i = 0; i != m_scheduled_preferred_size; i++) {
		float ttn = calc_entity_ttn((this->m_scheduled_preferred).m_array[i], spoolCentre, maxVelocity, 0.5f);
		(this->m_scheduled_preferred).m_array[i]->SetTTN(ttn);
	}
	size_t m_resident_size = (this->m_resident).m_size;
	for (size_t i = 0; i != m_resident_size; i++) {
		float ttn = calc_entity_ttn((this->m_resident).m_array[i], spoolCentre, maxVelocity, 0.0f);
		(this->m_resident).m_array[i]->SetTTN(ttn);
	}
}

// 0x295450 SpoolManager::RemoveSpoolCentre
void SpoolManager::RemoveSpoolCentre(struct SpoolCentre *pSC) {
	size_t m_spoolCentreList_size = (this->m_spoolCentreList).m_length;
	for (size_t i = 0; i < m_spoolCentreList_size; i++) {
		if ((this->m_spoolCentreList).m_contents[i] != pSC) {
			continue;
		}
		// dpl.h types TSpoolableEntityVisitor as void(*)(): the PS2 passes resetTTN (void(SpoolableEntity*, float)).
		pSC->VisitNearbySpoolableEntitiesCalling((TSpoolableEntityVisitor)resetTTN, false);
		(this->m_spoolCentreList).m_length = (this->m_spoolCentreList).m_length - 1;
		(this->m_spoolCentreList).m_contents[i] = nullptr;
		size_t index = (this->m_spoolCentreList).m_length;
		if (index != 0 && i < index) {
			(this->m_spoolCentreList).m_contents[i] = (this->m_spoolCentreList).m_contents[index];
		}
		if (this->m_primarySpoolCentrePtr != pSC) {
			return;
		}
		if ((this->m_spoolCentreList).m_length == 0) {
			this->m_primarySpoolCentrePtr = nullptr;
		} else {
			this->m_primarySpoolCentrePtr = (this->m_spoolCentreList).m_contents[0];
		}
		return;
	}
}

// 0x295530 SpoolManager::InsertEntitiesIntoCombined
static void init_map64(fuz__fixed_map_unsigned_short__unsigned_short__64__less_unsigned_short___ri__fuz_container_failure_policy_ &map) {
	map.m_list.m_allocator.m_num_freed = 0;
	map.m_list.m_allocator.m_size = 0;
	map.m_list.m_allocator.m_next_free = (fixed_list_node_pointers *)&map.m_list.m_allocator.m_array[0];
	map.m_list.m_end.prev = &map.m_list.m_end;
	map.m_list.m_end.next = &map.m_list.m_end;
}

void SpoolManager::InsertEntitiesIntoCombined(struct fuz__fixed_vector_SpoolableEntity____352__ri__fuz_container_failure_policy_ &combined_schedule) {
	size_t super_region_count = 0;
	size_t region_count = 0;
	bool external_interior = false;
	bool internal_interior = false;
	size_t m_city_schedule_size = (this->m_city_schedule).m_size;
	for (size_t i = 0; i != m_city_schedule_size; i++) {
		SpoolableEntity *&e = (this->m_city_schedule).m_array[i];
		CityEntityType entity_type = e->GetCityEntityType();
		bool insert = false;
		switch (entity_type) {
		case CityEntityType_PermanentRegion:
			insert = true;
			break;
		case CityEntityType_SuperRegion:
			if (super_region_count < 3) {
				super_region_count++;
				insert = true;
			}
			break;
		case CityEntityType_Region:
			if (region_count < 5) {
				region_count++;
				insert = true;
			}
			break;
		case CityEntityType_ExternalInterior:
			if (!external_interior) {
				external_interior = true;
				insert = true;
			}
			break;
		case CityEntityType_InternalInterior:
			if (super_region_count < 3 && !internal_interior) {
				super_region_count++;
				internal_interior = true;
				insert = true;
			}
			break;
		default:
			break;
		}
		if (insert) {
			SpoolableEntity **at = se_lower_bound(combined_schedule.m_array, combined_schedule.m_array + se_idx(combined_schedule.m_size), e);
			combined_schedule.insert(at, e);
		}
	}
	bool audio = false;
	bool animations = false;
	size_t mission_count = 0;
	size_t vehicles_count = 0;
	size_t characters_count = 0;
	size_t localisation_count = 0;
	size_t m_scheduled_size = (this->m_scheduled).m_size;
	fuz__fixed_map_unsigned_short__unsigned_short__64__less_unsigned_short___ri__fuz_container_failure_policy_ characters;
	fuz__fixed_map_unsigned_short__unsigned_short__64__less_unsigned_short___ri__fuz_container_failure_policy_ vehicles;
	init_map64(characters);
	init_map64(vehicles);
	for (size_t i = 0; i != m_scheduled_size; i++) {
		SpoolableEntity *&e = (this->m_scheduled).m_array[i];
		SpooledPackageType package = e->GetSpooledPackageType();
		bool insert = false;
		bool not_needed = false;
		switch (package) {
		case SpooledPackageType_Vehicles:
		case SpooledPackageType_CharacterSkins: {
			fuz__fixed_map_unsigned_short__unsigned_short__64__less_unsigned_short___ri__fuz_container_failure_policy_ &map = (package == SpooledPackageType_Vehicles) ? vehicles : characters;
			size_t &count = (package == SpooledPackageType_Vehicles) ? vehicles_count : characters_count;
			bool aquiredBuffer = e->AquiredBuffer();
			if (!(count < 6) && aquiredBuffer != true) {
				not_needed = true;
				break;
			}
			SpooledEntryID entryID = e->GetEntryID();
			auto er = map.equal_range(entryID);
			if (er.first.debug.ptr != er.second.debug.ptr && aquiredBuffer != true) {
				not_needed = true;
				break;
			}
			er = map.equal_range(entryID);
			if (er.first.debug.ptr == er.second.debug.ptr && map.m_list.m_allocator.m_size != 0x40) {
				pair_const_short_unsigned_int_short_unsigned_int_ val;
				val.first = entryID;
				val.second = 0;
				map.insert(val);
			}
			count++;
			insert = true;
			break;
		}
		case SpooledPackageType_Missions:
			if (mission_count < 2) {
				mission_count++;
				insert = true;
			} else {
				not_needed = true;
			}
			break;
		case SpooledPackageType_CharacterAnimations:
			if (!animations) {
				animations = true;
				insert = true;
			} else {
				not_needed = true;
			}
			break;
		case SpooledPackageType_Audio:
			if (!audio) {
				audio = true;
				insert = true;
			} else {
				not_needed = true;
			}
			break;
		case SpooledPackageType_Localisation:
			if (localisation_count < 2) {
				localisation_count++;
				insert = true;
			} else {
				not_needed = true;
			}
			break;
		default:
			break;
		}
		if (insert) {
			SpoolableEntity **at = se_lower_bound(combined_schedule.m_array, combined_schedule.m_array + se_idx(combined_schedule.m_size), e);
			combined_schedule.insert(at, e);
		} else if (not_needed) {
			if ((this->m_scheduled).m_array[i] != this->m_newSpoolingEntity) {
				(this->m_scheduled).m_array[i]->Step(TTNZone_NotNeeded);
			}
		}
	}
	// ~fixed_map(vehicles) then ~fixed_map(characters): C++ destroys the locals in that order.
}

// 0x295b48 SpoolManager::BuildCitySchedule
void SpoolManager::BuildCitySchedule() {
	(this->m_city_schedule).m_size = 0;
	int listLength = (int)(this->m_spoolCentreList).m_length;
	for (int i = 0; i < listLength; i++) {
		(this->m_spoolCentreList).m_contents[i]->UpdatePositionAndTimeUntilActive();
	}
	// dpl.h types TSpoolableEntityVisitor as void(*)(): the PS2 passes void(SpoolableEntity*, float) visitors.
	size_t spoolCentreListLength = (this->m_spoolCentreList).m_length;
	for (size_t i = 0; i < spoolCentreListLength; i++) {
		(this->m_spoolCentreList).m_contents[i]->VisitNearbySpoolableEntitiesCalling((TSpoolableEntityVisitor)resetTTN, false);
	}
	spoolCentreListLength = (this->m_spoolCentreList).m_length;
	for (size_t i = 0; i < spoolCentreListLength; i++) {
		(this->m_spoolCentreList).m_contents[i]->VisitNearbySpoolableEntitiesCalling((TSpoolableEntityVisitor)updateTTN, true);
	}
	this->m_permanentRegionSE.ResetTTN();
	this->m_permanentRegionSE.ReduceTTNto(0.0f);
	if (this->m_permanentRegionSE.GetStatus() != ESrStatusResident) {
		((SpoolManager *)_7hamster_g_aSingletons[ESingletonType_SpoolManager])->ScheduleCityEntity(&this->m_permanentRegionSE);
	}
	spoolCentreListLength = (this->m_spoolCentreList).m_length;
	for (size_t i = 0; i < spoolCentreListLength; i++) {
		(this->m_spoolCentreList).m_contents[i]->VisitNearbySpoolableEntitiesCalling((TSpoolableEntityVisitor)insertIntoUrgentList, false);
	}
	this->UpdateInteriorStatus();
	// boost::mem_fn(&SpoolManagerBufferHandler::UpdateActivationState) (PMF constant at 0x4434e8) applied with
	// for_each to m_SRBuffers[0..3) and m_RegionBuffers[0..6), then to the permanent and interior buffers.
	for (int i = 0; i < 3; i++) {
		this->m_SRBuffers[i].UpdateActivationState();
	}
	for (int i = 0; i < 6; i++) {
		this->m_RegionBuffers[i].UpdateActivationState();
	}
	this->m_PermanentRegionBuffer.UpdateActivationState();
	this->m_InteriorBuffer.UpdateActivationState();
}

// 0x295d70 SpoolManager::PreferredEntitiesStep
void SpoolManager::PreferredEntitiesStep() {
	size_t m_scheduled_preferred_size = (this->m_scheduled_preferred).m_size;
	for (size_t i = 0; i != m_scheduled_preferred_size; i++) {
		TTNZone zone = TTNZone_LoadNow;
		if ((this->m_scheduled_preferred).m_array[i]->GetSpooledPackageType() != SpooledPackageType_Audio &&
		    *(unsigned char *)&this->m_rule_n_activated != 0) {
			zone = TTNZone_NotNeeded;
		}
		if ((this->m_scheduled_preferred).m_array[i] != this->m_newSpoolingEntity) {
			(this->m_scheduled_preferred).m_array[i]->Step(zone);
		}
	}
}

// 0x295e10 SpoolManager::CheckRequiredDataNotPresent
bool SpoolManager::CheckRequiredDataNotPresent() {
	size_t m_city_schedule_size = (this->m_city_schedule).m_size;
	for (size_t i = 0; i != m_city_schedule_size; i++) {
		if ((this->m_city_schedule).m_array[i]->TTN() == 0.0f) {
			return true;
		}
	}
	size_t m_scheduled_size = (this->m_scheduled).m_size;
	for (size_t i = 0; i != m_scheduled_size; i++) {
		float ttn = (this->m_scheduled).m_array[i]->TTN();
		if ((this->m_scheduled).m_array[i]->ReadyToLoad() && ttn == 0.0f) {
			return true;
		}
	}
	SpoolState state = this->m_state;
	if (state == SpoolState_StandardLoadInProgress) {
		return this->m_newSpoolingEntity->TTN() == 0.0f;
	}
	if (!((int)state < 4)) {
		return false;
	}
	if ((int)state <= 0) {
		return false;
	}
	return this->m_pCityThingToLoadNext->TTN() == 0.0f;
}

// 0x295f48 SpoolManager::CancelAnyPreferredSwaps
void SpoolManager::CancelAnyPreferredSwaps(SpooledPackageType package) {
	fuz__fixed_vector_SpoolableEntity____20__ri__fuz_container_failure_policy_ pending_removals;
	pending_removals.m_size = 0;
	size_t m_scheduled_preferred_size = (this->m_scheduled_preferred).m_size;
	for (size_t i = 0; i != m_scheduled_preferred_size; i++) {
		SpoolableEntity *e = (this->m_scheduled_preferred).m_array[i];
		if (e->GetSpooledPackageType() != package) {
			continue;
		}
		if ((this->m_scheduled_preferred).m_array[i]->GetPriority() == ESpoolPriority_Required) {
			continue;
		}
		if (!(this->m_scheduled_preferred).m_array[i]->GetInitialNominate()) {
			continue;
		}
		bool reset = false;
		bool aquired = (this->m_scheduled_preferred).m_array[i]->AquiredBuffer();
		if (aquired == true) {
			bool unregistering = (this->m_scheduled_preferred).m_array[i]->IsUnregisteringBuffer();
			bool ready = (this->m_scheduled_preferred).m_array[i]->ReadyToLoad();
			bool loading = (this->m_scheduled_preferred).m_array[i]->IsLoading();
			bool finished = (this->m_scheduled_preferred).m_array[i]->IsFinishedLoading();
			if (!ready && !loading && !finished && !unregistering) {
				reset = (this->m_scheduled_preferred).m_array[i] != this->m_newSpoolingEntity;
			}
		}
		e = (this->m_scheduled_preferred).m_array[i];
		if (reset) {
			if (e != this->m_newSpoolingEntity) {
				pending_removals.m_array[pending_removals.m_size] = e;
				pending_removals.m_size = pending_removals.m_size + 1;
			}
		} else {
			e->SetInitialNominate(false);
		}
	}
	size_t pending_removals_size = pending_removals.m_size;
	for (size_t i = 0; i != pending_removals_size; i++) {
		this->UnScheduleEntity(pending_removals.m_array[i]);
		pending_removals.m_array[i]->Release(false);
	}
}

// 0x296230 SpoolManager::GetNumInteriors
size_t SpoolManager::GetNumInteriors() {
  if (this->m_pSuperRegionIndexData->nHeaderVersion == 2) {
    return this->m_pSuperRegionIndexData->nInteriors;
  }
  return 0;
}

// 0x296258 SpoolManager::GetInteriorMap
float *SpoolManager::GetInteriorMap(int i) {
	return dpl_ptr32<float>(this->m_pSuperRegionIndexData->_anon24.pInteriorsMap) + i * 0x10;
}

// 0x296270 {anonymous}::DitchIfNecessary
void _anonymous___DitchIfNecessary(struct SpoolManagerBufferHandler &handler) {
  bool isFree;
  
  isFree = ((SpoolManagerBufferHandler *)((&handler)))->IsFree();
  if (!isFree) {
    ((SpoolManagerBufferHandler *)((&handler)))->DitchContents();
  }
  return;
}

// 0x2962a8 SpoolManager::DiscardAllBuffers
void SpoolManager::DiscardAllBuffers() {
	this->m_bShuttingDown = true;
	// for_each(m_SRBuffers, m_SRBuffers + 3, DitchIfNecessary); for_each(m_RegionBuffers, m_RegionBuffers + 6, ...)
	for (int i = 0; i < 3; i++) {
		_anonymous___DitchIfNecessary(this->m_SRBuffers[i]);
	}
	for (int i = 0; i < 6; i++) {
		_anonymous___DitchIfNecessary(this->m_RegionBuffers[i]);
	}
	_anonymous___DitchIfNecessary(this->m_PermanentRegionBuffer);
	_anonymous___DitchIfNecessary(this->m_InteriorBuffer);
}

// 0x296320 SpoolManager::Release
void SpoolManager::Release() {
	// boost::mem_fn(&SpoolManagerBufferHandler::Release) (PMF constant at 0x443440) applied with for_each to
	// m_SRBuffers[0..3) and m_RegionBuffers[0..6), then to the permanent and interior buffers.
	for (int i = 0; i < 3; i++) {
		this->m_SRBuffers[i].Release();
	}
	for (int i = 0; i < 6; i++) {
		this->m_RegionBuffers[i].Release();
	}
	this->m_PermanentRegionBuffer.Release();
	this->m_InteriorBuffer.Release();
	(this->m_citySpoolLoader).m_pPointer->Release(&this->m_pSuperRegionIndexData);
	void_hamster__DeleteSingletonObjectVar_CitySpoolLoader_(ESingletonType_CitySpoolLoader);
}

// 0x2963f8 SpoolManager::CancelSelectedRequiredSwap
void SpoolManager::CancelSelectedRequiredSwap(SpooledPackageType package, SpooledEntryID pendingReleaseEntryID) {
	fuz__fixed_map_unsigned_short__unsigned_short__10__less_unsigned_short___ri__fuz_container_failure_policy_ &nominations = this->m_resident_nominations[package];
	auto er = nominations.equal_range__c(pendingReleaseEntryID);
	if (er.first.debug.ptr != er.second.debug.ptr) {
		// inlined fixed_map::erase(er.first)
		fixed_list_node_pointers *node = er.first.debug.ptr;
		fixed_list_node_pointers *prev = node->prev;
		fixed_list_node_pointers *next = node->next;
		prev->next = next;
		next->prev = prev;
		node->prev = nominations.m_list.m_allocator.m_next_free;
		nominations.m_list.m_allocator.m_next_free = node;
		nominations.m_list.m_allocator.m_num_freed = nominations.m_list.m_allocator.m_num_freed + 1;
		nominations.m_list.m_allocator.m_size = nominations.m_list.m_allocator.m_size - 1;
	}
}

// 0x296480 SpoolManager::IsNominatedRequiredSwap
bool SpoolManager::IsNominatedRequiredSwap(SpooledPackageType package, SpooledEntryID entryID) {
	auto er = this->m_resident_nominations[package].equal_range(entryID);
	return er.first.debug.ptr != er.second.debug.ptr;
}

// 0x2964c8 SpoolManager::IsLoadInProgress
bool SpoolManager::IsLoadInProgress() {
	return (int)this->m_state < 4 && !((int)this->m_state < 1);
}

// 0x2964f0 SpoolManager::SuperRegionBufferAlloc
void *SpoolManager::SuperRegionBufferAlloc(size_t allocation_size) {
  void *superRegionBufferAlignedAlloc;
  
  superRegionBufferAlignedAlloc = this->SuperRegionBufferAlignedAlloc(0x10, allocation_size);
  return superRegionBufferAlignedAlloc;
}

// 0x296510 SpoolManager::SuperRegionBufferFree
void SpoolManager::SuperRegionBufferFree(void *mem) {
  this->SuperRegionBufferAlignedFree(mem);
  return;
}

// 0x296530 SpoolManager::SuperRegionBufferAlignedAlloc
void *SpoolManager::SuperRegionBufferAlignedAlloc(size_t alignment, size_t allocation_size) {
	// locals in the PS2 build (incl. inlined callees):
	// void *allocation;
  void *allocation;
  
  allocation = 0;
  if ((this->m_heapSuperRegionStatus == SRLock_Locked) && (this->m_heapBufferBase != 0)) {
    allocation = HeapBigMemAlign(this->m_heapBufferBase,alignment,allocation_size);
    if (allocation == 0) {
      allocation = 0;
    }
    else {
      this->m_heapAllocCount = this->m_heapAllocCount + 1;
    }
  }
  return allocation;
}

// 0x296588 SpoolManager::SuperRegionBufferAlignedFree
void SpoolManager::SuperRegionBufferAlignedFree(void *mem) {
  this->m_heapAllocCount = this->m_heapAllocCount + -1;
  HeapBigFree(mem);
  if ((this->m_heapAllocCount == 0) && (this->m_heapSuperRegionStatus == SRLock_ShuttingDown)) {
    this->ShutdownSubHeap();
  }
  return;
}

// 0x2965e0 SpoolManager::SuperRegionBufferUnLockWhenFree
int SpoolManager::SuperRegionBufferUnLockWhenFree() {
  bool bVar1;
  
  bVar1 = this->m_heapAllocCount != 0;
  if (bVar1) {
    this->m_heapSuperRegionStatus = SRLock_ShuttingDown;
  }
  else {
    this->ShutdownSubHeap();
  }
  return (uint)bVar1;
}

// 0x296618 SpoolManager::ShutdownSubHeap
void SpoolManager::ShutdownSubHeap() {
  HeapBigRemoveSubHeap(this->m_heapBufferBase);
  ((SpoolManagerBufferHandler *)(this->m_SRBuffers + this->m_heapSuperRegion))->UnlockBuffer();
  this->m_heapBufferBase = 0;
  this->m_heapSuperRegionStatus = SRLock_Unlocked;
  this->m_spoolAllocationModule = SpoolAllocationModule_None;
  return;
}

// 0x296668 SpoolManager::SuperRegionBufferIsLocked
bool SpoolManager::SuperRegionBufferIsLocked() {
  if ((this->m_heapSuperRegionStatus == SRLock_Locked) || (this->m_heapSuperRegionStatus == SRLock_ShuttingDown)) {
    return true;
  }
  return false;
}

// 0x296690 resetTTN
void resetTTN(struct SpoolableEntity *pSE, float param) {
  pSE->ResetTTN();
  return;
}

// 0x2966b0 updateTTN
void updateTTN(struct SpoolableEntity *pSE, float param) {
  pSE->ReduceTTNto(param);
  return;
}

// 0x2966d0 insertIntoUrgentList
void insertIntoUrgentList(struct SpoolableEntity *pSE, float param) {
  ESrStatus status;
  
  status = pSE->GetStatus();
  if (status != ESrStatusResident) {
    ((SpoolManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolManager]))->ScheduleCityEntity(pSE);
  }
  return;
}

// 0x296710 sort_by_SE_TTN
bool sort_by_SE_TTN(struct SpoolableEntity *lhs, struct SpoolableEntity *rhs) {
	// locals in the PS2 build (incl. inlined callees):
	// float lhs_TTN;
  float tTN;
  float tTN2;
  
  tTN = lhs->TTN();
  tTN2 = rhs->TTN();
  return tTN < tTN2;
}

// 0x296760 SpoolManager::TryStartCityLoad
bool SpoolManager::TryStartCityLoad(struct SpoolableEntity *pMostUrgent) {
	// locals in the PS2 build (incl. inlined callees):
	// CityEntityType entity_type;
	// float mostUrgentTTN;
	// float otherBufferTTN;
  bool bNeedToDoTheInteriorCheck;
  CityEntityType entity;
  SpoolManagerBufferHandler *pSVar1;
  float minTTN;
  float mostUrgentTTN;
  float otherBufferTTN;
  
  entity = ((SpoolableEntity *)(pMostUrgent))->SpoolableEntity::GetCityEntityType();
  mostUrgentTTN = 0.0f;
  minTTN = ((SpoolableEntity *)(pMostUrgent))->SpoolableEntity::TTN();
  bNeedToDoTheInteriorCheck = ((SpoolableEntity *)(pMostUrgent))->SpoolableEntity::IsAnInteriorInt();
  otherBufferTTN = mostUrgentTTN;
  pSVar1 = this->GetFreeBuffer(entity, minTTN, bNeedToDoTheInteriorCheck, otherBufferTTN);
  this->m_pCityBufferForRequestedLoad = pSVar1;
  if (pSVar1 != (SpoolManagerBufferHandler *)0x0) {
    this->m_current_load_time = mostUrgentTTN;
    this->m_pCityThingToLoadNext = pMostUrgent;
    this->m_state = SpoolState_PendingCityLoad;
    ((SpoolableEntity *)(pMostUrgent))->SpoolableEntity::SetStatus(ESrStatusLoadRequestPending);
    this->ManageInProgressLoad();
  }
  else {
    ((SpoolableEntity *)(pMostUrgent))->SpoolableEntity::TTN();
  }
  return pSVar1 != (SpoolManagerBufferHandler *)0x0;
}

// 0x296828 SpoolManager::ScheduleCityEntity
void SpoolManager::ScheduleCityEntity(struct SpoolableEntity *pSE) {
	SpoolableEntity *val = pSE;
	if (!val->IsCityScheduled()) {
		val->SetCityScheduled();
		SpoolableEntity **at = se_lower_bound((this->m_city_schedule).m_array, (this->m_city_schedule).m_array + se_idx((this->m_city_schedule).m_size), val);
		(this->m_city_schedule).insert(at, val);
	}
}

// 0x2968a0 SpoolManager::GetNumOverstretchedSlotsRequired
size_t SpoolManager::GetNumOverstretchedSlotsRequired(SpooledPackageType package) {
	size_t count = 0;
	size_t m_scheduled_size = (this->m_scheduled).m_size;
	for (size_t i = 0; i != m_scheduled_size; i++) {
		if ((this->m_scheduled).m_array[i]->TTN() == 0.0f && !(this->m_scheduled).m_array[i]->AquiredBuffer()) {
			if (package == (this->m_scheduled).m_array[i]->GetSpooledPackageType()) {
				count++;
			}
		}
	}
	return count;
}

// 0x296950 SpoolManager::AddSpoolCentre
void SpoolManager::AddSpoolCentre(struct SpoolCentre *pSC, bool primary) {
	if (primary) {
		this->m_primarySpoolCentrePtr = pSC;
		pSC->GetSpoolCentre(); // MAv2 centre: unused
	}
	size_t length = (this->m_spoolCentreList).m_length;
	(this->m_spoolCentreList).m_contents[length] = pSC;
	(this->m_spoolCentreList).m_length = length + 1;
}

// 0x2969a8 SpoolManager::spoolManagerNumberOfSpoolCentres
unsigned int SpoolManager::spoolManagerNumberOfSpoolCentres() {
  return (this->m_spoolCentreList).m_length;
}

// 0x2969b0 SpoolManager::spoolManagerSpoolCentre
struct CAutoPtr_SpoolCentre_int_ SpoolManager::spoolManagerSpoolCentre(unsigned int index) {
	CAutoPtr_SpoolCentre_int_ result;
	result.m_pPointer = (this->m_spoolCentreList).m_contents[index];
	return result;
}

// 0x2969c0 SpoolManager::spoolManagerPrimarySpoolCentre
struct CAutoPtr_SpoolCentre_int_ SpoolManager::spoolManagerPrimarySpoolCentre() {
	CAutoPtr_SpoolCentre_int_ result;
	result.m_pPointer = this->m_primarySpoolCentrePtr;
	return result;
}

// 0x2969c8 SpoolManager::spoolManagerPrimarySpoolCentreIndex
unsigned int SpoolManager::spoolManagerPrimarySpoolCentreIndex() {
	unsigned int length = (this->m_spoolCentreList).m_length;
	for (unsigned int index = 0; index < length; index++) {
		if ((this->m_spoolCentreList).m_contents[index] == this->m_primarySpoolCentrePtr) {
			return index;
		}
	}
	return 0;
}

// 0x296a08 SpoolManager::ResidentAreaStep
void SpoolManager::ResidentAreaStep() {
	this->m_residentAreaAutoPtr->residentAreaStep(true);
}

// 0x296a28 SpoolManager::GetNumResidentEntities
size_t SpoolManager::GetNumResidentEntities(SpooledPackageType package) {
	size_t count = 0;
	size_t m_resident_size = (this->m_resident).m_size;
	for (size_t i = 0; i != m_resident_size; i++) {
		if ((this->m_resident).m_array[i]->GetSpooledPackageType() == package) {
			count++;
		}
	}
	return count;
}

// 0x296aa8 SpoolManager::getSpoolState
char *SpoolManager::getSpoolState() {
	switch (this->m_state) {
	case SpoolState_Uninitialised:
		return (char *)"Uninitialised";
	case SpoolState_PendingCityLoad:
		return (char *)"PendingCityLoad";
	case SpoolState_CityLoadInProgress:
		return (char *)"CityLoadInProgress";
	case SpoolState_StandardLoadInProgress:
		return (char *)"StandardLoadInProgress";
	case SpoolState_Idle:
		return (char *)"Idle";
	default:
		return (char *)"Unknown state";
	}
}

// 0x296b18 SpoolManager::CalcTTN
void SpoolManager::CalcTTN(struct SpoolableEntity *e) {
	float ttn = 0.0f;
	MAv2 spoolCentre = this->m_primarySpoolCentrePtr->GetSpoolCentre();
	float maxVelocity = this->m_primarySpoolCentrePtr->GetMaxVelocity();
	MAv2 *position = e->GetPosition();
	if (position != nullptr) {
		float dx = spoolCentre.m_Vector.v[0] - (position->m_Vector).v[0];
		float dy = spoolCentre.m_Vector.v[1] - (position->m_Vector).v[1];
		float distanceToCentre = sqrtf(dx * dx + dy * dy) - 210.0f;
		if (0.0f <= distanceToCentre) {
			float t = distanceToCentre / maxVelocity;
			ttn = (ttn < t) ? t : ttn; // max.s
		}
	}
	if (ttn < 0.0f) {
		ttn = 0.0f;
	}
	e->SetTTN(ttn);
}
