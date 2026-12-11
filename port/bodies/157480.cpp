	CAutoPtr_PedestrianClass_int_ found;
	found.m_pPointer = nullptr;
	for (size_t index = 0; index < m_tPedestrian.m_size; index++) {
		PedestrianClass *pedestrian = m_tPedestrian.m_array[index].m_pPointer;
		if (pedestrian != nullptr && pCCharacter.m_pPointer == pedestrian->m_pCCharacter.m_pPointer) {
			found.m_pPointer = pedestrian;
		}
	}
	return found;
