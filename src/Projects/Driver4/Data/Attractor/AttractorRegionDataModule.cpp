// STATUS: PORTED untested: 0x1635a8(PS2 crashed on random in-place kd_tree pointers, reviewed vs asm)
// bucket: vecmath   PS2 file: Projects/Driver4/Data/Attractor/AttractorRegionDataModule.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/Attractor/AttractorRegionDataModule.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "ps2_data.h"

// 0x1634e8 AttractorRegionDataModule::RegisterData
void AttractorRegionDataModule::RegisterData(struct CFileChunker *pFileChunker, uint32 nChunk) {
	// locals in the PS2 build (incl. inlined callees):
	// uint32_t i;
	RegionDataHeader *header;
	uint8 version = pFileChunker->GetChunkVersion(nChunk);
	if (version == 2) {
		header = (RegionDataHeader *)pFileChunker->GetChunkData(nChunk);
		this->m_header = header;
		// offsets are relative to the header start (&m_kd_tree); relocated in place
		header->m_kd_tree = dpl_reloc32(&header->m_kd_tree, header->m_kd_tree);
		uint32_t i = 0;
		do {
			i = i + 1;
			uint32_t *slot = dpl_ptr32<uint32_t>(header->m_kd_tree) + (i - 1);
			*slot = dpl_reloc32(&header->m_kd_tree, *slot);
		} while (i <= header->m_num_kd_trees);
		header = this->m_header;
	} else {
		header = this->m_header;
	}
	if (header != nullptr) {
		uint32_t combined = unsigned_int_attractor__impl__GetCombinedVersion_void_();
		if (header->m_combined_version != combined) {
			this->m_header = nullptr;
		}
	}
}

// 0x1635a8 AttractorRegionDataModule::FindAttractors
void AttractorRegionDataModule::FindAttractors(struct Search &search, struct AccessorObjectBase &accessor) {
	// locals in the PS2 build (incl. inlined callees):
	// struct const_iterator first;
	// struct const_iterator last;
	const_iterator first;
	const_iterator last;
	Search_2___94_10335 kdSearch;
	EAttractorType type = search.m_type;
	uint32_t firstWord = dpl_ptr32<uint32_t>(this->m_header->m_kd_tree)[type];
	first.m_iter = (uint8_t *)(uintptr_t)firstWord;
	first.m_size = unsigned_int_attractor__impl__GetSize_void_(type);
	first.m_type = type;
	type = search.m_type;
	uint32_t lastWord = dpl_ptr32<uint32_t>(this->m_header->m_kd_tree)[(uint32_t)type + 1];
	last.m_iter = (uint8_t *)(uintptr_t)lastWord;
	last.m_size = unsigned_int_attractor__impl__GetSize_void_(type);
	last.m_type = type;
	kdSearch.m_where[0] = AP_F4(search.m_where.m_Vector)[0];
	kdSearch.m_where[1] = AP_F4(search.m_where.m_Vector)[2];
	kdSearch.m_radius = search.m_radius;
	void_kdtree__Find_2__attractor__const_iterator__attractor__AccessorObjectBase_(first, last, kdSearch, accessor);
}
