	bool bFoundTarget = false;
	if (this->ValidWeapon() || m_data.m_requestedDrawWeapon.m_pPointer != nullptr) {
		MAm4 m4ShootMatrix = GameCamera::GetInstance()->GetCameraMatrix();
		// camera direction: the negated camera z axis, normalised over all four lanes
		float cameraDir[4];
		for (int lane = 0; lane < 4; lane++) {
			cameraDir[lane] = 0.0f - AP_F4(m4ShootMatrix.m_Matrix.col[2])[lane];
		}
		cameraDir[3] = (1.0f - AP_F4(m4ShootMatrix.m_Matrix.col[2])[3]) - 1.0f;
		float scale = 1.0f / sqrtf(cameraDir[0] * cameraDir[0] + cameraDir[1] * cameraDir[1] + cameraDir[2] * cameraDir[2] + cameraDir[3] * cameraDir[3]);
		MAv4 CameraDir;
		for (int lane = 0; lane < 4; lane++) {
			AP_F4(CameraDir.m_Vector)[lane] = cameraDir[lane] * scale;
		}
		MAv4 cameraPos;
		AP_COPY4(cameraPos.m_Vector, m4ShootMatrix.m_Matrix.col[3]);
		if (this->GetVehicle().m_pPointer == nullptr) {
			MAv4 shootPosition = this->GetShootPosition();
			bFoundTarget = m_data.m_autoTargeter.GetBestTarget_OnFoot(shootPosition, cameraPos, CameraDir, m_data.m_p_target);
		} else {
			MAv4 shootPosition = this->GetShootPosition();
			MAm4 characterMatrix = this->GetMatrix();
			STargetAngleBounds shootBounds;
			this->GetShootBounds(shootBounds);
			MAv4 direction;
			MAv4 up;
			AP_COPY4(direction.m_Vector, characterMatrix.m_Matrix.col[1]);
			AP_COPY4(up.m_Vector, characterMatrix.m_Matrix.col[0]);
			CAutoPtr_IVehicle_int_ vehicle = this->GetVehicle();
			bFoundTarget = m_data.m_autoTargeter.GetBestTarget_InCar(shootPosition, direction, up, cameraPos, CameraDir, shootBounds, m_data.m_p_target, vehicle);
		}
	}
	if (!bFoundTarget) {
		m_data.m_p_target.m_pPointer->Invalidate();
		this->InvalidateLookAt(false);
	}
	return bFoundTarget;
