	unsigned int numberOfVehicles = 0;
	for (unsigned int vehicleType = 0; vehicleType < 9; vehicleType++) {
		fixed_list_node_pointers *listEnd = &m_AIVehicleList[vehicleType].m_end;
		for (fixed_list_node_pointers *node = listEnd->next; node != listEnd; node = node->next) {
			AIVehicleClass &aiVehicle = static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(node)->value;
			unsigned int available = 0;
			if (aiVehicle.vehicleAutoPtr__c().m_pPointer != nullptr) {
				available = !aiVehicle.AIVehicleGetIsBorrowed();
			}
			numberOfVehicles = available + numberOfVehicles;
		}
	}
	return numberOfVehicles;
