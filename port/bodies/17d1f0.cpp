	CGameMenuLink *menuLink = (CGameMenuLink *)_7hamster_g_aSingletons[0x51];
	char *command = szCommand + 4;
	auto matches = [](const char *text, const char *prefix) {
		size_t length = strlen(prefix);
		return strncasecmp(text, prefix, length > 0x20 ? 0x20 : length) == 0;
	};

	if (matches(command, "enter")) {
		if (!isdisplaymsg) {
			((CMenuManager *)_7hamster_g_aSingletons[0x4f])->AddScreen((EMenu)6, (char *)"Telepor", true);
			return;
		}
		if (veditGarage__IsGarageOptionEnabled(eGarageOptions_Teleport)) {
			return;
		}
		menuLink->SetState(eMenuState_Disabled);
		return;
	}
	if (matches(command, "safehouse")) {
		if (isdisplaymsg) {
			if (veditGarage__IsGarageOptionEnabled(eGarageOptions_Safehouse)) {
				return;
			}
			menuLink->SetState(eMenuState_Disabled);
			return;
		}
		_11veditGarage_g_TeleportRequest = eGarageSafehouse;
	} else if (matches(command, "hunts")) {
		if (isdisplaymsg) {
			if (m_Garage == eGarageHuntsPoint) {
				menuLink->SetState(eMenuState_Disabled);
			}
			return;
		}
		_11veditGarage_g_TeleportRequest = eGarageHuntsPoint;
	} else if (matches(command, "jersey")) {
		if (isdisplaymsg) {
			if (m_Garage == eGarageJersey) {
				menuLink->SetState(eMenuState_Disabled);
			}
			return;
		}
		_11veditGarage_g_TeleportRequest = eGarageJersey;
	} else if (matches(command, "laguardia")) {
		if (isdisplaymsg) {
			if (m_Garage == eGarageLaGuardia) {
				menuLink->SetState(eMenuState_Disabled);
			}
			return;
		}
		_11veditGarage_g_TeleportRequest = eGarageLaGuardia;
	} else {
		return;
	}

	// leave the garage to teleport
	m_showMenus = false;
	((CMenuManager *)_7hamster_g_aSingletons[0x4f])->DeActivateMenu((EMenu)6);
	StartExitSequence();
	SaveWeaponAmmo();
	((CAutoSaveHandler *)_7hamster_g_aSingletons[0xbe])->RequestAutoSave(EAutoSaveType_All);
	GetParentStateHandler()->GoToPreviouslySetState();
