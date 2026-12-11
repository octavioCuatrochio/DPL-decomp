// STATUS: PORTED
// note (regression 2026-12-11): RegisterData FAILs 1-2/40 only on StaticInstanceManager m_spooling_config.m_region_id, copied by the real (ticked) StaticInstanceManager through the m_instance_data/m_interior unions the tester fills as other types (see StaticInstanceManager note)
// bucket: auto   PS2 file: Projects/Driver4/Data/Physics/SuperRegionPhysicsData.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/Physics/SuperRegionPhysicsData.cpp
#include "dpl.h"
#include "ps2_data.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x15ecf8 SuperRegionPhysicsDataModule::RegisterData
void SuperRegionPhysicsDataModule::RegisterData(struct CFileChunker *pFileChunker, uint32 nChunk) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SuperRegionPhysicsDataModule *pToCopy;
	// struct SuperRegionPhysicsDataModule *from;
	// struct SuperRegionPhysicsDataModule *p;
	// struct IChunkDataModule *from;
	// struct SpoolEvent event;
	// void *event;
	// struct SObserverData *iter;
	// size_t index;
	uint8 version = pFileChunker->GetChunkVersion(nChunk);
	if (version == 3) {
		SPhysicsDataHeader *hdr = (SPhysicsDataHeader *)pFileChunker->GetChunkData(nChunk);
		this->m_physics = hdr;
		hdr->_anon4.m_model_list = dpl_reloc32(hdr, hdr->_anon4.m_model_list_offset);   // 32-bit pointer in place (ps2_data.h)
		phResolveModels(dpl_ptr32<char>(this->m_physics->_anon4.m_model_list), (MMmodelList **)&this->m_physics->_anon4.m_model_list);
		phRegisterModelList(g_physics_engine, dpl_ptr32<MMmodelList>(this->m_physics->_anon4.m_model_list), this->m_physics->_anon0.m_super_region_index);
	}
	struct SpoolEvent event;
	event.m_event_type = ESpoolEvent_Registered;
	event.m_module.m_pPointer = this;
	{
		SuperRegionPhysicsDataManager *mgr = (SuperRegionPhysicsDataManager *)_7hamster_g_aSingletons[ESingletonType_SuperRegionPhysicsDataManager];
		DataObservee_1_ *obs = mgr;
		size_t count = obs->m_observers.m_size;
		for (size_t i = 0; i < count; i++) {
			SObserverData &o = obs->m_observers.m_array[i];
			o.m_observer.m_pPointer->OnDataEvent(&event, o.m_user_data);
		}
	}
}

// 0x15edf0 SuperRegionPhysicsDataModule::UnRegisterData
void SuperRegionPhysicsDataModule::UnRegisterData() {
	// locals in the PS2 build (incl. inlined callees):
	// struct SuperRegionPhysicsDataModule *pToCopy;
	// struct SuperRegionPhysicsDataModule *from;
	// struct SuperRegionPhysicsDataModule *p;
	// struct IChunkDataModule *from;
	// struct SpoolEvent event;
	// void *event;
	// struct SObserverData *iter;
	// size_t index;
	struct SpoolEvent event;
	event.m_event_type = ESpoolEvent_Unregistered;
	event.m_module.m_pPointer = this;
	{
		SuperRegionPhysicsDataManager *mgr = (SuperRegionPhysicsDataManager *)_7hamster_g_aSingletons[ESingletonType_SuperRegionPhysicsDataManager];
		DataObservee_1_ *obs = mgr;
		size_t count = obs->m_observers.m_size;
		for (size_t i = 0; i < count; i++) {
			SObserverData &o = obs->m_observers.m_array[i];
			o.m_observer.m_pPointer->OnDataEvent(&event, o.m_user_data);
		}
	}
	phUnregisterModelList(g_physics_engine, (MMmodelList *)this->m_physics->_anon4.m_model_list, this->m_physics->_anon0.m_super_region_index);
	this->m_physics = (struct SPhysicsDataHeader *)0;
	phResetObjectCache();
}

