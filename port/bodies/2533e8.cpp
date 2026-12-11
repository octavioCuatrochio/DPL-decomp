	CharacterData *data = this->m_data;
	bool turned = false;
	if ((&data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i() &&
		!(&this->m_data->m_fullBodyAnim)->IsFinished()) {
		data = this->m_data;
		float rotationY = data->m_animLinearRotationY;
		turned = true;
		if (rotationY != 0.0f) {
			MAm4 m4TurnMatrix;
			m4TurnMatrix.setYRotation(rotationY * 0.033333335f);
			data = this->m_data;
			MAm4 turnedMatrix = data->m_m4Matrix * m4TurnMatrix;
			data->m_m4Matrix = turnedMatrix;
		}
	}
	if (!turned) {
		this->m_data->m_animLinearRotationY = 0.0f;
	}
	// PS2: VU0 dot product of all four lanes, ((x*x + y*y) + z*z) + w*w
	data = this->m_data;
	float *vel = AP_F4(data->m_additionalVelocity.m_Vector);
	float speedSq = ((vel[0] * vel[0] + vel[1] * vel[1]) + vel[2] * vel[2]) + vel[3] * vel[3];
	if (0.001f <= speedSq) {
		this->ApplyFrictionAndGravityToVel(1.0f);
	}
	float groundHeight = this->m_groundHeight;
	if (-3.40282347e+38f < groundHeight) {
		data = this->m_data;
		if (!(groundHeight + 0.01f < AP_F4(data->m_m4Matrix.m_Matrix.col[3])[1])) {
			AP_F4(data->m_additionalVelocity.m_Vector)[1] = 0.0f;
			this->m_flying = false;
		}
	}
	groundHeight = this->m_groundHeight;
	if (-3.40282347e+38f < groundHeight) {
		data = this->m_data;
		if (AP_F4(data->m_m4Matrix.m_Matrix.col[3])[1] < groundHeight) {
			AP_F4(data->m_m4Matrix.m_Matrix.col[3])[1] = groundHeight;
			AP_F4(this->m_data->m_additionalVelocity.m_Vector)[1] = 0.0f;
		}
	}
