	CTankBehaviour_InputMap *node = new (hamster__cage_detail__AllocateCageSlot(ECageType_InputMaps)) CTankBehaviour_InputMap;
	node->m_piBase.m_pPointer = nullptr;
	node->m_piVehicle.m_pPointer = nullptr;
	node->m_fire = false;
	return node;
