	Enum AIManagerVehicleType = NumberOf;
	CAutoPtr_IVehicle_int_ vehicleCopy;
	vehicleCopy.m_pPointer = piVehicle.m_pPointer;
	AIManagerClass *aiManager = (AIManagerClass *)(_7hamster_g_aSingletons[0x29]);
	AIVehicleAutoPtrClass aiVehicle = aiManager->AIManagerAIVehicle(AIManagerVehicleType, piVehicle);
	if (aiVehicle != (AIVehicleAutoPtrClass)nullptr) {
		IPlayer *player = ((CLifeSystem *)(_7hamster_g_aSingletons[0xa8]))->GetPlayer(EPlayer1);
		if (player != nullptr) {
			CAutoPtr_CCharacter_int_ playerCharacterPtr = player->GetCharacter();
			CCharacter *character = playerCharacterPtr.m_pPointer;
			if (character != nullptr && character->IsDriving() && character->GetVehicle().m_pPointer == vehicleCopy.m_pPointer) {
				character->ExitVehicleImmediate();
				character->SetLodHint(ELodHint_DontDraw);
			}
		}
		aiManager->AIManagerVehicleDelete(vehicleCopy);
	}
