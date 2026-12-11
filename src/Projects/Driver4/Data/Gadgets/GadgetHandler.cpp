// STATUS: PORTED intended: PC sizes (RegisterData writes the lookup pointer into the chunk blob as a PC 8-byte field; differs only in those blob bytes on ~2% trials)
// bucket: auto   PS2 file: Projects/Driver4/Data/Gadgets/GadgetHandler.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/Gadgets/GadgetHandler.cpp
#include "dpl.h"

// 0x165fc0 CGadgetHandler::GetGadgetModelHandle
struct PI_HANDLE CGadgetHandler::GetGadgetModelHandle(uint assetID) {
	struct PI_HANDLE handle;
	handle.handle_m = 0xffff;
	if (m_bGadgetDataLoaded) {
		uint32_t entryMax = m_pGadgetLookup->m_nGadgetEntryMax;
		if (entryMax != 0) {
			struct SGadgetEntry *entry = m_pGadgetLookup->m_paGadgetLookupData;
			uint32_t i = 0;
			do {
				i++;
				if (entry->m_nGadgetID == assetID) {
					handle.handle_m = entry->m_nModelReference;
					return handle;
				}
				entry++;
			} while (i < entryMax);
		}
		handle.handle_m = _12GadgetLookup_PI_HANDLE_INVALID.handle_m;
	}
	return handle;
}

// 0x166018 CGadgetHandler::CreateModule
struct CAutoPtr_IChunkDataModule_int_ CGadgetHandler::CreateModule() {
	struct CAutoPtr_IChunkDataModule_int_ module;
	module.m_pPointer = static_cast<IChunkDataModule *>(this);
	return module;
}

// 0x166028 CGadgetHandler::DeleteModule
void CGadgetHandler::DeleteModule(struct CAutoPtr_IChunkDataModule_int_ &piModule) {
	// empty in original
}

// 0x166030 CGadgetHandler::RegisterData
void CGadgetHandler::RegisterData(struct CFileChunker *pFileChunker, uint32 nChunk) {
	if (pFileChunker->GetChunkVersion(nChunk) == 1) {
		m_bGadgetDataLoaded = true;
		struct SGadgetLookup *lookup = (struct SGadgetLookup *)pFileChunker->GetChunkData(nChunk);
		m_pGadgetLookup = lookup;
		lookup->m_paGadgetLookupData = (struct SGadgetEntry *)(lookup + 1);
	}
}

// 0x1660a0 CGadgetHandler::UnRegisterData
void CGadgetHandler::UnRegisterData() {
	m_bGadgetDataLoaded = false;
}
