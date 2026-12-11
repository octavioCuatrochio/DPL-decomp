	size_t count = m_tPedestrian.m_size;
	for (size_t index = 0; index < count; index++) {
		if (m_tPedestrian.m_array[index].m_pPointer != nullptr) {
			requestDeletion(m_tPedestrian.m_array[index]);
		}
	}
