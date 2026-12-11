	float left = (this->m_input).m_left.m_input.impl_.m_pPointer->value_ * (this->m_input).m_left.m_fScale;
	if (1.0f < left) {
		left = 1.0f;
	}
	else if (left < -1.0f) {
		left = -1.0f;
	}
	float right = (this->m_input).m_right.m_input.impl_.m_pPointer->value_ * (this->m_input).m_right.m_fScale;
	if (1.0f < right) {
		right = 1.0f;
	}
	else if (right < -1.0f) {
		right = -1.0f;
	}
	if ((left != 0.0f) && (right != 0.0f)) {
		return -1.0f;
	}
	if ((left == 0.0f) && (right == 0.0f)) {
		return 1.0f;
	}
	return vu0_cos((left + right) * (this->m_input).m_angle);
