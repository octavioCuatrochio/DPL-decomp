	AnimLib__CJointState *place = (AnimLib__CJointState *)(uintptr_t)_14CMatrixPalette_m_matrix_palette_address;
	for (uint32 i = 0; i < 0x16; i++) {
		new ((void *)(place)) AnimLib__CJointState();
		place = place + 1;
	}
	this->m_pMatrixPalette = (t_MatrixPalette *)(uintptr_t)_14CMatrixPalette_m_matrix_palette_address;
	_14CMatrixPalette_m_matrix_palette_address = _14CMatrixPalette_m_matrix_palette_address + 0x2c0;
	AnimLib__CJointState *joints = (AnimLib__CJointState *)this->m_pMatrixPalette;
	for (uint32 i = 0; i < 0x16; i++) {
		AP_F4(joints[i].m_rotation.rotation.m_Quaternion)[0] = _14CMatrixPalette_m_magic_unused_value;
		AP_F4(joints[i].m_translation.m_Vector)[0] = _14CMatrixPalette_m_magic_unused_value;
	}
