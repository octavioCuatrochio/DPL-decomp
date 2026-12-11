	float *orientation = phObjectOrientation(this->m_handlingData.body);
	MAq result;
	for (int i = 0; i < 4; i++) {
		AP_F4(result.m_Quaternion)[i] = orientation[i];
	}
	return result;
