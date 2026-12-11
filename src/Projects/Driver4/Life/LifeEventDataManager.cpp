// STATUS: PORTED untested: all functions UNTESTED by the tester ("unsupported reference result without an object" file-wide; ctor/CreateModule/NowUnregisteringData PS2 hang/crash); every stub reviewed twice vs asm; Initialise m_base_time = COP0 Count (AP_COP0_COUNT)
// bucket: auto   PS2 file: Projects/Driver4/Life/LifeEventDataManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/LifeEventDataManager.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x185ea8 CLifeEventDataManager::CLifeEventDataManager
CLifeEventDataManager::CLifeEventDataManager() {
  (this->m_lifeEventData).m_size = 0;
  (this->m_resident).m_size = 0;

  ((HamsterRandomClass *)(&this->m_rRandom))->seed(0x1e22b);
  hamster__CreateCageObject(ECageType_MissionNodes_Small,LIFE_SYSTEM_SMALL_CAGE_SIZE);
  hamster__CreateCageObject(ECageType_MissionNodes_Medium,LIFE_SYSTEM_MEDIUM_CAGE_SIZE);
  hamster__CreateCageObject(ECageType_MissionNodes_Large,LIFE_SYSTEM_LARGE_CAGE_SIZE);
  hamster__CreateCageObject(ECageType_LifeSystemActors_Small,LIFE_SYSTEM_SMALL_ACTOR_CAGE_SIZE);
  hamster__CreateCageObject(ECageType_LifeSystemActors_Medium,LIFE_SYSTEM_MEDIUM_ACTOR_CAGE_SIZE);
  hamster__CreateCageObject(ECageType_LifeSystemActors_Large,LIFE_SYSTEM_LARGE_ACTOR_CAGE_SIZE);
  hamster__CreateCageObject(ECageType_LifeSystem_CharacterInstances,LIFE_SYSTEM_CHARACTER_INSTANCE_CAGE_SIZE);
  hamster__CreateCageObject(ECageType_LifeSystem_VehicleInstances,LIFE_SYSTEM_VEHICLE_INSTANCE_CAGE_SIZE);
  hamster__CreateCageObject(ECageType_LifeSystem_SmallInstances,LIFE_SYSTEM_SMALL_INSTANCE_CAGE_SIZE);
  hamster__CreateCageObject(ECageType_DependencyList,0x40);
  hamster__CreateCageObject(ECageType_LifeNodeCollection,8);
  hamster__CreateCageObject(ECageType_LifeActorCollection,4);
  hamster__CreateCageObject(ECageType_PlayerVehicleBehaviour,MAX_PLAYERS);
  _7hamster_g_aSingletons[ESingletonType_LifeEntityManager] = hamster__CreateObject(ESingletonType_LifeEntityManager);
  this->m_floatingID = -1;
  this->m_bInitialised = false;
  this->m_floatingResident = false;
  this->m_floatingRequested = false;
}

// 0x185fe8 CLifeEventDataManager::~CLifeEventDataManager
CLifeEventDataManager::~CLifeEventDataManager() {
	// locals in the PS2 build (incl. inlined callees):
	// struct SChunkEvent *iterCurrent;
	// size_t index;
	// struct void_hamster__SHamsterDelete d;
	// size_t size;
	// int __in_chrg;
	// PS2: the vtable stores (IChunkDataCoordinator / IInterface) have no PC equivalent; the deleting variant's
	// __builtin_delete is C++ delete's job.
	void_hamster__DeleteSingletonObjectVar_CLifeEntityManager_(ESingletonType_LifeEntityManager);
	for (SChunkEvent *iter = &m_lifeEventData.m_array[0]; iter != &m_lifeEventData.m_array[0] + m_lifeEventData.m_size; iter++) {
		void_hamster__SHamsterDelete d;
		d(iter->m_chunkData.m_pPointer);
	}
	hamster__DeleteCageObject(ECageType_PlayerVehicleBehaviour);
	hamster__DeleteCageObject(ECageType_LifeNodeCollection);
	hamster__DeleteCageObject(ECageType_LifeActorCollection);
	hamster__DeleteCageObject(ECageType_DependencyList);
	hamster__DeleteCageObject(ECageType_LifeSystem_SmallInstances);
	hamster__DeleteCageObject(ECageType_LifeSystem_CharacterInstances);
	hamster__DeleteCageObject(ECageType_LifeSystem_VehicleInstances);
	hamster__DeleteCageObject(ECageType_LifeSystemActors_Large);
	hamster__DeleteCageObject(ECageType_LifeSystemActors_Medium);
	hamster__DeleteCageObject(ECageType_LifeSystemActors_Small);
	hamster__DeleteCageObject(ECageType_MissionNodes_Large);
	hamster__DeleteCageObject(ECageType_MissionNodes_Medium);
	hamster__DeleteCageObject(ECageType_MissionNodes_Small);
}

// 0x186150 CLifeEventDataManager::CreateModule
struct CAutoPtr_IChunkDataModule_int_ CLifeEventDataManager::CreateModule() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
	// creator_function_return_type p;
	// push_back of an uninitialised SChunkEvent (the PS2 copies stack garbage that is overwritten below)
	m_lifeEventData.m_size = m_lifeEventData.m_size + 1;
	SChunkEvent &slot = m_lifeEventData.m_array[m_lifeEventData.m_size - 1];
	slot.m_eStatus = ELAS_Created;
	slot.m_lifeEventID = (EMS_MissionID)-1;
	CLifeEventData *obj = (CLifeEventData *)hamster__CreateObject(EFactoryType_LifeEventDataModule);
	hamster__GetFactoryName(EFactoryType_LifeEventDataModule);
	slot.m_chunkData.m_pPointer = obj;
	CAutoPtr_IChunkDataModule_int_ result;
	result.m_pPointer = obj ? static_cast<IChunkDataModule *>(obj) : nullptr;
	return result;
}

// 0x1861f0 CLifeEventDataManager::Step
void CLifeEventDataManager::Step() {
	// locals in the PS2 build (incl. inlined callees):
	// struct SChunkEvent *iter_current;
	// size_t index;
	// struct void_hamster__SHamsterDelete d;
	// size_t size;
	SChunkEvent *begin = &m_lifeEventData.m_array[0];
	SChunkEvent *end = begin + m_lifeEventData.m_size;
	for (SChunkEvent *p = begin; p != end; p++) {
		CLifeEventData *data = p->m_chunkData.m_pPointer;
		if (data->m_bInitialised && p->m_eStatus != ELAS_Deactivated) {
			data->Step();
		}
	}
	((CLifeEntityManager *)_7hamster_g_aSingletons[0xa6])->Update();
	// erase() inlined into the loop: the loop keeps its original end and does not re-examine the shifted element
	for (SChunkEvent *p = begin; p != end; p++) {
		if (p->m_eStatus == ELAS_Deactivated) {
			void_hamster__SHamsterDelete d;
			d(p->m_chunkData.m_pPointer);
			uint32_t size = m_lifeEventData.m_size;
			if (p != begin + size) {
				int count = (int)size - (int)(p - begin) - 2;
				if (count != -1) {
					SChunkEvent *dst = p;
					SChunkEvent *src = p + 1;
					do {
						*dst = *src;
						count = count - 1;
						src++;
						dst++;
					} while (count != -1);
				}
			}
			m_lifeEventData.m_size = m_lifeEventData.m_size - 1;
		}
	}
}

// 0x1863b8 CLifeEventDataManager::NowUnregisteringData
void CLifeEventDataManager::NowUnregisteringData(uint16_t entryID) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
	// SpooledEntryID *from;
	// size_t size;
	unsigned short val = entryID;
	SpooledEntryID *begin = (SpooledEntryID *)&m_resident.m_array[0];
	SpooledEntryID *it = find_unsigned_short____unsigned_short_(begin, begin + m_resident.m_size, val, (random_access_iterator_tag)0);
	if (it == begin + m_resident.m_size) {
		return;
	}
	if (val == m_floatingID) {
		m_floatingResident = false;
		m_floatingID = 0xffff;
	}
	it = find_unsigned_short____unsigned_short_(begin, begin + m_resident.m_size, val, (random_access_iterator_tag)0);
	if (it == begin + m_resident.m_size) {
		return;
	}
	int count = (int)m_resident.m_size - (int)(it - begin) - 2;
	if (count != -1) {
		SpooledEntryID *dst = it;
		SpooledEntryID *src = it + 1;
		do {
			*dst = *src;
			count = count - 1;
			src++;
			dst++;
		} while (count != -1);
	}
	m_resident.m_size = m_resident.m_size - 1;
}

// 0x1864f0 CLifeEventDataManager::Initialise
void CLifeEventDataManager::Initialise() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
	// size_t index;
	// size_t i;
	// uint32 t;
	uint32_t size = m_lifeEventData.m_size;
	for (uint32_t i = 0; i < size; i++) {
		CLifeEventData *chunk = m_lifeEventData.m_array[size - 1 - i].m_chunkData.m_pPointer;
		if (chunk->DataLoaded()) {
			chunk->Initialise();
		}
	}
	this->m_base_time.time_ = (int32)AP_COP0_COUNT();
	this->m_bInitialised = true;
}

// 0x186590 CLifeEventDataManager::EventInitialised
bool CLifeEventDataManager::EventInitialised(EMS_MissionID eID) {
	// locals in the PS2 build (incl. inlined callees):
	// bool initialised;
	// size_t size;
	// size_t index;
	// size_t i;
	bool initialised = false;
	uint32_t size = m_lifeEventData.m_size;
	for (uint32_t i = 0; i < size; i++) {
		CLifeEventData *chunk = m_lifeEventData.m_array[size - 1 - i].m_chunkData.m_pPointer;
		if (chunk->GetLifeEventID() == eID) {
			initialised = chunk->Initialised();
		}
	}
	return initialised;
}

// 0x186630 CLifeEventDataManager::EndAllLifeEvents
void CLifeEventDataManager::EndAllLifeEvents() {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
	// size_t index;
	// size_t i;
	((CLifeEntityManager *)_7hamster_g_aSingletons[0xa6])->Flush();
	uint32_t size = m_lifeEventData.m_size;
	for (uint32_t i = 0; i < size; i++) {
		CLifeEventData *chunk = m_lifeEventData.m_array[size - 1 - i].m_chunkData.m_pPointer;
		if (chunk->DataLoaded()) {
			chunk->EndLifeEvent(false);
		}
	}
}

// 0x1866c8 CLifeEventDataManager::EndLifeEvent
void CLifeEventDataManager::EndLifeEvent(EMS_MissionID eID, bool restarting) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t size;
	// bool done;
	// size_t index;
	// size_t i;
	bool done = false;
	uint32_t size = m_lifeEventData.m_size;
	for (uint32_t i = 0; i < size && !done; i++) {
		CLifeEventData *chunk = m_lifeEventData.m_array[size - 1 - i].m_chunkData.m_pPointer;
		if (chunk->GetLifeEventID() == eID) {
			done = true;
			chunk->EndLifeEvent(restarting);
		}
	}
}

// 0x186780 CLifeEventDataManager::ReLoadLifeEvent
bool CLifeEventDataManager::ReLoadLifeEvent(EMS_MissionID eID, bool bRemoveInstances, bool endLifeEvent) {
	// locals in the PS2 build (incl. inlined callees):
	// bool reloaded;
	// size_t size;
	// bool done;
	// size_t index;
	// size_t i;
	bool reloaded = false;
	bool done = false;
	uint32_t size = m_lifeEventData.m_size;
	for (uint32_t i = 0; i < size && !done; i++) {
		CLifeEventData *chunk = m_lifeEventData.m_array[size - 1 - i].m_chunkData.m_pPointer;
		if (chunk->GetLifeEventID() == eID && chunk->DataLoaded()) {
			done = true;
			if (endLifeEvent) {
				chunk->EndLifeEvent(true);
			}
			reloaded = true;
			chunk->Initialise();
		}
	}
	if (bRemoveInstances) {
		getLifeInstanceManager().RemoveAllUnwanted(true);
	}
	return reloaded;
}

// 0x186890 CLifeEventDataManager::DeleteModule
void CLifeEventDataManager::DeleteModule(struct CAutoPtr_IChunkDataModule_int_ &module) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_CLifeEventData_int_ dataModule;
	// struct SChunkEvent *iterCurrent;
	// struct IChunkDataModule *p;
	// struct CLifeEventData *result;
	// size_t index;
	CLifeEventData *dataModule = module.m_pPointer ? static_cast<CLifeEventData *>(module.m_pPointer) : nullptr;
	SChunkEvent *begin = &m_lifeEventData.m_array[0];
	SChunkEvent *end = begin + m_lifeEventData.m_size;
	for (SChunkEvent *iterCurrent = begin; iterCurrent != end; iterCurrent++) {
		if (iterCurrent->m_chunkData.m_pPointer == dataModule) {
			iterCurrent->m_eStatus = ELAS_Deactivated;
			return;
		}
	}
}

// 0x186908 CLifeEventDataManager::Draw
void CLifeEventDataManager::Draw(struct CAutoPtr_IViewport_Draw_int_ pViewport) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SChunkEvent *iter_current;
	// size_t index;
	((CLifeEntityManager *)_7hamster_g_aSingletons[0xa6])->Render(pViewport);
	SChunkEvent *end = &m_lifeEventData.m_array[0] + m_lifeEventData.m_size;
	for (SChunkEvent *iter_current = &m_lifeEventData.m_array[0]; iter_current != end; iter_current++) {
		if (iter_current->m_chunkData.m_pPointer->m_bInitialised) {
			iter_current->m_chunkData.m_pPointer->Draw(pViewport);
		}
	}
}

// 0x186990 CLifeEventDataManager::GetNumLifeEvents
uint32 CLifeEventDataManager::GetNumLifeEvents() {
  return (this->m_lifeEventData).m_size;
}

// 0x186998 CLifeEventDataManager::GetLifeEventData
struct CAutoPtr_CLifeEventData_int_ CLifeEventDataManager::GetLifeEventData(uint index) {
	SChunkEvent &ev = m_lifeEventData.m_array[index];
	CAutoPtr_CLifeEventData_int_ result;
	result.m_pPointer = nullptr;
	if (ev.m_chunkData.m_pPointer->Initialised() && ev.m_chunkData.m_pPointer->DataLoaded()) {
		result.m_pPointer = ev.m_chunkData.m_pPointer;
	}
	return result;
}

// 0x1869e8 CLifeEventDataManager::GetLifeEvent
struct CAutoPtr_CLifeEventData_int_ CLifeEventDataManager::GetLifeEvent(EMS_MissionID ID) {
	// locals in the PS2 build (incl. inlined callees):
	// uint i;
	// size_t index;
	CAutoPtr_CLifeEventData_int_ result;
	result.m_pPointer = nullptr;
	for (uint32_t i = 0; i < m_lifeEventData.m_size; i++) {
		CLifeEventData *chunk = m_lifeEventData.m_array[i].m_chunkData.m_pPointer;
		if (chunk->Initialised() && chunk->DataLoaded() && chunk->GetLifeEventID() == ID) {
			result.m_pPointer = chunk;
			return result;
		}
	}
	return result;
}

// 0x186a80 CLifeEventDataManager::NominateReleaseEntryID
uint16_t CLifeEventDataManager::NominateReleaseEntryID(uint16_t pendingLoadEntryID, ESpoolPriority unused1, bool unused2) {
  return -1;
}

// 0x186a88 CLifeEventDataManager::CancelNominatedRelease
void CLifeEventDataManager::CancelNominatedRelease(uint16_t pendingLoadEntryID, ESpoolPriority unused1, uint16_t nominatedEntryID) {
  return;
}

// 0x186a90 CLifeEventDataManager::NowUnregisteringData
void CLifeEventDataManager::NowUnregisteringData(uint16_t pendingLoadEntryID, ESpoolPriority pendingLoadPriority, uint16_t nominatedEntryID) {
  (this)->NowUnregisteringData(nominatedEntryID);
  return;
}

// 0x186ac0 CLifeEventDataManager::RegistrationCompleted
void CLifeEventDataManager::RegistrationCompleted(uint16_t entryID, ESpoolPriority priority) {
	// locals in the PS2 build (incl. inlined callees):
	// size_t index;
	// PS2: sh entryID at m_array[m_size], then re-reads m_size (at m_size == 4 the store lands on m_size's low half).
	// Store through the vector's bytes so the compiler sees that alias too.
	unsigned char *bytes = (unsigned char *)&m_resident;
	memcpy(bytes + (uint32_t)m_resident.m_size * 2u, &entryID, sizeof(entryID));
	m_resident.m_size = m_resident.m_size + 1;
	if (priority == (ESpoolPriority)2) {
		m_floatingRequested = false;
		m_floatingResident = true;
	}
}

// 0x186b10 CLifeEventDataManager::SetEntityPriority
void CLifeEventDataManager::SetEntityPriority(uint16_t entryID, ESpoolPriority priority) {
  return;
}

// 0x186b18 CLifeEventDataManager::ResetPreferredCycle
void CLifeEventDataManager::ResetPreferredCycle() {
  return;
}

// 0x186b20 CLifeEventDataManager::Initialised
bool CLifeEventDataManager::Initialised() {
  return this->m_bInitialised;
}

