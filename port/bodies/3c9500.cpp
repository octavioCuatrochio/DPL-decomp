	CLoop *object = new CLoop();
	object->m_timeframes.m_next = &object->m_timeframes;
	object->m_timeframes.m_prev = &object->m_timeframes;
	return object;
