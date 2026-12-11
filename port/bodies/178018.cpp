	CGameMenuLink *menuLink = (CGameMenuLink *)_7hamster_g_aSingletons[0x51];
	CMenuManager *menuManager = (CMenuManager *)_7hamster_g_aSingletons[0x4f];
	CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
	char *in = szCommand + 5;
	auto matches = [](const char *text, const char *prefix) {
		size_t length = strlen(prefix);
		return strncasecmp(text, prefix, length > 0x20 ? 0x20 : length) == 0;
	};

	if (matches(in, "start")) {
		if (isdisplaymsg) {
			if (veditGarage__IsGarageOptionEnabled(eGarageOptions_VehicleSelect)) {
				return;
			}
			menuLink->SetState(eMenuState_Disabled);
			return;
		}
		menuManager->AddScreen((EMenu)6, (char *)(IsAnyCarStored() ? "VehSel" : "NoCar"), true);
		return;
	}
	if (matches(in, "entry")) {
		if (isdisplaymsg) {
			return;
		}
		if (EnterGarageOnFoot()) {
			menuManager->AddScreen((EMenu)6, (char *)"NoEntry", true);
		} else {
			if (!m_bEntryVehicleSelected) {
				m_bEntryVehicleSelected = true;
				m_SelectVehicleTimer = 1.5f;
				m_SelectedVehicle = m_EntryVehicleType;
				return;
			}
			if (_12garage_store_bTutorial) {
				return;
			}
			menuManager->AddScreen((EMenu)6, (char *)"Already", true);
		}
		return;
	}

	// vehicle category selection
	static const struct {
		const char *name;
		const char *screen;
		Type_info category;
	} categories[] = {
		{"commercial", "vCommer", Commercial},
		{"utility", "vUtilit", Utility},
		{"sports", "vSports", Sports},
		{"2doors", "v2Doors", TwoDoorSaloon},
		{"4doors", "v4Doors", FourDoorSaloon},
		{"motorbikes", "vMotorB", Bike},
		{"race", "vRace", Race},
		{"muscle", "vMuscle", Muscle},
	};
	for (const auto &entry : categories) {
		if (!matches(in, entry.name)) {
			continue;
		}
		if (!isdisplaymsg) {
			if (!EnterBodykitOrVehicleSelectScreen()) {
				return;
			}
			menuManager->AddScreen((EMenu)6, (char *)entry.screen, true);
			m_bDroppingBack = false;
			return;
		}
		if (IsAnyCarStoredinThisCategory(entry.category)) {
			return;
		}
		menuLink->SetState(eMenuState_Disabled);
		return;
	}

	if (matches(in, "accept")) {
		if (0.008333334f < m_SelectVehicleTimer) {
			return;
		}
		menuManager->SetScreen((EMenu)6, (char *)"Main", 0);
		return;
	}
	if (matches(in, "restore")) {
		ExitBodykitOrVehicleSelectScreen();
		m_bDroppingBack = true;
		return;
	}
	if (m_bDroppingBack) {
		return;
	}
	tVehicleModelUID vehicle = GetVehicleIDFromPartialNameInsensitive(in);
	if (!isdisplaymsg) {
		return;
	}
	uint garageSlot = FindCarInGarage(vehicle);
	if (vehicle != tVehicleModelUID_Invalid && garageSlot != 0) {
		if (menuLink->GetState() != eMenuState_On) {
			return;
		}
		if (!m_bEntryVehicleSelected || m_EntryVehicleSlot != 0) {
			if (vehicle == (tVehicleModelUID)(m_SelectedVehicle & 0xfff)) {
				return;
			}
		}
		m_bEntryVehicleSelected = garageSlot == m_EntryVehicleSlot;
		m_SelectedVehicle = (tVehicleModelUID)profile->m_vedit.sGarage.vehicles[garageSlot].make_ID;
		m_SelectVehicleTimer = 1.5f;
		return;
	}
	menuLink->SetState(eMenuState_Disabled);
