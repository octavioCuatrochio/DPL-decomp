	unsigned int numberOfAIVehiclesInCylinder = 0;
	float centreX = position.m_x;
	float centreZ = position.m_z;
	fixed_list_node_pointers *listEnd = &m_AIVehicleList[vehicleType].m_end;
	for (fixed_list_node_pointers *node = listEnd->next;
		node != listEnd && numberOfAIVehiclesInCylinder < inCylinderAIVehicleAutoPtrArraySize;
		node = node->next) {
		AIVehicleClass &aiVehicle = static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(node)->value;
		MAv4 vehiclePosition = aiVehicle.position();
		if (position.m_y - heightTolerance < AP_F4(vehiclePosition.m_Vector)[1]
			&& AP_F4(vehiclePosition.m_Vector)[1] < position.m_y + heightTolerance) {
			float dx = centreX - AP_F4(vehiclePosition.m_Vector)[0];
			float dz = centreZ - AP_F4(vehiclePosition.m_Vector)[2];
			if (dx * dx + dz * dz < radiusSquared) {
				numberOfAIVehiclesInCylinder = numberOfAIVehiclesInCylinder + 1;
				*inCylinderAIVehicleAutoPtrArray = &aiVehicle;
				inCylinderAIVehicleAutoPtrArray = inCylinderAIVehicleAutoPtrArray + 1;
			}
		}
	}
	return numberOfAIVehiclesInCylinder;
