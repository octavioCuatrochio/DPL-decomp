	CCharacter *character = piPlayer.m_pPointer->GetCharacter().m_pPointer;
	if (!character->IsCharacterHoldingWeapon()) {
		return;
	}
	MAv4 playerPosition = character->GetPosition();
	CCharacter *pedestrianCharacter = pPedestrian.m_pPointer->m_pCCharacter.m_pPointer;
	MAv4 pedestrianPosition = pedestrianCharacter->GetPosition();
	float *p = AP_F4(playerPosition.m_Vector);
	float *q = AP_F4(pedestrianPosition.m_Vector);
	float dx = p[0] - q[0];
	float dy = p[1] - q[1];
	float dz = p[2] - q[2];
	float dw = p[3] - q[3];
	float distance = sqrtf(dx * dx + dy * dy + dz * dz + dw * dw);
	if (!(distance < 13.0f)) {
		return;
	}
	float reciprocalDistance = 1.0f / distance;
	float heading = pPedestrian.m_pPointer->m_pCCharacter.m_pPointer->GetHeading();
	float headingCos = vu0_cos(heading);
	float headingSin = vu0_sin(heading);
	// facing test: dot product of the direction to the player with the pedestrian's heading vector
	float facing = headingSin * (dx * reciprocalDistance) + (dy * reciprocalDistance) * 0.0f
	             + headingCos * (dz * reciprocalDistance) + (dw * reciprocalDistance) * 0.0f;
	if (!(-0.25f < facing)) {
		return;
	}
	PedestrianClass *pedestrian = pPedestrian.m_pPointer;
	CTarget *target = pedestrian->m_pCCharacter.m_pPointer->GetActualTarget().m_pPointer;
	target->SetAsCharacter(CAutoPtr_ICharacter_int_{character});
	uint16 stateOfMind = pedestrian->m_ui16StateOfMind;
	uint16 newStateOfMind = stateOfMind | 0x400;
	pedestrian->m_ui16StateOfMind = newStateOfMind;
	if (stateOfMind != newStateOfMind) {
		pedestrian->m_rGossipTime = (float)((CGameTime *)_7hamster_g_aSingletons[0x25])->m_nGameFrame * 0.008333334f;
		pedestrian->ActionReaction(eREACT_NONE, 0);
		AdjustPingTime(-200, 0);
	}
