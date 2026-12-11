// STATUS: PORTED untested: 0x15f880(PS2 crashed every trial; reviewed against asm)
// bucket: auto   PS2 file: Projects/Driver4/Data/Props/PropData.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/Props/PropData.cpp
#include "dpl.h"
#include "ps2_data.h"

// 0x15f6a0 PropDataModule::RegisterData
void PropDataModule::RegisterData(struct CFileChunker *pFileChunker, uint32 nChunk) {
	uint8 version = pFileChunker->GetChunkVersion(nChunk);
	if (version == 1) {
		struct SDataHeader *data = (struct SDataHeader *)pFileChunker->GetChunkData(nChunk);
		this->m_header = data;
		// Serialised offsets (relative to the header) become 32-bit pointers in place (ps2_data.h).
		data->m_prop = dpl_reloc32(data, data->m_prop);
		data->m_fragment = dpl_reloc32(data, data->m_fragment);
		data->m_break_behaviour = dpl_reloc32(data, data->m_break_behaviour);
		data->m_mass_properties = dpl_reloc32(data, data->m_mass_properties);
	}
	struct SpoolEvent event;
	event.m_event_type = ESpoolEvent_Registered;
	event.m_module.m_pPointer = this;
	{
		PropDataManager *mgr = (PropDataManager *)_7hamster_g_aSingletons[ESingletonType_PropDataManager];
		DataObservee_1_ *obs = mgr;
		size_t count = obs->m_observers.m_size;
		for (size_t i = 0; i < count; i++) {
			SObserverData &o = obs->m_observers.m_array[i];
			o.m_observer.m_pPointer->OnDataEvent(&event, o.m_user_data);
		}
	}
}

// 0x15f798 PropDataModule::UnRegisterData
void PropDataModule::UnRegisterData() {
	struct SpoolEvent event;
	event.m_event_type = ESpoolEvent_Unregistered;
	event.m_module.m_pPointer = this;
	{
		PropDataManager *mgr = (PropDataManager *)_7hamster_g_aSingletons[ESingletonType_PropDataManager];
		DataObservee_1_ *obs = mgr;
		size_t count = obs->m_observers.m_size;
		for (size_t i = 0; i < count; i++) {
			SObserverData &o = obs->m_observers.m_array[i];
			o.m_observer.m_pPointer->OnDataEvent(&event, o.m_user_data);
		}
	}
	this->m_header = (struct SDataHeader *)0;
}

// 0x15f880 PropDataModule::GetPropData
bool PropDataModule::GetPropData(PI_MODEL_HANDLE model_handle, struct prop__CPropData &prop_data) {
	struct SPropData *first = dpl_ptr32<struct SPropData>(this->m_header->m_prop);
	struct SPropData *last = first + this->m_header->m_num_props;
	// Inlined here: __lower_bound (0x39a1c8).
	struct SPropData *iter = first;
	int count = (int)(last - first);
	while (count > 0) {
		int half = count >> 1;
		uint32 widened = ((uint32)(iter[half].m_unsmashed_model_handle.handle_m >> 10) << 16) |
		                 (uint32)(iter[half].m_unsmashed_model_handle.handle_m & 0x3ff);
		if (widened < model_handle.handle_m) {
			iter += half + 1;
			count = count - half - 1;
		} else {
			count = half;
		}
	}
	uint32 found = ((uint32)(iter->m_unsmashed_model_handle.handle_m >> 10) << 16) |
	               (uint32)(iter->m_unsmashed_model_handle.handle_m & 0x3ff);
	if (iter == last || found != model_handle.handle_m) {
		return false;
	}
	prop_data.Set(this->m_header, iter);
	return true;
}
