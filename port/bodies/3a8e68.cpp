	CLife_AITarget *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_Life_AITarget)) CLife_AITarget;
	node->m_pAITargetObject.m_pPointer = nullptr;
	node->m_pActor.m_pPointer = nullptr;
	node->m_pCharacter.m_pPointer = nullptr;
	node->m_refCount = 0;
	node->m_useSpoolHandler = false;
	return node;
