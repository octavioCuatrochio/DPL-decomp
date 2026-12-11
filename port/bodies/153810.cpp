	CCharacter *character = inPedestrian.m_pPointer->m_pCCharacter.m_pPointer;
	MAv4 characterPosition = character->GetPosition();
	MAv4 noVelocity;
	AP_SET4(noVelocity.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	if (!Collision(inPedestrian, noVelocity, characterPosition, v4StaticCollision, bPlayerOnly, true)) {
		return false;
	}
	if ((ui16MindStateChanges & 0x13) == 0) {
		float bumpSpeedSquared = AP_F4(v4StaticCollision.m_Vector)[0] * AP_F4(v4StaticCollision.m_Vector)[0] +
			AP_F4(v4StaticCollision.m_Vector)[1] * AP_F4(v4StaticCollision.m_Vector)[1] +
			AP_F4(v4StaticCollision.m_Vector)[2] * AP_F4(v4StaticCollision.m_Vector)[2] +
			AP_F4(v4StaticCollision.m_Vector)[3] * AP_F4(v4StaticCollision.m_Vector)[3];
		if (PEDESTRIAN_BUMPED_VELOCITY < bumpSpeedSquared) {
			ui16MindStateChanges = ui16MindStateChanges | 8;
			PlayCharacterSound(inPedestrian, 2);
		} else {
			inPedestrian.m_pPointer->m_ui16StateOfMind = inPedestrian.m_pPointer->m_ui16StateOfMind & 0xfff7;
		}
	}
	return true;
