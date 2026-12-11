	Life__Node__Watch__FacedByPlayer__Class *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) Life__Node__Watch__FacedByPlayer__Class;
	node->m_lifeActor_Targeted.m_pPointer = nullptr;
	node->m_lifeActor_Targeter.m_pPointer = nullptr;
	node->m_stateChanger.m_bInitialised = false;
	return node;
