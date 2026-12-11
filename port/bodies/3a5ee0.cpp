	Life__Node__Watch__WeaponDrawn__Class *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) Life__Node__Watch__WeaponDrawn__Class;
	node->m_lifeActor_CharacterPtr.m_pPointer = nullptr;
	node->m_stateChanger.m_bInitialised = false;
	node->m_value = false;
	return node;
