	CGenericStringManager *object = new CGenericStringManager();
	object->m_language = ((ISystemConfig *)_7hamster_g_aSingletons[8])->GetTextLanguage();
	for (unsigned int i = 0; i < 3; i++) {
		object->m_textHandles[i].szFilename[0] = 0;
		object->m_textHandles[i].hText = (RI_HTEXT)-1;
	}
	return object;
