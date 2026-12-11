	if (this->m_pSetList == nullptr) {
		return EStateOfActors_Max;
	}
	CGameTime *gameTime = (CGameTime *)_7hamster_g_aSingletons[0x25];
	unsigned int framesSinceUpdate = (unsigned int)gameTime->m_nGameFrame - this->m_lastUpdateFrame;
	if (framesSinceUpdate < 0x1f && this->m_currentState != EStateOfActors_Max) {
		return this->m_currentState;
	}
	return UpdateState();
