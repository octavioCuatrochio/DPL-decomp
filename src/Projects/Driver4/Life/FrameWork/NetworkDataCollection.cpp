// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/FrameWork/NetworkDataCollection.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/FrameWork/NetworkDataCollection.cpp
#include "dpl.h"

// 0x1a51d8 CNetworkDataCollection::~CNetworkDataCollection
CNetworkDataCollection::~CNetworkDataCollection() {
	// empty in original: the PS2 body only deletes `this` when (__in_chrg & 1); C++ emits that.
}

// 0x1a5200 CNetworkDataCollection::Initialise
void CNetworkDataCollection::Initialise(void *pData, size_t length) {
	this->m_DataLength = length;
	this->m_pRawData = pData;
}

// 0x1a5218 CNetworkDataCollection::Reset
void CNetworkDataCollection::Reset() {
	this->m_DataLength = 0;
	this->m_pRawData = (void *)0;
}
