	if (this->ValidWeapon()) {
		MAm4 m4ShootMatrix = GameCamera::GetInstance()->GetCameraMatrix();
		// camera direction: the negated camera z axis, flattened (y = 0) and normalised
		float cameraDir[4];
		for (int lane = 0; lane < 4; lane++) {
			cameraDir[lane] = 0.0f - AP_F4(m4ShootMatrix.m_Matrix.col[2])[lane];
		}
		cameraDir[3] = (1.0f - AP_F4(m4ShootMatrix.m_Matrix.col[2])[3]) - 1.0f;
		cameraDir[1] = 0.0f;
		float scale = 1.0f / sqrtf(cameraDir[0] * cameraDir[0] + cameraDir[1] * cameraDir[1] + cameraDir[2] * cameraDir[2] + cameraDir[3] * cameraDir[3]);
		MAv4 CameraDir;
		for (int lane = 0; lane < 4; lane++) {
			AP_F4(CameraDir.m_Vector)[lane] = cameraDir[lane] * scale;
		}
		MAv4 cameraPos;
		AP_COPY4(cameraPos.m_Vector, m4ShootMatrix.m_Matrix.col[3]);
		if (this->GetVehicle().m_pPointer == nullptr) {
			MAv4 shootPosition = this->GetShootPosition();
			m_data.m_autoTargeter.GetOptionalTargets_OnFoot(shootPosition, m_data.m_p_target, cameraPos, CameraDir, p_targetLeftRef, p_targetRightRef);
		} else {
			MAv4 shootPosition = this->GetShootPosition();
			MAm4 characterMatrix = this->GetMatrix();
			STargetAngleBounds shootBounds;
			this->GetShootBounds(shootBounds);
			MAv4 direction;
			MAv4 up;
			AP_COPY4(direction.m_Vector, characterMatrix.m_Matrix.col[2]);
			AP_COPY4(up.m_Vector, characterMatrix.m_Matrix.col[1]);
			CAutoPtr_IVehicle_int_ vehicle = this->GetVehicle();
			m_data.m_autoTargeter.GetOptionalTargets_InCar(shootPosition, m_data.m_p_target, direction, up, cameraPos, CameraDir, shootBounds, p_targetLeftRef, p_targetRightRef, vehicle);
		}
	}
