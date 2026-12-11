	if (this->m_bUpdating) {
		this->m_RemoveUpdated.m_array[this->m_RemoveUpdated.m_size] = entity;
		this->m_RemoveUpdated.m_size = this->m_RemoveUpdated.m_size + 1;
		return;
	}
	for (size_t index = 0; index != this->m_UpdatedEntities.m_size; index++) {
		if (this->m_UpdatedEntities.m_array[index].m_pPointer == entity.m_pPointer) {
			for (size_t next = index + 1; next < this->m_UpdatedEntities.m_size; next++) {
				this->m_UpdatedEntities.m_array[next - 1] = this->m_UpdatedEntities.m_array[next];
			}
			this->m_UpdatedEntities.m_size = this->m_UpdatedEntities.m_size - 1;
			return;
		}
	}
