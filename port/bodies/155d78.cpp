	CAutoPtr_PedestrianClass_int_ leastSignificant;
	leastSignificant.m_pPointer = nullptr;
	float lowestScore = 9999999.0f;
	MAm4 cameraMatrix = GameCamera::GetInstance()->GetCameraMatrix();
	for (size_t index = 0; index < m_tPedestrian.m_size; index++) {
		PedestrianClass *pedestrian = m_tPedestrian.m_array[index].m_pPointer;
		if (pedestrian == nullptr) {
			continue;
		}
		CCharacter *character = pedestrian->m_pCCharacter.m_pPointer;
		if (!bConsiderAll) {
			// cops and child pedestrians are not candidates
			if (character->GetRole() == eCharacterRole_Cop || pedestrian->m_childOf != 0) {
				continue;
			}
		}
		MAv4 characterPosition = character->GetPosition();
		MAv4 cameraToCharacter;
		float dx = AP_F4(characterPosition.m_Vector)[0] - AP_F4(cameraMatrix.m_Matrix.col[3])[0];
		float dy = AP_F4(characterPosition.m_Vector)[1] - AP_F4(cameraMatrix.m_Matrix.col[3])[1];
		float dz = AP_F4(characterPosition.m_Vector)[2] - AP_F4(cameraMatrix.m_Matrix.col[3])[2];
		float dw = AP_F4(characterPosition.m_Vector)[3] - AP_F4(cameraMatrix.m_Matrix.col[3])[3];
		AP_SET4(cameraToCharacter.m_Vector, dx, dy, dz, dw);
		MAv4 cameraFacing;
		AP_SET4(cameraFacing.m_Vector, 0.0f - AP_F4(cameraMatrix.m_Matrix.col[2])[0], 0.0f - AP_F4(cameraMatrix.m_Matrix.col[2])[1],
			0.0f - AP_F4(cameraMatrix.m_Matrix.col[2])[2], (1.0f - AP_F4(cameraMatrix.m_Matrix.col[2])[3]) - 1.0f);
		MAv4 cameraPosition;
		AP_COPY4(cameraPosition.m_Vector, cameraMatrix.m_Matrix.col[3]);
		MAreal score = PedestrianSignificanceScore(cameraPosition, cameraFacing, characterPosition, cameraToCharacter, dx * dx + dy * dy + dz * dz + dw * dw, false);
		if (score < lowestScore) {
			leastSignificant.m_pPointer = pedestrian;
			rReturnScore = score;
			lowestScore = score;
		}
	}
	return leastSignificant;
