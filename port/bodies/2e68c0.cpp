	SNewVehicleHierarchyPart *first = (SNewVehicleHierarchyPart *)(pHierarchy + 1);
	SNewVehicleHierarchyPart *last = first + first->m_nskip;
	SNewVehicleHierarchyPart *current = first;
	while (current < last) {
		if (current->m_eType == 1 && (ePartSubType)current->m_eSubType == stype) {
			return (int)(short)current->m_DamagePartRef;
		}
		uint step = 1;
		if ((current->m_ChildTypes & 1) == 0) {
			step = (uint)current->m_nskip;
		}
		current = current + step;
	}
	return -1;
