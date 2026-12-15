// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Data/Instances/InstanceData.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/Instances/InstanceData.cpp
#include "dpl.h"
#include "ps2_data.h"

// 0x15ef18 InstanceDataModule::RegisterData
void InstanceDataModule::RegisterData(struct CFileChunker *pFileChunker, uint32 nChunk) {
	struct InstanceDataHeader *data = (struct InstanceDataHeader *)pFileChunker->GetChunkData(nChunk);
	uint8 version = pFileChunker->GetChunkVersion(nChunk);
	if (version == 9) {
		this->m_instance_data = data;
		data->m_instances = dpl_reloc32(&data->m_instances, data->m_instances);   // PS2 in-place 32-bit pointer
	}
	struct SpoolEvent event;
	event.m_event_type = ESpoolEvent_Registered;
	event.m_module.m_pPointer = this;
	{
		InstanceDataManager *mgr = (InstanceDataManager *)_7hamster_g_aSingletons[ESingletonType_InstanceDataManager];
		DataObservee_30_ *obs = mgr;
		size_t count = obs->m_observers.m_size;
		for (size_t i = 0; i < count; i++) {
			SObserverData &o = obs->m_observers.m_array[i];
			o.m_observer.m_pPointer->OnDataEvent(&event, o.m_user_data);
		}
	}
	phResetInstanceTransformCache();
}

// 0x15eff8 InstanceDataModule::UnRegisterData
void InstanceDataModule::UnRegisterData() {
	struct SpoolEvent event;
	event.m_event_type = ESpoolEvent_Unregistered;
	event.m_module.m_pPointer = this;
	{
		InstanceDataManager *mgr = (InstanceDataManager *)_7hamster_g_aSingletons[ESingletonType_InstanceDataManager];
		DataObservee_30_ *obs = mgr;
		size_t count = obs->m_observers.m_size;
		for (size_t i = 0; i < count; i++) {
			SObserverData &o = obs->m_observers.m_array[i];
			o.m_observer.m_pPointer->OnDataEvent(&event, o.m_user_data);
		}
	}
	this->m_instance_data = (struct InstanceDataHeader *)0;
}
