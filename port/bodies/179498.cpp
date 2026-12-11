	CGameMenuLink *menuLink = (CGameMenuLink *)_7hamster_g_aSingletons[0x51];
	CMenuManager *menuManager = (CMenuManager *)_7hamster_g_aSingletons[0x4f];
	sCustomCar *mods = nullptr;
	if (_12garage_store_piModVehicle.m_pPointer != nullptr && _12garage_store_pModBaseVO3 != nullptr) {
		mods = _12garage_store_piModVehicle.m_pPointer->GetCustomCarData();
	}
	char *command = szCommand + 5;
	auto matches = [](const char *text, const char *prefix) {
		size_t length = strlen(prefix);
		return strncasecmp(text, prefix, length > 0x20 ? 0x20 : length) == 0;
	};
	auto clamp01 = [](float f) {
		f = f < 1.0f ? f : 1.0f;
		return 0.0f < f ? f : 0.0f;
	};
	// damage part index of the panel being edited, -1 when there is none
	auto findDamagePart = [this](ePartSubType panel) {
		int damagePartRef = -1;
		if (_12garage_store_pModBaseVO3 != nullptr && _12garage_store_piModVehicle.m_pPointer != nullptr) {
			CAutoPtr_const_IVehicleSpecification_int_ spec = _12garage_store_piModVehicle.m_pPointer->GetSpecification();
			SNewVehicleHierarchyHeader *header = (SNewVehicleHierarchyHeader *)((CVehicleSpecification *)spec.m_pPointer)->GetHierarchy();
			SNewVehicleHierarchyPart *part = (SNewVehicleHierarchyPart *)(header + 1);
			SNewVehicleHierarchyPart *end = part + part->m_nskip;
			while (part < end) {
				if (part->m_eType == 1 && part->m_eSubType == (uint)panel) {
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
		return damagePartRef;
	};

	if (matches(command, "enter")) {
		if (!isdisplaymsg) {
			float damage = _12garage_store_piModVehicle.m_pPointer->QueryVehicleDamage(false);
			menuManager->AddScreen((EMenu)6, (char *)(0.0f < damage ? "Damaged" : "PS_Resp"), true);
			return;
		}
		if (IsResprayOptionAvailable()) {
			return;
		}
		menuLink->SetState(eMenuState_Disabled);
		return;
	}
	if (matches(command, "accept")) {
		if (isdisplaymsg) {
			return;
		}
		if (m_CurPST == PST_NONE) {
			EnterBuyConfirmScreen(eBuyGroup_Respray, 0, ePriceTag_BaseColourPalette);
			return;
		}
		EnterBuyConfirmScreen(eBuyGroup_Respray, m_CurPST, ePriceTag_PartsColourPalette);
		return;
	}
	if (matches(command, "restore_colour")) {
		if (mods == nullptr) {
			return;
		}
		RestoreColour(mods);
		m_bColourSaved = false;
		return;
	}
	if (matches(command, "val_parts")) {
		int value;
		if (m_CurPST == PST_BONNET) {
			value = 4;
		} else if (m_CurPST == PST_NONE) {
			value = 0;
		} else if (m_CurPST == PST_FBUMPER) {
			value = 5;
		} else if (m_CurPST == PST_BBUMPER) {
			value = 1;
		} else {
			value = 6;
		}
		menuLink->SetValue(value);
		return;
	}

	ePartSubType panel = GetPanelFromMenuString(command);
	if (panel == PST_INVALID) {
		// a colour message for the panel being edited
		if (isdisplaymsg) {
			return;
		}
		MAv4 colour;
		if (m_CurPST == PST_NONE) {
			AP_F4(colour.m_Vector)[0] = clamp01((float)mods->basetint.rgb[0] * 0.003921569f);
			AP_F4(colour.m_Vector)[1] = clamp01((float)mods->basetint.rgb[1] * 0.003921569f);
			AP_F4(colour.m_Vector)[2] = clamp01((float)mods->basetint.rgb[2] * 0.003921569f);
			AP_F4(colour.m_Vector)[3] = 1.0f;
			if (!GetColourFromMenuMessage(command, colour)) {
				return;
			}
			if (mods == nullptr) {
				return;
			}
			mods->basetint.rgb[2] = (unsigned char)(int)(clamp01(AP_F4(colour.m_Vector)[2]) * 255.0f);
			mods->basetint.rgb[0] = (unsigned char)(int)(clamp01(AP_F4(colour.m_Vector)[0]) * 255.0f);
			mods->basetint.rgb[1] = (unsigned char)(int)(clamp01(AP_F4(colour.m_Vector)[1]) * 255.0f);
			if (_12garage_store_piModVehicle.m_pPointer == nullptr) {
				return;
			}
			sSimpleInstruction_eMsgRefreshTintFromCustomData_ msg;
			msg.msgid = eMsgRefreshTintFromCustomData;
			_12garage_store_piModVehicle.m_pPointer->SendVehicleMessage(msg);
			return;
		}
		int damagePartRef = findDamagePart(m_CurPST);
		if (damagePartRef == -1) {
			return;
		}
		AP_F4(colour.m_Vector)[0] = clamp01((float)mods->panelcolour[damagePartRef].rgb[0] * 0.003921569f);
		AP_F4(colour.m_Vector)[1] = clamp01((float)mods->panelcolour[damagePartRef].rgb[1] * 0.003921569f);
		AP_F4(colour.m_Vector)[2] = clamp01((float)mods->panelcolour[damagePartRef].rgb[2] * 0.003921569f);
		AP_F4(colour.m_Vector)[3] = 1.0f;
		if (GetColourFromMenuMessage(command, colour)) {
			if (mods == nullptr) {
				return;
			}
			mods->panelcolour[damagePartRef].rgb[2] = (unsigned char)(int)(clamp01(AP_F4(colour.m_Vector)[2]) * 255.0f);
			mods->panelcolour[damagePartRef].rgb[0] = (unsigned char)(int)(clamp01(AP_F4(colour.m_Vector)[0]) * 255.0f);
			mods->panelcolour[damagePartRef].rgb[1] = (unsigned char)(int)(clamp01(AP_F4(colour.m_Vector)[1]) * 255.0f);
			mods->panelversion[damagePartRef] = mods->panelversion[damagePartRef] | 0x80;
		}
		return;
	}

	// selecting a panel to respray
	m_CurPST = panel;
	if (!isdisplaymsg) {
		if (mods == nullptr) {
			return;
		}
		if (panel != PST_BONNET) {
			if ((int)panel < 5) {
				if (panel != PST_NONE) {
					return;
				}
				if (GetPartsAvailability(eVProp_PaintOptionsAvailable, eGOF_Bonnet1) != ePartsAvailability_Available) {
					return;
				}
				m_bColourSaved = false;
				m_PanelColourSaved = -1;
				m_bSaveNoTint = false;
				m_SavedColour.rgb[0] = mods->basetint.rgb[0];
				m_SavedColour.rgb[1] = mods->basetint.rgb[1];
				m_SavedColour.rgb[2] = mods->basetint.rgb[2];
				m_bColourSaved = true;
				menuManager->AddScreen((EMenu)6, (char *)"PS_Colo", true);
				return;
			}
			if ((int)panel > 0x24 || (int)panel < 0x23) {
				return;
			}
		}
		int damagePartRef = -1;
		if (_12garage_store_pModBaseVO3 != nullptr && _12garage_store_piModVehicle.m_pPointer != nullptr) {
			damagePartRef = findDamagePart(m_CurPST);
		}
		m_bColourSaved = false;
		m_bSaveNoTint = false;
		m_PanelColourSaved = damagePartRef;
		if (damagePartRef == -1) {
			m_SavedColour.rgb[0] = mods->basetint.rgb[0];
			m_SavedColour.rgb[1] = mods->basetint.rgb[1];
			m_SavedColour.rgb[2] = mods->basetint.rgb[2];
		} else if ((signed char)mods->panelversion[damagePartRef] < 0) {
			m_SavedColour.rgb[0] = mods->panelcolour[damagePartRef].rgb[0];
			m_SavedColour.rgb[1] = mods->panelcolour[damagePartRef].rgb[1];
			m_SavedColour.rgb[2] = mods->panelcolour[damagePartRef].rgb[2];
		} else {
			m_bSaveNoTint = true;
			m_SavedColour.rgb[0] = mods->basetint.rgb[0];
			m_SavedColour.rgb[1] = mods->basetint.rgb[1];
			m_SavedColour.rgb[2] = mods->basetint.rgb[2];
		}
		m_bColourSaved = true;
		menuManager->AddScreen((EMenu)6, (char *)"PS_Colo", true);
		return;
	}

	// display message: grey the option out when the panel cannot be resprayed
	if (mods == nullptr) {
		return;
	}
	if (panel == PST_BONNET) {
		if (IsPanelExistedAndResprayable(eGOF_BonnetRespray, mods)) {
			return;
		}
	} else if ((int)panel < 5) {
		if (panel != PST_NONE) {
			return;
		}
		if (GetPartsAvailability(eVProp_PaintOptionsAvailable, eGOF_Bonnet1) == ePartsAvailability_Available) {
			return;
		}
	} else if (panel == PST_FBUMPER) {
		if (IsPanelExistedAndResprayable(eGOF_FrontBumperRespray, mods)) {
			return;
		}
	} else {
		if (panel != PST_BBUMPER) {
			return;
		}
		if (IsPanelExistedAndResprayable(eGOF_FrontBumper1, mods)) {
			return;
		}
	}
	menuLink->SetState(eMenuState_Disabled);
