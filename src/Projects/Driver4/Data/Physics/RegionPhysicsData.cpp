// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Data/Physics/RegionPhysicsData.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/Physics/RegionPhysicsData.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x15eac0 RegionPhysicsDataModule::RegisterData
void RegionPhysicsDataModule::RegisterData(struct CFileChunker *pFileChunker, uint32 nChunk) {
	// locals in the PS2 build (incl. inlined callees):
	// struct RegionPhysicsDataModule *pToCopy;
	// struct RegionPhysicsDataModule *from;
	// struct RegionPhysicsDataModule *p;
	// struct IChunkDataModule *from;
	// struct SpoolEvent event;
	// void *event;
	// struct SObserverData *iter;
	// size_t index;
	uint8 version = pFileChunker->GetChunkVersion(nChunk);
	if (version == 5) {
		BPstaticsHeader *header = (BPstaticsHeader *)pFileChunker->GetChunkData(nChunk);
		this->m_physics = header;
		// Serialised offsets (relative to the header) become pointers.
		if (header->m_PhysicsBPstaticsSize == 0) {
			header->_anon0.m_PhysicsBPstatics = nullptr;
		} else {
			header->_anon0.m_PhysicsBPstatics = (BPstatics *)((char *)header + (uintptr_t)header->_anon0.m_PhysicsBPstaticsOffset);
		}
		if (header->m_NonPhysicsBPstaticsSize == 0) {
			header->_anon8.m_NonPhysicsBPstatics = nullptr;
		} else {
			header->_anon8.m_NonPhysicsBPstatics = (BPstatics *)((char *)header + (uintptr_t)header->_anon8.m_NonPhysicsBPstaticsOffset);
		}
		BPstatics *phys = this->m_physics->_anon0.m_PhysicsBPstatics;
		if (phys != nullptr) {
			phys->_anon0.m_pStaticsQuadTree = (BPNode *)((char *)phys + (intptr_t)phys->_anon0.m_iStaticsQuadTreeOffset);
			if (phys->m_iNumStatics > 0) {
				phys->_anon8.m_pStaticInstance = (PHstaticObject *)((char *)phys + (intptr_t)phys->_anon8.m_iStaticInstanceOffset);
			} else {
				phys->_anon8.m_pStaticInstance = nullptr;
			}
		}
	}
	struct SpoolEvent event;
	event.m_event_type = ESpoolEvent_Registered;
	event.m_module.m_pPointer = this;
	{
		RegionPhysicsDataManager *mgr = (RegionPhysicsDataManager *)_7hamster_g_aSingletons[ESingletonType_RegionPhysicsDataManager];
		DataObservee_1_ *obs = mgr;
		size_t count = obs->m_observers.m_size;
		for (size_t i = 0; i < count; i++) {
			SObserverData &o = obs->m_observers.m_array[i];
			o.m_observer.m_pPointer->OnDataEvent(&event, o.m_user_data);
		}
	}
}

// 0x15ebf0 RegionPhysicsDataModule::UnRegisterData
void RegionPhysicsDataModule::UnRegisterData() {
	// locals in the PS2 build (incl. inlined callees):
	// struct RegionPhysicsDataModule *pToCopy;
	// struct RegionPhysicsDataModule *from;
	// struct RegionPhysicsDataModule *p;
	// struct IChunkDataModule *from;
	// struct SpoolEvent event;
	// void *event;
	// struct SObserverData *iter;
	// size_t index;
	struct SpoolEvent event;
	event.m_event_type = ESpoolEvent_Unregistered;
	event.m_module.m_pPointer = this;
	{
		RegionPhysicsDataManager *mgr = (RegionPhysicsDataManager *)_7hamster_g_aSingletons[ESingletonType_RegionPhysicsDataManager];
		DataObservee_1_ *obs = mgr;
		size_t count = obs->m_observers.m_size;
		for (size_t i = 0; i < count; i++) {
			SObserverData &o = obs->m_observers.m_array[i];
			o.m_observer.m_pPointer->OnDataEvent(&event, o.m_user_data);
		}
	}
	this->m_physics = nullptr;
}

