// STATUS: PORTED
// note (regression 2026-12-11): RegisterData 1/40 FAIL only on StaticInstanceManager m_spooling_config.m_region_id, copied by the real (ticked) StaticInstanceManager through unions the tester fills as other types
// bucket: auto   PS2 file: Projects/Driver4/Data/SceneData/InteriorSceneDataModule.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/SceneData/InteriorSceneDataModule.cpp
#include "dpl.h"
#include "ps2_data.h"

// 0x163888 InteriorSceneDataModule::RegisterData
void InteriorSceneDataModule::RegisterData(struct CFileChunker *pFileChunker, uint32 nChunk) {
	uint8 version = pFileChunker->GetChunkVersion(nChunk);
	if (version == 2) {
		struct SInteriorHeader *header = (struct SInteriorHeader *)pFileChunker->GetChunkData(nChunk);
		this->m_scene_data = header;
		// Serialised offsets (relative to the header) become 32-bit pointers in place (ps2_data.h).
		header->m_room = dpl_reloc32(header, header->m_room);
		header->m_instance_indices = dpl_reloc32(header, header->m_instance_indices);
		header->m_portal = dpl_reloc32(header, header->m_portal);
		header->m_camera_box = dpl_reloc32(header, header->m_camera_box);
		header->ConvertCameraBoxen();
	}
	struct SpoolEvent__96_9787 event;
	event.m_event_type = ESpoolEvent_Registered;
	event.m_module.m_pPointer = this;
	event.m_module_type = EFactoryType_InteriorSceneDataModule;
	{
		SceneDataManager *mgr = (SceneDataManager *)_7hamster_g_aSingletons[0x3e];
		SObserverData *it = &mgr->m_observers.m_array[0];
		SObserverData *end = it + mgr->m_observers.m_size;
		for (; it != end; ++it) {
			it->m_observer.m_pPointer->OnDataEvent(&event, it->m_user_data);
		}
	}
}

// 0x163990 InteriorSceneDataModule::UnRegisterData
void InteriorSceneDataModule::UnRegisterData() {
	struct SpoolEvent__96_9787 event;
	event.m_event_type = ESpoolEvent_Unregistered;
	event.m_module.m_pPointer = this;
	event.m_module_type = EFactoryType_InteriorSceneDataModule;
	{
		SceneDataManager *mgr = (SceneDataManager *)_7hamster_g_aSingletons[0x3e];
		SObserverData *it = &mgr->m_observers.m_array[0];
		SObserverData *end = it + mgr->m_observers.m_size;
		for (; it != end; ++it) {
			it->m_observer.m_pPointer->OnDataEvent(&event, it->m_user_data);
		}
	}
	this->m_scene_data = (struct SInteriorHeader *)0;
}
