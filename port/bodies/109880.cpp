	AIManagerAIVehicleAIManagerCharacterAndDriverDeleteAll(true, true);
	AICivilianCarManagerDelete(m_AICivilianCarManagerAutoPtr);
	m_AICivilianCarManagerAutoPtr = nullptr;
	residentAreaGetSingleton()->residentAreaRemoveResidentAreaChangedEvent(static_cast<ResidentAreaChangedEventAutoPtrClass>(this));
	residentAreaGetSingleton()->residentAreaRemoveResidentAreaChangedEvent(static_cast<ResidentAreaChangedEventAutoPtrClass>(m_AICivilianRoadMapAutoPtr));
	AICivilianRoadMapDelete(m_AICivilianRoadMapAutoPtr);
	m_AICivilianRoadMapAutoPtr = nullptr;
	CAutoPtr_IUserCommand_int_ userCommand;
	userCommand.m_pPointer = static_cast<IUserCommand *>(this);
	static_cast<CUserCommandProxy *>(_7hamster_g_aSingletons[0x10])->UnregisterCommand(userCommand);
	AIManagerSingletonExists = false;
	for (fixed_list_node_pointers *node = m_externalAIVehicleList.m_end.next; node != &m_externalAIVehicleList.m_end;) {
		fixed_list_node_pointers *next = node->next;
		static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(node)->value.~AIVehicleClass();
		node = next;
	}
	for (fixed_list_node_pointers *node = m_AIManagerCharacterList.m_end.next; node != &m_AIManagerCharacterList.m_end;) {
		fixed_list_node_pointers *next = node->next;
		static_cast<fixed_node_AIManagerCharacterClass_fuz__fixed_list_node_pointers_ *>(node)->value.~AIManagerCharacterClass();
		node = next;
	}
	for (int vehicleTypeIndex = 8; vehicleTypeIndex >= 0; vehicleTypeIndex--) {
		fixed_list_node_pointers &end = m_AIVehicleList[vehicleTypeIndex].m_end;
		for (fixed_list_node_pointers *node = end.next; node != &end;) {
			fixed_list_node_pointers *next = node->next;
			static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(node)->value.~AIVehicleClass();
			node = next;
		}
	}
