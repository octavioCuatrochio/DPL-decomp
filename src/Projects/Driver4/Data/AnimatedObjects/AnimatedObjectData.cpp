// STATUS: PORTED
// note (regression 2026-12-11): RegisterData FAILs 1-2/40 only on StaticInstanceManager m_spooling_config.m_region_id, copied by the real (ticked) StaticInstanceManager through the m_instance_data/m_interior unions the tester fills as other types (see StaticInstanceManager note)
// bucket: auto   PS2 file: Projects/Driver4/Data/AnimatedObjects/AnimatedObjectData.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/AnimatedObjects/AnimatedObjectData.cpp
#include "dpl.h"
#include "ps2_data.h"

// 0x163270 AnimatedObjectDataModule::RegisterData
void AnimatedObjectDataModule::RegisterData(struct CFileChunker *pFileChunker, uint32 nChunk) {
	uint8 version = pFileChunker->GetChunkVersion(nChunk);
	if (version == 3) {
		struct Header *header = (struct Header *)pFileChunker->GetChunkData(nChunk);
		this->m_header = header;
		// Serialised offset (relative to the header start) becomes a pointer.
		header->m_anim_data = dpl_reloc32(header, header->m_anim_data);   // PS2 in-place 32-bit pointer
	}
	struct SpoolEvent event;
	event.m_event_type = ESpoolEvent_Registered;
	event.m_module.m_pPointer = this;
	{
		AnimatedObjectDataManager *mgr = (AnimatedObjectDataManager *)_7hamster_g_aSingletons[ESingletonType_AnimatedObjectDataManager];
		DataObservee_1_ *obs = mgr;
		size_t count = obs->m_observers.m_size;
		for (size_t i = 0; i < count; i++) {
			SObserverData &o = obs->m_observers.m_array[i];
			o.m_observer.m_pPointer->OnDataEvent(&event, o.m_user_data);
		}
	}
}

// 0x163340 AnimatedObjectDataModule::UnRegisterData
void AnimatedObjectDataModule::UnRegisterData() {
	struct SpoolEvent event;
	event.m_event_type = ESpoolEvent_Unregistered;
	event.m_module.m_pPointer = this;
	{
		AnimatedObjectDataManager *mgr = (AnimatedObjectDataManager *)_7hamster_g_aSingletons[ESingletonType_AnimatedObjectDataManager];
		DataObservee_1_ *obs = mgr;
		size_t count = obs->m_observers.m_size;
		for (size_t i = 0; i < count; i++) {
			SObserverData &o = obs->m_observers.m_array[i];
			o.m_observer.m_pPointer->OnDataEvent(&event, o.m_user_data);
		}
	}
	this->m_header = (struct Header *)0;
}

// 0x163428 AnimatedObjectDataModule::GetAnimatedObjectData
struct AnimData *AnimatedObjectDataModule::GetAnimatedObjectData(PI_MODEL_HANDLE model_handle) {
	struct AnimData *first = dpl_ptr32<struct AnimData>(this->m_header->m_anim_data);
	struct AnimData *last = first + this->m_header->m_num_anim_data;
	PI_MODEL_HANDLE key;
	key.handle_m = model_handle.handle_m;
	struct AnimData *iter = __lower_bound_anim_obj__AnimData____PI_MATERIAL_HANDLE__int_(first, last, key, (int *)0);
	uint32 handle = iter->m_model_handle.handle_m;
	uint32 widened = ((handle >> 10) << 16) | (handle & 0x3ff);
	if (iter == last || widened != key.handle_m) {
		return (struct AnimData *)0;
	}
	return iter;
}
