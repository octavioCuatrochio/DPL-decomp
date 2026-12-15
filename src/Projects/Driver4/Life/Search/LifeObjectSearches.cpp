// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/Search/LifeObjectSearches.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/Search/LifeObjectSearches.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x1d7658 lifeSystemSearch::FindActor
struct CAutoPtr_ILifeActor_int_ lifeSystemSearch__FindActor(uint64 uid) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ILifeActor_int_ pFoundActor;
	// uint32 numEvents;
	// uint i;
	// struct CAutoPtr_CLifeEventData_int_ pData;
	// struct LifeActorIterator actorIterator;
	CLifeEventDataManager *manager = (CLifeEventDataManager *)_7hamster_g_aSingletons[0xa9];
	ILifeActor *pFoundActor = nullptr;
	uint32 numEvents = manager->GetNumLifeEvents();
	for (uint i = 0; i < numEvents && pFoundActor == nullptr; ) {
		struct CAutoPtr_CLifeEventData_int_ pData = manager->GetLifeEventData(i);
		i++;
		if (pData.m_pPointer != nullptr) {
			struct CAutoPtr_ILifeActorCollection_int_ collection;
			collection.m_pPointer = pData.m_pPointer->m_dataObjects.m_actors.m_pPointer->m_pCollection;
			LifeActorIterator actorIterator(collection);
			while (!actorIterator.IsDone() && pFoundActor == nullptr) {
				ILifeActor *actor = actorIterator.GetActor();
				if (actor != nullptr && actor->GetUID() == uid) {
					pFoundActor = actor;
				}
				++actorIterator;
			}
		}
	}
	struct CAutoPtr_ILifeActor_int_ result = {};   // null: GetActor-style out-params leave it unwritten on a miss
	result.m_pPointer = pFoundActor;
	return result;
}

// 0x1d7768 lifeSystemSearch::FindActorFromVehicleInstance
struct CAutoPtr_ILifeActor_int_ lifeSystemSearch__FindActorFromVehicleInstance(struct CAutoPtr_ILifeInstance_Vehicle_int_ pVehicleInstance) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_ILifeActor_int_ pFoundActor;
	// uint32 numEvents;
	// uint i;
	// struct CAutoPtr_CLifeEventData_int_ pData;
	// struct LifeActorIterator actorIterator;
	CLifeEventDataManager *manager = (CLifeEventDataManager *)_7hamster_g_aSingletons[0xa9];
	ILifeActor *pFoundActor = nullptr;
	uint32 numEvents = manager->GetNumLifeEvents();
	for (uint i = 0; i < numEvents && pFoundActor == nullptr; ) {
		struct CAutoPtr_CLifeEventData_int_ pData = manager->GetLifeEventData(i);
		i++;
		if (pData.m_pPointer != nullptr) {
			struct CAutoPtr_ILifeActorCollection_int_ collection;
			collection.m_pPointer = pData.m_pPointer->m_dataObjects.m_actors.m_pPointer->m_pCollection;
			LifeActorIterator actorIterator(collection);
			while (!actorIterator.IsDone() && pFoundActor == nullptr) {
				ILifeActor *actor = actorIterator.GetActor();
				if (actor != nullptr && actor->hamsterFactoryType() == (EFactoryType)0x6f &&   // EFactoryType_LifeActor_Vehicle
				    static_cast<CLifeActor_Vehicle *>(actor)->m_piVehicleInstance.m_pPointer == pVehicleInstance.m_pPointer) {
					pFoundActor = actor;
				}
				++actorIterator;
			}
		}
	}
	struct CAutoPtr_ILifeActor_int_ result = {};   // null: GetActor-style out-params leave it unwritten on a miss
	result.m_pPointer = pFoundActor;
	return result;
}

// 0x1d7888 lifeSystemSearch::FindVehicleInstanceFromVehiclePtr
struct CAutoPtr_ILifeInstance_Vehicle_int_ lifeSystemSearch__FindVehicleInstanceFromVehiclePtr(struct CAutoPtr_const_IVehicle_int_ vehiclePtr) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32 numberOfLifeEvents;
	// unsigned int lifeEventIndex;
	// struct CLifeActorFactory *p;
	// struct CLifeActorFactory *from;
	// struct LifeActorIterator actorIterator;
	struct CAutoPtr_ILifeInstance_Vehicle_int_ result;
	result.m_pPointer = nullptr;
	if (vehiclePtr.m_pPointer == nullptr) return result;
	CLifeEventDataManager *manager = (CLifeEventDataManager *)_7hamster_g_aSingletons[0xa9];
	if (manager == nullptr) return result;
	uint32 numberOfLifeEvents = manager->GetNumLifeEvents();
	for (unsigned int lifeEventIndex = 0; lifeEventIndex < numberOfLifeEvents; lifeEventIndex++) {
		struct CAutoPtr_CLifeEventData_int_ pData = manager->GetLifeEventData(lifeEventIndex);
		if (pData.m_pPointer == nullptr) continue;
		struct CAutoPtr_ILifeActorCollection_int_ collection;
		collection.m_pPointer = pData.m_pPointer->m_dataObjects.m_actors.m_pPointer->m_pCollection;
		LifeActorIterator actorIterator(collection);
		while (!actorIterator.IsDone()) {
			ILifeActor *actor = actorIterator.GetActor();
			if (actor != nullptr && actor->hamsterFactoryType() == (EFactoryType)0x6f) {   // EFactoryType_LifeActor_Vehicle
				ILifeInstance_Vehicle *instance = static_cast<CLifeActor_Vehicle *>(actor)->m_piVehicleInstance.m_pPointer;
				if (instance != nullptr && instance->IVehiclePtr().m_pPointer == vehiclePtr.m_pPointer) {   // vtable[15]
					result.m_pPointer = instance;
					return result;   // ~LifeActorIterator runs first, as on the PS2
				}
			}
			++actorIterator;
		}
	}
	return result;
}

