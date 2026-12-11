	Life__Node__Character__DrawWeapon__Class *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) Life__Node__Character__DrawWeapon__Class;
	node->m_lifeActor_CharacterPtr.m_pPointer = nullptr;
	node->m_stateChanger.m_bInitialised = false;
	return node;
