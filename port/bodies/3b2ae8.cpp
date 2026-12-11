	CCharacterSoundManager *object = new CCharacterSoundManager();
	object->m_bInitialised = false;
	object->m_cLoader.Initialise((char *)"AUDIO:SOUNDS\\CHRSOUND.DAT");
	for (int i = 0; i < 4; i++) {
		object->m_pcCharacterSoundModules[i] = new CharacterSoundModule(&object->m_cLoader, 0x15c + i);
	}
	return object;
