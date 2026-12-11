	Life__Node__Envrionment__TimeWatchNode__Class *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_MissionNodes_Small)) Life__Node__Envrionment__TimeWatchNode__Class;
	node->m_startHours = 0;
	node->m_startMins = 0;
	node->m_endHours = 0;
	node->m_endMins = 0;
	node->m_stateChanger.m_bInitialised = false;
	return node;
