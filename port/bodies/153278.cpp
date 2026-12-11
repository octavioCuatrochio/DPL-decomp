	if (inPedestrian.m_pPointer == nullptr) {
		return false;
	}
	CCharacter *ownCharacter = inPedestrian.m_pPointer->m_pCCharacter.m_pPointer;
	if (ownCharacter == nullptr) {
		return false;
	}
	bool bTakeAvoidingAction = false;
	if (!bJustPlayerCharacter) {
		// check against every other pedestrian
		for (size_t index = 0; index < m_tPedestrian.m_size; index++) {
			PedestrianClass *other = m_tPedestrian.m_array[index].m_pPointer;
			if (other == nullptr) {
				continue;
			}
			CCharacter *otherCharacter = other->m_pCCharacter.m_pPointer;
			if (otherCharacter == nullptr || otherCharacter == ownCharacter) {
				continue;
			}
			MAv4 otherPosition = otherCharacter->GetPosition();
			MAv4 vectorToOther;
			AP_SET4(vectorToOther.m_Vector, AP_F4(otherPosition.m_Vector)[0] - AP_F4(v4CheckPosition.m_Vector)[0],
				AP_F4(otherPosition.m_Vector)[1] - AP_F4(v4CheckPosition.m_Vector)[1],
				AP_F4(otherPosition.m_Vector)[2] - AP_F4(v4CheckPosition.m_Vector)[2],
				AP_F4(otherPosition.m_Vector)[3] - AP_F4(v4CheckPosition.m_Vector)[3]);
			CollisionReaction(v4CheckVelocity, vectorToOther, v4OutAnyCollision, bTakeAvoidingAction, bStaticCollision, 0.25f);
		}
	}
	// and against the player
	CLifeSystem *lifeSystem = (CLifeSystem *)_7hamster_g_aSingletons[0xa8];
	if (lifeSystem->GetNumberOfPlayers() != 0) {
		IPlayer *player = lifeSystem->GetPlayer(EPlayer1);
		if (player == nullptr) {
			return bTakeAvoidingAction;
		}
		MAv4 playerPosition = player->GetPosition();
		MAv4 vectorToPlayer;
		AP_SET4(vectorToPlayer.m_Vector, AP_F4(playerPosition.m_Vector)[0] - AP_F4(v4CheckPosition.m_Vector)[0],
			AP_F4(playerPosition.m_Vector)[1] - AP_F4(v4CheckPosition.m_Vector)[1],
			AP_F4(playerPosition.m_Vector)[2] - AP_F4(v4CheckPosition.m_Vector)[2],
			AP_F4(playerPosition.m_Vector)[3] - AP_F4(v4CheckPosition.m_Vector)[3]);
		CollisionReaction(v4CheckVelocity, vectorToPlayer, v4OutAnyCollision, bTakeAvoidingAction, bStaticCollision, 0.41f);
	}
	return bTakeAvoidingAction;
