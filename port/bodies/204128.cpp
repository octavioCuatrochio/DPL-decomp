	ReleaseUnusedFnFFX__H2Z10CSfxSparksi16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(this->m_FreeSFXSparks, this->m_UsedSFXSparks);
	ReleaseUnusedFnFFX__H2Z10CSfxSplashi4__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(this->m_FreeSFXSplash, this->m_UsedSFXSplash);
	ReleaseUnusedFnFFX__H2Z16CSfxBulletImpacti16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(this->m_FreeSFXBulletImpact, this->m_UsedSFXBulletImpact);
	ReleaseUnusedFnFFX__H2Z13CSfxExplosioni6__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(this->m_FreeSFXExplosion, this->m_UsedSFXExplosion);
	ReleaseUnusedFnFFX__H2Z12CSfxGunSmokei16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(this->m_FreeSFXGunFire, this->m_UsedSFXGunFire);
	ReleaseUnusedFnFFX__H2Z10CSfxDebrisi4__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(this->m_FreeSFXDebris, this->m_UsedSFXDebris);
	ReleaseUnusedFnFFX__H2Z15CSfxDebrisSmokei1__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(this->m_FreeSFXDebrisSmoke, this->m_UsedSFXDebrisSmoke);
	ReleaseUnusedFnFFX__H2Z15CSfxDebrisGlassi8__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(this->m_FreeSFXGlassSmash, this->m_UsedSFXGlassSmash);
	ReleaseUnusedFnFFX__H2Z15CSfxBulletShelli16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(this->m_FreeSFXBulletShell, this->m_UsedSFXBulletShell);
	void_nSFXServerFX_ShutdownKeeperFXPool_CSfxWheelDust__6_(this->m_FreeSFXDust, this->m_UsedSFXDust);
	void_nSFXServerFX_ShutdownKeeperFXPool_CSfxLeaves__6_(this->m_FreeSFXLeaves, this->m_UsedSFXLeaves);
	void_nSFXServerFX_ShutdownKeeperFXPool_CSfxEngineSmoke__3_(this->m_FreeSFXEngineSmoke, this->m_UsedSFXEngineSmoke);
	void_nSFXServerFX_ShutdownKeeperFXPool_CSfxExhaustSmoke__6_(this->m_FreeSFXExhaustSmoke, this->m_UsedSFXExhaustSmoke);
	void_nSFXServerFX_ShutdownKeeperFXPool_CVSkidmark__4_(this->m_FreeSFXSkidmark, this->m_UsedSFXSkidmark);
	void_nSFXServerFX_ShutdownKeeperFXPool_CSfxWheelSmoke__6_(this->m_FreeSFXWheelSmoke, this->m_UsedSFXWheelSmoke);
	ShutdownFnFFXPool__H2Z10CSfxSparksi16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(this->m_FreeSFXSparks, this->m_UsedSFXSparks);
	ShutdownFnFFXPool__H2Z10CSfxSplashi4__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(this->m_FreeSFXSplash, this->m_UsedSFXSplash);
	ShutdownFnFFXPool__H2Z16CSfxBulletImpacti16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(this->m_FreeSFXBulletImpact, this->m_UsedSFXBulletImpact);
	ShutdownFnFFXPool__H2Z13CSfxExplosioni6__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(this->m_FreeSFXExplosion, this->m_UsedSFXExplosion);
	ShutdownFnFFXPool__H2Z12CSfxGunSmokei16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(this->m_FreeSFXGunFire, this->m_UsedSFXGunFire);
	ShutdownFnFFXPool__H2Z10CSfxDebrisi4__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(this->m_FreeSFXDebris, this->m_UsedSFXDebris);
	ShutdownFnFFXPool__H2Z15CSfxDebrisSmokei1__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(this->m_FreeSFXDebrisSmoke, this->m_UsedSFXDebrisSmoke);
	ShutdownFnFFXPool__H2Z15CSfxDebrisGlassi8__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(this->m_FreeSFXGlassSmash, this->m_UsedSFXGlassSmash);
	void_nSFXServerFX_ShutdownKeeperFXPool_CSfxSeaSparkles__1_(this->m_FreeSFXSeaSparkles, this->m_UsedSFXSeaSparkles);
	ShutdownFnFFXPool__H2Z15CSfxBulletShelli16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(this->m_FreeSFXBulletShell, this->m_UsedSFXBulletShell);
	void_nSFXServerFX_ShutdownKeeperFXPool_CSfxHelicopterSmoke__1_(this->m_FreeSFXHelicopterSmoke, this->m_UsedSFXHelicopterSmoke);
	if (this->m_piParticlesLineMC.m_pPointer != nullptr) {
		CDeleteRuntimeModelContainer *task = new (__builtin_new(sizeof(CDeleteRuntimeModelContainer))) CDeleteRuntimeModelContainer();
		IModelContainer *container = this->m_piParticlesLineMC.m_pPointer;
		task->m_piContainer.m_pPointer = container;
		container->UnRegisterData();
		((CTaskManager *)_7hamster_g_aSingletons[9])->AddTask(CAutoPtr_ITask_int_{task});
		this->m_piParticlesLineMC.m_pPointer = nullptr;
	}
	if (this->m_piParticlesMC.m_pPointer != nullptr) {
		CDeleteRuntimeModelContainer *task = new (__builtin_new(sizeof(CDeleteRuntimeModelContainer))) CDeleteRuntimeModelContainer();
		IModelContainer *container = this->m_piParticlesMC.m_pPointer;
		task->m_piContainer.m_pPointer = container;
		container->UnRegisterData();
		((CTaskManager *)_7hamster_g_aSingletons[9])->AddTask(CAutoPtr_ITask_int_{task});
		this->m_piParticlesMC.m_pPointer = nullptr;
	}
	if (this->m_piVRTMMC.m_pPointer != nullptr) {
		CDeleteRuntimeModelContainer *task = new (__builtin_new(sizeof(CDeleteRuntimeModelContainer))) CDeleteRuntimeModelContainer();
		IModelContainer *container = this->m_piVRTMMC.m_pPointer;
		task->m_piContainer.m_pPointer = container;
		container->UnRegisterData();
		((CTaskManager *)_7hamster_g_aSingletons[9])->AddTask(CAutoPtr_ITask_int_{task});
	}
	if (this->m_pHeadLights != nullptr) {
		this->m_pHeadLights->Shutdown();
		delete this->m_pHeadLights;
		this->m_pHeadLights = nullptr;
	}
	if (this->m_pNewHeadLights != nullptr) {
		this->m_pNewHeadLights->Shutdown();
		delete this->m_pNewHeadLights;
		this->m_pNewHeadLights = nullptr;
	}
	if (this->m_pTracers != nullptr) {
		this->m_pTracers->Shutdown();
		delete this->m_pTracers;
		this->m_pTracers = nullptr;
	}
	if (this->m_pReticule != nullptr) {
		this->m_pReticule->Shutdown();
		delete this->m_pReticule;
		this->m_pReticule = nullptr;
	}
	if (this->m_pBlobShadows != nullptr) {
		this->m_pBlobShadows->Shutdown();
		delete this->m_pBlobShadows;
		this->m_pBlobShadows = nullptr;
	}
	void_hamster__SHamsterDelete d;
	d(this->m_FlareManager.m_pPointer);
	// m_BulletHoles and m_3dDebris are destroyed as members
