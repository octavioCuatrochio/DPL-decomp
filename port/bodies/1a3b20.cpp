	this->m_bUpdating = true;
	if (this->m_UpdatedEntities.m_size != 0) {
		size_t index = 0;
		do {
			ILifeEntity *entity = this->m_UpdatedEntities.m_array[index].m_pPointer;
			index++;
			entity->Update();
		} while (index != this->m_UpdatedEntities.m_size);
	}
	this->m_bUpdating = false;
	if (this->m_RemoveUpdated.m_size != 0) {
		size_t index = 0;
		do {
			CAutoPtr_ILifeEntity_int_ entity = this->m_RemoveUpdated.m_array[index];
			index++;
			UnregisterUpdate(entity);
		} while (index != this->m_RemoveUpdated.m_size);
	}
	this->m_RemoveUpdated.m_size = 0;
