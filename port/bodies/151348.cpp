	CAutoPtr_CCharacter_int_ character = piPlayer.m_pPointer->GetCharacter();
	CAutoPtr_IVehicle_int_ vehicle = character.m_pPointer->GetVehicle();
	if (vehicle.m_pPointer == nullptr) {
		return;
	}
	for (size_t index = 0; index < m_tPedestrian.m_size; index++) {
		PedestrianClass *pedestrian = m_tPedestrian.m_array[index].m_pPointer;
		if (pedestrian != nullptr) {
			CAutoPtr_const_IVehicle_int_ scaryVehicle;
			scaryVehicle.m_pPointer = vehicle.m_pPointer;
			pedestrian->DealWithScaryVehicle(scaryVehicle);
		}
	}
