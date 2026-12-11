	CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
	if (_12garage_store_piModVehicle.m_pPointer != nullptr) {
		CAutoPtr_const_IVehicle_int_ vehicle;
		vehicle.m_pPointer = _12garage_store_piModVehicle.m_pPointer;
		((AIFelonySystemFelonyManagerClass *)(_7hamster_g_aSingletons[0x2b]))->SetVehicleFelonyLevel(vehicle, profile->m_vedit.sGarage.vehicles[_12garage_store_MVgarageslot].felony, (AIFelonySystemPatrolCarTypeEnum)0);
	}
