	float x = AP_F4(m_data.m_v4ShootPositionOffset_Smoothed.m_Vector)[0];
	float y = AP_F4(m_data.m_v4ShootPositionOffset_Smoothed.m_Vector)[1];
	float z = AP_F4(m_data.m_v4ShootPositionOffset_Smoothed.m_Vector)[2];
	MAm4 matrix;
	if (this->GetAttached().m_pPointer == nullptr) {
		matrix = LinearInterpolate(m_data.m_m4PreviousMatrix, m_data.m_m4Matrix, sf, 1, 2);
	} else if (!this->IsDriving()) {
		matrix = this->GetAnimatedAttachedMatrix(sf, 1.0f);
	} else {
		matrix = this->GetAttachedMatrix(sf);
	}
	MAv4 shootPosition;
	for (int lane = 0; lane < 4; lane++) {
		AP_F4(shootPosition.m_Vector)[lane] =
			AP_F4(matrix.m_Matrix.col[0])[lane] * x + AP_F4(matrix.m_Matrix.col[1])[lane] * y +
			AP_F4(matrix.m_Matrix.col[2])[lane] * z + AP_F4(matrix.m_Matrix.col[3])[lane] * 1.0f;
	}
	return shootPosition;
