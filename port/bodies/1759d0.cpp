	CMenuManager *menuManager = (CMenuManager *)_7hamster_g_aSingletons[0x4f];
	CProfileSettings *profile = (CProfileSettings *)_7hamster_g_aSingletons[0xa1];
	SpoolableResourceManager *spoolResources = (SpoolableResourceManager *)_7hamster_g_aSingletons[0x4c];

	HandleNoControllerDetection();
	if (m_showMenus) {
		menuManager->Step((EMenu)6);
	}
	if (m_bNoController) {
		return;
	}

	// tutorial start delay
	int tutorialDelay = m_nTutorialStartDelay - 1;
	if (m_nTutorialStartDelay >= 1) {
		m_nTutorialStartDelay = tutorialDelay;
		if (tutorialDelay < 1 && !m_bTutorialRunthroughEnded) {
			menuManager->EnableInput(false);
			ProcessTutorialCommand((char *)"ve_tut_speech1", (char *)"", eBuyGroup_None);
		}
	}
	_12garage_store_bDontPlayAcceptSound = 0.008333334f < m_SelectVehicleTimer;

	int enableInputCountDown = m_nEnableInputCountDown - 1;
	if (m_nEnableInputCountDown > 0) {
		m_nEnableInputCountDown = enableInputCountDown;
		if (enableInputCountDown < 1) {
			menuManager->EnableInput(true);
		}
	}
	if (m_bLaunchOverwriteScreen) {
		menuManager->AddScreen((EMenu)6, (char *)"Overwrite", true);
		EnterConfirmOrCancelDialog((char *)"ve_overwrite", (char *)"");
		m_bLaunchOverwriteScreen = false;
	}
	if (m_eCurrentState != eRunning) {
		return;
	}

	IPlayer *player = ((CLifeSystem *)_7hamster_g_aSingletons[0xa8])->GetPlayer(EPlayer1);
	if (player != nullptr) {
		CAutoPtr_CCharacter_int_ character = player->GetCharacter();
		if (character.m_pPointer != nullptr) {
			character.m_pPointer->SetLodHint(ELodHint_DontDraw);
		}
	}
	GameCamera::GetInstance()->Step();
	((LightingEnvironment *)_7hamster_g_aSingletons[0x5c])->Step();
	spoolResources->Step(false);

	// count down the vehicle selection timer; when it expires check the display vehicle is the selected one
	bool timerExpired = false;
	if (m_SelectVehicleTimer > 0.0f) {
		m_SelectVehicleTimer = m_SelectVehicleTimer - 0.008333334f;
		if (m_SelectVehicleTimer <= 0.0f) {
			m_SelectVehicleTimer = 0.0f;
			timerExpired = true;
		}
	}
	if (timerExpired) {
		bool needRespawn = true;
		if (m_piDisplayVehicle.m_pPointer != nullptr) {
			CAutoPtr_const_IVehicleSpecification_int_ displaySpec = m_piDisplayVehicle.m_pPointer->GetSpecification();
			needRespawn = m_SelectedVehicle != ((CVehicleSpecification *)displaySpec.m_pPointer)->GetVehicleType();
		}
		if (needRespawn) {
			UnSpawnDisplayVehicle();
			tVehicleModelUID selected = m_SelectedVehicle;
			if (selected != tVehicleModelUID_Invalid) {
				if (m_LastVehicleLoaded != tVehicleModelUID_Invalid) {
					spoolResources->ReleaseEntity(SpooledPackageType_Vehicles, (SpooledEntryID)m_LastVehicleLoaded, nullptr, ESpoolPriority_Required);
					m_LastVehicleLoaded = tVehicleModelUID_Invalid;
				}
				spoolResources->RequestEntity(SpooledPackageType_Vehicles, (SpooledEntryID)selected, nullptr, ESpoolPriority_Required);
				m_LastVehicleLoaded = selected;
			}
		}
		if (m_piDisplayVehicle.m_pPointer != nullptr && m_SelectedVehicle == m_EntryVehicleType && profile->m_vedit.sGarage.vehicles[0].make_ID != 0xc9) {
			UnSpawnDisplayVehicle();
			tVehicleModelUID selected = m_SelectedVehicle;
			if (selected != tVehicleModelUID_Invalid) {
				if (m_LastVehicleLoaded != tVehicleModelUID_Invalid) {
					spoolResources->ReleaseEntity(SpooledPackageType_Vehicles, (SpooledEntryID)m_LastVehicleLoaded, nullptr, ESpoolPriority_Required);
					m_LastVehicleLoaded = tVehicleModelUID_Invalid;
				}
				spoolResources->RequestEntity(SpooledPackageType_Vehicles, (SpooledEntryID)selected, nullptr, ESpoolPriority_Required);
				m_LastVehicleLoaded = selected;
			}
		}
	}

	// no display vehicle: spawn the selected one once it is loaded
	if (m_piDisplayVehicle.m_pPointer == nullptr && m_SelectedVehicle != tVehicleModelUID_Invalid) {
		if (!((CVehicleSpecificationManager_Proper *)_7hamster_g_aSingletons[0xc1])->IsVehicleLoaded(m_SelectedVehicle)) {
			if (!m_bLoadingOn) {
				menuManager->AddScreen((EMenu)6, (char *)"Loading", true);
				m_bLoadingOn = true;
			}
		} else {
			MAreal heading = veditGarage__GetGarageDisplayHeading(m_Garage);
			MAv4 position = veditGarage__GetGarageDisplayPosition(m_Garage);
			SpawnDisplayVehicle(m_SelectedVehicle, position, heading * 0.017453294f);
			if (m_bLoadingOn) {
				menuManager->DropBack((EMenu)6, true);
				m_bLoadingOn = false;
			}
		}
	}

	if (m_nEnableInputCountDown < 1 && !_12garage_store_bTutorial) {
		menuManager->EnableInput(!m_bLoadingOn);
	}

	// pad input rotates and tilts the display vehicle
	if (m_piDisplayVehicle.m_pPointer != nullptr) {
		CGamepad *gamepad = (CGamepad *)_7hamster_g_aSingletons[0x20];
		float stickX = gamepad->GetStickF(GAMEPAD1, STICK_RIGHT_HORZ);
		if (0.125f < stickX) {
			m_DisplayRotate = m_DisplayRotate + (stickX - 0.125f) * 0.014959967f;
		}
		if (stickX < -0.125f) {
			m_DisplayRotate = m_DisplayRotate - (fabsf(stickX) - 0.125f) * 0.014959967f;
		}
		float rotate = m_DisplayRotate;
		if (6.2831855f < rotate) {
			do {
				rotate = rotate - 6.2831855f;
			} while (6.2831855f < rotate);
			m_DisplayRotate = rotate;
		}
		rotate = m_DisplayRotate;
		if (rotate < -6.2831855f) {
			do {
				rotate = rotate + 6.2831855f;
			} while (rotate < -6.2831855f);
			m_DisplayRotate = rotate;
		}

		float stickY = gamepad->GetStickF(GAMEPAD1, STICK_RIGHT_VERT);
		if (fabsf(stickY) < 0.125f) {
			float elevate = m_DisplayElevate;
			if (0.01745f < fabsf(elevate)) {
				float scale = 0.0f;
				float direction = 0.0f;
				if (elevate < 0.0f) {
					direction = 1.0f;
					scale = -elevate * 10.185916f;
				}
				if (0.0f < elevate) {
					direction = -1.0f;
					scale = elevate * 2.546479f;
				}
				stickY = stickY + direction * 0.125f + (scale * 0.15625f + 0.03125f) * direction;
			}
		}
		if (0.125f < stickY) {
			m_DisplayElevate = m_DisplayElevate + (stickY - 0.125f) * 0.014959967f;
		} else if (stickY < -0.125f) {
			m_DisplayElevate = m_DisplayElevate - (fabsf(stickY) - 0.125f) * 0.014959967f;
		}
		float elevate = m_DisplayElevate;
		if (!(-0.09817477f < elevate)) {
			elevate = -0.09817477f;
		}
		if (!(elevate < 0.3926991f)) {
			elevate = 0.3926991f;
		}
		m_GarageCam.m_EO = elevate;
		m_DisplayElevate = elevate;
		m_GarageCam.RecalculateMatrix();
		m_GarageCam.m_HO = m_DisplayRotate;
		m_GarageCam.RecalculateMatrix();
	}

	if (m_bModsChanged) {
		garage_store__RefreshModVehicle();
	}
	bool triggerPlaylist = m_bTriggerPlaylist;
	m_bModsChanged = false;
	if (triggerPlaylist && !_12garage_store_bTutorial) {
		m_nCurSpeechIndex = 0;
		m_bTriggerPlaylist = false;
		CGameMusicManager *music = (CGameMusicManager *)_7hamster_g_aSingletons[0x68];
		music->SetPlayList(EPlayList_VEditMusic, &m_playList);
		music->Activate(EPlayList_VEditMusic, 1);
	}
	((CGameSoundManager *)_7hamster_g_aSingletons[0x5e])->Step(false);
