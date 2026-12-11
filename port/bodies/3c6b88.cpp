	CSubtitles *subtitles = new (hamster__cage_detail__AllocateCageSlot(ECageType_Subtitles)) CSubtitles;
	subtitles->m_hFile = -1;
	subtitles->m_bInitialised = false;
	subtitles->m_pBuffer = nullptr;
	subtitles->m_bFreeBuffer = false;
	subtitles->m_fCurrentTime = 0.0f;
	subtitles->m_hText = -1;
	for (unsigned int i = 0; i < 12; i++) {
		subtitles->m_pSubtitles[i] = nullptr;
	}
	return subtitles;
