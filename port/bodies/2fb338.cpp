	if (m_vVultures.m_size < 0x40) {
		for (size_t i = 0; i != m_vVehicles.m_size; i++) {
			SVehicleData &data = m_vVehicles.m_array[i];
			if (data.piVehicle.m_pPointer == piSubject.m_pPointer) {
				data.bHasVultures = true;
				sVultureData &vulture = m_vVultures.m_array[m_vVultures.m_size];
				vulture.piVehicle.m_pPointer = piSubject.m_pPointer;
				vulture.piVulture.m_pPointer = piInformee.m_pPointer;
				vulture.IODid = id;
				m_vVultures.m_size = m_vVultures.m_size + 1;
				return true;
			}
		}
	}
	return false;
