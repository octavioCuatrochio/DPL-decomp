	unsigned int counter = 0;
	for (unsigned int vehicleType = 0; vehicleType < 9; vehicleType++) {
		fixed_list_node_pointers *listEnd = &m_AIVehicleList[vehicleType].m_end;
		for (fixed_list_node_pointers *node = listEnd->next; node != listEnd; node = node->next) {
			AIVehicleClass &aiVehicle = static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(node)->value;
			bool available = false;
			if (aiVehicle.vehicleAutoPtr().m_pPointer != nullptr) {
				available = !aiVehicle.AIVehicleGetIsBorrowed();
			}
			if (available) {
				bool wanted = index == counter;
				counter = counter + 1;
				if (wanted) {
					return aiVehicle.vehicleAutoPtr();
				}
			}
		}
	}
	CAutoPtr_IVehicle_int_ none;
	none.m_pPointer = nullptr;
	return none;
