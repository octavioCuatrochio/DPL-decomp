	Life__Node__Watch__TargetedByPlayer__Class *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) Life__Node__Watch__TargetedByPlayer__Class;
	node->targetType = eTargetTypeIsNotAvailable;
	node->m_numberOfUpdatesSinceGunmanTargetHackWasSuccessFul = 0x79;
	node->m_targetedActor.m_pPointer = nullptr;
	node->m_lifeActor_Targeter.m_pPointer = nullptr;
	node->m_stateChanger.m_bInitialised = false;
	return node;
