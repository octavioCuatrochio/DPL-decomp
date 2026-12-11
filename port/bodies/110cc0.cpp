	struct Entry {
		AIVirtualVehicleClass *virtualVehicle;
		float distanceSquared;
	};
	Entry entries[33];
	unsigned int size = 0;
	float radiusSquared = maxRadiusToConsider * maxRadiusToConsider;
	float zero = 0.0f;
	fixed_list_node_pointers *listEnd = &m_AIVehicleList[0].m_end;
	for (fixed_list_node_pointers *node = listEnd->next; node != listEnd; node = node->next) {
		AIVehicleClass &aiVehicle = static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(node)->value;
		if (aiVehicle.vehicleAutoPtr().m_pPointer != nullptr) {
			continue;
		}
		MAv4 vehiclePosition = aiVehicle.position();
		float dx = AP_F4(vehiclePosition.m_Vector)[0] - AP_F4(v4Position.m_Vector)[0];
		float dy = AP_F4(vehiclePosition.m_Vector)[1] - AP_F4(v4Position.m_Vector)[1];
		float dz = AP_F4(vehiclePosition.m_Vector)[2] - AP_F4(v4Position.m_Vector)[2];
		float dw = AP_F4(vehiclePosition.m_Vector)[3] - AP_F4(v4Position.m_Vector)[3];
		float distanceSquared = dx * dx + dy * dy + dz * dz + dw * dw;
		if (!(maxRadiusToConsider == zero || distanceSquared < radiusSquared)) {
			continue;
		}
		Entry candidate;
		candidate.virtualVehicle = aiVehicle.GetVirtualVehiclePtr();
		candidate.distanceSquared = distanceSquared;
		// upper bound: first entry strictly further away than the candidate
		unsigned int at = 0;
		while (at < size && !(candidate.distanceSquared < entries[at].distanceSquared)) {
			at++;
		}
		if (size == virtualVehiclePtrListSize) {
			if (at == size) {
				continue;
			}
			size = size - 1;
		}
		for (unsigned int move = size; move > at; move--) {
			entries[move] = entries[move - 1];
		}
		entries[at] = candidate;
		size = size + 1;
	}
	for (unsigned int i = 0; i < size; i++) {
		virtualVehiclePtrList[i].m_pPointer = entries[i].virtualVehicle;
	}
	return size;
