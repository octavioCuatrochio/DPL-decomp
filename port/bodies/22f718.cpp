	for (int i = 0; i < 2; i++) {
		for (int j = 0; j < 2; j++) {
			if (m_data.m_missionAnimations[i][j].m_state == 0) {
				return true;
			}
		}
	}
	return false;
