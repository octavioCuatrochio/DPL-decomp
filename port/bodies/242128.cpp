	bool vacant;
	if (door == EVehicleDoor_FrontLeft) {
		IVehicle *vehicle = (this->m_data->m_vehicle).m_pPointer;
		CAutoPtr_ICharacter_int_ driver = vehicle->GetDriver();
		vacant = driver.m_pPointer == nullptr;
	} else {
		vacant = true;
		CAutoPtr_ICharacter_int_ passengers[6];
		for (int i = 0; i < 6; i++) {
			passengers[i].m_pPointer = nullptr;
		}
		IVehicle *vehicle = (this->m_data->m_vehicle).m_pPointer;
		uint count = vehicle->GetPassengers(passengers, 6);
		for (uint i = 0; i < count; i++) {
			vacant = door != passengers[i].m_pPointer->GetVehicleDoor();
			if (!vacant) {
				break;
			}
		}
		if (vacant) {
			CAutoPtr_ICharacter_int_ occupant =
				((CCharacterManager *)(_7hamster_g_aSingletons[0x71]))->FindEnterExitCharacterInVehicle(this->m_data->m_vehicle, door);
			if (occupant.m_pPointer != nullptr) {
				vacant = false;
			}
		}
	}
	return vacant;
