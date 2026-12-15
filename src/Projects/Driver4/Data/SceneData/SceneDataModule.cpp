// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Data/SceneData/SceneDataModule.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/SceneData/SceneDataModule.cpp
#include "dpl.h"
#include "ps2_data.h"

// 0x163cb8 SceneDataModule::RegisterData
void SceneDataModule::RegisterData(struct CFileChunker *pFileChunker, uint32 nChunk) {
	uint8 version = pFileChunker->GetChunkVersion(nChunk);
	if (version == 1) {
		struct QuadTree *tree = (struct QuadTree *)pFileChunker->GetChunkData(nChunk);
		this->m_scene_data = tree;
		// Serialised offsets (relative to the header start) become pointers.
		tree->_anon0.m_quad_tree = dpl_reloc32(tree, tree->_anon0.m_quad_tree_offset);   // PS2 in-place 32-bit pointers
		if (tree->m_num_instances == 0) {
			tree->_anon4.m_instance = 0;
		} else {
			tree->_anon4.m_instance = dpl_reloc32(tree, tree->_anon4.m_instance_offset);
		}
	}
	struct SpoolEvent__96_9787 event;
	event.m_module_type = EFactoryType_SceneDataModule;
	event.m_event_type = ESpoolEvent_Registered;
	event.m_module.m_pPointer = this;
	{
		SceneDataManager *mgr = (SceneDataManager *)_7hamster_g_aSingletons[ESingletonType_SceneDataManager];
		DataObservee_1_ *obs = mgr;
		size_t count = obs->m_observers.m_size;
		for (size_t i = 0; i < count; i++) {
			SObserverData &o = obs->m_observers.m_array[i];
			o.m_observer.m_pPointer->OnDataEvent(&event, o.m_user_data);
		}
	}
}

// 0x163db8 SceneDataModule::UnRegisterData
void SceneDataModule::UnRegisterData() {
	struct SpoolEvent__96_9787 event;
	event.m_module_type = EFactoryType_SceneDataModule;
	event.m_event_type = ESpoolEvent_Unregistered;
	event.m_module.m_pPointer = this;
	{
		SceneDataManager *mgr = (SceneDataManager *)_7hamster_g_aSingletons[ESingletonType_SceneDataManager];
		DataObservee_1_ *obs = mgr;
		size_t count = obs->m_observers.m_size;
		for (size_t i = 0; i < count; i++) {
			SObserverData &o = obs->m_observers.m_array[i];
			o.m_observer.m_pPointer->OnDataEvent(&event, o.m_user_data);
		}
	}
	this->m_scene_data = (struct QuadTree *)0;
}
