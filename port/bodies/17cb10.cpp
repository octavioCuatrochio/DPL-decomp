	CGameMenuLink *menuLink = (CGameMenuLink *)_7hamster_g_aSingletons[0x51];
	CMenuManager *menuManager = (CMenuManager *)_7hamster_g_aSingletons[0x4f];
	CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
	CGameMusicManager *musicManager = (CGameMusicManager *)_7hamster_g_aSingletons[0x68];
	CInGameSubtitles *subtitles = (CInGameSubtitles *)_7hamster_g_aSingletons[0x82];
	IMenuGUI *menuGui = menuManager->GetGUIPointer((EMenu)6).m_pPointer;

	if (strncmp(szCommand, "ve_tut_begin_timer", 0x12) == 0) {
		m_nTutorialStartDelay = 0x1e;
		if (!m_bTutorialRunthroughEnded) {
			m_fStartTime = menuGui->GetFrameTime();
		}
		return;
	}
	if (strncmp(szCommand, "ve_tut_fake_damage", 0x12) == 0) {
		menuLink->SetFloatValue(10.0f);
		return;
	}
	if (strncmp(szCommand, "ve_tut_timer_", 0xd) == 0) {
		int start = atoi(szCommand + 0xd);
		int duration = atoi(szParameters);
		float elapsed = menuGui->GetFrameTime() - m_fStartTime;
		if ((float)start < elapsed && elapsed < (float)(duration + start)) {
			menuLink->SetState(eMenuState_On);
			m_bTutorialRunthroughEnded = true;
			return;
		}
		menuLink->SetState(eMenuState_Off);
		return;
	}
	if (strncmp(szCommand, "ve_tut_first_button_", 0x14) == 0) {
		int start = atoi(szCommand + 0x14);
		float elapsed = menuGui->GetFrameTime() - m_fStartTime;
		if ((float)start <= elapsed) {
			if (!m_bDurationOver) {
				menuManager->EnableInput(true);
				menuLink->SetState(eMenuState_On);
				m_bDurationOver = true;
			}
			return;
		}
		if (m_bDurationOver) {
			return;
		}
		menuManager->EnableInput(false);
		menuLink->SetState(eMenuState_Off);
		return;
	}
	if (strncmp(szCommand, "ve_tut_replay", 0xd) == 0) {
		menuManager->ResetScreen((EMenu)6);
		m_bTutorialRunthroughEnded = false;
		m_bDurationOver = false;
		ProcessTutorialCommand((char *)"ve_tut_begin_timer", szParameters, eBuyGroup_None);
		return;
	}

	// start playing a speech sample as a one entry playlist
	auto playSpeech = [this, musicManager](const char *speech) {
		memset(&m_entry[0], 0, sizeof(m_entry[0]));
		m_entry[0].eType = EEntryType_Game;
		strcpy(m_entry[0].sData.sGameTrack.szFilename, speech);
	};
	auto startPlayList = [this, musicManager]() {
		m_playList.nCurrent = 0;
		m_playList.nEntries = 1;
		m_playList.pEntries = m_entry;
		m_playList.GeneratePlayOrder(false);
		m_playList.playOrder[m_playList.nEntries] = 0xff;
		EPlayList playList = _12garage_store_bTutorial ? EPlayList_VEditTut : EPlayList_VEditMusic;
		musicManager->SetPlayList(playList, &m_playList);
		musicManager->Activate(playList, 1);
	};
	bool subtitlesOn = (profile->m_current.sGameplay.flags >> 6 & 1) != 0;

	if (strncmp(szCommand, "ve_tut_invalidchoice_", 0x15) != 0) {
		if (strncmp(szCommand, "ve_tut_speech", 0xd) != 0) {
			return;
		}
		int speechIndex = atoi(szCommand + 0xd);
		m_nCurSpeechIndex = speechIndex;
		if ((unsigned long)(long)speechIndex > 0xd || speechIndex == 0) {
			return;
		}
		playSpeech(m_szSpeech[speechIndex - 1]);
		m_playList.pEntries = m_entry;
		m_playList.nCurrent = 0;
		m_playList.nEntries = 1;
		m_playList.GeneratePlayOrder(false);
		m_playList.playOrder[m_playList.nEntries] = 0xff;
		EPlayList playList = _12garage_store_bTutorial ? EPlayList_VEditTut : EPlayList_VEditMusic;
		musicManager->SetPlayList(playList, &m_playList);
		musicManager->Activate(playList, 1);
		if (!subtitlesOn) {
			return;
		}
		strcpy(m_cSubtitleText, "MUSIC\\01_2_TUT_0");
		strcat(m_cSubtitleText, szCommand + 0xd);
		subtitles->Activate(m_cSubtitleText);
		return;
	}

	// nagging when the wrong choice is made, cycling through three samples
	if (strncmp(szCommand + 0x15, "a", 1) == 0) {
		playSpeech(m_szSpeech[m_nNegativeSpeechCycle + 8]);
		if (subtitlesOn) {
			if (m_nNegativeSpeechCycle == 1) {
				subtitles->Activate((char *)"MUSIC\\01_2_TUT_NAG_01B");
			} else if (m_nNegativeSpeechCycle == 0) {
				subtitles->Activate((char *)"MUSIC\\01_2_TUT_NAG_01A");
			} else if (m_nNegativeSpeechCycle == 2) {
				subtitles->Activate((char *)"MUSIC\\01_2_TUT_NAG_01C");
			}
		}
	} else {
		playSpeech(m_szSpeech[m_nNegativeSpeechCycle + 0xb]);
		if (subtitlesOn) {
			if (m_nNegativeSpeechCycle == 1) {
				subtitles->Activate((char *)"MUSIC\\01_2_TUT_NAG_02B");
			} else if (m_nNegativeSpeechCycle == 0) {
				subtitles->Activate((char *)"MUSIC\\01_2_TUT_NAG_02A");
			} else if (m_nNegativeSpeechCycle == 2) {
				subtitles->Activate((char *)"MUSIC\\01_2_TUT_NAG_02C");
			}
		}
	}
	m_nNegativeSpeechCycle = m_nNegativeSpeechCycle + 1;
	if (2 < m_nNegativeSpeechCycle) {
		m_nNegativeSpeechCycle = 0;
	}
	startPlayList();
