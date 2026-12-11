	((CLoadingScreen *)_7hamster_g_aSingletons[0x9f])->Activate(_11veditGarage_g_TeleportRequest != eGarageNone);
	_12garage_store_bBypassCharacterDraw = false;
	_12garage_store_bentryvehicleexit = m_bEntryVehicleSelected;
	CAutoPtr_ICamera_int_ noCamera;
	noCamera.m_pPointer = nullptr;
	GameCamera::GetInstance()->SetOverrideCamera(noCamera, 1);
	CAutoPtr_IUserCommand_int_ userCommand;
	userCommand.m_pPointer = this;
	((CUserCommandProxy *)_7hamster_g_aSingletons[0x10])->UnregisterCommand(userCommand);
	((CMenuManager *)_7hamster_g_aSingletons[0x4f])->UnLoadMenu((EMenu)6);
	wipe__fade_from_vedit wipe;
	wipe.m_alpha = 1.0f;
	_13fromveditwipe_bPendingGameRunning = true;
	wipe.m_duration = 1.0f;
	((CWipeManager *)_7hamster_g_aSingletons[0xa0])->AddWipe(wipe, EAddWipe_Replace, true);
	bool leavinginadifferentcar = SpawnExitVehicle();
	if (m_piDisplayVehicle.m_pPointer != nullptr) {
		UnSpawnDisplayVehicle();
	}
	if (m_LastVehicleLoaded != tVehicleModelUID_Invalid) {
		((SpoolableResourceManager *)_7hamster_g_aSingletons[0x4c])->ReleaseEntity(SpooledPackageType_Vehicles, (SpooledEntryID)m_LastVehicleLoaded, nullptr, ESpoolPriority_Required);
		m_LastVehicleLoaded = tVehicleModelUID_Invalid;
	}
	DisappearPlayer(false, leavinginadifferentcar);
	((IRenderer *)_7hamster_g_aSingletons[4])->DrawIfReady();
	((SpoolManager *)_7hamster_g_aSingletons[0x4b])->SuperRegionBufferUnLockWhenFree();
	m_eCurrentState = eShuttingDown;
	GameCamera::GetInstance()->Reset(true);
