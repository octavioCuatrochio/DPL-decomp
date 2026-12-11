	Life__Node__Watch__Alerted__Class *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Medium)) Life__Node__Watch__Alerted__Class;
	node->m_lifeActor_CharacterPtrPatroler.m_pPointer = nullptr;
	node->m_lifeActor_CharacterPtrTarget.m_pPointer = nullptr;
	node->m_stateChanger.m_bInitialised = false;
	return node;
