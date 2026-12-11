	if (!m_bColourSaved) {
		return;
	}
	int panel = m_PanelColourSaved;
	if (panel == -1) {
		pmods->basetint.rgb[0] = m_SavedColour.rgb[0];
		pmods->basetint.rgb[1] = m_SavedColour.rgb[1];
		pmods->basetint.rgb[2] = m_SavedColour.rgb[2];
		sSimpleInstruction_eMsgRefreshTintFromCustomData_ msg;
		msg.msgid = eMsgRefreshTintFromCustomData;
		_12garage_store_piModVehicle.m_pPointer->SendVehicleMessage(msg);
		return;
	}
	pmods->panelcolour[panel].rgb[0] = m_SavedColour.rgb[0];
	pmods->panelcolour[panel].rgb[1] = m_SavedColour.rgb[1];
	pmods->panelcolour[panel].rgb[2] = m_SavedColour.rgb[2];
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
	if (damagePartRef != -1 && m_bSaveNoTint) {
		pmods->panelversion[damagePartRef] = pmods->panelversion[damagePartRef] & 0x7f;
	}
