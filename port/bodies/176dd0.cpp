	CGameMenuLink *menuLink = (CGameMenuLink *)_7hamster_g_aSingletons[0x51];
	CMenuManager *menuManager = (CMenuManager *)_7hamster_g_aSingletons[0x4f];
	CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
	auto matches = [](const char *text, const char *prefix) {
		size_t length = strlen(prefix);
		return strncasecmp(text, prefix, length > 0x20 ? 0x20 : length) == 0;
	};
	// leave the garage (used by "exit" and "testrun")
	auto leaveGarage = [this, menuManager]() {
		menuManager->DeActivateMenu((EMenu)6);
		StartExitSequence();
		SaveWeaponAmmo();
		((CAutoSaveHandler *)_7hamster_g_aSingletons[0xbe])->RequestAutoSave(EAutoSaveType_All);
		GetParentStateHandler()->GoToPreviouslySetState();
	};

	if (m_bNoController) {
		ProcessNoControllerCommand(szCommand, szParameters);
		return;
	}
	if (strlen(szCommand) == 0) {
		return;
	}
	if (matches(szCommand, "ve_tut_")) {
		ProcessTutorialCommand(szCommand, szParameters, eBuyGroup_None);
		return;
	}
	if (!matches(szCommand, "ve_")) {
		return;
	}

	char *command = szCommand + 3;
	bool isdisplaymsg = matches(command, "stat_");
	if (isdisplaymsg) {
		command = szCommand + 8;
	} else if (matches(command, "enable_input")) {
		m_nEnableInputCountDown = 0xf;
	} else if (matches(command, "quit_oncancel")) {
		menuManager->AddScreen((EMenu)6, (char *)"Dialog", true);
		CAutoPtr_IUserCommand_int_ noSender;
		noSender.m_pPointer = nullptr;
		((CUserCommandProxy *)_7hamster_g_aSingletons[0x10])->IssueCommand((char *)"ve_exit", noSender);
	} else if (matches(command, "val_credit")) {
		menuLink->SetValue(profile->m_current.sGameSettings.iMoney);
	} else if (matches(command, "txt_vehname")) {
		UpdateVehicleNameIfNecessary();
		menuLink->SetText(m_VName);
	}

	if (matches(command, "overwrite")) {
		if (isdisplaymsg) {
			return;
		}
		CAutoPtr_IVehicle_int_ vehicle;
		vehicle.m_pPointer = m_piDisplayVehicle.m_pPointer;
		if (vehicle.m_pPointer == nullptr) {
			return;
		}
		CAutoPtr_const_IVehicleSpecification_int_ spec = vehicle.m_pPointer->GetSpecification();
		tVehicleModelUID vehicleType = ((CVehicleSpecification *)spec.m_pPointer)->GetVehicleType();
		uint garageSlot = GarageSlotFromVehicleID(vehicleType, true);
		garage_store__SetCurrentModCar(vehicle, garageSlot, true);
		profile->m_vedit.sGarage.vehicles[0].make_ID = 0xc9;
		m_EntryVehicleSlot = garageSlot;
		return;
	}
	if (matches(command, "exit")) {
		if (isdisplaymsg) {
			return;
		}
		if (!m_bDialogReturn) {
			strncpy(m_DialogTriggerMessage, szCommand, 0x40);
			return;
		}
		if (_12garage_store_bTutorial) {
			m_bTutorialRunthroughEnded = false;
			m_bDurationOver = false;
			((CInGameSubtitles *)_7hamster_g_aSingletons[0x82])->Deactivate();
		}
		m_showMenus = false;
		leaveGarage();
		return;
	}
	if (matches(command, "save")) {
		if (!isdisplaymsg) {
			if (!m_bDialogReturn) {
				strncpy(m_DialogTriggerMessage, szCommand, 0x40);
				return;
			}
			CAutoPtr_IUserCommand_int_ noSender;
			noSender.m_pPointer = nullptr;
			((CUserCommandProxy *)_7hamster_g_aSingletons[0x10])->IssueCommand((char *)"ve_overwrite", noSender);
			return;
		}
		if (!EnterGarageOnFoot()) {
			return;
		}
		menuLink->SetState(eMenuState_Disabled);
		return;
	}
	if (matches(command, "buyparts")) {
		if (!isdisplaymsg) {
			return;
		}
		if (veditGarage__IsGarageOptionEnabled(eGarageOptions_Bodywork) ||
			veditGarage__IsGarageOptionEnabled(eGarageOptions_PerformanceParts) ||
			veditGarage__IsGarageOptionEnabled(eGarageOptions_Accessories) ||
			veditGarage__IsGarageOptionEnabled(eGarageOptions_Respray)) {
			if (!EnterGarageOnFoot()) {
				if (IsBodyworkOptionAvailable()) {
					return;
				}
				if (IsResprayOptionAvailable()) {
					return;
				}
				if (IsPerformancePartsOptionAvailable()) {
					return;
				}
				if (IsAccessoriesOptionAvailable()) {
					return;
				}
			}
		}
		menuLink->SetState(eMenuState_Disabled);
		return;
	}
	if (matches(command, "testrun")) {
		if (!isdisplaymsg) {
			if (!m_bDialogReturn) {
				strncpy(m_DialogTriggerMessage, szCommand, 0x40);
				return;
			}
			_12garage_store_bTTA = true;
			_11veditGarage_g_veditInfo.m_bTestTrackActive = true;
			m_showMenus = false;
			leaveGarage();
			return;
		}
		// the test run is only offered for the selected, undamaged vehicle
		bool disabled = true;
		if (veditGarage__IsGarageOptionEnabled(eGarageOptions_TestTrack) && m_piDisplayVehicle.m_pPointer != nullptr && _12garage_store_pModBaseVO3 != nullptr) {
			CAutoPtr_const_IVehicleSpecification_int_ spec = m_piDisplayVehicle.m_pPointer->GetSpecification();
			tVehicleModelUID vehicleType = ((CVehicleSpecification *)spec.m_pPointer)->GetVehicleType();
			if (vehicleType == m_SelectedVehicle) {
				disabled = !(_12garage_store_piModVehicle.m_pPointer->QueryVehicleDamage(false) < 1.0f);
			}
		}
		if (!disabled) {
			return;
		}
		menuLink->SetState(eMenuState_Disabled);
		return;
	}
	if (matches(command, "repair")) {
		if (!isdisplaymsg) {
			if (_12garage_store_piModVehicle.m_pPointer != nullptr) {
				EnterBuyConfirmScreen(eBuyGroup_Repair, 0, ePriceTag_Repair);
			}
			return;
		}
		if (!ShouldRepairOptionBeDisabled()) {
			return;
		}
		menuLink->SetState(eMenuState_Disabled);
		return;
	}
	if (matches(command, "maskid")) {
		if (!isdisplaymsg) {
			if (_12garage_store_piModVehicle.m_pPointer != nullptr && _12garage_store_pModBaseVO3 != nullptr) {
				EnterBuyConfirmScreen(eBuyGroup_MaskId, 0, ePriceTag_MaskId);
			}
			return;
		}
		if (veditGarage__IsGarageOptionEnabled(eGarageOptions_MaskID)) {
			if (!EnterGarageOnFoot() && _12garage_store_piModVehicle.m_pPointer != nullptr) {
				CAutoPtr_const_IVehicle_int_ vehicle;
				vehicle.m_pPointer = _12garage_store_piModVehicle.m_pPointer;
				float felony = ((AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b])->GetVehicleFelonyLevel(vehicle, (AIFelonySystemPatrolCarTypeEnum)0);
				if (0.0f < felony) {
					return;
				}
			}
		}
		menuLink->SetState(eMenuState_Disabled);
		return;
	}

	// answers to the confirmation dialog
	bool answeredNo = matches(command, "no");
	if (matches(command, "yes") && !isdisplaymsg) {
		m_bDialogReturn = true;
		ProcessCommand(m_DialogTriggerMessage, (char *)"");
		m_bDialogReturn = false;
		if (!matches(m_DialogTriggerMessage, "ve_exit")) {
			if (_12garage_store_bTutorial) {
				m_DialogTriggerMessage[0] = '\0';
				return;
			}
			menuManager->DropBack((EMenu)6, true);
		}
		m_DialogTriggerMessage[0] = '\0';
		return;
	}
	if ((answeredNo && !isdisplaymsg) || matches(command, "dropback")) {
		if (_12garage_store_bTutorial) {
			return;
		}
		menuManager->DropBack((EMenu)6, true);
		return;
	}
	if (matches(command, "dialog_title_")) {
		if (!isdisplaymsg) {
			return;
		}
		if (!matches(command + 0xd, "exit_testru")) {
			return;
		}
		if (matches(m_DialogTriggerMessage, "ve_exit")) {
			menuLink->SetState(eMenuState_On);
		} else if (matches(m_DialogTriggerMessage, "ve_testrun")) {
			menuLink->SetState(eMenuState_Off);
		} else if (matches(m_DialogTriggerMessage, "ve_save")) {
			menuLink->SetState(eMenuState_Disabled);
		}
		return;
	}
	if (matches(command, "backtomain")) {
		menuManager->SetScreen((EMenu)6, (char *)"Main", 0);
		return;
	}
	if (matches(command, "progress_")) {
		ProcessProgressBarsCommand(command, szParameters, isdisplaymsg);
	} else if (matches(command, "vsel_")) {
		ProcessVehicleSelectCommand(command, szParameters, isdisplaymsg);
	} else if (matches(command, "cat")) {
		ProcessCategoryIconsCommand(command, szParameters, isdisplaymsg);
	} else if (matches(command, "tint_")) {
		ProcessResprayCommand(command, szParameters, isdisplaymsg);
	} else if (matches(command, "custom_")) {
		ProcessCustomResprayCommand(command, szParameters, isdisplaymsg);
	} else if (matches(command, "buy_")) {
		ProcessBuyCommand(command, szParameters);
	} else if (matches(command, "custombody")) {
		ProcessCustomBodyCommand(command, szParameters, isdisplaymsg);
	} else if (matches(command, "acc_")) {
		ProcessAccessoriesCommand(command, szParameters, isdisplaymsg);
	} else if (matches(command, "pp_")) {
		ProcessPerformancePartsCommand(command, szParameters, isdisplaymsg);
	} else if (matches(command, "ammo_")) {
		ProcessAmmoCommand(command, szParameters, isdisplaymsg);
	} else if (matches(command, "tel_")) {
		ProcessTeleportCommand(command, szParameters, isdisplaymsg);
	}
