	this->m_bRendering = true;
	if (this->m_RenderedEntities.m_size != 0) {
		size_t index = 0;
		do {
			ILifeEntity *entity = this->m_RenderedEntities.m_array[index].m_pPointer;
			index++;
			entity->Render(viewport);
		} while (index != this->m_RenderedEntities.m_size);
	}
	this->m_bRendering = false;
	if (this->m_RemoveRendered.m_size != 0) {
		size_t index = 0;
		do {
			CAutoPtr_ILifeEntity_int_ entity = this->m_RemoveRendered.m_array[index];
			index++;
			InternalUnregisterRender(entity);
		} while (index != this->m_RemoveRendered.m_size);
	}
	this->m_RemoveRendered.m_size = 0;
