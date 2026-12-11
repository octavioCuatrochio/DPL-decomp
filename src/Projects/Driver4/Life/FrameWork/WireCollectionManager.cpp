// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/FrameWork/WireCollectionManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/FrameWork/WireCollectionManager.cpp
#include "dpl.h"

// 0x1a72e8 CWireCollectionManager::GetCollection
bool CWireCollectionManager::GetCollection(int ident, struct WireCollection &collection) {
	if (ident < 0 || *(int *)m_pDataBlock <= ident) {
		return false;
	}
	struct WireCollectionHeader *list = (struct WireCollectionHeader *)((int *)m_pDataBlock + 1);
	while (--ident != -1) {
		list += list->count + 1;
	}
	{
		struct WireCollection temp(list, m_pNodeFactory);
		collection = temp;
	}
	return true;
}

// 0x1a73d0 CWireCollectionManager::~CWireCollectionManager
CWireCollectionManager::~CWireCollectionManager() {
	// empty in original
}

// 0x1a73f8 CWireCollectionManager::Initialise
void CWireCollectionManager::Initialise(void *pDataBlock, size_t length) {
	m_pDataBlock = pDataBlock;
	m_DataLength = length;
}

// 0x1a7408 CWireCollectionManager::Release
void CWireCollectionManager::Release() {
	m_pDataBlock = nullptr;
}

// 0x1a7410 CWireCollectionManager::SetLifeEventData
void CWireCollectionManager::SetLifeEventData(struct CLifeNodeFactory *pNodeFactory) {
	m_pNodeFactory = pNodeFactory;
}
