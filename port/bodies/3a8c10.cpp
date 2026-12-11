	CLife_AIAntiTarget *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_Life_AIAntiTarget)) CLife_AIAntiTarget;
	node->m_pAITargetObject.m_pPointer = nullptr;
	node->m_pActor.m_pPointer = nullptr;
	node->m_pCharacter.m_pPointer = nullptr;
	node->m_refCount = 0;
	node->m_useSpoolHandler = false;
	return node;
