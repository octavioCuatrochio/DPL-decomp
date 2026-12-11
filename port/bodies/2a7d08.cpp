	AnimLib__CJointState *joints = (AnimLib__CJointState *)this->m_pMatrixPalette;
	AnimLib__CJointState *otherJoints = (AnimLib__CJointState *)other.m_pMatrixPalette;
	for (uint32 i = 0; i < 0x16; i++) {
		if (AP_F4(otherJoints[i].m_rotation.rotation.m_Quaternion)[0] != _14CMatrixPalette_m_magic_unused_value) {
			joints[i].m_rotation.rotation = AnimLib__nLerp(joints[i].m_rotation.rotation, otherJoints[i].m_rotation.rotation, by * p_fBlendAlphaArray[i]);
		}
	}
	return;
