	static int stepcount = 0;
	garage_store__SaveModVehicleFelonyToSlot();
	if (m_vHitlist.m_size != 0) {
		int attempts = 0x1f;
		while (true) {
			CAutoPtr_IVehicle_int_ piVehicle = m_vHitlist.m_array[m_vHitlist.m_size - 1];
			nVehicleGameSpoolingStubs__Game_EmergencyGetRidOfVehicle(piVehicle);
			// remove every entry for this vehicle (swap-with-last)
			for (int idx = (int)m_vHitlist.m_size - 1; idx >= 0; idx--) {
				if (m_vHitlist.m_array[idx].m_pPointer == piVehicle.m_pPointer) {
					m_vHitlist.m_array[idx] = m_vHitlist.m_array[m_vHitlist.m_size - 1];
					m_vHitlist.m_size = m_vHitlist.m_size - 1;
				}
			}
			attempts--;
			if (m_vHitlist.m_size == 0 || attempts == 0) {
				break;
			}
		}
	}
	for (size_t i = 0; i != m_vVehicles.m_size; i++) {
		IVehicle *vehicle = m_vVehicles.m_array[i].piVehicle.m_pPointer;
		if (vehicle != nullptr) {
			vehicle->GetPassenger((EVehicleDoor)0);
		}
	}
	UpdateSpoolingFun();
	m_HighRequests.AgeRequests(0.008333334f);
	m_LowRequests.AgeRequests(0.008333334f);
	m_Available.AgeRequests(0.008333334f);
	uint i = (uint)(m_Available.list.m_pNext - m_Available.list.m_Stack);
	while (i != 0) {
		i--;
		tVehicleModelUID type = m_Available.list.m_Stack[i].incoming;
		if (!((CVehicleSpecificationManager_Proper *)_7hamster_g_aSingletons[0xc1])->IsVehicleLoaded(type) || IsNominated(type)) {
			m_Available.RemoveRequest(i);
		}
		if (((SpoolableResourceManager *)_7hamster_g_aSingletons[0x4c])->SpoolableResourceManager::IsRequiredEntity(SpooledPackageType_Vehicles, (SpooledEntryID)type) != 0) {
			m_Available.RemoveRequest(i);
		}
	}
	m_pref.Step(0.008333334f);
	int phase = stepcount % 0x78;
	stepcount = stepcount + 1;
	if (phase == 0) {
		nCVehicleDebug__UpdateVehicleDebug();
	}
