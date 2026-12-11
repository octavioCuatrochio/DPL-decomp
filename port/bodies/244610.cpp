	if (piQH.m_pPointer == nullptr) {
		fCrash = -3.4028235e38f;
		return false;
	}
	const float *accel = AP_F4(this->m_v4Accel.m_Vector);
	const float *prevVel = AP_F4(this->m_v4PrevVel.m_Vector);
	float accelSq = accel[0] * accel[0] + accel[1] * accel[1] + accel[2] * accel[2];
	float limit = bAiming ? 196.06001f : 294.09003f;
	limit = limit * g_fInCarStateMachineShuntG;
	if (!(limit * limit < accelSq)) {
		fCrash = 0.0f;
		return false;
	}
	float accelLength = sqrtf(accelSq);
	float dot = accel[0] * prevVel[0] + accel[1] * prevVel[1] + accel[2] * prevVel[2] + accel[3] * prevVel[3];
	float prevForward = prevVel[2];
	float prevLength = sqrtf(prevVel[0] * prevVel[0] + prevVel[1] * prevVel[1] + prevVel[2] * prevVel[2]);
	float crash;
	if (0.0f < prevForward) {
		if (dot < 0.0f) {
			if (!(dot / (accelLength * prevLength) <= vu0_cos(2.0943954f))) {
				fCrash = 0.0f;
				return false;
			}
			crash = accelLength / limit;
		} else if (dot <= 0.0f) {
			fCrash = 0.0f;
			return false;
		} else {
			if (!(dot / (accelLength * prevLength) <= vu0_cos(1.0471977f))) {
				fCrash = 0.0f;
				return false;
			}
			crash = -accelLength / limit;
		}
	} else if (0.0f <= prevForward) {
		fCrash = 0.0f;
		return false;
	} else {
		if (0.0f <= dot) {
			fCrash = 0.0f;
			return false;
		}
		if (!(dot / (accelLength * prevLength) <= vu0_cos(2.0943954f))) {
			fCrash = 0.0f;
			return false;
		}
		crash = -accelLength / limit;
	}
	fCrash = crash;
	if (1.25f < crash) {
		fCrash = 1.25f;
	} else if (crash < -1.25f) {
		fCrash = -1.25f;
	}
	return true;
