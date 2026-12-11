	if (hitPedestrian == nullptr) {
		return;
	}
	for (size_t index = 0; index < m_tPedestrian.m_size; index++) {
		PedestrianClass *pedestrian = m_tPedestrian.m_array[index].m_pPointer;
		if (pedestrian == nullptr || pedestrian->m_pCCharacter.m_pPointer != hitPedestrian) {
			continue;
		}
		CAutoPtr_CTarget_int_ target = hitPedestrian->GetActualTarget();
		if (piVehicle.m_pPointer == nullptr) {
			target.m_pPointer->SetAsPosition(*relative_position);
		} else {
			CAutoPtr_ICharacter_int_ driver = piVehicle.m_pPointer->GetDriver();
			if (driver.m_pPointer == nullptr) {
				target.m_pPointer->SetAsPosition(*relative_position);
			} else {
				target.m_pPointer->SetAsCharacter(driver);
			}
		}
		uint16 stateOfMind = pedestrian->m_ui16StateOfMind;
		pedestrian->m_ui16StateOfMind = stateOfMind | 0x100;
		if (stateOfMind != pedestrian->m_ui16StateOfMind) {
			pedestrian->ActionReaction(eREACT_NONE, 0);
		}
		return;
	}
