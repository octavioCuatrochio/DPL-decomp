	CGameMenuLink *menuLink = (CGameMenuLink *)_7hamster_g_aSingletons[0x51];
	sCustomCar *mods = nullptr;
	if (_12garage_store_piModVehicle.m_pPointer != nullptr && _12garage_store_pModBaseVO3 != nullptr) {
		mods = _12garage_store_piModVehicle.m_pPointer->GetCustomCarData();
	}
	char *command = szCommand + 4;
	auto matches = [](const char *text, const char *prefix) {
		size_t length = strlen(prefix);
		return strncasecmp(text, prefix, length > 0x20 ? 0x20 : length) == 0;
	};
	// parts that cannot be bought (or are already fitted) disable the menu entry
	auto isUnavailable = [](EPartsAvailability availability) {
		return availability == ePartsAvailability_Error || availability == ePartsAvailability_NotAvailable ||
			availability == ePartsAvailability_FactoryFitted || availability == ePartsAvailability_BeenBought;
	};

	if (matches(command, "enter")) {
		if (!isdisplaymsg) {
			((CMenuManager *)_7hamster_g_aSingletons[0x4f])->AddScreen((EMenu)6, (char *)"Accesso", true);
			return;
		}
		if (IsAccessoriesOptionAvailable()) {
			return;
		}
		menuLink->SetState(eMenuState_Disabled);
		return;
	}
	if (matches(command, "tick_prooftyres")) {
		bool bought = GetPartsAvailability(eVProp_MiscOptionsAvailable, eGOF_BulletproofTyres) == ePartsAvailability_BeenBought;
		menuLink->SetState(bought ? eMenuState_On : eMenuState_Disabled);
		return;
	}
	if (matches(command, "tick_tintedglass")) {
		bool bought = GetPartsAvailability(eVProp_MiscOptionsAvailable, eGOF_Bonnet3) == ePartsAvailability_BeenBought;
		menuLink->SetState(bought ? eMenuState_On : eMenuState_Disabled);
		return;
	}
	if (matches(command, "tick_proofglass")) {
		bool bought = GetPartsAvailability(eVProp_MiscOptionsAvailable, eGOF_Bonnet2) == ePartsAvailability_BeenBought;
		menuLink->SetState(bought ? eMenuState_On : eMenuState_Disabled);
		return;
	}
	if (matches(command, "tintedglass")) {
		if (!isdisplaymsg) {
			if (mods != nullptr) {
				EnterBuyConfirmScreen(eBuyGroup_SpecialParts, 3, ePriceTag_TintedGlass);
			}
			return;
		}
		if (isUnavailable(GetPartsAvailability(eVProp_MiscOptionsAvailable, eGOF_Bonnet3))) {
			menuLink->SetState(eMenuState_Disabled);
		}
		return;
	}
	if (matches(command, "bulletproofglass")) {
		if (isdisplaymsg) {
			if (isUnavailable(GetPartsAvailability(eVProp_MiscOptionsAvailable, eGOF_Bonnet2))) {
				menuLink->SetState(eMenuState_Disabled);
			}
			return;
		}
		if (mods != nullptr) {
			EnterBuyConfirmScreen(eBuyGroup_SpecialParts, 2, ePriceTag_BulletProofGlass);
		}
		return;
	}
	if (matches(command, "bulletprooftyres")) {
		if (isdisplaymsg) {
			if (isUnavailable(GetPartsAvailability(eVProp_MiscOptionsAvailable, eGOF_BulletproofTyres))) {
				menuLink->SetState(eMenuState_Disabled);
			}
			return;
		}
		if (mods != nullptr) {
			EnterBuyConfirmScreen(eBuyGroup_SpecialParts, 1, ePriceTag_BulletProofTyres);
		}
		return;
	}
