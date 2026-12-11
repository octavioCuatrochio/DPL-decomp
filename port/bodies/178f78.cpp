	sCustomCar *customCar = nullptr;
	if (_12garage_store_piModVehicle.m_pPointer != nullptr && _12garage_store_pModBaseVO3 != nullptr) {
		customCar = _12garage_store_piModVehicle.m_pPointer->GetCustomCarData();
	}
	auto matches = [](const char *text, const char *prefix) {
		size_t length = strlen(prefix);
		return strncasecmp(text, prefix, length > 0x20 ? 0x20 : length) == 0;
	};
	char *command = szCommand + 7;
	int channel = -1;
	if (matches(command, "red_")) {
		command = szCommand + 0xb;
		channel = 0;
	} else if (matches(command, "green_")) {
		command = szCommand + 0xd;
		channel = 1;
	} else if (matches(command, "blue_")) {
		command = szCommand + 0xc;
		channel = 2;
	} else if (matches(command, "enter")) {
		m_bCustomColourMode = true;
	} else if (matches(command, "exit")) {
		m_bCustomColourMode = false;
	}
	if (channel == -1 || m_CurPST == PST_INVALID) {
		return;
	}
	int step = 0;
	if (matches(command, "inc")) {
		step = 1;
	} else if (matches(command, "dec")) {
		step = -1;
	}
	if (m_CurPST == PST_NONE) {
		// base tint of the whole vehicle
		if (customCar == nullptr) {
			return;
		}
		unsigned char *component = customCar->basetint.rgb + channel;
		int value = *component + step * 2;
		m_bSaveNoTint = false;
		if (value > 0xff) {
			value = 0xff;
		}
		if (value < 0) {
			value = 0;
		}
		if (!m_bColourSaved) {
			m_PanelColourSaved = -1;
			m_SavedColour.rgb[0] = customCar->basetint.rgb[0];
			m_SavedColour.rgb[1] = customCar->basetint.rgb[1];
			m_SavedColour.rgb[2] = customCar->basetint.rgb[2];
			m_bColourSaved = true;
		}
		*component = (unsigned char)value;
		if (_12garage_store_piModVehicle.m_pPointer != nullptr) {
			sSimpleInstruction_eMsgRefreshTintFromCustomData_ msg;
			msg.msgid = eMsgRefreshTintFromCustomData;
			_12garage_store_piModVehicle.m_pPointer->SendVehicleMessage(msg);
		}
		return;
	}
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
	if (!isdisplaymsg && damagePartRef != -1 && customCar != nullptr) {
		int value = customCar->panelcolour[damagePartRef].rgb[channel] + step * 2;
		m_bSaveNoTint = false;
		if (value > 0xff) {
			value = 0xff;
		}
		if (value < 0) {
			value = 0;
		}
		if (!m_bColourSaved) {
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
		customCar->panelcolour[damagePartRef].rgb[channel] = (unsigned char)value;
		customCar->panelversion[damagePartRef] = customCar->panelversion[damagePartRef] | 0x80;
	}
