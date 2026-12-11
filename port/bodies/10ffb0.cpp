	for (unsigned int listIndex = 0; listIndex < 9; listIndex++) {
		unsigned int position = 0;
		while (position < m_AIVehicleList[listIndex].m_allocator.m_size) {
			fixed_list_node_pointers *node = m_AIVehicleList[listIndex].m_end.next;
			for (unsigned int skip = position; skip != 0; skip--) {
				node = node->next;
			}
			AIVehicleClass *aiVehicle = &static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(node)->value;
			bool deleteVehicle = !aiVehicle->AIVehicleGetIsBorrowed() || includingBorrowed;
			if (aiVehicle->AIVehicleGetHasEverBeenBorrowed()) {
				deleteVehicle = includingHasEverBorrowed && deleteVehicle;
			}
			if (deleteVehicle) {
				AIVehicleAutoPtrClass vehicleToDelete = aiVehicle;
				for (unsigned int vehicleType = Civilian; vehicleType < NumberOf; vehicleType++) {
					unsigned int numberOfVehicles = AIManagerNumberOfAIVehicles((Enum)vehicleType);
					bool deleted = false;
					for (unsigned int index = 0; index < numberOfVehicles; index++) {
						AIVehicleAutoPtrClass candidate = AIManagerAIVehicle((Enum)vehicleType, index);
						if (vehicleToDelete == candidate) {
							AIManagerAIVehicleDelete(vehicleToDelete, (Enum)vehicleType);
							vehicleToDelete = nullptr;
							deleted = true;
							break;
						}
					}
					if (deleted) {
						break;
					}
				}
			}
			else {
				position = position + 1;
			}
		}
	}
	while (m_AIManagerCharacterList.m_allocator.m_size != 0) {
		AIManagerCharacterDelete(static_cast<fixed_node_AIManagerCharacterClass_fuz__fixed_list_node_pointers_ *>(m_AIManagerCharacterList.m_end.next)->value);
	}
