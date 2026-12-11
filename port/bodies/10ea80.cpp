	Enum vehicleType = NumberOf;
	AIVehicleAutoPtrClass leastSignificantVehicleAIVehicleAutoPtr = nullptr;
	CAutoPtr_SpoolCentre_int_ spoolCentre = ((SpoolManager *)_7hamster_g_aSingletons[0x4b])->spoolManagerPrimarySpoolCentre();
	if (spoolCentre.m_pPointer == nullptr) {
		// The PS2 code steps the vehicle type by two here, so only every other list is searched.
		for (int type = Civilian; type < NumberOf && leastSignificantVehicleAIVehicleAutoPtr == nullptr; type += 2) {
			fixed_list_node_pointers *listEnd = &m_AIVehicleList[type].m_end;
			for (fixed_list_node_pointers *node = listEnd->next; node != listEnd && leastSignificantVehicleAIVehicleAutoPtr == nullptr; node = node->next) {
				AIVehicleClass &aiVehicle = static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(node)->value;
				bool eligible;
				if (considerRealsOnly && aiVehicle.vehicleAutoPtr().m_pPointer == nullptr) {
					eligible = false;
				}
				else {
					eligible = !aiVehicle.AIVehicleGetIsBorrowed();
				}
				if (eligible) {
					leastSignificantVehicleAIVehicleAutoPtr = &aiVehicle;
					vehicleType = (Enum)type;
				}
			}
		}
	}
	else {
		MAv2 spoolCentrePosition = spoolCentre.m_pPointer->GetSpoolCentre();
		float centreX = spoolCentrePosition.m_Vector.v[0];
		float centreY = 0.0f;
		float centreZ = spoolCentrePosition.m_Vector.v[1];
		float largestDistanceSquared = 0.0f;
		for (int type = Civilian; type < NumberOf; type++) {
			fixed_list_node_pointers *listEnd = &m_AIVehicleList[type].m_end;
			for (fixed_list_node_pointers *node = listEnd->next; node != listEnd; node = node->next) {
				AIVehicleClass &aiVehicle = static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(node)->value;
				bool eligible;
				if (considerRealsOnly && aiVehicle.vehicleAutoPtr().m_pPointer == nullptr) {
					eligible = false;
				}
				else {
					eligible = !aiVehicle.AIVehicleGetIsBorrowed();
				}
				if (eligible) {
					MAv4 position = aiVehicle.position();
					float dx = AP_F4(position.m_Vector)[0] - centreX;
					float dy = AP_F4(position.m_Vector)[1] - centreY;
					float dz = AP_F4(position.m_Vector)[2] - centreZ;
					float distanceSquared = dx * dx + dy * dy + dz * dz;
					if (largestDistanceSquared < distanceSquared) {
						leastSignificantVehicleAIVehicleAutoPtr = &aiVehicle;
						largestDistanceSquared = distanceSquared;
						vehicleType = (Enum)type;
					}
				}
			}
		}
		if (leastSignificantVehicleAIVehicleAutoPtr == nullptr) {
			return false;
		}
	}
	if (leastSignificantVehicleAIVehicleAutoPtr == nullptr) {
		return false;
	}
	AIManagerAIVehicleDelete(leastSignificantVehicleAIVehicleAutoPtr, vehicleType);
	return true;
