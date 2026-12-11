	CMenuManager *menuManager = (CMenuManager *)_7hamster_g_aSingletons[0x4f];
	CGameMusicManager *musicManager = (CGameMusicManager *)_7hamster_g_aSingletons[0x68];
	CUserCommandProxy *commandProxy = (CUserCommandProxy *)_7hamster_g_aSingletons[0x10];

	uint32 moodData = 0;
	((IRenderer *)_7hamster_g_aSingletons[4])->SetMoodPrivate((ERendererMood)0x10, &moodData);
	((SimulationInputManager *)_7hamster_g_aSingletons[0x74])->Reconnect();
	((VisualsInputManager *)_7hamster_g_aSingletons[0x75])->Reconnect();
	((FrontendInputManager *)_7hamster_g_aSingletons[0x76])->Reconnect();
	((CLoadingScreen *)_7hamster_g_aSingletons[0x9f])->Activate(false);
	_12garage_store_bInGarageMode = true;
	m_bNoController = false;
	_12garage_store_bDontPlayAcceptSound = false;
	m_nTutorialStartDelay = 0;
	_11veditGarage_g_TeleportRequest = eGarageNone;
	if (FindCarInGarage((tVehicleModelUID)0x2f) == 0) {
		veditGarage__AddVehicleToGarage((tVehicleModelUID)0x2f);
	}
	g_bMenuSFXDrawOverride = false;

	// work out which garage the player is at
	IPlayer *player = ((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->GetPlayer(EPlayer1);
	m_Garage = eGarageHuntsPoint;
	m_bTeleporting = false;
	if (player != nullptr) {
		MAv4 playerPosition = player->GetPosition();
		m_Garage = veditGarage__GetNearestGarage(playerPosition, m_bTeleporting);
	}
	m_eCurrentState = eLoading;
	m_GarageCam.m_Garage = m_Garage;
	CAutoPtr_ICamera_int_ garageCamera;
	garageCamera.m_pPointer = &m_GarageCam;
	CAutoPtr_IVehicle_int_ noVehicle;
	noVehicle.m_pPointer = nullptr;
	m_GarageCam.SetVehicle(noVehicle);
	m_GarageCam.SyncCoords();
	m_GarageCam.m_EO = 0.0f;
	m_GarageCam.m_HO = 0.0f;
	m_GarageCam.RecalculateMatrix();
	m_bLoadingOn = false;
	m_bCustomColourMode = false;
	_11veditGarage_g_veditInfo.m_bTestTrackActive = false;
	_12garage_store_bTTA = false;
	_12garage_store_bentryvehicleexit = false;
	_11veditGarage_g_veditInfo.m_bWasInGarage = true;

	// reset the state of the editor
	m_SelectVehicleTimer = 0.0f;
	m_DialogTriggerMessage[0] = '\0';
	m_SavedSelectedSlotOnEnter = _12garage_store_MVgarageslot;
	m_CurPST = PST_INVALID;
	m_DisplayElevate = 0.0f;
	m_DisplayHeading = 0.0f;
	m_DisplayRotate = 0.0f;
	m_SelectedVehicle = tVehicleModelUID_Invalid;
	m_VehicleInNameBuffer = tVehicleModelUID_Invalid;
	m_EntryVehicleType = tVehicleModelUID_Invalid;
	m_SavedSelectedVehicleOnEnter = tVehicleModelUID_Invalid;
	m_LastVehicleLoaded = tVehicleModelUID_Invalid;
	m_VName = nullptr;
	m_piEntryVehicle.m_pPointer = nullptr;
	m_piDisplayVehicle.m_pPointer = nullptr;
	m_SavedModKitPartsOnEnter = 0;
	m_nVariationOnEnter = 0;
	AP_SET4(m_DisplayPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	m_bDialogReturn = false;
	m_bColourSaved = false;
	m_bSaveNoTint = false;
	m_PanelColourSaved = -1;
	m_bEntryVehicleSelected = false;
	m_EntryVehicleSlot = 0;
	m_nCurrentSelectedKit = 0;
	m_bSavedEntryVehicleSelectedOnEnter = false;
	m_bDroppingBack = false;
	CAutoPtr_IUserCommand_int_ noSender;
	noSender.m_pPointer = nullptr;
	commandProxy->IssueCommand((char *)"exitMenu", noSender);
	CGameOverlayManager *overlayManager = (CGameOverlayManager *)_7hamster_g_aSingletons[0x80];
	overlayManager->EnableOverlays(false);
	overlayManager->EnableOverheadMap(false);
	((FrontendInputManager *)_7hamster_g_aSingletons[0x76])->DisableAction(EInputAction_Jukebox_NextTrack);
	((FrontendInputManager *)_7hamster_g_aSingletons[0x76])->DisableAction(EInputAction_Jukebox_PrevTrack);
	m_bLaunchOverwriteScreen = false;
	SavePlayerEntryCar();

	// put the player character back into the vehicle it came in (or onto its feet) and hide it
	if (player != nullptr) {
		CAutoPtr_CCharacter_int_ character = player->GetCharacter();
		if (character.m_pPointer != nullptr) {
			CCharacter *playerCharacter = character.m_pPointer;
			playerCharacter->SetLodHint(ELodHint_DontDraw);
			CAutoPtr_IVehicle_int_ entryVehicle = m_piEntryVehicle;
			if (entryVehicle.m_pPointer == nullptr) {
				MAv4 position = playerCharacter->GetPosition();
				MAreal heading = playerCharacter->GetHeading();
				ECharacterType characterType = playerCharacter->GetCharacterType();
				ECharacterRoles role = playerCharacter->GetRole();
				CAutoPtr_IWeapon_int_ weapon = playerCharacter->GetWeapon__c();
				MAreal health = playerCharacter->GetHealth();
				CAutoPtr_ICharacter_int_ noTarget;
				noTarget.m_pPointer = nullptr;
				playerCharacter->Reset(position, heading, characterType, eACond_Default, role, nullptr, false, weapon, nullptr, noTarget, false, health, false);
			} else {
				EVehicleDoor door = playerCharacter->GetVehicleDoor();
				CloseDoor(entryVehicle, door);
				MAv4 offset;
				AP_SET4(offset.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
				ECharacterType characterType = playerCharacter->GetCharacterType();
				ECharacterRoles role = playerCharacter->GetRole();
				CAutoPtr_IWeapon_int_ weapon = playerCharacter->GetWeapon__c();
				MAreal health = playerCharacter->GetHealth();
				playerCharacter->Reset(m_piEntryVehicle, offset, characterType, role, EVehicleDoor_FrontLeft, eACond_Default, eAState_Default, weapon, eWeaponAnimType_Undef, health);
			}
		}
	}
	DisappearPlayer(true, true);

	// start the garage camera from the game camera
	m_GarageCam.m_GameCacheMat = GameCamera::GetInstance()->GetCameraMatrix();
	if (m_piEntryVehicle.m_pPointer != nullptr) {
		CAutoPtr_const_IVehicleSpecification_int_ spec = m_piEntryVehicle.m_pPointer->GetSpecification();
		m_SelectedVehicle = ((CVehicleSpecification *)spec.m_pPointer)->GetVehicleType();
		SpawnDisplayVehicle();
		m_GarageCam.m_Origin = m_GarageCam.m_tOrigin;
		m_GarageCam.m_H = m_GarageCam.m_tH;
		m_GarageCam.m_E = m_GarageCam.m_tE;
		m_GarageCam.m_Z = m_GarageCam.m_tZ;
		m_GarageCam.m_Frac = 0.0f;
	}
	GameCamera::GetInstance()->SetOverrideCamera(garageCamera, 1);
	GameCamera::GetInstance()->Step();

	wipe__fade_from_colour wipe;
	AP_SET4(wipe.m_colour.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	wipe.m_duration = 0.75f;
	wipe.m_bAdditive = false;
	((CWipeManager *)_7hamster_g_aSingletons[0xa0])->AddWipe(wipe, EAddWipe_Replace, true);

	// wait for the spooler to free up the super region buffer
	int lockResult;
	while (true) {
		lockResult = ((SpoolManager *)_7hamster_g_aSingletons[0x4b])->SuperRegionBufferLock(SpoolAllocationModule_VEdit);
		if (lockResult != 1) {
			break;
		}
		((SpoolableResourceManager *)_7hamster_g_aSingletons[0x4c])->Step(false);
		((IRenderer *)_7hamster_g_aSingletons[4])->DrawIfReady();
	}
	CAutoPtr_IUserCommand_int_ userCommand;
	userCommand.m_pPointer = this;
	commandProxy->RegisterCommand(userCommand);

	// load the garage menu
	char *menuName;
	if (!_12garage_store_bTutorial) {
		m_bModernEra = false;
		m_bTriggerPlaylist = false;
		menuName = gs_LevelList.GetVEditMenu();
		if (strcasecmp(menuName, "GUI\\VEGarage90S") == 0) {
			m_bModernEra = true;
		}
	} else {
		menuName = gs_LevelList.GetVEditTutorialMenu();
		m_bModernEra = false;
	}
	menuManager->LoadMenu(menuName, (EMenu)6, lockResult == 0);
	while (!menuManager->AreYouDoneYet()) {
	}
	menuManager->ActivateMenu((EMenu)6);
	m_showMenus = true;
	m_nPartsToConfirm = -1;
	m_bModsChanged = false;
	m_eCurrentState = eRunning;
	m_eBuyGroupToConfirm = eBuyGroup_None;
	m_ePriceToConfirm = ePriceTag_None;
	((CLifeSystemCommentLog *)_7hamster_g_aSingletons[0xb5])->ClearMessages();
	void_FragmentManager *fragmentManager = (void_FragmentManager *)_7hamster_g_aSingletons[0x59];
	fragmentManager->RemoveFragments(EType_Rocket);
	fragmentManager->RemoveFragments(EType_Grenade);
	fragmentManager->RemoveFragments(EType_Flash);
	fragmentManager->RemoveFragments(EType_VehiclePanel);
	fragmentManager->RemoveFragments(EType_First);
	((VisualsInputManager *)_7hamster_g_aSingletons[0x75])->DisableAction(EInputAction_Camera_Thrill_Toggle);
	m_oldList = musicManager->m_ePlayList;
	m_oldFlags = musicManager->m_iPlayListFlags;
	((CAmbientSoundManager *)_7hamster_g_aSingletons[0x65])->EnableMusic(false);

	// set up the playlist: background music, or the tutorial speech
	memset(&m_entry[0], 0, sizeof(m_entry[0]));
	m_entry[0].eType = EEntryType_Game;
	unsigned char endMarker;
	if (!_12garage_store_bTutorial) {
		m_szBackgroundMusic = m_bModernEra ? (char *)"MUSIC\\H.XA" : (char *)"MUSIC\\G.XA";
		strcpy(m_entry[0].sData.sGameTrack.szFilename, m_szBackgroundMusic);
		endMarker = 0xfe;
	} else {
		((CSound *)_7hamster_g_aSingletons[0x1c])->SetVolume(SoundSource_MASTER, 1.0f);
		strcpy(m_entry[0].sData.sGameTrack.szFilename, m_szSpeech[0]);
		endMarker = 0xff;
	}
	m_playList.pEntries = m_entry;
	m_playList.nEntries = 1;
	m_playList.nCurrent = 0;
	m_playList.GeneratePlayOrder(false);
	m_playList.playOrder[m_playList.nEntries] = endMarker;
	m_bTriggerPlaylist = true;
	if (_12garage_store_bTutorial) {
		m_nCurSpeechIndex = 0;
	}
	((CLoadingScreen *)_7hamster_g_aSingletons[0x9f])->Deactivate();
