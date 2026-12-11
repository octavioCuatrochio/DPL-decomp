	CAutoPtr_ICharacter_int_ noCharacter;
	noCharacter.m_pPointer = nullptr;
	for (unsigned int vehicleType = 0; vehicleType < 9; vehicleType++) {
		fixed_list_node_pointers *listEnd = &m_AIVehicleList[vehicleType].m_end;
		for (fixed_list_node_pointers *node = listEnd->next; node != listEnd; node = node->next) {
			static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(node)->value.setClimbingCharacter(noCharacter);
		}
	}
	fixed_list_node_pointers *externalEnd = &m_externalAIVehicleList.m_end;
	for (fixed_list_node_pointers *node = externalEnd->next; node != externalEnd; node = node->next) {
		static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(node)->value.setClimbingCharacter(noCharacter);
	}
