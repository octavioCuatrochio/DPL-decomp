	unsigned int count = 0;
	for (unsigned int vehicleType = 0; vehicleType < 9; vehicleType++) {
		fixed_list_node_pointers *listEnd = &m_AIVehicleList[vehicleType].m_end;
		for (fixed_list_node_pointers *node = listEnd->next; node != listEnd; node = node->next) {
			AIVehicleClass &aiVehicle = static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(node)->value;
			CAutoPtr_IVehicle_int_ vehicleAutoPtr = aiVehicle.vehicleAutoPtr();
			CAutoPtr_const_IVehicleSpecification_int_ specification;
			if (vehicleAutoPtr.m_pPointer == nullptr) {
				specification.m_pPointer = aiVehicle.GetVirtualVehiclePtr()->m_piVehicleSpecification.m_pPointer;
			}
			else {
				specification = vehicleAutoPtr.m_pPointer->GetSpecification();
			}
			if (vehicleTypeID == ((CVehicleSpecification *)specification.m_pPointer)->GetVehicleType()) {
				count = count + 1;
			}
		}
	}
	return count;
