	float tsf = 1.0f;
	float last[3];
	float offset[3];
	for (int lane = 0; lane < 3; lane++) {
		last[lane] = AP_F4(m_data.m_v4TargettablePositionOffsetLast_Smoothed.m_Vector)[lane];
	}
	float sf = ((float)((CGameTime *)_7hamster_g_aSingletons[0x25])->m_nGameFrame * 0.008333334f - m_data.m_fLastStepTime) * 29.999998f;
	if (!(sf < 1.0f)) {
		sf = 1.0f;
	}
	if (!(0.0f < sf)) {
		sf = 0.0f;
	}
	for (int lane = 0; lane < 3; lane++) {
		offset[lane] = (last[lane] * 1.0f - last[lane] * sf) + AP_F4(m_data.m_v4TargettablePositionOffset_Smoothed.m_Vector)[lane] * sf;
	}
	MAm4 matrix;
	if (this->GetAttached().m_pPointer == nullptr) {
		matrix = LinearInterpolate(m_data.m_m4PreviousMatrix, m_data.m_m4Matrix, sf, 1, 2);
	} else if (!this->IsDriving()) {
		matrix = this->GetAnimatedAttachedMatrix(tsf, tsf);
	} else {
		matrix = this->GetAttachedMatrix(tsf);
	}
	MAv4 targetPosition;
	for (int lane = 0; lane < 4; lane++) {
		AP_F4(targetPosition.m_Vector)[lane] =
			AP_F4(matrix.m_Matrix.col[0])[lane] * offset[0] + AP_F4(matrix.m_Matrix.col[1])[lane] * offset[1] +
			AP_F4(matrix.m_Matrix.col[2])[lane] * offset[2] + AP_F4(matrix.m_Matrix.col[3])[lane] * 1.0f;
	}
	return targetPosition;
