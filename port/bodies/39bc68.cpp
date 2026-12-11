	CSpoolableTextDataCoordinator *object = new CSpoolableTextDataCoordinator();
	object->m_lastEntryID = 0xffff;
	return static_cast<IChunkDataCoordinator *>(object);
