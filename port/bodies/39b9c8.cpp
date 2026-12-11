	CSpooledVehicleSoundModule *object = new CSpooledVehicleSoundModule();
	CSoundSystem *soundSystem = (CSoundSystem *)_7hamster_g_aSingletons[0x1b];
	object->m_pVSS = nullptr;
	object->m_pSBK = nullptr;
	object->m_addr = soundSystem->AllocateSoundMemory(0x8000);
	object->m_bDone = true;
	object->m_bSwapped = false;
	g_CSpooledVehicleSoundModuleList.AddModule(object);
	return static_cast<IChunkDataModule *>(object);
