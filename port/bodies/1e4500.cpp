	for (uint32 scrIndex = 0; scrIndex < m_ScreensList.m_size; scrIndex++) {
		if (strncasecmp(scrName, m_ScreensList.m_array[scrIndex].m_pPointer->m_ExpData.strScreenTag, 7) == 0) {
			this->AddScreenToStack(scrIndex, bSkipDeactivateEffects);
			return true;
		}
	}
	return false;
