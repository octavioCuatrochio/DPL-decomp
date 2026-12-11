	CLife_AIPursuer *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_Life_AIPursuer)) CLife_AIPursuer;
	node->m_pPursuer.m_pPointer = nullptr;
	node->m_usedCount = 0;
	return node;
