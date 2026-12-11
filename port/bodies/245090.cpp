	eCharPositionType position = this->m_data->m_animPositionType;
	if (position == eCharPositionType_GenericPosition) {
		return -256.0f;
	}
	// the time of the clip when the character looks straight ahead, per seat
	float defaultTime;
	if (position == eCharPositionType_FrontRight || position == eCharPositionType_Driver) {
		defaultTime = g_fZeroAimHeadTime;
	} else if (position == eCharPositionType_RearLeft || position == eCharPositionType_RearRight) {
		defaultTime = 1.0f;
	} else {
		defaultTime = -256.0f;
	}
	if (defaultTime == -256.0f) {
		return defaultTime;
	}
	if (eCharPositionType_BackRight < this->m_data->m_animPositionType) {
		return defaultTime;
	}
	// target relative to the character, in the character's frame
	const float *r0 = AP_F4(m.m_Matrix.col[0]);
	const float *r1 = AP_F4(m.m_Matrix.col[1]);
	const float *r2 = AP_F4(m.m_Matrix.col[2]);
	const float *r3 = AP_F4(m.m_Matrix.col[3]);
	const float *t = AP_F4(target.m_Vector);
	const float *o = AP_F4(off.m_Vector);
	float diff[4];
	for (int i = 0; i < 4; i++) {
		diff[i] = t[i] - r3[i];
	}
	float local[4];
	local[0] = (r0[0] * diff[0] + r0[1] * diff[1] + r0[2] * diff[2] + r3[0] * diff[3]) - o[0];
	local[1] = (r1[0] * diff[0] + r1[1] * diff[1] + r1[2] * diff[2] + r3[1] * diff[3]) - o[1];
	local[2] = (r2[0] * diff[0] + r2[1] * diff[1] + r2[2] * diff[2] + r3[2] * diff[3]) - o[2];
	local[3] = (r0[3] * diff[0] + r1[3] * diff[1] + r2[3] * diff[2] + r3[3] * diff[3]) - o[3];
	if (local[0] * local[0] + local[1] * local[1] + local[2] * local[2] + local[3] * local[3] < 9.9999994e-11f) {
		return defaultTime;
	}
	position = this->m_data->m_animPositionType;
	float dir[2] = { 0.0f, 0.0f };
	if (position == eCharPositionType_FrontRight || position == eCharPositionType_Driver ||
	    position == eCharPositionType_RearLeft || position == eCharPositionType_RearRight) {
		float x = -local[0];
		float length = sqrtf(local[2] * local[2] + x * x);
		dir[1] = x / length;
		dir[0] = local[2] / length;
	}
	// MAv2 'is zero' test: |v - 0| < max(1, |2v|) * 5e-6 on both axes
	float scale0 = fabsf(dir[0] + dir[0]);
	float scale1 = fabsf(dir[1] + dir[1]);
	bool isZero = fabsf(dir[0] - 0.0f) < (1.0f < scale0 ? scale0 : 1.0f) * 5e-06f &&
	              fabsf(dir[1] - 0.0f) < (1.0f < scale1 ? scale1 : 1.0f) * 5e-06f;
	MAreal angle = isZero ? 0.0f : maATan2(dir[1], dir[0]);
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
