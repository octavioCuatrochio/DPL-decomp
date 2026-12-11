	if (_12garage_store_piModVehicle.m_pPointer != nullptr) {
		CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
		_12garage_store_piModVehicle.m_pPointer->SaveCreationData(profile->m_vedit.sGarage.vehicles[_12garage_store_MVgarageslot].damage_state, 0x80, 1);
	}
