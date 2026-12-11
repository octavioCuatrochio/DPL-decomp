	if (GetPartsAvailability(eVProp_PaintOptionsAvailable, eOption) == ePartsAvailability_NotAvailable) {
		return false;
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
	if (damagePartRef == -1 || pMods == nullptr) {
		return false;
	}
	m_bColourSaved = false;
	m_bSaveNoTint = false;
	m_PanelColourSaved = damagePartRef;
	if ((signed char)pMods->panelversion[damagePartRef] < 0) {
		m_SavedColour.rgb[0] = pMods->panelcolour[damagePartRef].rgb[0];
		m_SavedColour.rgb[1] = pMods->panelcolour[damagePartRef].rgb[1];
		m_SavedColour.rgb[2] = pMods->panelcolour[damagePartRef].rgb[2];
	} else {
		m_bSaveNoTint = true;
		m_SavedColour.rgb[0] = pMods->basetint.rgb[0];
		m_SavedColour.rgb[1] = pMods->basetint.rgb[1];
		m_SavedColour.rgb[2] = pMods->basetint.rgb[2];
	}
	m_bColourSaved = true;
	return true;
