	CMenuManager *menuManager = (CMenuManager *)_7hamster_g_aSingletons[0x4f];
	CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
	auto matches = [](const char *text, const char *prefix) {
		size_t length = strlen(prefix);
		return strncasecmp(text, prefix, length > 0x20 ? 0x20 : length) == 0;
	};

	if (!matches(szCommand, "buy_yes")) {
		if (!matches(szCommand, "buy_no") && !matches(szCommand, "buy_continue")) {
			if (matches(szCommand, "buy_refuse")) {
				m_eBuyGroupToConfirm = eBuyGroup_None;
				m_nPartsToConfirm = -1;
			} else if (matches(szCommand, "buy_price")) {
				((CGameMenuLink *)_7hamster_g_aSingletons[0x51])->SetValue(GetCost(m_ePriceToConfirm));
			}
			return;
		}
		if (_12garage_store_bTutorial && m_eBuyGroupToConfirm == eBuyGroup_Respray) {
			ProcessTutorialCommand((char *)"ve_tut_speech7", szParameters, eBuyGroup_None);
		}
		m_eBuyGroupToConfirm = eBuyGroup_None;
		m_nPartsToConfirm = -1;
		menuManager->DropBack((EMenu)6, true);
		return;
	}

	// the purchase was confirmed
	if (_12garage_store_bTutorial) {
		const char *tutorialCommand = nullptr;
		switch (m_eBuyGroupToConfirm) {
		case eBuyGroup_PhysicalKitPart:
			tutorialCommand = "ve_tut_speech7";
			break;
		case eBuyGroup_SpecialParts:
			tutorialCommand = "ve_tut_speech5";
			break;
		case eBuyGroup_Repair:
			tutorialCommand = "ve_tut_speech2";
			break;
		case eBuyGroup_MaskId:
			tutorialCommand = "ve_tut_speech3";
			break;
		case eBuyGroup_Respray:
			ProcessTutorialCommand((char *)"ve_tut_speech6", szParameters, eBuyGroup_None);
			break;
		default:
			break;
		}
		if (tutorialCommand != nullptr) {
			ProcessTutorialCommand((char *)tutorialCommand, szParameters, eBuyGroup_None);
		}
	}
	int remainingMoney = profile->m_current.sGameSettings.iMoney - GetCost(m_ePriceToConfirm);
	if (remainingMoney < 0) {
		menuManager->DropBack((EMenu)6, true);
		menuManager->AddScreen((EMenu)6, (char *)"NotEnou", true);
		return;
	}
	profile->SetMoney(remainingMoney);
	m_cSound.Trigger(0, 5, 1.0f, 1.0f);

	sCustomCar *customCar = nullptr;
	if (_12garage_store_piModVehicle.m_pPointer != nullptr) {
		customCar = _12garage_store_piModVehicle.m_pPointer->GetCustomCarData();
	}
	switch (m_eBuyGroupToConfirm) {
	case eBuyGroup_PhysicalKitPart:
		if (customCar != nullptr) {
			customCar->KitParts = customCar->KitParts | 1 << (m_nPartsToConfirm & 0x1f);
			m_bModsChanged = true;
		}
		break;
	case eBuyGroup_TuningParts:
		if (customCar != nullptr) {
			customCar->KitParts = customCar->KitParts | 1 << ((m_nPartsToConfirm + 6) & 0x1f);
			m_bModsChanged = true;
		}
		break;
	case eBuyGroup_SpecialParts:
		if (customCar != nullptr) {
			customCar->KitParts = customCar->KitParts | 1 << ((m_nPartsToConfirm + 0xc) & 0x1f);
			m_bModsChanged = true;
		}
		break;
	case eBuyGroup_NitroShots: {
		float nitroShot = 0.0f;
		if (m_nPartsToConfirm == 1) {
			nitroShot = 20.0f;
		} else if (m_nPartsToConfirm == 0) {
			nitroShot = 10.0f;
		} else if (m_nPartsToConfirm == 2) {
			nitroShot = 40.0f;
		}
		if (customCar != nullptr) {
			float nitroScale = 1.0f;
			if (profile->IsCheatActive(eCheat_DoubleNitro)) {
				nitroScale = 2.0f;
				nitroShot = nitroShot * 2.0f;
			} else {
				nitroShot = nitroShot * 1.0f;
			}
			float nitro = customCar->nitro + nitroShot;
			float nitroMax = nitroScale * 40.0f;
			customCar->nitro = nitroMax < nitro ? nitroMax : nitro;
		}
		break;
	}
	case eBuyGroup_Repair:
		if (_12garage_store_piModVehicle.m_pPointer != nullptr) {
			_12garage_store_piModVehicle.m_pPointer->ResetDamage();
			sSimpleInstruction_eMsgRefreshTintFromCustomData_ msg;
			msg.msgid = eMsgRefreshTintFromCustomData;
			_12garage_store_piModVehicle.m_pPointer->SendVehicleMessage(msg);
			UpdateDisplayVehicleTransform();
			_12garage_store_piModVehicle.m_pPointer->SaveCreationData(profile->m_vedit.sGarage.vehicles[_12garage_store_MVgarageslot].damage_state, 0x80, 1);
			MAreal heading = veditGarage__GetGarageDisplayHeading(m_Garage);
			MAv4 position = veditGarage__GetGarageDisplayPosition(m_Garage);
			SpawnDisplayVehicle(m_SelectedVehicle, position, heading * 0.017453294f);
		}
		break;
	case eBuyGroup_MaskId:
		if (_12garage_store_piModVehicle.m_pPointer != nullptr) {
			CAutoPtr_const_IVehicle_int_ vehicle;
			vehicle.m_pPointer = _12garage_store_piModVehicle.m_pPointer;
			((AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b])->SetVehicleFelonyLevel(vehicle, 0.0f, (AIFelonySystemPatrolCarTypeEnum)0);
			profile->m_vedit.sGarage.vehicles[_12garage_store_MVgarageslot].felony = 0.0f;
		}
		break;
	case eBuyGroup_Respray:
		if (customCar != nullptr) {
			if (m_CurPST == PST_NONE) {
				m_bColourSaved = false;
				m_PanelColourSaved = -1;
				m_bSaveNoTint = false;
				m_SavedColour.rgb[0] = customCar->basetint.rgb[0];
				m_SavedColour.rgb[1] = customCar->basetint.rgb[1];
				m_SavedColour.rgb[2] = customCar->basetint.rgb[2];
				m_bColourSaved = true;
			} else {
				// find the damage part of the panel being edited
				int damagePartRef = -1;
				if (_12garage_store_pModBaseVO3 != nullptr && _12garage_store_piModVehicle.m_pPointer != nullptr) {
					CAutoPtr_const_IVehicleSpecification_int_ spec = _12garage_store_piModVehicle.m_pPointer->GetSpecification();
					SNewVehicleHierarchyHeader *header = (SNewVehicleHierarchyHeader *)((CVehicleSpecification *)spec.m_pPointer)->GetHierarchy();
					SNewVehicleHierarchyPart *part = (SNewVehicleHierarchyPart *)(header + 1);
					SNewVehicleHierarchyPart *end = part + part->m_nskip;
					while (part < end) {
						if (part->m_eType == 1 && part->m_eSubType == (uint)m_CurPST) {
							damagePartRef = part->m_DamagePartRef;
							break;
						}
						uint skip = 1;
						if ((part->m_ChildTypes & 1) == 0) {
							skip = part->m_nskip;
						}
						part = part + skip;
					}
				}
				if (damagePartRef != -1) {
					m_bColourSaved = false;
					m_bSaveNoTint = false;
					m_PanelColourSaved = damagePartRef;
					if ((signed char)customCar->panelversion[damagePartRef] < 0) {
						m_SavedColour.rgb[0] = customCar->panelcolour[damagePartRef].rgb[0];
						m_SavedColour.rgb[1] = customCar->panelcolour[damagePartRef].rgb[1];
						m_SavedColour.rgb[2] = customCar->panelcolour[damagePartRef].rgb[2];
					} else {
						m_bSaveNoTint = true;
						m_SavedColour.rgb[0] = customCar->basetint.rgb[0];
						m_SavedColour.rgb[1] = customCar->basetint.rgb[1];
						m_SavedColour.rgb[2] = customCar->basetint.rgb[2];
					}
					m_bColourSaved = true;
				}
			}
			if (!_12garage_store_bTutorial) {
				menuManager->DropBack((EMenu)6, true);
			}
			if (m_bCustomColourMode) {
				if (!_12garage_store_bTutorial) {
					menuManager->DropBack((EMenu)6, true);
				}
				m_bCustomColourMode = false;
			}
		}
		break;
	case eBuyGroup_CustomBody:
		menuManager->SetScreen((EMenu)6, (char *)"Main", 0);
		if (m_bEntryVehicleSelected) {
			m_EntryVehicleType = m_SelectedVehicle;
		}
		return;
	case eBuyGroup_Ammo: {
		IPlayer *player = ((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->GetPlayer(EPlayer1);
		CAutoPtr_IPlayerDriverBehaviour_int_ driverBehaviour = player->GetDriverBehaviour();
		CAutoPtr_CCharacterWeapons_int_ gunBelt = driverBehaviour.m_pPointer->GetGunBelt();
		EWeapons weaponType = ConvertEAmmoToEWeapons((EAmmo)m_nPartsToConfirm);
		CAutoPtr_IWeapon_int_ weapon = gunBelt.m_pPointer->FindSpecificWeapon(weaponType);
		weapon.m_pPointer->AddClip(1);
		break;
	}
	default:
		break;
	}
	if (_12garage_store_bTutorial) {
		return;
	}
	menuManager->DropBack((EMenu)6, true);
