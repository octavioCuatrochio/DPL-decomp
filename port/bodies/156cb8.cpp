	if (!(0.0f <= rRadiusSquared) || m_tPedestrian.m_size == 0) {
		return false;
	}
	bool found = false;
	for (size_t index = 0; index < m_tPedestrian.m_size; index++) {
		PedestrianClass *pedestrian = m_tPedestrian.m_array[index].m_pPointer;
		if (pedestrian == nullptr || pedestrian == excludePedestrian.m_pPointer) {
			continue;
		}
		MAv4 pedestrianPosition = pedestrian->m_pCCharacter.m_pPointer->GetPosition();
		float dx = AP_F4(pedestrianPosition.m_Vector)[0] - AP_F4(v4Position.m_Vector)[0];
		float dy = AP_F4(pedestrianPosition.m_Vector)[1] - AP_F4(v4Position.m_Vector)[1];
		float dz = AP_F4(pedestrianPosition.m_Vector)[2] - AP_F4(v4Position.m_Vector)[2];
		float dw = AP_F4(pedestrianPosition.m_Vector)[3] - AP_F4(v4Position.m_Vector)[3];
		float distanceSquared = dx * dx + dy * dy + dz * dz + dw * dw;
		if (distanceSquared < rRadiusSquared) {
			if (justCheck) {
				return true;
			}
			AP_SET4(v4VectorToNearest.m_Vector, dx, dy, dz, dw);
			found = true;
			rRadiusSquared = distanceSquared;
		}
	}
	if (includePlayer) {
		CLifeSystem *lifeSystem = (CLifeSystem *)_7hamster_g_aSingletons[0xa8];
		IPlayer *player = nullptr;
		if (lifeSystem->GetNumberOfPlayers() != 0) {
			player = lifeSystem->GetPlayer(EPlayer1);
		}
		if (player == nullptr) {
			return found;
		}
		MAv4 playerPosition = player->GetPosition();
		float dx = AP_F4(playerPosition.m_Vector)[0] - AP_F4(v4Position.m_Vector)[0];
		float dy = AP_F4(playerPosition.m_Vector)[1] - AP_F4(v4Position.m_Vector)[1];
		float dz = AP_F4(playerPosition.m_Vector)[2] - AP_F4(v4Position.m_Vector)[2];
		float dw = AP_F4(playerPosition.m_Vector)[3] - AP_F4(v4Position.m_Vector)[3];
		if (rRadiusSquared <= dx * dx + dy * dy + dz * dz + dw * dw) {
			return found;
		}
		AP_SET4(v4VectorToNearest.m_Vector, dx, dy, dz, dw);
		found = true;
	}
	return found;
