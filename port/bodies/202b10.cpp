	this->m_pNewHeadLights = nullptr;
	this->m_pHeadLights = nullptr;
	this->m_pBlobShadows = nullptr;
	this->m_pTracers = nullptr;
	this->m_pReticule = nullptr;
	IRenderer *renderer = (IRenderer *)_7hamster_g_aSingletons[4];
	// adds a freshly built effect object to a pool's free list
	auto pushFree = [](auto &freeStack, void *fx) {
		*freeStack.m_pNext = fx;
		freeStack.m_pNext = freeStack.m_pNext + 1;
	};

	cHeadLights *headLights = new (__builtin_new(sizeof(cHeadLights))) cHeadLights();
	headLights->m_HLReq.m_pNext = headLights->m_HLReq.m_Stack;
	headLights->m_cachemaxL = 3.4028234663852886e+38f;
	headLights->m_bHaveValidCamera = false;
	headLights->m_cachemaxI = 0;
	headLights->m_pBucket = nullptr;
	headLights->m_piRTMMC.m_pPointer = nullptr;
	this->m_pHeadLights = headLights;
	this->m_pHeadLights->Initialise();

	this->m_pNewHeadLights = new (__builtin_new(sizeof(CNewHeadLights))) CNewHeadLights();
	this->m_pNewHeadLights->Initialise();

	cBlobShadows *blobShadows = new (__builtin_new(sizeof(cBlobShadows))) cBlobShadows();
	blobShadows->m_piRTMMC.m_pPointer = nullptr;
	blobShadows->m_pBucket = nullptr;
	blobShadows->m_pCarBucket = nullptr;
	blobShadows->m_nDrawn = 0;
	this->m_pBlobShadows = blobShadows;
	this->m_pBlobShadows->Initialise();

	this->m_pTracers = new (__builtin_new(sizeof(CSfxTracer))) CSfxTracer();
	this->m_pTracers->Initialise();

	this->m_pReticule = new (__builtin_new(sizeof(CSfxReticule))) CSfxReticule();
	this->m_pReticule->Initialise();

	// line particles (sparks)
	this->m_piParticlesLineMC.m_pPointer = renderer->CreateModelContainer(MC_PARTICLE, nullptr).m_pPointer;
	if (this->m_piParticlesLineMC.m_pPointer != nullptr) {
		this->m_piParticlesLineMC.m_pPointer->BeginParticleGroupCreation();
		for (int n = 0; n < 16; n++) {
			pushFree(this->m_FreeSFXSparks, new (__builtin_new(sizeof(CSfxSparks))) CSfxSparks(this->m_piParticlesLineMC));
		}
		this->m_piParticlesLineMC.m_pPointer->EndParticleGroupCreation();
	}

	// sprite particles
	this->m_piParticlesMC.m_pPointer = renderer->CreateModelContainer(MC_PARTICLE, nullptr).m_pPointer;
	if (this->m_piParticlesMC.m_pPointer != nullptr) {
		this->m_piParticlesMC.m_pPointer->BeginParticleGroupCreation();
		for (int n = 0; n < 6; n++) {
			pushFree(this->m_FreeSFXDust, new (__builtin_new(sizeof(CSfxWheelDust))) CSfxWheelDust(this->m_piParticlesMC));
		}
		if ((int)((IInitialisationData *)_7hamster_g_aSingletons[0x4e])->GetEra() == 1) {
			for (int n = 0; n < 6; n++) {
				pushFree(this->m_FreeSFXLeaves, new (__builtin_new(sizeof(CSfxLeaves))) CSfxLeaves(this->m_piParticlesMC));
			}
		}
		for (int n = 0; n < 3; n++) {
			pushFree(this->m_FreeSFXEngineSmoke, new (__builtin_new(sizeof(CSfxEngineSmoke))) CSfxEngineSmoke(this->m_piParticlesMC));
		}
		for (int n = 0; n < 6; n++) {
			pushFree(this->m_FreeSFXExhaustSmoke, new (__builtin_new(sizeof(CSfxExhaustSmoke))) CSfxExhaustSmoke(this->m_piParticlesMC));
		}
		for (int n = 0; n < 6; n++) {
			pushFree(this->m_FreeSFXWheelSmoke, new (__builtin_new(sizeof(CSfxWheelSmoke))) CSfxWheelSmoke(this->m_piParticlesMC));
		}
		for (int n = 0; n < 4; n++) {
			pushFree(this->m_FreeSFXSplash, new (__builtin_new(sizeof(CSfxSplash))) CSfxSplash(this->m_piParticlesMC));
		}
		for (int n = 0; n < 16; n++) {
			pushFree(this->m_FreeSFXBulletImpact, new (__builtin_new(sizeof(CSfxBulletImpact))) CSfxBulletImpact(this->m_piParticlesMC));
		}
		for (int n = 0; n < 6; n++) {
			pushFree(this->m_FreeSFXExplosion, new (__builtin_new(sizeof(CSfxExplosion))) CSfxExplosion(this->m_piParticlesMC));
		}
		for (int n = 0; n < 16; n++) {
			pushFree(this->m_FreeSFXGunFire, new (__builtin_new(sizeof(CSfxGunSmoke))) CSfxGunSmoke(this->m_piParticlesMC));
		}
		for (int n = 0; n < 4; n++) {
			pushFree(this->m_FreeSFXDebris, new (__builtin_new(sizeof(CSfxDebris))) CSfxDebris(this->m_piParticlesMC));
		}
		for (int n = 0; n < 1; n++) {
			pushFree(this->m_FreeSFXDebrisSmoke, new (__builtin_new(sizeof(CSfxDebrisSmoke))) CSfxDebrisSmoke(this->m_piParticlesMC));
		}
		for (int n = 0; n < 8; n++) {
			pushFree(this->m_FreeSFXGlassSmash, new (__builtin_new(sizeof(CSfxDebrisGlass))) CSfxDebrisGlass(this->m_piParticlesMC));
		}
		for (int n = 0; n < 1; n++) {
			pushFree(this->m_FreeSFXSeaSparkles, new (__builtin_new(sizeof(CSfxSeaSparkles))) CSfxSeaSparkles(this->m_piParticlesMC));
		}
		for (int n = 0; n < 16; n++) {
			pushFree(this->m_FreeSFXBulletShell, new (__builtin_new(sizeof(CSfxBulletShell))) CSfxBulletShell(this->m_piParticlesMC));
		}
		for (int n = 0; n < 1; n++) {
			pushFree(this->m_FreeSFXHelicopterSmoke, new (__builtin_new(sizeof(CSfxHelicopterSmoke))) CSfxHelicopterSmoke(this->m_piParticlesMC));
		}
		this->m_piParticlesMC.m_pPointer->EndParticleGroupCreation();
	}

	// runtime model container for the skidmarks
	SRTModel createmodel;
	createmodel.hMaterial.handle_m = 0x3b000d;
	createmodel.nNumRTModels = 4;
	createmodel.nNumVerticesPerRTModel = 600;
	createmodel.nModelContainerID = 0x43f;
	createmodel.eType = ST_TRIANGLE;
	this->m_piVRTMMC.m_pPointer = renderer->CreateModelContainer(MC_RUNTIMEGEOM, &createmodel).m_pPointer;
	if (this->m_piVRTMMC.m_pPointer != nullptr) {
		for (unsigned int id = 3; id != 0xffffffff; id--) {
			PI_MODEL_HANDLE modelHandle;
			modelHandle.handle_m = id | 0x43f0000;
			pushFree(this->m_FreeSFXSkidmark, new (__builtin_new(sizeof(CVSkidmark))) CVSkidmark(modelHandle, createmodel.hMaterial, this->m_piVRTMMC));
		}
	}

	PI_MATERIAL_HANDLE decalMaterial;
	decalMaterial.handle_m = 0x3b000b;
	this->m_BulletHoles.Initialise(0x32, 0.2f, decalMaterial);
	CIFlareManager *flareManager = (CIFlareManager *)hamster__CreateObject(EFactoryType_FlareManager);
	this->m_FlareManager.m_pPointer = (IFlareManager *)flareManager;
	flareManager->Initialise(false);
