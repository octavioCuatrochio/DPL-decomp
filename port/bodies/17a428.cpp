	CGameMenuLink *menuLink = (CGameMenuLink *)_7hamster_g_aSingletons[0x51];
	CMenuManager *menuManager = (CMenuManager *)_7hamster_g_aSingletons[0x4f];
	sCustomCar *mods = nullptr;
	if (_12garage_store_piModVehicle.m_pPointer != nullptr && _12garage_store_pModBaseVO3 != nullptr) {
		mods = _12garage_store_piModVehicle.m_pPointer->GetCustomCarData();
	}
	char *command = szCommand + 3;
	auto matches = [](const char *text, const char *prefix) {
		size_t length = strlen(prefix);
		return strncasecmp(text, prefix, length > 0x20 ? 0x20 : length) == 0;
	};
	// parts that cannot be bought (or are already fitted) disable the menu entry
	auto isUnavailable = [](EPartsAvailability availability) {
		return availability == ePartsAvailability_Error || availability == ePartsAvailability_NotAvailable ||
			availability == ePartsAvailability_FactoryFitted || availability == ePartsAvailability_BeenBought;
	};
	// a tick box is on once the part has been bought
	auto tickBox = [&](eGarageOptionFlags option, eVPropID group) {
		bool bought = GetPartsAvailability(group, option) == ePartsAvailability_BeenBought;
		menuLink->SetState(bought ? eMenuState_On : eMenuState_Disabled);
	};
	// buy button: disabled when unavailable, otherwise opens the buy screen
	auto buyButton = [&](eGarageOptionFlags option, EBuyGroup buyGroup, int parts, EPriceTag priceTag) {
		if (isdisplaymsg) {
			if (isUnavailable(GetPartsAvailability(eVProp_PerformancePartsAvailable, option))) {
				menuLink->SetState(eMenuState_Disabled);
			}
			return;
		}
		if (mods != nullptr) {
			EnterBuyConfirmScreen(buyGroup, parts, priceTag);
		}
	};

	if (matches(command, "enter")) {
		if (!isdisplaymsg) {
			menuManager->AddScreen((EMenu)6, (char *)"Perform", true);
			return;
		}
		if (IsPerformancePartsOptionAvailable()) {
			return;
		}
		menuLink->SetState(eMenuState_Disabled);
		return;
	}

	if (matches(command, "sus_")) {
		command = szCommand + 7;
		if (matches(command, "enter")) {
			if (!isdisplaymsg) {
				menuManager->AddScreen((EMenu)6, (char *)"P_Suspe", true);
				return;
			}
			if (!HaveAllSuspensionPartsBeenBoughtOrFactoryFitted()) {
				return;
			}
			menuLink->SetState(eMenuState_Disabled);
		} else if (matches(command, "tick_springs")) {
			tickBox(eGOF_Bonnet1, eVProp_PerformancePartsAvailable);
		} else if (matches(command, "tick_dampers")) {
			tickBox(eGOF_Bonnet2, eVProp_PerformancePartsAvailable);
		} else if (matches(command, "tick_rideh")) {
			tickBox(eGOF_Bonnet3, eVProp_PerformancePartsAvailable);
		} else if (matches(command, "tick_brakes")) {
			tickBox(eGOF_BulletproofTyres, eVProp_PerformancePartsAvailable);
		} else if (matches(command, "springs")) {
			buyButton(eGOF_Bonnet1, eBuyGroup_TuningParts, 0, ePriceTag_Springs);
		} else if (matches(command, "dampers")) {
			buyButton(eGOF_Bonnet2, eBuyGroup_TuningParts, 3, ePriceTag_Dampers);
		} else if (matches(command, "rideheight")) {
			buyButton(eGOF_Bonnet3, eBuyGroup_TuningParts, 4, ePriceTag_RideHeight);
		} else if (matches(command, "brakes")) {
			buyButton(eGOF_BulletproofTyres, eBuyGroup_TuningParts, 5, ePriceTag_UpratedBrake);
		}
		return;
	}

	if (matches(command, "eng_")) {
		command = szCommand + 7;
		if (matches(command, "enter")) {
			if (!isdisplaymsg) {
				menuManager->AddScreen((EMenu)6, (char *)"P_Engin", true);
				g_bEngStage2Swap = IsGapBetweenEngineStages();
				return;
			}
			if (!HaveAllEnginePartsBeenBoughtOrFactoryFitted()) {
				return;
			}
			menuLink->SetState(eMenuState_Disabled);
		} else if (matches(command, "t1")) {
			tickBox(eGOF_FrontSpoiler2, eVProp_PerformancePartsAvailable);
		} else if (matches(command, "t2")) {
			tickBox(eGOF_BonnetRespray, eVProp_PerformancePartsAvailable);
		} else if (matches(command, "t3")) {
			tickBox(eGOF_FrontSpoilerRespray, eVProp_PerformancePartsAvailable);
		} else if (matches(command, "tnitro")) {
			tickBox(eGOF_PerformanceNitroKit, eVProp_PerformancePartsAvailable);
		} else if (matches(command, "nitro")) {
			if (isdisplaymsg) {
				if (isUnavailable(GetPartsAvailability(eVProp_PerformancePartsAvailable, eGOF_PerformanceNitroKit))) {
					menuLink->SetState(eMenuState_Disabled);
				}
				return;
			}
			if (mods != nullptr) {
				EnterBuyConfirmScreen(eBuyGroup_SpecialParts, 0, ePriceTag_NitroKit);
			}
		} else if (matches(command, "stage")) {
			char stage = szCommand[0xc];
			if (stage == '1') {
				buyButton(eGOF_FrontSpoiler2, eBuyGroup_PhysicalKitPart, 1, ePriceTag_EngineS1);
			} else if (stage == '2') {
				if (!isdisplaymsg) {
					if (mods != nullptr) {
						EnterBuyConfirmScreen(eBuyGroup_PhysicalKitPart, 2, ePriceTag_EngineS2);
					}
					return;
				}
				if (isUnavailable(GetPartsAvailability(eVProp_PerformancePartsAvailable, eGOF_BonnetRespray))) {
					menuLink->SetState(eMenuState_Disabled);
				}
				if (CarDoesNotHaveOption(eVProp_PerformancePartsAvailable, eGOF_FrontSpoiler2)) {
					return;
				}
				if (ModVehicleHasPart(eVProp_PerformancePartsAvailable, eGOF_FrontSpoiler2)) {
					return;
				}
				menuLink->SetState(eMenuState_Disabled);
			} else if (stage == '3') {
				if (!isdisplaymsg) {
					if (mods != nullptr) {
						EnterBuyConfirmScreen(eBuyGroup_PhysicalKitPart, 3, ePriceTag_EngineS3);
					}
					return;
				}
				if (isUnavailable(GetPartsAvailability(eVProp_PerformancePartsAvailable, eGOF_FrontSpoilerRespray))) {
					menuLink->SetState(eMenuState_Disabled);
				}
				if (!CarDoesNotHaveOption(eVProp_PerformancePartsAvailable, eGOF_FrontSpoiler2) &&
					!ModVehicleHasPart(eVProp_PerformancePartsAvailable, eGOF_FrontSpoiler2)) {
					menuLink->SetState(eMenuState_Disabled);
					return;
				}
				if (CarDoesNotHaveOption(eVProp_PerformancePartsAvailable, eGOF_BonnetRespray)) {
					return;
				}
				if (ModVehicleHasPart(eVProp_PerformancePartsAvailable, eGOF_BonnetRespray)) {
					return;
				}
				menuLink->SetState(eMenuState_Disabled);
			}
		}
		return;
	}

	if (!matches(command, "nit_")) {
		return;
	}
	command = szCommand + 7;
	if (matches(command, "enter")) {
		if (!isdisplaymsg) {
			menuManager->AddScreen((EMenu)6, (char *)"P_Nitro", true);
			return;
		}
		if (!ModVehicleHasPart(eVProp_PerformancePartsAvailable, eGOF_PerformanceNitroKit)) {
			menuLink->SetState(eMenuState_Disabled);
		}
		if (!AllNitroBottlesNotAvailable()) {
			return;
		}
		menuLink->SetState(eMenuState_Disabled);
		return;
	}
	uint bottle;
	if (matches(command, "small")) {
		if (!isdisplaymsg) {
			if (mods != nullptr) {
				EnterBuyConfirmScreen(eBuyGroup_NitroShots, 0, ePriceTag_SmallNitro);
			}
			return;
		}
		bottle = 0;
	} else if (matches(command, "med")) {
		if (!isdisplaymsg) {
			if (mods != nullptr) {
				EnterBuyConfirmScreen(eBuyGroup_NitroShots, 1, ePriceTag_MediumNitro);
			}
			return;
		}
		bottle = 1;
	} else if (matches(command, "large")) {
		if (!isdisplaymsg) {
			if (mods != nullptr) {
				EnterBuyConfirmScreen(eBuyGroup_NitroShots, 2, ePriceTag_LargeNitro);
			}
			return;
		}
		bottle = 2;
	} else {
		return;
	}
	if (CheckNitroBottleAvailabilty(mods, bottle)) {
		return;
	}
	menuLink->SetState(eMenuState_Disabled);
