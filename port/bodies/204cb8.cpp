	CSFXServer *server = this->m_pI;
	for (int i = 0; i < (int)(server->m_UsedSFXSkidmark.m_pNext - server->m_UsedSFXSkidmark.m_Stack); i++) {
		static_cast<CVSkidmark *>(*server->m_UsedSFXSkidmark.m_Stack[i].pClientPtr)->Reset(true);
	}
	for (int i = 0; i < (int)(server->m_FreeSFXSkidmark.m_pNext - server->m_FreeSFXSkidmark.m_Stack); i++) {
		static_cast<CVSkidmark *>(server->m_FreeSFXSkidmark.m_Stack[i])->Reset(true);
	}
