	AnimLib__CJointState *joints = (AnimLib__CJointState *)this->m_pMatrixPalette;
	for (uint32 i = 0; i < 0x16; i++) {
		AP_F4(joints[i].m_rotation.rotation.m_Quaternion)[0] = _14CMatrixPalette_m_magic_unused_value;
		AP_F4(joints[i].m_translation.m_Vector)[0] = _14CMatrixPalette_m_magic_unused_value;
	}
	return;
