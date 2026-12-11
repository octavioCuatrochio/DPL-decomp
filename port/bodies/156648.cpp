	if (hitPedestrian == nullptr) {
		return;
	}
	for (size_t index = 0; index < m_tPedestrian.m_size; index++) {
		PedestrianClass *pedestrian = m_tPedestrian.m_array[index].m_pPointer;
		if (pedestrian == nullptr || pedestrian->m_pCCharacter.m_pPointer != hitPedestrian) {
			continue;
		}
		if (perpetrator.m_pPointer != nullptr) {
			hitPedestrian->GetActualTarget().m_pPointer->SetAsCharacter(perpetrator);
		}
		uint16 stateOfMind = pedestrian->m_ui16StateOfMind;
		pedestrian->m_ui16StateOfMind = stateOfMind | 0x40;
		if (stateOfMind != pedestrian->m_ui16StateOfMind) {
			pedestrian->ActionReaction(eREACT_NONE, 0);
		}
		return;
	}
