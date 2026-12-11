	CParticleEffectManager *object = new CParticleEffectManager();
	object->_vb17649 = static_cast<CChunkDataReceiver *>(object);
	object->m_nChunkID = 0x54445450;
	object->m_EffectsDrawChain.m_next = &object->m_EffectsDrawChain;
	object->m_EffectsDrawChain.m_prev = &object->m_EffectsDrawChain;
	return object;
