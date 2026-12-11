	Life__Node__Helicopter__PathMove__Class *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) Life__Node__Helicopter__PathMove__Class;
	node->m_actorHelicopterPtr.m_pPointer = nullptr;
	node->m_actorPathPtr.m_pPointer = nullptr;
	node->m_bSuccessFired = false;
	return node;
