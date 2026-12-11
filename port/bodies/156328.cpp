	MAv4 cameraFacing;
	MAv4 cameraPosition;
	AP_SET4(cameraFacing.m_Vector, 0.0f, 0.0f, 1.0f, 0.0f);
	AP_SET4(cameraPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	GameCamera *camera = GameCamera::GetInstance();
	if (camera != nullptr) {
		MAm4 cameraMatrix = camera->GetCameraMatrix();
		AP_F4(cameraFacing.m_Vector)[0] = AP_F4(cameraMatrix.m_Matrix.col[2])[0] * -1.0f;
		AP_F4(cameraFacing.m_Vector)[1] = AP_F4(cameraMatrix.m_Matrix.col[2])[1] * -1.0f;
		AP_F4(cameraFacing.m_Vector)[2] = AP_F4(cameraMatrix.m_Matrix.col[2])[2] * -1.0f;
		AP_F4(cameraFacing.m_Vector)[3] = AP_F4(cameraMatrix.m_Matrix.col[2])[3] * -1.0f;
		AP_COPY4(cameraPosition.m_Vector, cameraMatrix.m_Matrix.col[3]);
	}
	if (pCCharacter.m_pPointer == nullptr) {
		return 9.0f;
	}
	MAv4 characterPosition = pCCharacter.m_pPointer->GetPosition();
	MAv4 cameraToCharacter;
	AP_F4(cameraToCharacter.m_Vector)[0] = AP_F4(characterPosition.m_Vector)[0] - AP_F4(cameraPosition.m_Vector)[0];
	AP_F4(cameraToCharacter.m_Vector)[1] = AP_F4(characterPosition.m_Vector)[1] - AP_F4(cameraPosition.m_Vector)[1];
	AP_F4(cameraToCharacter.m_Vector)[2] = AP_F4(characterPosition.m_Vector)[2] - AP_F4(cameraPosition.m_Vector)[2];
	AP_F4(cameraToCharacter.m_Vector)[3] = AP_F4(characterPosition.m_Vector)[3] - AP_F4(cameraPosition.m_Vector)[3];
	float distanceSquared = AP_F4(cameraToCharacter.m_Vector)[0] * AP_F4(cameraToCharacter.m_Vector)[0] +
		AP_F4(cameraToCharacter.m_Vector)[1] * AP_F4(cameraToCharacter.m_Vector)[1] +
		AP_F4(cameraToCharacter.m_Vector)[2] * AP_F4(cameraToCharacter.m_Vector)[2] +
		AP_F4(cameraToCharacter.m_Vector)[3] * AP_F4(cameraToCharacter.m_Vector)[3];
	MAreal score = PedestrianSignificanceScore(cameraPosition, cameraFacing, characterPosition, cameraToCharacter, distanceSquared, bInCar);
	return score - (1.0f - 1.0f / distanceSquared);
