	CGameMenuLink *menuLink = (CGameMenuLink *)_7hamster_g_aSingletons[0x51];
	CMenuManager *menuManager = (CMenuManager *)_7hamster_g_aSingletons[0x4f];
	sCustomCar *mods = nullptr;
	if (_12garage_store_piModVehicle.m_pPointer != nullptr && _12garage_store_pModBaseVO3 != nullptr) {
		mods = _12garage_store_piModVehicle.m_pPointer->GetCustomCarData();
	}
	char *command = szCommand + 0xb;
	auto matches = [](const char *text, const char *prefix) {
		size_t length = strlen(prefix);
		return strncasecmp(text, prefix, length > 0x20 ? 0x20 : length) == 0;
	};

	if (matches(command, "enter")) {
		if (isdisplaymsg) {
			if (IsBodyworkOptionAvailable()) {
				return;
			}
			menuLink->SetState(eMenuState_Disabled);
			return;
		}
		if (!IsAnyBodyworkAvailableForThisVehicle(m_SelectedVehicle)) {
			return;
		}
		if (_12garage_store_piModVehicle.m_pPointer->QueryVehicleDamage(false) <= 0.0f) {
			if (EnterBodykitOrVehicleSelectScreen()) {
				menuManager->AddScreen((EMenu)6, (char *)"Bodywor", true);
				m_nCurrentSelectedKit = -1;
				CAutoPtr_IUserCommand_int_ noSender;
				noSender.m_pPointer = nullptr;
				((CUserCommandProxy *)_7hamster_g_aSingletons[0x10])->IssueCommand((char *)"ve_custombody next", noSender);
				CAutoPtr_const_IVehicleSpecification_int_ spec = _12garage_store_piModVehicle.m_pPointer->GetSpecification();
				tVehicleModelUID vehicleType = ((CVehicleSpecification *)spec.m_pPointer)->GetVehicleType();
				m_nVariationOnEnter = vehicleType >> 0xc & 0xf;
			}
			return;
		}
		menuManager->AddScreen((EMenu)6, (char *)"Damaged", true);
		return;
	}
	if (matches(command, "std_accepted")) {
		menuManager->SetScreen((EMenu)6, (char *)"Main", 0);
		return;
	}
	if (matches(command, "restore")) {
		ExitBodykitOrVehicleSelectScreen();
		return;
	}
	if (!matches(command, "accept")) {
		// previous / next bodykit
		if (isdisplaymsg) {
			uint variation = atoi(szParameters);
			if (IsThisBodyworkAvailableForThisVehicle(variation, m_SelectedVehicle)) {
				return;
			}
			menuLink->SetState(eMenuState_Disabled);
			return;
		}
		bool changed = false;
		if (matches(szParameters, "prev")) {
			int kit = m_nCurrentSelectedKit;
			while (true) {
				m_nCurrentSelectedKit = kit - 1;
				if (kit - 1 < 0) {
					m_nCurrentSelectedKit = 4;
				}
				if (IsThisBodyworkAvailableForThisVehicle(m_nCurrentSelectedKit, m_SelectedVehicle)) {
					break;
				}
				kit = m_nCurrentSelectedKit;
			}
			changed = true;
		} else if (matches(szParameters, "next")) {
			int kit = m_nCurrentSelectedKit;
			while (true) {
				m_nCurrentSelectedKit = kit + 1;
				if (4 < kit + 1) {
					m_nCurrentSelectedKit = 0;
				}
				if (IsThisBodyworkAvailableForThisVehicle(m_nCurrentSelectedKit, m_SelectedVehicle)) {
					break;
				}
				kit = m_nCurrentSelectedKit;
			}
			changed = true;
		}
		if (!changed) {
			return;
		}
		tVehicleModelUID selected = m_SelectedVehicle;
		if (selected != tVehicleModelUID_Invalid && (int)(selected >> 0xc & 0xf) != m_nCurrentSelectedKit) {
			m_SelectVehicleTimer = 1.5f;
			m_SelectedVehicle = (tVehicleModelUID)((m_nCurrentSelectedKit & 0xfu) << 0xc | selected & 0xfff);
		}
		return;
	}

	// accept the chosen bodykit
	if (0.008333334f < m_SelectVehicleTimer) {
		return;
	}
	int variation = atoi(szParameters);
	if (isdisplaymsg) {
		return;
	}
	if (mods == nullptr) {
		return;
	}
	if (m_nVariationOnEnter == variation) {
		menuManager->AddScreen((EMenu)6, (char *)"OnAlrea", true);
		return;
	}
	if (0 < variation) {
		EnterBuyConfirmScreen(eBuyGroup_CustomBody, variation, (EPriceTag)(variation + ePriceTag_LargeNitro));
		return;
	}
	menuManager->AddScreen((EMenu)6, (char *)"StdBody", true);
