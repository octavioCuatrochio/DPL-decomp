	CGameMenuLink *menuLink = (CGameMenuLink *)_7hamster_g_aSingletons[0x51];
	CMenuManager *menuManager = (CMenuManager *)_7hamster_g_aSingletons[0x4f];
	auto matches = [](const char *text, const char *prefix) {
		size_t length = strlen(prefix);
		return strncasecmp(text, prefix, length > 0x20 ? 0x20 : length) == 0;
	};
	menuManager->EnableInput(true);
	if (matches(szCommand, "ve_ctrl_insert")) {
		m_bNoController = false;
		menuManager->DropBack((EMenu)6, true);
		((CGameMusicManager *)_7hamster_g_aSingletons[0x68])->UnPause();
		((CGameSoundManager *)_7hamster_g_aSingletons[0x5e])->UnPause();
		((CInGameSubtitles *)_7hamster_g_aSingletons[0x82])->UnPause();
		return;
	}
	if (!matches(szCommand, "stat_territory")) {
		return;
	}
	int territory = ((CSystemConfig *)_7hamster_g_aSingletons[8])->GetTerritory();
	if (territory == 1) {
		menuLink->SetState(eMenuState_Off);
	} else if (territory < 2) {
		menuLink->SetState(eMenuState_On);
	} else if (territory < 4) {
		menuLink->SetState(eMenuState_Disabled);
	} else {
		menuLink->SetState(eMenuState_On);
	}
