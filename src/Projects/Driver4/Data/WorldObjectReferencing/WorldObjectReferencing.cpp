// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Data/WorldObjectReferencing/WorldObjectReferencing.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Data/WorldObjectReferencing/WorldObjectReferencing.cpp
#include "dpl.h"

// 0x1660f8 CWorldObjectReferencing::RegisterData
void CWorldObjectReferencing::RegisterData(struct CFileChunker *pFileChunker, uint32 nChunk) {
	if (pFileChunker->GetChunkVersion(nChunk) == 1) {
		m_pWORMSLookup = (struct SWORMSLookup *)pFileChunker->GetChunkData(nChunk);
		// The entries follow the header (a class-static pointer).
		_Q211WORMSLookup12SWORMSLookup_m_paWORMSLookupData = (struct SWORMSData *)(m_pWORMSLookup + 1);
	}
}

// 0x166168 CWorldObjectReferencing::UnRegisterData
void CWorldObjectReferencing::UnRegisterData() {
	// empty in original
}

// 0x166170 CWorldObjectReferencing::GetWorldObjectInfo
struct SWORMSData *CWorldObjectReferencing::GetWorldObjectInfo(struct SMD5Key &key) {
	struct SWORMSLookup *lookup = m_pWORMSLookup;
	if (lookup == nullptr || lookup->m_nWORMSEntryMax == 0) {
		return nullptr;
	}
	struct SWORMSData *entry = _Q211WORMSLookup12SWORMSLookup_m_paWORMSLookupData;
	uint32_t nLoop = 0;
	do {
		struct SMD5Key theKey;
		for (int i = 0; i < 16; i++) {
			theKey.key[i] = entry->m_key[i];
		}
		bool equal = true;
		for (int i = 0; i < 16; i++) {
			if (theKey.key[i] != key.key[i]) {
				equal = false;
				break;
			}
		}
		if (equal) {
			return entry;
		}
		nLoop++;
		entry++;
	} while (nLoop < lookup->m_nWORMSEntryMax);
	return nullptr;
}
