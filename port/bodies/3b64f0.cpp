	CPlayerVehicleBehaviour *behaviour = new (hamster__cage_detail__AllocateCageSlot(ECageType_PlayerVehicleBehaviour)) CPlayerVehicleBehaviour;
	creator_function_return_type inputMap = hamster__CreateObject(EFactoryType_InputMap);
	hamster__GetFactoryName(EFactoryType_InputMap);
	behaviour->m_piInputMap.m_pPointer = static_cast<IInputMap *>(inputMap);
	return behaviour;
