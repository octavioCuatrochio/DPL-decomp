	if (m_data.m_vehicle.m_pPointer != nullptr) {
		return m_data.m_vehicle.m_pPointer->GetHeading();
	}
	float stepFraction = ((float)((CGameTime *)_7hamster_g_aSingletons[0x25])->m_nGameFrame * 0.008333334f - m_data.m_fLastStepTime) * 29.999998f;
	if (!(stepFraction < 1.0f)) {
		stepFraction = 1.0f;
	}
	MAm4 *from = &m_data.m_m4PreviousMatrix;
	MAm4 *to = &m_data.m_m4Matrix;
	if (m_data.m_eRoleInLife == eCharacterRole_Player) {
		IPlayer *player = ((CLifeSystem *)(_7hamster_g_aSingletons[0xa8]))->GetPlayer(EPlayer1);
		CAutoPtr_IPlayerDriverBehaviour_int_ driverBehaviour = player->GetDriverBehaviour();
		if (driverBehaviour.m_pPointer->IsFreeAiming()) {
			from = &_10CCharacter_Static_matPlayerPrevious;
			to = &_10CCharacter_Static_matPlayerCurrent;
		}
	}
	if (!(0.0f < stepFraction)) {
		stepFraction = 0.0f;
	}
	MAm4 matrix = LinearInterpolate(*from, *to, stepFraction, 1, 2);
	return maATan2(AP_F4(matrix.m_Matrix.col[2])[0], AP_F4(matrix.m_Matrix.col[2])[2]);
