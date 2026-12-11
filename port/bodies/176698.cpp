	sCustomCar *customCar = nullptr;
	if (_12garage_store_piModVehicle.m_pPointer != nullptr && _12garage_store_pModBaseVO3 != nullptr) {
		customCar = _12garage_store_piModVehicle.m_pPointer->GetCustomCarData();
	}
	uint8 component;
	if (m_CurPST == PST_INVALID) {
		component = 0;
	} else if (m_CurPST == PST_NONE) {
		component = (customCar == nullptr) ? 0 : customCar->basetint.rgb[index];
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
		component = 0;
		if (damagePartRef != -1 && customCar != nullptr) {
			component = customCar->panelcolour[damagePartRef].rgb[index];
		}
	}
	return component;
