	TVehicleAndDistanceVector vDistances;
	vDistances.m_size = 0;
	float radiusSquared = fRadius * fRadius;
	for (size_t i = 0; i != m_vVehicles.m_size; i++) {
		IVehicle *vehicle = m_vVehicles.m_array[i].piVehicle.m_pPointer;
		if (vehicle == nullptr) {
			continue;
		}
		MAv4 position = vehicle->GetPosition();
		float dx = AP_F4(position.m_Vector)[0] - AP_F4(v4Position.m_Vector)[0];
		float dz = AP_F4(position.m_Vector)[2] - AP_F4(v4Position.m_Vector)[2];
		float distanceSquared = dx * dx + dz * dz;
		if (fRadius == 0.0f || distanceSquared < radiusSquared) {
			SVehicleAndDistance entry;
			entry.piVehicle.m_pPointer = vehicle;
			entry.fDistanceSquared = distanceSquared;
			// first element that is further away than the new one (keeps the list sorted by distance)
			SVehicleAndDistance *at = &vDistances.m_array[0];
			SVehicleAndDistance *end = at + vDistances.m_size;
			while (at != end && !(entry.fDistanceSquared < at->fDistanceSquared)) {
				at++;
			}
			if (vDistances.m_size == nMaxVehiclesToReturn) {
				if (at != end) {
					vDistances.m_size = vDistances.m_size - 1;
					vDistances.insert(at, entry);
				}
			} else {
				vDistances.insert(at, entry);
			}
		}
	}
	for (size_t i = 0; i != vDistances.m_size; i++) {
		pVehicles[i] = vDistances.m_array[i].piVehicle;
	}
	return vDistances.m_size;
