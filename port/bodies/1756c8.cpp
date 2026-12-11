	CAutoPtr_IVehicle_int_ vehicle;
	vehicle.m_pPointer = nullptr;
	IPlayer *player = ((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->GetPlayer(EPlayer1);
	if (player == nullptr) {
		return vehicle;
	}
	CAutoPtr_CCharacter_int_ character = player->GetCharacter();
	if (character.m_pPointer == nullptr) {
		return vehicle;
	}
	if (character.m_pPointer->IsDriving()) {
		vehicle = character.m_pPointer->GetVehicle();
	} else if (!character.m_pPointer->IsOnFloor()) {
		vehicle = character.m_pPointer->GetEnteringVehicle();
	}
	return vehicle;
