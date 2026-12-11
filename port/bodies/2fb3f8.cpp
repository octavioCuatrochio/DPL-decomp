	for (size_t n = m_vVultures.m_size; n != 0; n--) {
		sVultureData &vulture = m_vVultures.m_array[n - 1];
		if (vulture.piVehicle.m_pPointer == piSubject.m_pPointer && vulture.piVulture.m_pPointer == piInformee.m_pPointer &&
		    vulture.IODid == id) {
			// swap-with-last removal
			vulture = m_vVultures.m_array[m_vVultures.m_size - 1];
			m_vVultures.m_size = m_vVultures.m_size - 1;
		}
	}
	return true;
