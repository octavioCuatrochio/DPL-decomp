// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Data/Attractor/AttractorSuperRegionDataModule.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/Attractor/AttractorSuperRegionDataModule.cpp
#include <cstdint>
#include "dpl.h"
#include "ps2_data.h"

// The model handle widened to a material handle: top 6 bits go to bit 16, low 10 bits stay.
static uint32 WidenHandle(uint16 handle) {
	return ((uint32)(handle >> 10) << 16) | (handle & 0x3ff);
}

// 0x163708 AttractorSuperRegionDataModule::RegisterData
void AttractorSuperRegionDataModule::RegisterData(struct CFileChunker *pFileChunker, uint32 nChunk) {
	if (pFileChunker->GetChunkVersion(nChunk) == 2) {
		struct SuperRegionDataHeader *header = (struct SuperRegionDataHeader *)pFileChunker->GetChunkData(nChunk);
		m_header = header;
		// Serialised offsets (relative to the header) become pointers.
		header->m_model_attractor = dpl_reloc32(header, header->m_model_attractor);   // PS2 in-place 32-bit pointers
		uint32_t i = 0;
		do {
			struct ModelAttractor &entry = dpl_ptr32<struct ModelAttractor>(header->m_model_attractor)[i];
			entry.m_attractor = dpl_reloc32(header, entry.m_attractor);
			i++;
		} while (header->m_num_model_attractors >= i);
	}
	if (m_header != nullptr) {
		if (m_header->m_combined_version != unsigned_int_attractor__impl__GetCombinedVersion_void_()) {
			m_header = nullptr;
		}
	}
}

// 0x1637c8 AttractorSuperRegionDataModule::GetModelAttractors
bool AttractorSuperRegionDataModule::GetModelAttractors(PI_MODEL_HANDLE model_handle, struct const_iterator_var &begin, struct const_iterator_var &end) {
	struct ModelAttractor *first = dpl_ptr32<struct ModelAttractor>(m_header->m_model_attractor);
	struct ModelAttractor *last = first + m_header->m_num_model_attractors;
	// Inlined here: __lower_bound (0x39b270).
	struct ModelAttractor *iter = first;
	int count = (int)(last - first);
	while (count > 0) {
		int half = count >> 1;
		if (WidenHandle(iter[half].m_model_handle.handle_m) < model_handle.handle_m) {
			iter += half + 1;
			count = count - half - 1;
		} else {
			count = half;
		}
	}
	uint32 found = WidenHandle(iter->m_model_handle.handle_m);
	if (iter == last || found != model_handle.handle_m) {
		return false;
	}
	begin.m_iter = dpl_ptr32<struct attractor__Base>(iter->m_attractor);
	end.m_iter = dpl_ptr32<struct attractor__Base>(iter[1].m_attractor);
	return true;
}
