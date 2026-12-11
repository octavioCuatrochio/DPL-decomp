	if (m_tShotRegister.m_size == 0x10) {
		// the register is full: drop the oldest shot
		for (size_t index = 0; index < m_tShotRegister.m_size - 1; index++) {
			memcpy(&m_tShotRegister.m_array[index], &m_tShotRegister.m_array[index + 1], sizeof(MAv4));
		}
		m_tShotRegister.m_size = m_tShotRegister.m_size - 1;
	}
	memcpy(&m_tShotRegister.m_array[m_tShotRegister.m_size], &fromPosition, sizeof(MAv4));
	m_tShotRegister.m_size = m_tShotRegister.m_size + 1;
	AdjustPingTime((int16)0xff88, (int16)0xfd44);
