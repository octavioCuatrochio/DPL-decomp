	AnimLib__CJointState *joints = (AnimLib__CJointState *)this->m_pMatrixPalette;
	AnimLib__CJointState *otherJoints = (AnimLib__CJointState *)otherPalette.m_pMatrixPalette;
	for (uint32 i = 0; i < 0x16; i++) {
		if (AP_F4(otherJoints[i].m_translation.m_Vector)[0] != _14CMatrixPalette_m_magic_unused_value) {
			joints[i].m_translation = otherJoints[i].m_translation;
		}
	}
	for (uint32 i = 0; i < 0x16; i++) {
		if (AP_F4(otherJoints[i].m_rotation.rotation.m_Quaternion)[0] != _14CMatrixPalette_m_magic_unused_value) {
			joints[i].m_rotation = otherJoints[i].m_rotation;
		}
	}
	return *this;
