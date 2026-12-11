	for (unsigned int vehicleType = 0; vehicleType < 9; vehicleType++) {
		auto &vehicleList = m_AIVehicleList[vehicleType];
		if (index < vehicleList.m_allocator.m_size) {
			fixed_list_node_pointers *node = vehicleList.m_end.next;
			for (unsigned int skip = index; skip != 0; skip--) {
				node = node->next;
			}
			return &static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(node)->value;
		}
		index = index - vehicleList.m_allocator.m_size;
	}
	return nullptr;
