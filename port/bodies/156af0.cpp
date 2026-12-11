	if (MaximumReturnNumber == 0) {
		return 0;
	}
	uint count = 0;
	for (size_t index = 0; index < m_tPedestrian.m_size; index++) {
		PedestrianClass *pedestrian = m_tPedestrian.m_array[index].m_pPointer;
		if (pedestrian == nullptr) {
			continue;
		}
		MAv4 pedestrianPosition = pedestrian->m_pCCharacter.m_pPointer->GetPosition();
		float dx = AP_F4(pedestrianPosition.m_Vector)[0] - AP_F4(v4Position.m_Vector)[0];
		float dy = AP_F4(pedestrianPosition.m_Vector)[1] - AP_F4(v4Position.m_Vector)[1];
		float dz = AP_F4(pedestrianPosition.m_Vector)[2] - AP_F4(v4Position.m_Vector)[2];
		float dw = AP_F4(pedestrianPosition.m_Vector)[3] - AP_F4(v4Position.m_Vector)[3];
		float distanceSquared = dx * dx + dy * dy + dz * dz + dw * dw;
		if (!(rRadiusSquared == 0.0f || distanceSquared < rRadiusSquared)) {
			continue;
		}
		if (count < MaximumReturnNumber) {
			RETURNListPointer[count].m_pPointer = pedestrian;
			m_rRealArraySizeMAX_PEDESTRIANS[count] = distanceSquared;
			count = (count + 1) & 0xff;
		} else {
			// the list is full: replace an entry that is further away than this pedestrian
			float replacedDistance = 0.0f;
			uint replaceIndex = 0;
			bool replace = false;
			for (uint entry = 0; entry < MaximumReturnNumber; entry++) {
				if (distanceSquared < m_rRealArraySizeMAX_PEDESTRIANS[entry] && replacedDistance < distanceSquared) {
					replaceIndex = entry;
					replace = true;
					replacedDistance = m_rRealArraySizeMAX_PEDESTRIANS[entry];
				}
			}
			if (replace) {
				RETURNListPointer[replaceIndex].m_pPointer = pedestrian;
				m_rRealArraySizeMAX_PEDESTRIANS[replaceIndex] = distanceSquared;
			}
		}
	}
	return (uint8)count;
