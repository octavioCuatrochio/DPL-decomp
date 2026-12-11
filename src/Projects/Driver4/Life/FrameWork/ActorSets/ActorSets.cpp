// STATUS: PORTED
// bucket: auto   PS2 file: Projects/Driver4/Life/FrameWork/ActorSets/ActorSets.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Life/FrameWork/ActorSets/ActorSets.cpp
#include "dpl.h"

// 0x1a7b50 CActorSets::GetCollection
bool CActorSets::GetCollection(int index, struct CActorSetCollection &set) {
	if (index < 0 || index >= *(int *)this->m_pDataBlock) {
		return false;
	}
	struct CollectionHeader *pCollection = (struct CollectionHeader *)((char *)this->m_pDataBlock + 4);
	while (index = index - 1, index != -1) {
		pCollection = pCollection + pCollection->count + 1;
	}
	struct CActorSetCollection collection(pCollection, this->m_pActorFactory);
	set.m_currentState = collection.m_currentState;
	set.m_lastUpdateFrame = collection.m_lastUpdateFrame;
	set.m_pSetList = collection.m_pSetList;
	set.m_pActorFactory = collection.m_pActorFactory;
	return true;
}

// 0x1a7c58 CActorSets::~CActorSets
CActorSets::~CActorSets() {
	// empty in original: the PS2 body only deletes `this` when (__in_chrg & 1); C++ emits that.
}

// 0x1a7c80 CActorSets::Initialise
void CActorSets::Initialise(void *pData, size_t length) {
	this->m_DataLength = length;
	this->m_pDataBlock = pData;
}

// 0x1a7c90 CActorSets::Release
void CActorSets::Release() {
	this->m_pDataBlock = (void *)0;
}

// 0x1a7c98 CActorSets::SetActorFactory
void CActorSets::SetActorFactory(struct CAutoPtr_CLifeActorFactory_int_ pFactory) {
	this->m_pActorFactory.m_pPointer = pFactory.m_pPointer;
}
