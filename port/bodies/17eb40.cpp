	m_bEntryVehicleSelected = m_bSavedEntryVehicleSelectedOnEnter;
	uint garageSlot = _12garage_store_MVgarageslot;
	m_SelectedVehicle = m_SavedSelectedVehicleOnEnter;
	m_SelectVehicleTimer = 0.008333334f;
	if (m_SavedSelectedSlotOnEnter == garageSlot) {
		CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
		profile->m_vedit.sGarage.vehicles[m_SavedSelectedSlotOnEnter].mod_state.KitParts = m_SavedModKitPartsOnEnter;
	}
