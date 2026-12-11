	CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
	if (_12garage_store_piModVehicle.m_pPointer != nullptr) {
		CAutoPtr_const_IVehicle_int_ vehicle;
		vehicle.m_pPointer = _12garage_store_piModVehicle.m_pPointer;
		float felony = ((AIFelonySystemFelonyManagerClass *)(_7hamster_g_aSingletons[0x2b]))->GetVehicleFelonyLevel(vehicle, (AIFelonySystemPatrolCarTypeEnum)0);
		profile->m_vedit.sGarage.vehicles[_12garage_store_MVgarageslot].felony = felony;
	}
