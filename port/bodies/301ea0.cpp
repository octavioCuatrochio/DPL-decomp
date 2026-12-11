	if (this->m_pHeader->m_uiVersion < 5) {
		return -1;
	}
	SNewVehicleHierarchyPart *first = this->m_pNewParts;
	SNewVehicleHierarchyPart *end = first + first->m_nskip;
	SNewVehicleHierarchyPart *cur = first;
	while (cur < end) {
		if ((int)type == (int)cur->m_eType && (int)stype == (int)cur->m_eSubType) {
			return (int32)(cur - first);
		}
		unsigned int skip = 1;
		if (cur->m_ChildTypes == 0) {
			skip = cur->m_nskip;
		}
		cur = cur + skip;
	}
	return -1;
