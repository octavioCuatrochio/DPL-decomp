// STATUS: PORTED untested: 0x1a6a98(Initialise: PS2 crashes on every random input (garbage count -> out-of-bounds); reviewed twice against asm: store length/pData, then for each of header->count 32-bit entries entry += pData (32-bit addu). The 4-byte entries cannot hold 64-bit host pointers, so the port adds the low 32 bits of the base)
// bucket: auto   PS2 file: Projects/Driver4/Life/FrameWork/StringCollection.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/FrameWork/StringCollection.cpp
#include "dpl.h"

// 0x1a6a70 CStringCollection::~CStringCollection
CStringCollection::~CStringCollection() {
	// empty in original: the PS2 body only deletes `this` when (__in_chrg & 1); C++ emits that.
}

// 0x1a6a98 CStringCollection::Initialise
void CStringCollection::Initialise(void *pData, size_t length) {
	this->m_DataLength = length;
	this->m_pData = pData;
	struct StringCollectionHeader *header = (struct StringCollectionHeader *)pData;
	uint32 *iterator = (uint32 *)((char *)pData + 4);
	uint32 base = (uint32)(uintptr_t)pData;
	uint32 count = (uint32)header->count;
	while (iterator != (uint32 *)((char *)pData + count * 4 + 4)) {
		*iterator = *iterator + base;
		iterator = iterator + 1;
	}
}

// 0x1a6b08 CStringCollection::Release
void CStringCollection::Release() {
	this->m_pData = (void *)0;
}

// 0x1a6b10 CStringCollection::GetString
char *CStringCollection::GetString(size_t index) {
	if (index < (size_t)*(uint32 *)this->m_pData) {
		uint32 offset = *(uint32 *)((char *)this->m_pData + (index + 1) * 4);
		return (char *)(uintptr_t)offset;
	}
	return (char *)0;
}
