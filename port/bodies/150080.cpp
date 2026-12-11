	PedestrianClass *pedestrian = pPedestrian.m_pPointer;
	MAv4 pedestrianPosition = pedestrian->m_pCCharacter.m_pPointer->GetPosition();
	for (size_t index = 0; index < m_tShotRegister.m_size; index++) {
		MAv4 shotPosition;
		memcpy(&shotPosition, &m_tShotRegister.m_array[index], sizeof(MAv4));
		float *s = AP_F4(shotPosition.m_Vector);
		float *p = AP_F4(pedestrianPosition.m_Vector);
		float dx = s[0] - p[0];
		float dz = s[2] - p[2];
		float dw = s[3] - p[3];
		// the vertical difference is ignored (y is cleared)
		if (sqrtf(dx * dx + 0.0f * 0.0f + dz * dz + dw * dw) < 25.0f) {
			CTarget *target = pedestrian->m_pCCharacter.m_pPointer->GetActualTarget().m_pPointer;
			target->SetAsPosition(shotPosition);
			uint16 stateOfMind = pedestrian->m_ui16StateOfMind;
			pedestrian->m_ui16StateOfMind = stateOfMind | 0x800;
			if (stateOfMind != pedestrian->m_ui16StateOfMind) {
				pedestrian->m_rGossipTime = (float)((CGameTime *)_7hamster_g_aSingletons[0x25])->m_nGameFrame * 0.008333334f;
				pedestrian->ActionReaction(eREACT_NONE, 0);
			}
			return;
		}
	}
