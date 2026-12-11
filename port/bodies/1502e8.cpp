	RETURNbUsingCameraDistance = false;
	RETURNrMAXCameraDistanceORPingRadiusSquared = 4356.0f;
	CLifeSystem *lifeSystem = (CLifeSystem *)_7hamster_g_aSingletons[0xa8];
	IPlayer *player = nullptr;
	if (lifeSystem->GetNumberOfPlayers() != 0) {
		player = lifeSystem->GetPlayer(EPlayer1);
	}
	GameCamera *camera = GameCamera::GetInstance();
	float distanceSquared = 0.0f;
	if (camera != nullptr && player != nullptr) {
		MAm4 cameraMatrix = camera->GetCameraMatrix();
		MAv4 playerPosition = player->GetPosition();
		float *p = AP_F4(playerPosition.m_Vector);
		float *c = AP_F4(cameraMatrix.m_Matrix.col[3]);
		float dx = p[0] - c[0];
		float dy = p[1] - c[1];
		float dz = p[2] - c[2];
		float dw = p[3] - c[3];
		distanceSquared = dx * dx + dy * dy + dz * dz + dw * dw + 64.0f;
	}
	if (4356.0f < distanceSquared && m_bDoneDisc != false && distanceSquared < 60000.0f) {
		RETURNbUsingCameraDistance = true;
		RETURNrMAXCameraDistanceORPingRadiusSquared = distanceSquared;
	}
