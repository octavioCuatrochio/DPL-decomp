	if (this->m_bRendering) {
		this->m_RemoveRendered.m_array[this->m_RemoveRendered.m_size] = entity;
		this->m_RemoveRendered.m_size = this->m_RemoveRendered.m_size + 1;
		return;
	}
	for (size_t index = 0; index != this->m_RenderedEntities.m_size; index++) {
		if (this->m_RenderedEntities.m_array[index].m_pPointer == entity.m_pPointer) {
			for (size_t next = index + 1; next < this->m_RenderedEntities.m_size; next++) {
				this->m_RenderedEntities.m_array[next - 1] = this->m_RenderedEntities.m_array[next];
			}
			this->m_RenderedEntities.m_size = this->m_RenderedEntities.m_size - 1;
			return;
		}
	}
