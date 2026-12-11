	CMenuManager *menuManager = (CMenuManager *)_7hamster_g_aSingletons[0x4f];
	if (!m_bNoController && ((CGamepad *)_7hamster_g_aSingletons[0x20])->IsPressed(GAMEPAD1, BUTTON_NOCONTROLLER) && !menuManager->IsScreenDeactivating()) {
		m_bNoController = true;
		menuManager->AddScreen((EMenu)6, (char *)"NoContr", true);
		((CGameSoundManager *)_7hamster_g_aSingletons[0x5e])->Pause();
		((CGameMusicManager *)_7hamster_g_aSingletons[0x68])->Pause();
		((CInGameSubtitles *)_7hamster_g_aSingletons[0x82])->Pause();
	}
