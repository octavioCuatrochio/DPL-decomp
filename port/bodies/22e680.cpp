	float tsf = 1.0f;
	float last[3];
	float offset[3];
	for (int lane = 0; lane < 3; lane++) {
		last[lane] = AP_F4(m_data.m_v4ShootPositionOffsetLast_Smoothed.m_Vector)[lane];
	}
	float sf = ((float)((CGameTime *)_7hamster_g_aSingletons[0x25])->m_nGameFrame * 0.008333334f - m_data.m_fLastStepTime) * 29.999998f;
	if (!(sf < 1.0f)) {
		sf = 1.0f;
	}
	if (!(0.0f < sf)) {
		sf = 0.0f;
	}
	for (int lane = 0; lane < 3; lane++) {
		offset[lane] = (last[lane] * 1.0f - last[lane] * sf) + AP_F4(m_data.m_v4ShootPositionOffset_Smoothed.m_Vector)[lane] * sf;
	}
	MAm4 interp;
	if (this->IsStandingOnMissionTruck()) {
		interp = this->GetAttachedMatrix(tsf);
	} else {
		CAutoPtr_IVehicle_int_ vehicle = this->GetVehicle();
		if (vehicle.m_pPointer == nullptr) {
			CAutoPtr_IVehicle_int_ enteringVehicle = this->GetEnteringVehicle();
			bool onFoot = enteringVehicle.m_pPointer == nullptr ||
			              m_data.m_embarkationState == EDriverEmbarkationState_AttemptingToGetIn ||
			              m_data.m_embarkationState == EDriverEmbarkationState_OutOfVehicle;
			if (onFoot) {
				MAq prev = MAq::construct(m_data.m_m4PreviousMatrix);
				MAq curr = MAq::construct(m_data.m_m4Matrix);
				MAq q = prev.slerp(curr, sf);
				MAv4 v;
				for (int lane = 0; lane < 3; lane++) {
					AP_F4(v.m_Vector)[lane] = 0.0f + (AP_F4(m_data.m_m4PreviousMatrix.m_Matrix.col[3])[lane] * 1.0f - AP_F4(m_data.m_m4PreviousMatrix.m_Matrix.col[3])[lane] * sf) +
					                          AP_F4(m_data.m_m4Matrix.m_Matrix.col[3])[lane] * sf;
				}
				AP_F4(v.m_Vector)[3] = 0.0f;
				MAm4 result;
				result.initFromQandV3(q, *(MAv3 *)&v);
				MAv4 shootPosition;
				for (int lane = 0; lane < 4; lane++) {
					AP_F4(shootPosition.m_Vector)[lane] =
						AP_F4(result.m_Matrix.col[0])[lane] * offset[0] + AP_F4(result.m_Matrix.col[1])[lane] * offset[1] +
						AP_F4(result.m_Matrix.col[2])[lane] * offset[2] + AP_F4(result.m_Matrix.col[3])[lane] * 1.0f;
				}
				return shootPosition;
			}
			interp = this->GetAnimatedAttachedMatrix(sf, 1.0f);
		} else if (this->IsDriving()) {
			interp = this->GetAttachedMatrix(tsf);
		} else {
			interp = this->GetAnimatedAttachedMatrix(sf, tsf);
		}
	}
	MAv4 shootPosition;
	for (int lane = 0; lane < 4; lane++) {
		AP_F4(shootPosition.m_Vector)[lane] =
			AP_F4(interp.m_Matrix.col[0])[lane] * offset[0] + AP_F4(interp.m_Matrix.col[1])[lane] * offset[1] +
			AP_F4(interp.m_Matrix.col[2])[lane] * offset[2] + AP_F4(interp.m_Matrix.col[3])[lane] * 1.0f;
	}
	return shootPosition;
