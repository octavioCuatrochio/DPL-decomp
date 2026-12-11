	CSpoolableAudioDataCoordinator *object = new CSpoolableAudioDataCoordinator();
	object->m_lastEntryID = 0xffff;
	object->m_bRequired = false;
	return static_cast<IChunkDataCoordinator *>(object);
