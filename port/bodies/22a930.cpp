	float x = AP_F4(m_data.m_v4TargettablePositionOffset_Smoothed.m_Vector)[0];
	float y = AP_F4(m_data.m_v4TargettablePositionOffset_Smoothed.m_Vector)[1];
	float z = AP_F4(m_data.m_v4TargettablePositionOffset_Smoothed.m_Vector)[2];
	MAm4 attachedMatrix;
	const MAm4 *matrix = &m_data.m_m4Matrix;
	if (this->GetAttached().m_pPointer != nullptr) {
		if (!this->IsDriving()) {
			attachedMatrix = this->GetAnimatedAttachedMatrix(1.0f, 1.0f);
		} else {
			attachedMatrix = this->GetAttachedMatrix(1.0f);
		}
		matrix = &attachedMatrix;
	}
	MAv4 targetPosition;
	for (int lane = 0; lane < 4; lane++) {
		AP_F4(targetPosition.m_Vector)[lane] =
			AP_F4(matrix->m_Matrix.col[0])[lane] * x + AP_F4(matrix->m_Matrix.col[1])[lane] * y +
			AP_F4(matrix->m_Matrix.col[2])[lane] * z + AP_F4(matrix->m_Matrix.col[3])[lane] * 1.0f;
	}
	return targetPosition;
