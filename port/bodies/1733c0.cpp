	bool teleportrequired = false;
	IPlayer *player = ((CLifeSystem *)(_7hamster_g_aSingletons[0xa8]))->GetPlayer(EPlayer1);
	if (player != nullptr) {
		MAv4 playerPos = player->GetPosition();
		eGarages garage = veditGarage__GetNearestGarage(playerPos, teleportrequired);
		if (!teleportrequired) {
			((CLoadingScreen *)(_7hamster_g_aSingletons[0x9f]))->Deactivate();
		} else {
			ITeleport *teleport = (ITeleport *)_7hamster_g_aSingletons[0x96];
			MAv4 displayPos = veditGarage__GetGarageDisplayPosition(garage);
			teleport->RequestTeleport(displayPos, 0.0f, true);
		}
	}
	return teleportrequired;
