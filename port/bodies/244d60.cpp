	eCharPositionType position = this->m_data->m_animPositionType;
	if (position == eCharPositionType_GenericPosition) {
		return -256.0f;
	}
	// the time of the clip when the character looks straight ahead, per seat
	float defaultTime;
	if (position == eCharPositionType_FrontRight || position == eCharPositionType_Driver) {
		defaultTime = g_fZeroAimHeadTime;
	} else if (position == eCharPositionType_RearLeft) {
		defaultTime = 1.0f;
	} else if (position == eCharPositionType_RearRight) {
		defaultTime = 0.0f;
	} else {
		defaultTime = -256.0f;
	}
	if (defaultTime == -256.0f) {
		return defaultTime;
	}
	if (eCharPositionType_BackRight < this->m_data->m_animPositionType) {
		return defaultTime;
	}
	// direction in the character's frame (rotation part transposed, like MAm4::getTranspose without the w column)
	const float *r0 = AP_F4(m.m_Matrix.col[0]);
	const float *r1 = AP_F4(m.m_Matrix.col[1]);
	const float *r2 = AP_F4(m.m_Matrix.col[2]);
	const float *r3 = AP_F4(m.m_Matrix.col[3]);
	const float *d = AP_F4(dir.m_Vector);
	float local[4];
	local[0] = r0[0] * d[0] + r0[1] * d[1] + r0[2] * d[2] + r3[0] * d[3];
	local[1] = r1[0] * d[0] + r1[1] * d[1] + r1[2] * d[2] + r3[1] * d[3];
	local[2] = r2[0] * d[0] + r2[1] * d[1] + r2[2] * d[2] + r3[2] * d[3];
	local[3] = r0[3] * d[0] + r1[3] * d[1] + r2[3] * d[2] + r3[3] * d[3];
	if (local[0] * local[0] + local[1] * local[1] + local[2] * local[2] + local[3] * local[3] < 9.9999994e-11f) {
		return defaultTime;
	}
	position = this->m_data->m_animPositionType;
	MAreal angle = 0.0f;
	if (position == eCharPositionType_FrontRight || position == eCharPositionType_Driver ||
	    position == eCharPositionType_RearLeft || position == eCharPositionType_RearRight) {
		angle = maATan2(-local[0], local[2]);
	}
	if (1.5707964f < angle) {
		if (s_fPosMinAimHeadingAngle[position] < -3.1415927f && s_fPosMaxAimHeadingAngle[position] < angle) {
			angle = angle - 6.2831855f;
		}
	} else if (angle < -1.5707964f) {
		if (3.1415927f < s_fPosMaxAimHeadingAngle[position] && angle < s_fPosMinAimHeadingAngle[position]) {
			angle = angle + 6.2831855f;
		}
	}
	float time = (angle - s_fPosMinAimHeadingAngle[position]) /
	             (s_fPosMaxAimHeadingAngle[position] - s_fPosMinAimHeadingAngle[position]);
	if (position == eCharPositionType_FrontRight || position == eCharPositionType_RearRight) {
		return 1.0f - time;
	}
	return time;
