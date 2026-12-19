// STATUS: PORTED
// bucket: manual   PS2 file: Projects/Driver4/Sfx/CSFXServer.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Sfx/CSFXServer.cpp
#include "dpl.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"

// 0x202b10 CSFXServer::Initialise
void CSFXServer::Initialise() {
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

	cHeadLights *headLights = new (operator_new(sizeof(cHeadLights), (char *)"z:/Projects/Driver4/Sfx/CSFXServer.cpp", 0x199)) cHeadLights();
	headLights->m_HLReq.m_pNext = headLights->m_HLReq.m_Stack;
	headLights->m_cachemaxL = 3.4028234663852886e+38f;
	headLights->m_bHaveValidCamera = false;
	headLights->m_cachemaxI = 0;
	headLights->m_pBucket = nullptr;
	headLights->m_piRTMMC.m_pPointer = nullptr;
	this->m_pHeadLights = headLights;
	this->m_pHeadLights->Initialise();

	this->m_pNewHeadLights = new (operator_new(sizeof(CNewHeadLights), (char *)"z:/Projects/Driver4/Sfx/CSFXServer.cpp", 0x1a1)) CNewHeadLights();
	this->m_pNewHeadLights->Initialise();

	cBlobShadows *blobShadows = new (operator_new(sizeof(cBlobShadows), (char *)"z:/Projects/Driver4/Sfx/CSFXServer.cpp", 0x1a9)) cBlobShadows();
	blobShadows->m_piRTMMC.m_pPointer = nullptr;
	blobShadows->m_pBucket = nullptr;
	blobShadows->m_pCarBucket = nullptr;
	blobShadows->m_nDrawn = 0;
	this->m_pBlobShadows = blobShadows;
	this->m_pBlobShadows->Initialise();

	this->m_pTracers = new (operator_new(sizeof(CSfxTracer), (char *)"z:/Projects/Driver4/Sfx/CSFXServer.cpp", 0x1ad)) CSfxTracer();
	this->m_pTracers->Initialise();

	this->m_pReticule = new (operator_new(sizeof(CSfxReticule), (char *)"z:/Projects/Driver4/Sfx/CSFXServer.cpp", 0x1b3)) CSfxReticule();
	this->m_pReticule->Initialise();

	// line particles (sparks)
	this->m_piParticlesLineMC.m_pPointer = renderer->CreateModelContainer(MC_PARTICLE, nullptr).m_pPointer;
	if (this->m_piParticlesLineMC.m_pPointer != nullptr) {
		this->m_piParticlesLineMC.m_pPointer->BeginParticleGroupCreation();
		for (int n = 0; n < 16; n++) {
			pushFree(this->m_FreeSFXSparks, new (operator_new(sizeof(CSfxSparks), (char *)"z:/Projects/Driver4/Sfx/CSFXServer.cpp", 0x1c6)) CSfxSparks(this->m_piParticlesLineMC));
		}
		this->m_piParticlesLineMC.m_pPointer->EndParticleGroupCreation();
	}

	// sprite particles
	this->m_piParticlesMC.m_pPointer = renderer->CreateModelContainer(MC_PARTICLE, nullptr).m_pPointer;
	if (this->m_piParticlesMC.m_pPointer != nullptr) {
		this->m_piParticlesMC.m_pPointer->BeginParticleGroupCreation();
		for (int n = 0; n < 6; n++) {
			pushFree(this->m_FreeSFXDust, new (operator_new(sizeof(CSfxWheelDust), (char *)"z:/Projects/Driver4/Sfx/CSFXServer.cpp", 0x1d4)) CSfxWheelDust(this->m_piParticlesMC));
		}
		if ((int)((IInitialisationData *)_7hamster_g_aSingletons[0x4e])->GetEra() == 1) {
			for (int n = 0; n < 6; n++) {
				pushFree(this->m_FreeSFXLeaves, new (operator_new(sizeof(CSfxLeaves), (char *)"z:/Projects/Driver4/Sfx/CSFXServer.cpp", 0x1e0)) CSfxLeaves(this->m_piParticlesMC));
			}
		}
		for (int n = 0; n < 3; n++) {
			pushFree(this->m_FreeSFXEngineSmoke, new (operator_new(sizeof(CSfxEngineSmoke), (char *)"z:/Projects/Driver4/Sfx/CSFXServer.cpp", 0x1e8)) CSfxEngineSmoke(this->m_piParticlesMC));
		}
		for (int n = 0; n < 6; n++) {
			pushFree(this->m_FreeSFXExhaustSmoke, new (operator_new(sizeof(CSfxExhaustSmoke), (char *)"z:/Projects/Driver4/Sfx/CSFXServer.cpp", 0x1eb)) CSfxExhaustSmoke(this->m_piParticlesMC));
		}
		for (int n = 0; n < 6; n++) {
			pushFree(this->m_FreeSFXWheelSmoke, new (operator_new(sizeof(CSfxWheelSmoke), (char *)"z:/Projects/Driver4/Sfx/CSFXServer.cpp", 0x1ee)) CSfxWheelSmoke(this->m_piParticlesMC));
		}
		for (int n = 0; n < 4; n++) {
			pushFree(this->m_FreeSFXSplash, new (operator_new(sizeof(CSfxSplash), (char *)"z:/Projects/Driver4/Sfx/CSFXServer.cpp", 0x1f1)) CSfxSplash(this->m_piParticlesMC));
		}
		for (int n = 0; n < 16; n++) {
			pushFree(this->m_FreeSFXBulletImpact, new (operator_new(sizeof(CSfxBulletImpact), (char *)"z:/Projects/Driver4/Sfx/CSFXServer.cpp", 0x1f4)) CSfxBulletImpact(this->m_piParticlesMC));
		}
		for (int n = 0; n < 6; n++) {
			pushFree(this->m_FreeSFXExplosion, new (operator_new(sizeof(CSfxExplosion), (char *)"z:/Projects/Driver4/Sfx/CSFXServer.cpp", 0x1f7)) CSfxExplosion(this->m_piParticlesMC));
		}
		for (int n = 0; n < 16; n++) {
			pushFree(this->m_FreeSFXGunFire, new (operator_new(sizeof(CSfxGunSmoke), (char *)"z:/Projects/Driver4/Sfx/CSFXServer.cpp", 0x1fa)) CSfxGunSmoke(this->m_piParticlesMC));
		}
		for (int n = 0; n < 4; n++) {
			pushFree(this->m_FreeSFXDebris, new (operator_new(sizeof(CSfxDebris), (char *)"z:/Projects/Driver4/Sfx/CSFXServer.cpp", 0x1fd)) CSfxDebris(this->m_piParticlesMC));
		}
		for (int n = 0; n < 1; n++) {
			pushFree(this->m_FreeSFXDebrisSmoke, new (operator_new(sizeof(CSfxDebrisSmoke), (char *)"z:/Projects/Driver4/Sfx/CSFXServer.cpp", 0x200)) CSfxDebrisSmoke(this->m_piParticlesMC));
		}
		for (int n = 0; n < 8; n++) {
			pushFree(this->m_FreeSFXGlassSmash, new (operator_new(sizeof(CSfxDebrisGlass), (char *)"z:/Projects/Driver4/Sfx/CSFXServer.cpp", 0x203)) CSfxDebrisGlass(this->m_piParticlesMC));
		}
		for (int n = 0; n < 1; n++) {
			pushFree(this->m_FreeSFXSeaSparkles, new (operator_new(sizeof(CSfxSeaSparkles), (char *)"z:/Projects/Driver4/Sfx/CSFXServer.cpp", 0x206)) CSfxSeaSparkles(this->m_piParticlesMC));
		}
		for (int n = 0; n < 16; n++) {
			pushFree(this->m_FreeSFXBulletShell, new (operator_new(sizeof(CSfxBulletShell), (char *)"z:/Projects/Driver4/Sfx/CSFXServer.cpp", 0x209)) CSfxBulletShell(this->m_piParticlesMC));
		}
		for (int n = 0; n < 1; n++) {
			pushFree(this->m_FreeSFXHelicopterSmoke, new (operator_new(sizeof(CSfxHelicopterSmoke), (char *)"z:/Projects/Driver4/Sfx/CSFXServer.cpp", 0x20d)) CSfxHelicopterSmoke(this->m_piParticlesMC));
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
			pushFree(this->m_FreeSFXSkidmark, new (operator_new(sizeof(CVSkidmark), (char *)"z:/Projects/Driver4/Sfx/CSFXServer.cpp", 0x222)) CVSkidmark(modelHandle, createmodel.hMaterial, this->m_piVRTMMC));
		}
	}

	PI_MATERIAL_HANDLE decalMaterial;
	decalMaterial.handle_m = 0x3b000b;
	this->m_BulletHoles.Initialise(0x32, 0.2f, decalMaterial);
	CIFlareManager *flareManager = (CIFlareManager *)hamster__CreateObject(EFactoryType_FlareManager);
	this->m_FlareManager.m_pPointer = (IFlareManager *)flareManager;
	flareManager->Initialise(false);
}

// 0x203290 CSFXServer::Step
void CSFXServer::Step() {
	this->ReleaseUnusedFX();
	this->m_3dDebris.Step();
	if (this->m_pHeadLights != nullptr && this->m_pHeadLights->m_pBucket != nullptr) {
		this->m_pHeadLights->Step();
	}
	if (this->m_pNewHeadLights != nullptr) {
		this->m_pNewHeadLights->Step();
	}
	if (this->m_pBlobShadows != nullptr && (this->m_pBlobShadows->m_pBucket != nullptr || this->m_pBlobShadows->m_pCarBucket != nullptr)) {
		this->m_pBlobShadows->Step();
	}
	if (this->m_pTracers != nullptr) {
		this->m_pTracers->Step();
	}
	if (this->m_pReticule != nullptr) {
		this->m_pReticule->Step();
	}
	for (int i = 0; i < (int)(this->m_UsedSFXDust.m_pNext - this->m_UsedSFXDust.m_Stack); i++) {
		CSfxWheelDust *fx = static_cast<CSfxWheelDust *>(*this->m_UsedSFXDust.m_Stack[i].pClientPtr);
		fx->Step();
	}
	for (int i = 0; i < (int)(this->m_UsedSFXLeaves.m_pNext - this->m_UsedSFXLeaves.m_Stack); i++) {
		CSfxLeaves *fx = static_cast<CSfxLeaves *>(*this->m_UsedSFXLeaves.m_Stack[i].pClientPtr);
		fx->Step();
	}
	for (int i = 0; i < (int)(this->m_UsedSFXEngineSmoke.m_pNext - this->m_UsedSFXEngineSmoke.m_Stack); i++) {
		CSfxEngineSmoke *fx = static_cast<CSfxEngineSmoke *>(*this->m_UsedSFXEngineSmoke.m_Stack[i].pClientPtr);
		fx->Step();
	}
	for (int i = 0; i < (int)(this->m_UsedSFXExhaustSmoke.m_pNext - this->m_UsedSFXExhaustSmoke.m_Stack); i++) {
		CSfxExhaustSmoke *fx = static_cast<CSfxExhaustSmoke *>(*this->m_UsedSFXExhaustSmoke.m_Stack[i].pClientPtr);
		fx->Step();
	}
	for (int i = 0; i < (int)(this->m_UsedSFXWheelSmoke.m_pNext - this->m_UsedSFXWheelSmoke.m_Stack); i++) {
		CSfxWheelSmoke *fx = static_cast<CSfxWheelSmoke *>(*this->m_UsedSFXWheelSmoke.m_Stack[i].pClientPtr);
		fx->m_Wheel->m_fEmitterGameTime += 0.5f;
		if (fx->uiUnavailable != 0) {
			fx->uiUnavailable = fx->uiUnavailable - 1;
		}
	}
	for (int i = 0; i < (int)(this->m_UsedSFXSparks.m_pNext - this->m_UsedSFXSparks.m_Stack); i++) {
		CSfxSparks *fx = static_cast<CSfxSparks *>(this->m_UsedSFXSparks.m_Stack[i]);
		fx->Step();
	}
	for (int i = 0; i < (int)(this->m_UsedSFXSplash.m_pNext - this->m_UsedSFXSplash.m_Stack); i++) {
		CSfxSplash *fx = static_cast<CSfxSplash *>(this->m_UsedSFXSplash.m_Stack[i]);
		fx->Step();
	}
	for (int i = 0; i < (int)(this->m_UsedSFXBulletImpact.m_pNext - this->m_UsedSFXBulletImpact.m_Stack); i++) {
		CSfxBulletImpact *fx = static_cast<CSfxBulletImpact *>(this->m_UsedSFXBulletImpact.m_Stack[i]);
		fx->Step();
	}
	for (int i = 0; i < (int)(this->m_UsedSFXExplosion.m_pNext - this->m_UsedSFXExplosion.m_Stack); i++) {
		CSfxExplosion *fx = static_cast<CSfxExplosion *>(this->m_UsedSFXExplosion.m_Stack[i]);
		fx->Step();
	}
	for (int i = 0; i < (int)(this->m_UsedSFXGunFire.m_pNext - this->m_UsedSFXGunFire.m_Stack); i++) {
		CSfxGunSmoke *fx = static_cast<CSfxGunSmoke *>(this->m_UsedSFXGunFire.m_Stack[i]);
		fx->Step();
	}
	for (int i = 0; i < (int)(this->m_UsedSFXDebris.m_pNext - this->m_UsedSFXDebris.m_Stack); i++) {
		CSfxDebris *fx = static_cast<CSfxDebris *>(this->m_UsedSFXDebris.m_Stack[i]);
		fx->Step();
	}
	for (int i = 0; i < (int)(this->m_UsedSFXDebrisSmoke.m_pNext - this->m_UsedSFXDebrisSmoke.m_Stack); i++) {
		CSfxDebrisSmoke *fx = static_cast<CSfxDebrisSmoke *>(this->m_UsedSFXDebrisSmoke.m_Stack[i]);
		fx->Step();
	}
	for (int i = 0; i < (int)(this->m_UsedSFXGlassSmash.m_pNext - this->m_UsedSFXGlassSmash.m_Stack); i++) {
		CSfxDebrisGlass *fx = static_cast<CSfxDebrisGlass *>(this->m_UsedSFXGlassSmash.m_Stack[i]);
		fx->Step();
	}
	for (int i = 0; i < (int)(this->m_UsedSFXSeaSparkles.m_pNext - this->m_UsedSFXSeaSparkles.m_Stack); i++) {
		CSfxSeaSparkles *fx = static_cast<CSfxSeaSparkles *>(*this->m_UsedSFXSeaSparkles.m_Stack[i].pClientPtr);
		fx->m_Sparkles->m_fEmitterGameTime += 0.5f;
		if (fx->uiUnavailable != 0) {
			fx->uiUnavailable = fx->uiUnavailable - 1;
		}
	}
	for (int i = 0; i < (int)(this->m_UsedSFXBulletShell.m_pNext - this->m_UsedSFXBulletShell.m_Stack); i++) {
		CSfxBulletShell *fx = static_cast<CSfxBulletShell *>(this->m_UsedSFXBulletShell.m_Stack[i]);
		fx->m_Shells->m_fEmitterGameTime += 0.5f;
	}
	for (int i = 0; i < (int)(this->m_UsedSFXHelicopterSmoke.m_pNext - this->m_UsedSFXHelicopterSmoke.m_Stack); i++) {
		CSfxHelicopterSmoke *fx = static_cast<CSfxHelicopterSmoke *>(*this->m_UsedSFXHelicopterSmoke.m_Stack[i].pClientPtr);
		fx->Step();
	}
	this->m_BulletHoles.Step();
	((IInitialisationData *)_7hamster_g_aSingletons[0x4e])->GetEra();
}

// 0x203908 CSFXServer::Draw
void CSFXServer::Draw(struct CAutoPtr_IViewport_Draw_int_ piViewport) {
	float fDrawTimeFraction = ((CGameTime *)_7hamster_g_aSingletons[0x25])->m_fStepFraction;
	bool showsfx = MenuSFXDrawOverride();
	if (showsfx) {
		this->m_3dDebris.Draw(CAutoPtr_IViewport_int_{piViewport.m_pPointer}, fDrawTimeFraction);
	}
	if (this->m_pHeadLights != nullptr && this->m_pHeadLights->m_pBucket != nullptr) {
		this->m_pHeadLights->Draw(piViewport);
	}
	if (this->m_pNewHeadLights != nullptr) {
		this->m_pNewHeadLights->Draw(piViewport.m_pPointer);
	}
	if (this->m_pBlobShadows != nullptr && (this->m_pBlobShadows->m_pBucket != nullptr || this->m_pBlobShadows->m_pCarBucket != nullptr)) {
		this->m_pBlobShadows->Draw(piViewport);
	}
	if (this->m_pTracers != nullptr) {
		this->m_pTracers->Draw(piViewport);
	}
	if (this->m_pReticule != nullptr) {
		this->m_pReticule->Draw(piViewport);
	}
	((CIFlareManager *)this->m_FlareManager.m_pPointer)->Draw(piViewport);
	if (showsfx) {
		for (int i = 0; i < (int)(this->m_UsedSFXDust.m_pNext - this->m_UsedSFXDust.m_Stack); i++) {
			CSfxWheelDust *fx = static_cast<CSfxWheelDust *>(*this->m_UsedSFXDust.m_Stack[i].pClientPtr);
			fx->Draw(CAutoPtr_IViewport_int_{piViewport.m_pPointer}, fDrawTimeFraction);
		}
		for (int i = 0; i < (int)(this->m_UsedSFXLeaves.m_pNext - this->m_UsedSFXLeaves.m_Stack); i++) {
			CSfxLeaves *fx = static_cast<CSfxLeaves *>(*this->m_UsedSFXLeaves.m_Stack[i].pClientPtr);
			fx->Draw(CAutoPtr_IViewport_int_{piViewport.m_pPointer}, fDrawTimeFraction);
		}
		for (int i = 0; i < (int)(this->m_UsedSFXEngineSmoke.m_pNext - this->m_UsedSFXEngineSmoke.m_Stack); i++) {
			CSfxEngineSmoke *fx = static_cast<CSfxEngineSmoke *>(*this->m_UsedSFXEngineSmoke.m_Stack[i].pClientPtr);
			fx->Draw(CAutoPtr_IViewport_int_{piViewport.m_pPointer}, fDrawTimeFraction);
		}
		for (int i = 0; i < (int)(this->m_UsedSFXExhaustSmoke.m_pNext - this->m_UsedSFXExhaustSmoke.m_Stack); i++) {
			CSfxExhaustSmoke *fx = static_cast<CSfxExhaustSmoke *>(*this->m_UsedSFXExhaustSmoke.m_Stack[i].pClientPtr);
			uint uiSubstance = 0;
			fx->m_Smoke->Draw(CAutoPtr_IViewport_int_{piViewport.m_pPointer}, fDrawTimeFraction, uiSubstance);
		}
	}
	for (int i = 0; i < (int)(this->m_UsedSFXSkidmark.m_pNext - this->m_UsedSFXSkidmark.m_Stack); i++) {
		CVSkidmark *fx = static_cast<CVSkidmark *>(*this->m_UsedSFXSkidmark.m_Stack[i].pClientPtr);
		fx->Draw(piViewport);
	}
	for (int i = 0; i < (int)(this->m_FreeSFXSkidmark.m_pNext - this->m_FreeSFXSkidmark.m_Stack); i++) {
		static_cast<CVSkidmark *>(this->m_FreeSFXSkidmark.m_Stack[i])->Draw(piViewport);
	}
	if (showsfx) {
		for (int i = 0; i < (int)(this->m_UsedSFXWheelSmoke.m_pNext - this->m_UsedSFXWheelSmoke.m_Stack); i++) {
			CSfxWheelSmoke *fx = static_cast<CSfxWheelSmoke *>(*this->m_UsedSFXWheelSmoke.m_Stack[i].pClientPtr);
			uint uiSubstance = 0;
			fx->m_Wheel->Draw(CAutoPtr_IViewport_int_{piViewport.m_pPointer}, fDrawTimeFraction, uiSubstance);
		}
		for (int i = 0; i < (int)(this->m_UsedSFXSparks.m_pNext - this->m_UsedSFXSparks.m_Stack); i++) {
			CSfxSparks *fx = static_cast<CSfxSparks *>(this->m_UsedSFXSparks.m_Stack[i]);
			if (fx->m_bRunning) {
				uint uiSubstance = 0;
				fx->m_Sparks->Draw(CAutoPtr_IViewport_int_{piViewport.m_pPointer}, fDrawTimeFraction, uiSubstance);
			}
		}
		for (int i = 0; i < (int)(this->m_UsedSFXSplash.m_pNext - this->m_UsedSFXSplash.m_Stack); i++) {
			CSfxSplash *fx = static_cast<CSfxSplash *>(this->m_UsedSFXSplash.m_Stack[i]);
			uint uiSubstance = 0;
			fx->m_Smoke->Draw(CAutoPtr_IViewport_int_{piViewport.m_pPointer}, fDrawTimeFraction, uiSubstance);
		}
		for (int i = 0; i < (int)(this->m_UsedSFXBulletImpact.m_pNext - this->m_UsedSFXBulletImpact.m_Stack); i++) {
			CSfxBulletImpact *fx = static_cast<CSfxBulletImpact *>(this->m_UsedSFXBulletImpact.m_Stack[i]);
			uint uiSubstance = 0;
			fx->m_Smoke->Draw(CAutoPtr_IViewport_int_{piViewport.m_pPointer}, fDrawTimeFraction, uiSubstance);
			uint uiSubstance2 = 0;
			fx->m_Debris->Draw(CAutoPtr_IViewport_int_{piViewport.m_pPointer}, fDrawTimeFraction, uiSubstance2);
		}
		for (int i = 0; i < (int)(this->m_UsedSFXExplosion.m_pNext - this->m_UsedSFXExplosion.m_Stack); i++) {
			CSfxExplosion *fx = static_cast<CSfxExplosion *>(this->m_UsedSFXExplosion.m_Stack[i]);
			fx->Draw(CAutoPtr_IViewport_int_{piViewport.m_pPointer}, fDrawTimeFraction);
		}
		for (int i = 0; i < (int)(this->m_UsedSFXGunFire.m_pNext - this->m_UsedSFXGunFire.m_Stack); i++) {
			CSfxGunSmoke *fx = static_cast<CSfxGunSmoke *>(this->m_UsedSFXGunFire.m_Stack[i]);
			uint uiSubstance = 0;
			fx->m_Smoke->Draw(CAutoPtr_IViewport_int_{piViewport.m_pPointer}, fDrawTimeFraction, uiSubstance);
		}
		for (int i = 0; i < (int)(this->m_UsedSFXDebris.m_pNext - this->m_UsedSFXDebris.m_Stack); i++) {
			CSfxDebris *fx = static_cast<CSfxDebris *>(this->m_UsedSFXDebris.m_Stack[i]);
			fx->Draw(CAutoPtr_IViewport_int_{piViewport.m_pPointer}, fDrawTimeFraction);
		}
		for (int i = 0; i < (int)(this->m_UsedSFXDebrisSmoke.m_pNext - this->m_UsedSFXDebrisSmoke.m_Stack); i++) {
			CSfxDebrisSmoke *fx = static_cast<CSfxDebrisSmoke *>(this->m_UsedSFXDebrisSmoke.m_Stack[i]);
			uint uiSubstance = 0;
			fx->m_Smoke->Draw(CAutoPtr_IViewport_int_{piViewport.m_pPointer}, fDrawTimeFraction, uiSubstance);
		}
		for (int i = 0; i < (int)(this->m_UsedSFXGlassSmash.m_pNext - this->m_UsedSFXGlassSmash.m_Stack); i++) {
			CSfxDebrisGlass *fx = static_cast<CSfxDebrisGlass *>(this->m_UsedSFXGlassSmash.m_Stack[i]);
			uint uiSubstance = 0;
			fx->m_Debris->Draw(CAutoPtr_IViewport_int_{piViewport.m_pPointer}, fDrawTimeFraction, uiSubstance);
		}
	}
	if (speed__GetMasterSpeedMultiplier() != 0.0f) {
		for (int i = 0; i < (int)(this->m_UsedSFXSeaSparkles.m_pNext - this->m_UsedSFXSeaSparkles.m_Stack); i++) {
			CSfxSeaSparkles *fx = static_cast<CSfxSeaSparkles *>(*this->m_UsedSFXSeaSparkles.m_Stack[i].pClientPtr);
			uint uiSubstance = 0;
			fx->m_Sparkles->Draw(CAutoPtr_IViewport_int_{piViewport.m_pPointer}, fDrawTimeFraction, uiSubstance);
		}
	}
	if (showsfx) {
		for (int i = 0; i < (int)(this->m_UsedSFXBulletShell.m_pNext - this->m_UsedSFXBulletShell.m_Stack); i++) {
			CSfxBulletShell *fx = static_cast<CSfxBulletShell *>(this->m_UsedSFXBulletShell.m_Stack[i]);
			fx->Draw(CAutoPtr_IViewport_int_{piViewport.m_pPointer}, fDrawTimeFraction);
		}
		for (int i = 0; i < (int)(this->m_UsedSFXHelicopterSmoke.m_pNext - this->m_UsedSFXHelicopterSmoke.m_Stack); i++) {
			CSfxHelicopterSmoke *fx = static_cast<CSfxHelicopterSmoke *>(*this->m_UsedSFXHelicopterSmoke.m_Stack[i].pClientPtr);
			uint uiSubstance = 0;
			fx->m_Smoke->Draw(CAutoPtr_IViewport_int_{piViewport.m_pPointer}, fDrawTimeFraction, uiSubstance);
		}
	}
	this->m_BulletHoles.Draw(piViewport);
}

// 0x204128 CSFXServer::~CSFXServer
CSFXServer::~CSFXServer() {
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
		CDeleteRuntimeModelContainer *task = new (operator_new(sizeof(CDeleteRuntimeModelContainer), (char *)"z:/Projects/Driver4/Sfx/CSFXServer.cpp", 0x49b)) CDeleteRuntimeModelContainer();
		IModelContainer *container = this->m_piParticlesLineMC.m_pPointer;
		task->m_piContainer.m_pPointer = container;
		container->UnRegisterData();
		((CTaskManager *)_7hamster_g_aSingletons[9])->AddTask(CAutoPtr_ITask_int_{task});
		this->m_piParticlesLineMC.m_pPointer = nullptr;
	}
	if (this->m_piParticlesMC.m_pPointer != nullptr) {
		CDeleteRuntimeModelContainer *task = new (operator_new(sizeof(CDeleteRuntimeModelContainer), (char *)"z:/Projects/Driver4/Sfx/CSFXServer.cpp", 0x4a4)) CDeleteRuntimeModelContainer();
		IModelContainer *container = this->m_piParticlesMC.m_pPointer;
		task->m_piContainer.m_pPointer = container;
		container->UnRegisterData();
		((CTaskManager *)_7hamster_g_aSingletons[9])->AddTask(CAutoPtr_ITask_int_{task});
		this->m_piParticlesMC.m_pPointer = nullptr;
	}
	if (this->m_piVRTMMC.m_pPointer != nullptr) {
		CDeleteRuntimeModelContainer *task = new (operator_new(sizeof(CDeleteRuntimeModelContainer), (char *)"z:/Projects/Driver4/Sfx/CSFXServer.cpp", 0x4b2)) CDeleteRuntimeModelContainer();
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
}

// 0x2045f8 CSFXServer::ReleaseUnusedFX
void CSFXServer::ReleaseUnusedFX() {
	ReleaseUnusedFnFFX__H2Z10CSfxSparksi16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(this->m_FreeSFXSparks, this->m_UsedSFXSparks);
	ReleaseUnusedFnFFX__H2Z10CSfxSplashi4__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(this->m_FreeSFXSplash, this->m_UsedSFXSplash);
	ReleaseUnusedFnFFX__H2Z16CSfxBulletImpacti16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(this->m_FreeSFXBulletImpact, this->m_UsedSFXBulletImpact);
	ReleaseUnusedFnFFX__H2Z13CSfxExplosioni6__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(this->m_FreeSFXExplosion, this->m_UsedSFXExplosion);
	ReleaseUnusedFnFFX__H2Z12CSfxGunSmokei16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(this->m_FreeSFXGunFire, this->m_UsedSFXGunFire);
	ReleaseUnusedFnFFX__H2Z10CSfxDebrisi4__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(this->m_FreeSFXDebris, this->m_UsedSFXDebris);
	ReleaseUnusedFnFFX__H2Z15CSfxDebrisSmokei1__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(this->m_FreeSFXDebrisSmoke, this->m_UsedSFXDebrisSmoke);
	ReleaseUnusedFnFFX__H2Z15CSfxDebrisGlassi8__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(this->m_FreeSFXGlassSmash, this->m_UsedSFXGlassSmash);
	ReleaseUnusedFnFFX__H2Z15CSfxBulletShelli16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(this->m_FreeSFXBulletShell, this->m_UsedSFXBulletShell);
}

// 0x2046c8 CISFXServer::Initialise
void CISFXServer::Initialise() {
  ((CSFXServer *)(this->m_pI))->Initialise();
  return;
}

// 0x2046e8 CISFXServer::Step
void CISFXServer::Step() {
  ((CSFXServer *)(this->m_pI))->Step();
  return;
}

// 0x204708 CISFXServer::PreDraw
void CISFXServer::PreDraw(struct CAutoPtr_IViewport_Draw_int_ piVP) {
  CSFXServer *pCVar1;
  cBlobShadows *pcVar2;
  bool bVar3;
  cHeadLights *pcVar4;
  CNewHeadLights *pCVar5;
  
  pCVar1 = this->m_pI;
  ((CIFlareManager *)((CIFlareManager *)(pCVar1->m_FlareManager).m_pPointer))->CIFlareManager::PreDraw(piVP);
  pcVar2 = pCVar1->m_pBlobShadows;
  if (pcVar2 == (cBlobShadows *)0x0) {
    pcVar4 = pCVar1->m_pHeadLights;
  }
  else {
    if ((pcVar2->m_pBucket != (cQuadDecalBucket *)0x0) || (bVar3 = false, pcVar2->m_pCarBucket != (cQuadDecalBucket *)0x0)) {
      bVar3 = true;
    }
    if (bVar3) {
      ((cBlobShadows *)(pCVar1->m_pBlobShadows))->cBlobShadows::PreDraw(CAutoPtr_IViewport_Draw_int_{(decltype(CAutoPtr_IViewport_Draw_int_::m_pPointer))(piVP.m_pPointer)});
      pcVar4 = pCVar1->m_pHeadLights;
    }
    else {
      pcVar4 = pCVar1->m_pHeadLights;
    }
  }
  if (pcVar4 == (cHeadLights *)0x0) {
    pCVar5 = pCVar1->m_pNewHeadLights;
  }
  else if (pcVar4->m_pBucket == (cQuadDecalBucket *)0x0) {
    pCVar5 = pCVar1->m_pNewHeadLights;
  }
  else {
    ((cHeadLights *)(pcVar4))->cHeadLights::PreDraw(CAutoPtr_IViewport_Draw_int_{(decltype(CAutoPtr_IViewport_Draw_int_::m_pPointer))(piVP.m_pPointer)});
    pCVar5 = pCVar1->m_pNewHeadLights;
  }
  if (pCVar5 != (CNewHeadLights *)0x0) {
    ((CNewHeadLights *)(pCVar5))->CNewHeadLights::PreDraw(CAutoPtr_IViewport_Draw_int_{(decltype(CAutoPtr_IViewport_Draw_int_::m_pPointer))(piVP.m_pPointer)});
  }
  return;
}

// 0x2047b0 CISFXServer::Draw
void CISFXServer::Draw(struct CAutoPtr_IViewport_Draw_int_ piVP) {
  ((CSFXServer *)(this->m_pI))->Draw(piVP);
  return;
}

// 0x2047d0 CISFXServer::GetDustFX
void CISFXServer::GetDustFX(struct CAutoPtr_IObjectGetSFX_int_ iobj, CVSfxDust *&sfx) {
	void_nSFXServerFX_GetKeeperFXObject_CSfxWheelDust__6_(iobj, reinterpret_cast<void *&>(sfx), this->m_pI->m_FreeSFXDust, this->m_pI->m_UsedSFXDust);
}

// 0x204800 CISFXServer::GetEngineSmokeFX
void CISFXServer::GetEngineSmokeFX(struct CAutoPtr_IObjectGetSFX_int_ iobj, CVSfxEngineSmoke *&sfx) {
	void_nSFXServerFX_GetKeeperFXObject_CSfxEngineSmoke__3_(iobj, reinterpret_cast<void *&>(sfx), this->m_pI->m_FreeSFXEngineSmoke, this->m_pI->m_UsedSFXEngineSmoke);
}

// 0x204830 CISFXServer::GetExhaustSmokeFX
void CISFXServer::GetExhaustSmokeFX(struct CAutoPtr_IObjectGetSFX_int_ iobj, CVSfxExhaustSmoke *&sfx) {
	void_nSFXServerFX_GetKeeperFXObject_CSfxExhaustSmoke__6_(iobj, reinterpret_cast<void *&>(sfx), this->m_pI->m_FreeSFXExhaustSmoke, this->m_pI->m_UsedSFXExhaustSmoke);
}

// 0x204860 CISFXServer::GetSkidmarkFX
void CISFXServer::GetSkidmarkFX(struct CAutoPtr_IObjectGetSFX_int_ iobj, struct CVSkidmark *&sfx) {
	void_nSFXServerFX_GetKeeperFXObject_CVSkidmark__4_(iobj, reinterpret_cast<void *&>(sfx), this->m_pI->m_FreeSFXSkidmark, this->m_pI->m_UsedSFXSkidmark);
}

// 0x204890 CISFXServer::GetWheelSmokeFX
void CISFXServer::GetWheelSmokeFX(struct CAutoPtr_IObjectGetSFX_int_ iobj, CVSfxWheelSmoke *&sfx) {
	void_nSFXServerFX_GetKeeperFXObject_CSfxWheelSmoke__6_(iobj, reinterpret_cast<void *&>(sfx), this->m_pI->m_FreeSFXWheelSmoke, this->m_pI->m_UsedSFXWheelSmoke);
}

// 0x2048c0 CISFXServer::GetSeaSparklesFX
void CISFXServer::GetSeaSparklesFX(struct CAutoPtr_IObjectGetSFX_int_ iobj, CVSfxSeaSparkles *&sfx) {
	void_nSFXServerFX_GetKeeperFXObject_CSfxSeaSparkles__1_(iobj, reinterpret_cast<void *&>(sfx), this->m_pI->m_FreeSFXSeaSparkles, this->m_pI->m_UsedSFXSeaSparkles);
}

// 0x2048f8 CISFXServer::GetLeavesFX
void CISFXServer::GetLeavesFX(struct CAutoPtr_IObjectGetSFX_int_ iobj, struct CSfxLeaves *&sfx) {
	void_nSFXServerFX_GetKeeperFXObject_CSfxLeaves__6_(iobj, reinterpret_cast<void *&>(sfx), this->m_pI->m_FreeSFXLeaves, this->m_pI->m_UsedSFXLeaves);
}

// 0x204928 CISFXServer::GetSparksFX
CVSfxSparks *CISFXServer::GetSparksFX() {
	return static_cast<CVSfxSparks *>(GetFnFFXObject__H2Z10CSfxSparksi16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_Pv(this->m_pI->m_FreeSFXSparks, this->m_pI->m_UsedSFXSparks));
}

// 0x204950 CISFXServer::GetSplashFX
CVSfxSplash *CISFXServer::GetSplashFX() {
	return static_cast<CVSfxSplash *>(GetFnFFXObject__H2Z10CSfxSplashi4__12nSFXServerFXRt11cFixedStack2ZPviY11T1_Pv(this->m_pI->m_FreeSFXSplash, this->m_pI->m_UsedSFXSplash));
}

// 0x204978 CISFXServer::GetExplosionFX
CVSfxExplosion *CISFXServer::GetExplosionFX() {
	return static_cast<CVSfxExplosion *>(GetFnFFXObject__H2Z13CSfxExplosioni6__12nSFXServerFXRt11cFixedStack2ZPviY11T1_Pv(this->m_pI->m_FreeSFXExplosion, this->m_pI->m_UsedSFXExplosion));
}

// 0x2049a8 CISFXServer::GetDebrisFX
CVSfxDebris *CISFXServer::GetDebrisFX() {
	return static_cast<CVSfxDebris *>(GetFnFFXObject__H2Z10CSfxDebrisi4__12nSFXServerFXRt11cFixedStack2ZPviY11T1_Pv(this->m_pI->m_FreeSFXDebris, this->m_pI->m_UsedSFXDebris));
}

// 0x2049d0 CISFXServer::GetDebrisSmokeFX
CVSfxDebrisSmoke *CISFXServer::GetDebrisSmokeFX() {
	return static_cast<CVSfxDebrisSmoke *>(GetFnFFXObject__H2Z15CSfxDebrisSmokei1__12nSFXServerFXRt11cFixedStack2ZPviY11T1_Pv(this->m_pI->m_FreeSFXDebrisSmoke, this->m_pI->m_UsedSFXDebrisSmoke));
}

// 0x2049f8 CISFXServer::GetGlassSmashFX
CVSfxGlassSmash *CISFXServer::GetGlassSmashFX() {
	return static_cast<CVSfxGlassSmash *>(GetFnFFXObject__H2Z15CSfxDebrisGlassi8__12nSFXServerFXRt11cFixedStack2ZPviY11T1_Pv(this->m_pI->m_FreeSFXGlassSmash, this->m_pI->m_UsedSFXGlassSmash));
}

// 0x204a20 CISFXServer::GetBulletImpactFX
CVSfxBulletImpact *CISFXServer::GetBulletImpactFX() {
	return static_cast<CVSfxBulletImpact *>(GetFnFFXObject__H2Z16CSfxBulletImpacti16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_Pv(this->m_pI->m_FreeSFXBulletImpact, this->m_pI->m_UsedSFXBulletImpact));
}

// 0x204a48 CISFXServer::GetBulletShellFX
CVSfxBulletShell *CISFXServer::GetBulletShellFX() {
	return static_cast<CVSfxBulletShell *>(GetFnFFXObject__H2Z15CSfxBulletShelli16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_Pv(this->m_pI->m_FreeSFXBulletShell, this->m_pI->m_UsedSFXBulletShell));
}

// 0x204a70 CISFXServer::Get3dDebrisFX
struct CSfx3dDebris *CISFXServer::Get3dDebrisFX() {
  return &this->m_pI->m_3dDebris;
}

// 0x204a80 CISFXServer::GetTracerFX
struct CSfxTracer *CISFXServer::GetTracerFX() {
  return this->m_pI->m_pTracers;
}

// 0x204a90 CISFXServer::GetReticuleFX
struct CSfxReticule *CISFXServer::GetReticuleFX() {
  return this->m_pI->m_pReticule;
}

// 0x204aa0 CISFXServer::ReleaseDustFX
void CISFXServer::ReleaseDustFX(CVSfxDust *&sfx) {
	void_nSFXServerFX_ReleaseKeeperFXObject_CSfxWheelDust__6_(reinterpret_cast<void *&>(sfx), this->m_pI->m_FreeSFXDust, this->m_pI->m_UsedSFXDust);
}

// 0x204ac8 CISFXServer::ReleaseEngineSmokeFX
void CISFXServer::ReleaseEngineSmokeFX(CVSfxEngineSmoke *&sfx) {
	void_nSFXServerFX_ReleaseKeeperFXObject_CSfxEngineSmoke__3_(reinterpret_cast<void *&>(sfx), this->m_pI->m_FreeSFXEngineSmoke, this->m_pI->m_UsedSFXEngineSmoke);
}

// 0x204af0 CISFXServer::ReleaseExhaustSmokeFX
void CISFXServer::ReleaseExhaustSmokeFX(CVSfxExhaustSmoke *&sfx) {
	void_nSFXServerFX_ReleaseKeeperFXObject_CSfxExhaustSmoke__6_(reinterpret_cast<void *&>(sfx), this->m_pI->m_FreeSFXExhaustSmoke, this->m_pI->m_UsedSFXExhaustSmoke);
}

// 0x204b18 CISFXServer::ReleaseSkidmarkFX
void CISFXServer::ReleaseSkidmarkFX(struct CVSkidmark *&sfx) {
	void_nSFXServerFX_ReleaseKeeperFXObject_CVSkidmark__4_(reinterpret_cast<void *&>(sfx), this->m_pI->m_FreeSFXSkidmark, this->m_pI->m_UsedSFXSkidmark);
}

// 0x204b40 CISFXServer::ReleaseWheelSmokeFX
void CISFXServer::ReleaseWheelSmokeFX(CVSfxWheelSmoke *&sfx) {
	void_nSFXServerFX_ReleaseKeeperFXObject_CSfxWheelSmoke__6_(reinterpret_cast<void *&>(sfx), this->m_pI->m_FreeSFXWheelSmoke, this->m_pI->m_UsedSFXWheelSmoke);
}

// 0x204b68 CISFXServer::ReleaseSeaSparklesFX
void CISFXServer::ReleaseSeaSparklesFX(CVSfxSeaSparkles *&sfx) {
	void_nSFXServerFX_ReleaseKeeperFXObject_CSfxSeaSparkles__1_(reinterpret_cast<void *&>(sfx), this->m_pI->m_FreeSFXSeaSparkles, this->m_pI->m_UsedSFXSeaSparkles);
}

// 0x204b90 CISFXServer::ReleaseLeavesFX
void CISFXServer::ReleaseLeavesFX(struct CSfxLeaves *&sfx) {
	void_nSFXServerFX_ReleaseKeeperFXObject_CSfxLeaves__6_(reinterpret_cast<void *&>(sfx), this->m_pI->m_FreeSFXLeaves, this->m_pI->m_UsedSFXLeaves);
}

// 0x204bb8 CISFXServer::GetFlareManager
struct CAutoPtr_IFlareManager_int_ CISFXServer::GetFlareManager() {
  return CAutoPtr_IFlareManager_int_{(decltype(CAutoPtr_IFlareManager_int_::m_pPointer))((this->m_pI->m_FlareManager).m_pPointer)};
}

// 0x204bc8 CISFXServer::SetHeadlightsIntensity
void CISFXServer::SetHeadlightsIntensity(float intensity) {
	CSFXServer *server = this->m_pI;
	float level = intensity;
	server->m_pHeadLights->SetHeadlightsIntensity(intensity);
	server->m_pNewHeadLights->SetHeadlightsIntensity(level);
}

// 0x204c08 CISFXServer::SetFlareSubstance
void CISFXServer::SetFlareSubstance(uint subst) {
  (((CIFlareManager *)(this->m_pI->m_FlareManager).m_pPointer))->CIFlareManager::SetFlareSubstance(subst)
  ;
  return;
}

// 0x204c28 CISFXServer::AddBulletHole
void CISFXServer::AddBulletHole(struct MAv4 &position, struct MAv4 &normal, MAreal size) {
	auto *position__p = &position;
	auto *normal__p = &normal;
  ((cRMMQuadDecalBucket *)(&this->m_pI->m_BulletHoles))->cRMMQuadDecalBucket::AddQuad(AP_VEC<MAv4ref>(*&position__p->m_Vector), AP_VEC<MAv4ref>(*&normal__p->m_Vector), size);
  return;
}

// 0x204c50 CISFXServer::AddPS2PlayerCarHeadlights
void CISFXServer::AddPS2PlayerCarHeadlights(struct sHeadlightsOnRoad &hlreq, MAm4ref m4Vehicle, MAv4ref v4HLpos1, MAv4ref v4HLpos2) {
	auto *hlreq__p = &hlreq;
  ((CNewHeadLights *)(this->m_pI->m_pNewHeadLights))->CNewHeadLights::AddHeadlights(*(hlreq__p), m4Vehicle, v4HLpos1, v4HLpos2);
  return;
}

// 0x204c70 CISFXServer::AddHeadlights
void CISFXServer::AddHeadlights(struct sHeadlightsOnRoad &hl) {
	auto *hl__p = &hl;
  ((cHeadLights *)(this->m_pI->m_pHeadLights))->cHeadLights::AddHeadlights(*(hl__p));
  return;
}

// 0x204c90 CISFXServer::AddBlobShadow
void CISFXServer::AddBlobShadow(struct sBlobShadow &bs) {
	auto *bs__p = &bs;
  ((cBlobShadows *)(this->m_pI->m_pBlobShadows))->cBlobShadows::AddBlobShadow(*(bs__p));
  return;
}

// 0x204cb0 CISFXServer::VehicleManagerShutdownNotice
void CISFXServer::VehicleManagerShutdownNotice() {
  return;
}

// 0x204cb8 CISFXServer::ResetEffectsOnMissionRestart
void CISFXServer::ResetEffectsOnMissionRestart() {
	CSFXServer *server = this->m_pI;
	for (int i = 0; i < (int)(server->m_UsedSFXSkidmark.m_pNext - server->m_UsedSFXSkidmark.m_Stack); i++) {
		static_cast<CVSkidmark *>(*server->m_UsedSFXSkidmark.m_Stack[i].pClientPtr)->Reset(true);
	}
	for (int i = 0; i < (int)(server->m_FreeSFXSkidmark.m_pNext - server->m_FreeSFXSkidmark.m_Stack); i++) {
		static_cast<CVSkidmark *>(server->m_FreeSFXSkidmark.m_Stack[i])->Reset(true);
	}
}

// 0x3ad0a0 void nSFXServerFX ShutdownKeeperFXPool<CSfxWheelDust, 6>
void void_nSFXServerFX_ShutdownKeeperFXPool_CSfxWheelDust__6_(struct cFixedStack_void___6_ &FreeSFX, struct cFixedStack_CSFXServer__sSFXAllocationRecord_void__6_ &UsedSFX) {
	while (UsedSFX.m_pNext - UsedSFX.m_Stack != 0) {
		sSFXAllocationRecord_void_ &record = UsedSFX.m_pNext[-1];
		CSfxWheelDust *fx = static_cast<CSfxWheelDust *>(*record.pClientPtr);
		if (fx != nullptr) {
			delete fx;
		}
		record.piClient.m_pPointer = nullptr;
		*record.pClientPtr = nullptr;
		UsedSFX.m_pNext = UsedSFX.m_pNext - 1;
	}
	while (FreeSFX.m_pNext - FreeSFX.m_Stack != 0) {
		CSfxWheelDust *fx = static_cast<CSfxWheelDust *>(FreeSFX.m_pNext[-1]);
		if (fx != nullptr) {
			delete fx;
		}
		FreeSFX.m_pNext = FreeSFX.m_pNext - 1;
	}
}

// 0x3ad170 void nSFXServerFX ShutdownKeeperFXPool<CSfxLeaves, 6>
void void_nSFXServerFX_ShutdownKeeperFXPool_CSfxLeaves__6_(struct cFixedStack_void___6_ &FreeSFX, struct cFixedStack_CSFXServer__sSFXAllocationRecord_void__6_ &UsedSFX) {
	while (UsedSFX.m_pNext - UsedSFX.m_Stack != 0) {
		sSFXAllocationRecord_void_ &record = UsedSFX.m_pNext[-1];
		CSfxLeaves *fx = static_cast<CSfxLeaves *>(*record.pClientPtr);
		if (fx != nullptr) {
			delete fx;
		}
		record.piClient.m_pPointer = nullptr;
		*record.pClientPtr = nullptr;
		UsedSFX.m_pNext = UsedSFX.m_pNext - 1;
	}
	while (FreeSFX.m_pNext - FreeSFX.m_Stack != 0) {
		CSfxLeaves *fx = static_cast<CSfxLeaves *>(FreeSFX.m_pNext[-1]);
		if (fx != nullptr) {
			delete fx;
		}
		FreeSFX.m_pNext = FreeSFX.m_pNext - 1;
	}
}

// 0x3ad240 void nSFXServerFX ShutdownKeeperFXPool<CSfxEngineSmoke, 3>
void void_nSFXServerFX_ShutdownKeeperFXPool_CSfxEngineSmoke__3_(struct cFixedStack_void___3_ &FreeSFX, struct cFixedStack_CSFXServer__sSFXAllocationRecord_void__3_ &UsedSFX) {
	while (UsedSFX.m_pNext - UsedSFX.m_Stack != 0) {
		sSFXAllocationRecord_void_ &record = UsedSFX.m_pNext[-1];
		CSfxEngineSmoke *fx = static_cast<CSfxEngineSmoke *>(*record.pClientPtr);
		if (fx != nullptr) {
			delete fx;
		}
		record.piClient.m_pPointer = nullptr;
		*record.pClientPtr = nullptr;
		UsedSFX.m_pNext = UsedSFX.m_pNext - 1;
	}
	while (FreeSFX.m_pNext - FreeSFX.m_Stack != 0) {
		CSfxEngineSmoke *fx = static_cast<CSfxEngineSmoke *>(FreeSFX.m_pNext[-1]);
		if (fx != nullptr) {
			delete fx;
		}
		FreeSFX.m_pNext = FreeSFX.m_pNext - 1;
	}
}

// 0x3ad310 void nSFXServerFX ShutdownKeeperFXPool<CSfxExhaustSmoke, 6>
void void_nSFXServerFX_ShutdownKeeperFXPool_CSfxExhaustSmoke__6_(struct cFixedStack_void___6_ &FreeSFX, struct cFixedStack_CSFXServer__sSFXAllocationRecord_void__6_ &UsedSFX) {
	while (UsedSFX.m_pNext - UsedSFX.m_Stack != 0) {
		sSFXAllocationRecord_void_ &record = UsedSFX.m_pNext[-1];
		CSfxExhaustSmoke *fx = static_cast<CSfxExhaustSmoke *>(*record.pClientPtr);
		if (fx != nullptr) {
			delete fx;
		}
		record.piClient.m_pPointer = nullptr;
		*record.pClientPtr = nullptr;
		UsedSFX.m_pNext = UsedSFX.m_pNext - 1;
	}
	while (FreeSFX.m_pNext - FreeSFX.m_Stack != 0) {
		CSfxExhaustSmoke *fx = static_cast<CSfxExhaustSmoke *>(FreeSFX.m_pNext[-1]);
		if (fx != nullptr) {
			delete fx;
		}
		FreeSFX.m_pNext = FreeSFX.m_pNext - 1;
	}
}

// 0x3ad3e0 void nSFXServerFX ShutdownKeeperFXPool<CVSkidmark, 4>
void void_nSFXServerFX_ShutdownKeeperFXPool_CVSkidmark__4_(struct cFixedStack_void___4_ &FreeSFX, struct cFixedStack_CSFXServer__sSFXAllocationRecord_void__4_ &UsedSFX) {
	while (UsedSFX.m_pNext - UsedSFX.m_Stack != 0) {
		sSFXAllocationRecord_void_ &record = UsedSFX.m_pNext[-1];
		CVSkidmark *fx = static_cast<CVSkidmark *>(*record.pClientPtr);
		if (fx != nullptr) {
			delete fx;
		}
		record.piClient.m_pPointer = nullptr;
		*record.pClientPtr = nullptr;
		UsedSFX.m_pNext = UsedSFX.m_pNext - 1;
	}
	while (FreeSFX.m_pNext - FreeSFX.m_Stack != 0) {
		CVSkidmark *fx = static_cast<CVSkidmark *>(FreeSFX.m_pNext[-1]);
		if (fx != nullptr) {
			delete fx;
		}
		FreeSFX.m_pNext = FreeSFX.m_pNext - 1;
	}
}

// 0x3ad490 void nSFXServerFX ShutdownKeeperFXPool<CSfxWheelSmoke, 6>
void void_nSFXServerFX_ShutdownKeeperFXPool_CSfxWheelSmoke__6_(struct cFixedStack_void___6_ &FreeSFX, struct cFixedStack_CSFXServer__sSFXAllocationRecord_void__6_ &UsedSFX) {
	while (UsedSFX.m_pNext - UsedSFX.m_Stack != 0) {
		sSFXAllocationRecord_void_ &record = UsedSFX.m_pNext[-1];
		CSfxWheelSmoke *fx = static_cast<CSfxWheelSmoke *>(*record.pClientPtr);
		if (fx != nullptr) {
			delete fx;
		}
		record.piClient.m_pPointer = nullptr;
		*record.pClientPtr = nullptr;
		UsedSFX.m_pNext = UsedSFX.m_pNext - 1;
	}
	while (FreeSFX.m_pNext - FreeSFX.m_Stack != 0) {
		CSfxWheelSmoke *fx = static_cast<CSfxWheelSmoke *>(FreeSFX.m_pNext[-1]);
		if (fx != nullptr) {
			delete fx;
		}
		FreeSFX.m_pNext = FreeSFX.m_pNext - 1;
	}
}

// 0x3ad560 void nSFXServerFX ShutdownKeeperFXPool<CSfxSeaSparkles, 1>
void void_nSFXServerFX_ShutdownKeeperFXPool_CSfxSeaSparkles__1_(struct cFixedStack_void___1_ &FreeSFX, struct cFixedStack_CSFXServer__sSFXAllocationRecord_void__1_ &UsedSFX) {
	while (UsedSFX.m_pNext - UsedSFX.m_Stack != 0) {
		sSFXAllocationRecord_void_ &record = UsedSFX.m_pNext[-1];
		CSfxSeaSparkles *fx = static_cast<CSfxSeaSparkles *>(*record.pClientPtr);
		if (fx != nullptr) {
			delete fx;
		}
		record.piClient.m_pPointer = nullptr;
		*record.pClientPtr = nullptr;
		UsedSFX.m_pNext = UsedSFX.m_pNext - 1;
	}
	while (FreeSFX.m_pNext - FreeSFX.m_Stack != 0) {
		CSfxSeaSparkles *fx = static_cast<CSfxSeaSparkles *>(FreeSFX.m_pNext[-1]);
		if (fx != nullptr) {
			delete fx;
		}
		FreeSFX.m_pNext = FreeSFX.m_pNext - 1;
	}
}

// 0x3ad630 void nSFXServerFX ShutdownKeeperFXPool<CSfxHelicopterSmoke, 1>
void void_nSFXServerFX_ShutdownKeeperFXPool_CSfxHelicopterSmoke__1_(struct cFixedStack_void___1_ &FreeSFX, struct cFixedStack_CSFXServer__sSFXAllocationRecord_void__1_ &UsedSFX) {
	while (UsedSFX.m_pNext - UsedSFX.m_Stack != 0) {
		sSFXAllocationRecord_void_ &record = UsedSFX.m_pNext[-1];
		CSfxHelicopterSmoke *fx = static_cast<CSfxHelicopterSmoke *>(*record.pClientPtr);
		if (fx != nullptr) {
			delete fx;
		}
		record.piClient.m_pPointer = nullptr;
		*record.pClientPtr = nullptr;
		UsedSFX.m_pNext = UsedSFX.m_pNext - 1;
	}
	while (FreeSFX.m_pNext - FreeSFX.m_Stack != 0) {
		CSfxHelicopterSmoke *fx = static_cast<CSfxHelicopterSmoke *>(FreeSFX.m_pNext[-1]);
		if (fx != nullptr) {
			delete fx;
		}
		FreeSFX.m_pNext = FreeSFX.m_pNext - 1;
	}
}

// 0x3ad700 void nSFXServerFX GetKeeperFXObject<CSfxWheelDust, 6>
void void_nSFXServerFX_GetKeeperFXObject_CSfxWheelDust__6_(struct CAutoPtr_IObjectGetSFX_int_ piClient, void *&ptr, struct cFixedStack_void___6_ &FreeSFX, struct cFixedStack_CSFXServer__sSFXAllocationRecord_void__6_ &UsedSFX) {
	int count = (int)(UsedSFX.m_pNext - UsedSFX.m_Stack);
	if (FreeSFX.m_pNext - FreeSFX.m_Stack == 0) {
		// no free object: steal one that is no longer in use, else one owned by a lower-priority client
		int found = -1;
		for (int i = 0; i < count; i++) {
			CSfxWheelDust *fx = static_cast<CSfxWheelDust *>(*UsedSFX.m_Stack[i].pClientPtr);
			if (fx->uiUnavailable == 0 && fx->GetActiveParticleNumber() == 0) {
				found = i;
				break;
			}
		}
		if (found == -1 && piClient.m_pPointer != nullptr) {
			for (int i = 0; i < count; i++) {
				IObjectGetSFX *owner = UsedSFX.m_Stack[i].piClient.m_pPointer;
				if (owner != nullptr) {
					unsigned int ownerPriority = (unsigned int)owner->SFXRenderingPriority();
					unsigned int newPriority = (unsigned int)piClient.m_pPointer->SFXRenderingPriority();
					if (newPriority < ownerPriority) {
						found = i;
						break;
					}
				}
			}
		}
		if (found == -1) {
			ptr = nullptr;
			return;
		}
		sSFXAllocationRecord_void_ &record = UsedSFX.m_Stack[found];
		void **oldSlot = record.pClientPtr;
		record.piClient.m_pPointer = piClient.m_pPointer;
		ptr = *oldSlot;
		*record.pClientPtr = nullptr;
		record.pClientPtr = &ptr;
	} else {
		ptr = FreeSFX.m_pNext[-1];
		FreeSFX.m_pNext = FreeSFX.m_pNext - 1;
		sSFXAllocationRecord_void_ *record = UsedSFX.m_pNext;
		record->piClient.m_pPointer = piClient.m_pPointer;
		record->pClientPtr = &ptr;
		UsedSFX.m_pNext = record + 1;
	}
	static_cast<CSfxWheelDust *>(ptr)->Reset();
}

// 0x3ad8f8 void nSFXServerFX GetKeeperFXObject<CSfxLeaves, 6>
void void_nSFXServerFX_GetKeeperFXObject_CSfxLeaves__6_(struct CAutoPtr_IObjectGetSFX_int_ piClient, void *&ptr, struct cFixedStack_void___6_ &FreeSFX, struct cFixedStack_CSFXServer__sSFXAllocationRecord_void__6_ &UsedSFX) {
	int count = (int)(UsedSFX.m_pNext - UsedSFX.m_Stack);
	if (FreeSFX.m_pNext - FreeSFX.m_Stack == 0) {
		// no free object: steal one that is no longer in use, else one owned by a lower-priority client
		int found = -1;
		for (int i = 0; i < count; i++) {
			CSfxLeaves *fx = static_cast<CSfxLeaves *>(*UsedSFX.m_Stack[i].pClientPtr);
			if (fx->uiUnavailable == 0 && fx->GetActiveParticleNumber() == 0) {
				found = i;
				break;
			}
		}
		if (found == -1 && piClient.m_pPointer != nullptr) {
			for (int i = 0; i < count; i++) {
				IObjectGetSFX *owner = UsedSFX.m_Stack[i].piClient.m_pPointer;
				if (owner != nullptr) {
					unsigned int ownerPriority = (unsigned int)owner->SFXRenderingPriority();
					unsigned int newPriority = (unsigned int)piClient.m_pPointer->SFXRenderingPriority();
					if (newPriority < ownerPriority) {
						found = i;
						break;
					}
				}
			}
		}
		if (found == -1) {
			ptr = nullptr;
			return;
		}
		sSFXAllocationRecord_void_ &record = UsedSFX.m_Stack[found];
		void **oldSlot = record.pClientPtr;
		record.piClient.m_pPointer = piClient.m_pPointer;
		ptr = *oldSlot;
		*record.pClientPtr = nullptr;
		record.pClientPtr = &ptr;
	} else {
		ptr = FreeSFX.m_pNext[-1];
		FreeSFX.m_pNext = FreeSFX.m_pNext - 1;
		sSFXAllocationRecord_void_ *record = UsedSFX.m_pNext;
		record->piClient.m_pPointer = piClient.m_pPointer;
		record->pClientPtr = &ptr;
		UsedSFX.m_pNext = record + 1;
	}
	static_cast<CSfxLeaves *>(ptr)->Reset();
}

// 0x3adaf0 void nSFXServerFX GetKeeperFXObject<CSfxEngineSmoke, 3>
void void_nSFXServerFX_GetKeeperFXObject_CSfxEngineSmoke__3_(struct CAutoPtr_IObjectGetSFX_int_ piClient, void *&ptr, struct cFixedStack_void___3_ &FreeSFX, struct cFixedStack_CSFXServer__sSFXAllocationRecord_void__3_ &UsedSFX) {
	int count = (int)(UsedSFX.m_pNext - UsedSFX.m_Stack);
	if (FreeSFX.m_pNext - FreeSFX.m_Stack == 0) {
		// no free object: steal one that is no longer in use, else one owned by a lower-priority client
		int found = -1;
		for (int i = 0; i < count; i++) {
			CSfxEngineSmoke *fx = static_cast<CSfxEngineSmoke *>(*UsedSFX.m_Stack[i].pClientPtr);
			if (fx->uiUnavailable == 0 && fx->GetActiveParticleNumber() == 0) {
				found = i;
				break;
			}
		}
		if (found == -1 && piClient.m_pPointer != nullptr) {
			for (int i = 0; i < count; i++) {
				IObjectGetSFX *owner = UsedSFX.m_Stack[i].piClient.m_pPointer;
				if (owner != nullptr) {
					unsigned int ownerPriority = (unsigned int)owner->SFXRenderingPriority();
					unsigned int newPriority = (unsigned int)piClient.m_pPointer->SFXRenderingPriority();
					if (newPriority < ownerPriority) {
						found = i;
						break;
					}
				}
			}
		}
		if (found == -1) {
			ptr = nullptr;
			return;
		}
		sSFXAllocationRecord_void_ &record = UsedSFX.m_Stack[found];
		void **oldSlot = record.pClientPtr;
		record.piClient.m_pPointer = piClient.m_pPointer;
		ptr = *oldSlot;
		*record.pClientPtr = nullptr;
		record.pClientPtr = &ptr;
	} else {
		ptr = FreeSFX.m_pNext[-1];
		FreeSFX.m_pNext = FreeSFX.m_pNext - 1;
		sSFXAllocationRecord_void_ *record = UsedSFX.m_pNext;
		record->piClient.m_pPointer = piClient.m_pPointer;
		record->pClientPtr = &ptr;
		UsedSFX.m_pNext = record + 1;
	}
	static_cast<CSfxEngineSmoke *>(ptr)->Reset();
}

// 0x3adce8 void nSFXServerFX GetKeeperFXObject<CSfxExhaustSmoke, 6>
void void_nSFXServerFX_GetKeeperFXObject_CSfxExhaustSmoke__6_(struct CAutoPtr_IObjectGetSFX_int_ piClient, void *&ptr, struct cFixedStack_void___6_ &FreeSFX, struct cFixedStack_CSFXServer__sSFXAllocationRecord_void__6_ &UsedSFX) {
	int count = (int)(UsedSFX.m_pNext - UsedSFX.m_Stack);
	if (FreeSFX.m_pNext - FreeSFX.m_Stack == 0) {
		// no free object: steal one that is no longer in use, else one owned by a lower-priority client
		int found = -1;
		for (int i = 0; i < count; i++) {
			CSfxExhaustSmoke *fx = static_cast<CSfxExhaustSmoke *>(*UsedSFX.m_Stack[i].pClientPtr);
			if (fx->uiUnavailable == 0 && fx->GetActiveParticleNumber() == 0) {
				found = i;
				break;
			}
		}
		if (found == -1 && piClient.m_pPointer != nullptr) {
			for (int i = 0; i < count; i++) {
				IObjectGetSFX *owner = UsedSFX.m_Stack[i].piClient.m_pPointer;
				if (owner != nullptr) {
					unsigned int ownerPriority = (unsigned int)owner->SFXRenderingPriority();
					unsigned int newPriority = (unsigned int)piClient.m_pPointer->SFXRenderingPriority();
					if (newPriority < ownerPriority) {
						found = i;
						break;
					}
				}
			}
		}
		if (found == -1) {
			ptr = nullptr;
			return;
		}
		sSFXAllocationRecord_void_ &record = UsedSFX.m_Stack[found];
		void **oldSlot = record.pClientPtr;
		record.piClient.m_pPointer = piClient.m_pPointer;
		ptr = *oldSlot;
		*record.pClientPtr = nullptr;
		record.pClientPtr = &ptr;
	} else {
		ptr = FreeSFX.m_pNext[-1];
		FreeSFX.m_pNext = FreeSFX.m_pNext - 1;
		sSFXAllocationRecord_void_ *record = UsedSFX.m_pNext;
		record->piClient.m_pPointer = piClient.m_pPointer;
		record->pClientPtr = &ptr;
		UsedSFX.m_pNext = record + 1;
	}
	CSfxExhaustSmoke *fx = static_cast<CSfxExhaustSmoke *>(ptr);
	fx->m_Smoke->Reset();
	fx->uiUnavailable = 0x78;
}

// 0x3adee8 void nSFXServerFX GetKeeperFXObject<CVSkidmark, 4>
void void_nSFXServerFX_GetKeeperFXObject_CVSkidmark__4_(struct CAutoPtr_IObjectGetSFX_int_ piClient, void *&ptr, struct cFixedStack_void___4_ &FreeSFX, struct cFixedStack_CSFXServer__sSFXAllocationRecord_void__4_ &UsedSFX) {
	int count = (int)(UsedSFX.m_pNext - UsedSFX.m_Stack);
	if (FreeSFX.m_pNext - FreeSFX.m_Stack == 0) {
		// no free object: steal one that is no longer in use, else one owned by a lower-priority client
		int found = -1;
		for (int i = 0; i < count; i++) {
			if (static_cast<CVSkidmark *>(*UsedSFX.m_Stack[i].pClientPtr)->IsAvailable()) {
				found = i;
				break;
			}
		}
		if (found == -1 && piClient.m_pPointer != nullptr) {
			for (int i = 0; i < count; i++) {
				IObjectGetSFX *owner = UsedSFX.m_Stack[i].piClient.m_pPointer;
				if (owner != nullptr) {
					unsigned int ownerPriority = (unsigned int)owner->SFXRenderingPriority();
					unsigned int newPriority = (unsigned int)piClient.m_pPointer->SFXRenderingPriority();
					if (newPriority < ownerPriority) {
						found = i;
						break;
					}
				}
			}
		}
		if (found == -1) {
			ptr = nullptr;
			return;
		}
		sSFXAllocationRecord_void_ &record = UsedSFX.m_Stack[found];
		void **oldSlot = record.pClientPtr;
		record.piClient.m_pPointer = piClient.m_pPointer;
		ptr = *oldSlot;
		*record.pClientPtr = nullptr;
		record.pClientPtr = &ptr;
	} else {
		ptr = FreeSFX.m_pNext[-1];
		FreeSFX.m_pNext = FreeSFX.m_pNext - 1;
		sSFXAllocationRecord_void_ *record = UsedSFX.m_pNext;
		record->piClient.m_pPointer = piClient.m_pPointer;
		record->pClientPtr = &ptr;
		UsedSFX.m_pNext = record + 1;
	}
	static_cast<CVSkidmark *>(ptr)->Reset(false);
}

// 0x3ae0d0 void nSFXServerFX GetKeeperFXObject<CSfxWheelSmoke, 6>
void void_nSFXServerFX_GetKeeperFXObject_CSfxWheelSmoke__6_(struct CAutoPtr_IObjectGetSFX_int_ piClient, void *&ptr, struct cFixedStack_void___6_ &FreeSFX, struct cFixedStack_CSFXServer__sSFXAllocationRecord_void__6_ &UsedSFX) {
	int count = (int)(UsedSFX.m_pNext - UsedSFX.m_Stack);
	if (FreeSFX.m_pNext - FreeSFX.m_Stack == 0) {
		// no free object: steal one that is no longer in use, else one owned by a lower-priority client
		int found = -1;
		for (int i = 0; i < count; i++) {
			CSfxWheelSmoke *fx = static_cast<CSfxWheelSmoke *>(*UsedSFX.m_Stack[i].pClientPtr);
			if (fx->uiUnavailable == 0 && fx->GetActiveParticleNumber() == 0) {
				found = i;
				break;
			}
		}
		if (found == -1 && piClient.m_pPointer != nullptr) {
			for (int i = 0; i < count; i++) {
				IObjectGetSFX *owner = UsedSFX.m_Stack[i].piClient.m_pPointer;
				if (owner != nullptr) {
					unsigned int ownerPriority = (unsigned int)owner->SFXRenderingPriority();
					unsigned int newPriority = (unsigned int)piClient.m_pPointer->SFXRenderingPriority();
					if (newPriority < ownerPriority) {
						found = i;
						break;
					}
				}
			}
		}
		if (found == -1) {
			ptr = nullptr;
			return;
		}
		sSFXAllocationRecord_void_ &record = UsedSFX.m_Stack[found];
		void **oldSlot = record.pClientPtr;
		record.piClient.m_pPointer = piClient.m_pPointer;
		ptr = *oldSlot;
		*record.pClientPtr = nullptr;
		record.pClientPtr = &ptr;
	} else {
		ptr = FreeSFX.m_pNext[-1];
		FreeSFX.m_pNext = FreeSFX.m_pNext - 1;
		sSFXAllocationRecord_void_ *record = UsedSFX.m_pNext;
		record->piClient.m_pPointer = piClient.m_pPointer;
		record->pClientPtr = &ptr;
		UsedSFX.m_pNext = record + 1;
	}
	CSfxWheelSmoke *fx = static_cast<CSfxWheelSmoke *>(ptr);
	fx->m_Wheel->Reset();
	fx->uiUnavailable = 0x78;
}

// 0x3ae2d0 GetFnFFXObject__H2Z10CSfxSparksi16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_Pv
void *GetFnFFXObject__H2Z10CSfxSparksi16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_Pv(struct cFixedStack_void___16_ &FreeSFX, struct cFixedStack_void___16_ &UsedSFX) {
	CSfxSparks *fx;
	if (FreeSFX.m_pNext - FreeSFX.m_Stack == 0) {
		// nothing free: reuse the last pooled object that has finished
		int found = -1;
		int count = (int)(UsedSFX.m_pNext - UsedSFX.m_Stack);
		for (int i = 0; i < count; i++) {
			fx = static_cast<CSfxSparks *>(UsedSFX.m_Stack[i]);
			if (!fx->m_bRunning) {
				found = i;
			}
		}
		if (found == -1) {
			return nullptr;
		}
		fx = static_cast<CSfxSparks *>(UsedSFX.m_Stack[found]);
	} else {
		fx = static_cast<CSfxSparks *>(FreeSFX.m_pNext[-1]);
		FreeSFX.m_pNext = FreeSFX.m_pNext - 1;
		*UsedSFX.m_pNext = fx;
		UsedSFX.m_pNext = UsedSFX.m_pNext + 1;
	}
	fx->m_Sparks->Reset();
	return fx;
}

// 0x3ae390 GetFnFFXObject__H2Z10CSfxSplashi4__12nSFXServerFXRt11cFixedStack2ZPviY11T1_Pv
void *GetFnFFXObject__H2Z10CSfxSplashi4__12nSFXServerFXRt11cFixedStack2ZPviY11T1_Pv(struct cFixedStack_void___4_ &FreeSFX, struct cFixedStack_void___4_ &UsedSFX) {
	CSfxSplash *fx;
	if (FreeSFX.m_pNext - FreeSFX.m_Stack == 0) {
		// nothing free: reuse the last pooled object that has finished
		int found = -1;
		int count = (int)(UsedSFX.m_pNext - UsedSFX.m_Stack);
		for (int i = 0; i < count; i++) {
			fx = static_cast<CSfxSplash *>(UsedSFX.m_Stack[i]);
			if (!fx->m_bRunning) {
				found = i;
			}
		}
		if (found == -1) {
			return nullptr;
		}
		fx = static_cast<CSfxSplash *>(UsedSFX.m_Stack[found]);
	} else {
		fx = static_cast<CSfxSplash *>(FreeSFX.m_pNext[-1]);
		FreeSFX.m_pNext = FreeSFX.m_pNext - 1;
		*UsedSFX.m_pNext = fx;
		UsedSFX.m_pNext = UsedSFX.m_pNext + 1;
	}
	fx->Reset();
	return fx;
}

// 0x3ae458 GetFnFFXObject__H2Z16CSfxBulletImpacti16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_Pv
void *GetFnFFXObject__H2Z16CSfxBulletImpacti16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_Pv(struct cFixedStack_void___16_ &FreeSFX, struct cFixedStack_void___16_ &UsedSFX) {
	CSfxBulletImpact *fx;
	if (FreeSFX.m_pNext - FreeSFX.m_Stack == 0) {
		// nothing free: reuse the last pooled object that has finished
		int found = -1;
		int count = (int)(UsedSFX.m_pNext - UsedSFX.m_Stack);
		for (int i = 0; i < count; i++) {
			fx = static_cast<CSfxBulletImpact *>(UsedSFX.m_Stack[i]);
			if (!fx->m_bRunning) {
				found = i;
			}
		}
		if (found == -1) {
			return nullptr;
		}
		fx = static_cast<CSfxBulletImpact *>(UsedSFX.m_Stack[found]);
	} else {
		fx = static_cast<CSfxBulletImpact *>(FreeSFX.m_pNext[-1]);
		FreeSFX.m_pNext = FreeSFX.m_pNext - 1;
		*UsedSFX.m_pNext = fx;
		UsedSFX.m_pNext = UsedSFX.m_pNext + 1;
	}
	fx->Reset();
	return fx;
}

// 0x3ae520 GetFnFFXObject__H2Z13CSfxExplosioni6__12nSFXServerFXRt11cFixedStack2ZPviY11T1_Pv
void *GetFnFFXObject__H2Z13CSfxExplosioni6__12nSFXServerFXRt11cFixedStack2ZPviY11T1_Pv(struct cFixedStack_void___6_ &FreeSFX, struct cFixedStack_void___6_ &UsedSFX) {
	CSfxExplosion *fx;
	if (FreeSFX.m_pNext - FreeSFX.m_Stack == 0) {
		// nothing free: reuse the last pooled object that has finished
		int found = -1;
		int count = (int)(UsedSFX.m_pNext - UsedSFX.m_Stack);
		for (int i = 0; i < count; i++) {
			fx = static_cast<CSfxExplosion *>(UsedSFX.m_Stack[i]);
			if (!fx->m_bRunning) {
				found = i;
			}
		}
		if (found == -1) {
			return nullptr;
		}
		fx = static_cast<CSfxExplosion *>(UsedSFX.m_Stack[found]);
	} else {
		fx = static_cast<CSfxExplosion *>(FreeSFX.m_pNext[-1]);
		FreeSFX.m_pNext = FreeSFX.m_pNext - 1;
		*UsedSFX.m_pNext = fx;
		UsedSFX.m_pNext = UsedSFX.m_pNext + 1;
	}
	fx->Reset();
	return fx;
}

// 0x3ae5e8 GetFnFFXObject__H2Z10CSfxDebrisi4__12nSFXServerFXRt11cFixedStack2ZPviY11T1_Pv
void *GetFnFFXObject__H2Z10CSfxDebrisi4__12nSFXServerFXRt11cFixedStack2ZPviY11T1_Pv(struct cFixedStack_void___4_ &FreeSFX, struct cFixedStack_void___4_ &UsedSFX) {
	CSfxDebris *fx;
	if (FreeSFX.m_pNext - FreeSFX.m_Stack == 0) {
		// nothing free: reuse the last pooled object that has finished
		int found = -1;
		int count = (int)(UsedSFX.m_pNext - UsedSFX.m_Stack);
		for (int i = 0; i < count; i++) {
			fx = static_cast<CSfxDebris *>(UsedSFX.m_Stack[i]);
			if (!fx->m_bRunning) {
				found = i;
			}
		}
		if (found == -1) {
			return nullptr;
		}
		fx = static_cast<CSfxDebris *>(UsedSFX.m_Stack[found]);
	} else {
		fx = static_cast<CSfxDebris *>(FreeSFX.m_pNext[-1]);
		FreeSFX.m_pNext = FreeSFX.m_pNext - 1;
		*UsedSFX.m_pNext = fx;
		UsedSFX.m_pNext = UsedSFX.m_pNext + 1;
	}
	fx->Reset();
	return fx;
}

// 0x3ae6b0 GetFnFFXObject__H2Z15CSfxDebrisSmokei1__12nSFXServerFXRt11cFixedStack2ZPviY11T1_Pv
void *GetFnFFXObject__H2Z15CSfxDebrisSmokei1__12nSFXServerFXRt11cFixedStack2ZPviY11T1_Pv(struct cFixedStack_void___1_ &FreeSFX, struct cFixedStack_void___1_ &UsedSFX) {
	CSfxDebrisSmoke *fx;
	if (FreeSFX.m_pNext - FreeSFX.m_Stack == 0) {
		// nothing free: reuse the last pooled object that has finished
		int found = -1;
		int count = (int)(UsedSFX.m_pNext - UsedSFX.m_Stack);
		for (int i = 0; i < count; i++) {
			fx = static_cast<CSfxDebrisSmoke *>(UsedSFX.m_Stack[i]);
			if (!fx->m_bRunning) {
				found = i;
			}
		}
		if (found == -1) {
			return nullptr;
		}
		fx = static_cast<CSfxDebrisSmoke *>(UsedSFX.m_Stack[found]);
	} else {
		fx = static_cast<CSfxDebrisSmoke *>(FreeSFX.m_pNext[-1]);
		FreeSFX.m_pNext = FreeSFX.m_pNext - 1;
		*UsedSFX.m_pNext = fx;
		UsedSFX.m_pNext = UsedSFX.m_pNext + 1;
	}
	fx->Reset();
	return fx;
}

// 0x3ae778 GetFnFFXObject__H2Z15CSfxDebrisGlassi8__12nSFXServerFXRt11cFixedStack2ZPviY11T1_Pv
void *GetFnFFXObject__H2Z15CSfxDebrisGlassi8__12nSFXServerFXRt11cFixedStack2ZPviY11T1_Pv(struct cFixedStack_void___8_ &FreeSFX, struct cFixedStack_void___8_ &UsedSFX) {
	CSfxDebrisGlass *fx;
	if (FreeSFX.m_pNext - FreeSFX.m_Stack == 0) {
		// nothing free: reuse the last pooled object that has finished
		int found = -1;
		int count = (int)(UsedSFX.m_pNext - UsedSFX.m_Stack);
		for (int i = 0; i < count; i++) {
			fx = static_cast<CSfxDebrisGlass *>(UsedSFX.m_Stack[i]);
			if (!fx->m_bRunning) {
				found = i;
			}
		}
		if (found == -1) {
			return nullptr;
		}
		fx = static_cast<CSfxDebrisGlass *>(UsedSFX.m_Stack[found]);
	} else {
		fx = static_cast<CSfxDebrisGlass *>(FreeSFX.m_pNext[-1]);
		FreeSFX.m_pNext = FreeSFX.m_pNext - 1;
		*UsedSFX.m_pNext = fx;
		UsedSFX.m_pNext = UsedSFX.m_pNext + 1;
	}
	fx->m_Debris->Reset();
	fx->m_bRunning = false;
	fx->m_iFrameCounter = 0;
	return fx;
}

// 0x3ae850 void nSFXServerFX GetKeeperFXObject<CSfxSeaSparkles, 1>
void void_nSFXServerFX_GetKeeperFXObject_CSfxSeaSparkles__1_(struct CAutoPtr_IObjectGetSFX_int_ piClient, void *&ptr, struct cFixedStack_void___1_ &FreeSFX, struct cFixedStack_CSFXServer__sSFXAllocationRecord_void__1_ &UsedSFX) {
	int count = (int)(UsedSFX.m_pNext - UsedSFX.m_Stack);
	if (FreeSFX.m_pNext - FreeSFX.m_Stack == 0) {
		// no free object: steal one that is no longer in use, else one owned by a lower-priority client
		int found = -1;
		for (int i = 0; i < count; i++) {
			CSfxSeaSparkles *fx = static_cast<CSfxSeaSparkles *>(*UsedSFX.m_Stack[i].pClientPtr);
			if (fx->uiUnavailable == 0 && fx->GetActiveParticleNumber() == 0) {
				found = i;
				break;
			}
		}
		if (found == -1 && piClient.m_pPointer != nullptr) {
			for (int i = 0; i < count; i++) {
				IObjectGetSFX *owner = UsedSFX.m_Stack[i].piClient.m_pPointer;
				if (owner != nullptr) {
					unsigned int ownerPriority = (unsigned int)owner->SFXRenderingPriority();
					unsigned int newPriority = (unsigned int)piClient.m_pPointer->SFXRenderingPriority();
					if (newPriority < ownerPriority) {
						found = i;
						break;
					}
				}
			}
		}
		if (found == -1) {
			ptr = nullptr;
			return;
		}
		sSFXAllocationRecord_void_ &record = UsedSFX.m_Stack[found];
		void **oldSlot = record.pClientPtr;
		record.piClient.m_pPointer = piClient.m_pPointer;
		ptr = *oldSlot;
		*record.pClientPtr = nullptr;
		record.pClientPtr = &ptr;
	} else {
		ptr = FreeSFX.m_pNext[-1];
		FreeSFX.m_pNext = FreeSFX.m_pNext - 1;
		sSFXAllocationRecord_void_ *record = UsedSFX.m_pNext;
		record->piClient.m_pPointer = piClient.m_pPointer;
		record->pClientPtr = &ptr;
		UsedSFX.m_pNext = record + 1;
	}
	CSfxSeaSparkles *fx = static_cast<CSfxSeaSparkles *>(ptr);
	fx->m_Sparkles->Reset();
	fx->uiUnavailable = 0x78;
}

// 0x3aea50 GetFnFFXObject__H2Z15CSfxBulletShelli16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_Pv
void *GetFnFFXObject__H2Z15CSfxBulletShelli16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_Pv(struct cFixedStack_void___16_ &FreeSFX, struct cFixedStack_void___16_ &UsedSFX) {
	CSfxBulletShell *fx;
	if (FreeSFX.m_pNext - FreeSFX.m_Stack == 0) {
		// nothing free: reuse the last pooled object that has finished
		int found = -1;
		int count = (int)(UsedSFX.m_pNext - UsedSFX.m_Stack);
		for (int i = 0; i < count; i++) {
			fx = static_cast<CSfxBulletShell *>(UsedSFX.m_Stack[i]);
			if (fx->GetActiveParticleNumber() == 0) {
				found = i;
			}
		}
		if (found == -1) {
			return nullptr;
		}
		fx = static_cast<CSfxBulletShell *>(UsedSFX.m_Stack[found]);
	} else {
		fx = static_cast<CSfxBulletShell *>(FreeSFX.m_pNext[-1]);
		FreeSFX.m_pNext = FreeSFX.m_pNext - 1;
		*UsedSFX.m_pNext = fx;
		UsedSFX.m_pNext = UsedSFX.m_pNext + 1;
	}
	fx->m_Shells->Reset();
	return fx;
}

// 0x3aeb40 void nSFXServerFX ReleaseKeeperFXObject<CSfxWheelDust, 6>
void void_nSFXServerFX_ReleaseKeeperFXObject_CSfxWheelDust__6_(void *&ptr, struct cFixedStack_void___6_ &FreeSFX, struct cFixedStack_CSFXServer__sSFXAllocationRecord_void__6_ &UsedSFX) {
	int index = (int)(UsedSFX.m_pNext - UsedSFX.m_Stack) - 1;
	for (; index >= 0; index--) {
		sSFXAllocationRecord_void_ *record = &UsedSFX.m_Stack[index];
		if (record->pClientPtr == &ptr) {
			record->piClient.m_pPointer = nullptr;
			if (index < (int)(UsedSFX.m_pNext - UsedSFX.m_Stack) - 1) {
				// move the last record into the vacated slot
				*record = UsedSFX.m_pNext[-1];
			}
			UsedSFX.m_pNext[-1].piClient.m_pPointer = nullptr;
			UsedSFX.m_pNext = UsedSFX.m_pNext - 1;
			break;
		}
	}
	*FreeSFX.m_pNext = ptr;
	FreeSFX.m_pNext = FreeSFX.m_pNext + 1;
	ptr = nullptr;
}

// 0x3aebd8 void nSFXServerFX ReleaseKeeperFXObject<CSfxLeaves, 6>
void void_nSFXServerFX_ReleaseKeeperFXObject_CSfxLeaves__6_(void *&ptr, struct cFixedStack_void___6_ &FreeSFX, struct cFixedStack_CSFXServer__sSFXAllocationRecord_void__6_ &UsedSFX) {
	int index = (int)(UsedSFX.m_pNext - UsedSFX.m_Stack) - 1;
	for (; index >= 0; index--) {
		sSFXAllocationRecord_void_ *record = &UsedSFX.m_Stack[index];
		if (record->pClientPtr == &ptr) {
			record->piClient.m_pPointer = nullptr;
			if (index < (int)(UsedSFX.m_pNext - UsedSFX.m_Stack) - 1) {
				// move the last record into the vacated slot
				*record = UsedSFX.m_pNext[-1];
			}
			UsedSFX.m_pNext[-1].piClient.m_pPointer = nullptr;
			UsedSFX.m_pNext = UsedSFX.m_pNext - 1;
			break;
		}
	}
	*FreeSFX.m_pNext = ptr;
	FreeSFX.m_pNext = FreeSFX.m_pNext + 1;
	ptr = nullptr;
}

// 0x3aec70 void nSFXServerFX ReleaseKeeperFXObject<CSfxEngineSmoke, 3>
void void_nSFXServerFX_ReleaseKeeperFXObject_CSfxEngineSmoke__3_(void *&ptr, struct cFixedStack_void___3_ &FreeSFX, struct cFixedStack_CSFXServer__sSFXAllocationRecord_void__3_ &UsedSFX) {
	int index = (int)(UsedSFX.m_pNext - UsedSFX.m_Stack) - 1;
	for (; index >= 0; index--) {
		sSFXAllocationRecord_void_ *record = &UsedSFX.m_Stack[index];
		if (record->pClientPtr == &ptr) {
			record->piClient.m_pPointer = nullptr;
			if (index < (int)(UsedSFX.m_pNext - UsedSFX.m_Stack) - 1) {
				// move the last record into the vacated slot
				*record = UsedSFX.m_pNext[-1];
			}
			UsedSFX.m_pNext[-1].piClient.m_pPointer = nullptr;
			UsedSFX.m_pNext = UsedSFX.m_pNext - 1;
			break;
		}
	}
	*FreeSFX.m_pNext = ptr;
	FreeSFX.m_pNext = FreeSFX.m_pNext + 1;
	ptr = nullptr;
}

// 0x3aed08 void nSFXServerFX ReleaseKeeperFXObject<CSfxExhaustSmoke, 6>
void void_nSFXServerFX_ReleaseKeeperFXObject_CSfxExhaustSmoke__6_(void *&ptr, struct cFixedStack_void___6_ &FreeSFX, struct cFixedStack_CSFXServer__sSFXAllocationRecord_void__6_ &UsedSFX) {
	int index = (int)(UsedSFX.m_pNext - UsedSFX.m_Stack) - 1;
	for (; index >= 0; index--) {
		sSFXAllocationRecord_void_ *record = &UsedSFX.m_Stack[index];
		if (record->pClientPtr == &ptr) {
			record->piClient.m_pPointer = nullptr;
			if (index < (int)(UsedSFX.m_pNext - UsedSFX.m_Stack) - 1) {
				// move the last record into the vacated slot
				*record = UsedSFX.m_pNext[-1];
			}
			UsedSFX.m_pNext[-1].piClient.m_pPointer = nullptr;
			UsedSFX.m_pNext = UsedSFX.m_pNext - 1;
			break;
		}
	}
	*FreeSFX.m_pNext = ptr;
	FreeSFX.m_pNext = FreeSFX.m_pNext + 1;
	ptr = nullptr;
}

// 0x3aeda0 void nSFXServerFX ReleaseKeeperFXObject<CVSkidmark, 4>
void void_nSFXServerFX_ReleaseKeeperFXObject_CVSkidmark__4_(void *&ptr, struct cFixedStack_void___4_ &FreeSFX, struct cFixedStack_CSFXServer__sSFXAllocationRecord_void__4_ &UsedSFX) {
	int index = (int)(UsedSFX.m_pNext - UsedSFX.m_Stack) - 1;
	for (; index >= 0; index--) {
		sSFXAllocationRecord_void_ *record = &UsedSFX.m_Stack[index];
		if (record->pClientPtr == &ptr) {
			record->piClient.m_pPointer = nullptr;
			if (index < (int)(UsedSFX.m_pNext - UsedSFX.m_Stack) - 1) {
				// move the last record into the vacated slot
				*record = UsedSFX.m_pNext[-1];
			}
			UsedSFX.m_pNext[-1].piClient.m_pPointer = nullptr;
			UsedSFX.m_pNext = UsedSFX.m_pNext - 1;
			break;
		}
	}
	*FreeSFX.m_pNext = ptr;
	FreeSFX.m_pNext = FreeSFX.m_pNext + 1;
	ptr = nullptr;
}

// 0x3aee38 void nSFXServerFX ReleaseKeeperFXObject<CSfxWheelSmoke, 6>
void void_nSFXServerFX_ReleaseKeeperFXObject_CSfxWheelSmoke__6_(void *&ptr, struct cFixedStack_void___6_ &FreeSFX, struct cFixedStack_CSFXServer__sSFXAllocationRecord_void__6_ &UsedSFX) {
	int index = (int)(UsedSFX.m_pNext - UsedSFX.m_Stack) - 1;
	for (; index >= 0; index--) {
		sSFXAllocationRecord_void_ *record = &UsedSFX.m_Stack[index];
		if (record->pClientPtr == &ptr) {
			record->piClient.m_pPointer = nullptr;
			if (index < (int)(UsedSFX.m_pNext - UsedSFX.m_Stack) - 1) {
				// move the last record into the vacated slot
				*record = UsedSFX.m_pNext[-1];
			}
			UsedSFX.m_pNext[-1].piClient.m_pPointer = nullptr;
			UsedSFX.m_pNext = UsedSFX.m_pNext - 1;
			break;
		}
	}
	*FreeSFX.m_pNext = ptr;
	FreeSFX.m_pNext = FreeSFX.m_pNext + 1;
	ptr = nullptr;
}

// 0x3aeed0 void nSFXServerFX ReleaseKeeperFXObject<CSfxSeaSparkles, 1>
void void_nSFXServerFX_ReleaseKeeperFXObject_CSfxSeaSparkles__1_(void *&ptr, struct cFixedStack_void___1_ &FreeSFX, struct cFixedStack_CSFXServer__sSFXAllocationRecord_void__1_ &UsedSFX) {
	int index = (int)(UsedSFX.m_pNext - UsedSFX.m_Stack) - 1;
	for (; index >= 0; index--) {
		sSFXAllocationRecord_void_ *record = &UsedSFX.m_Stack[index];
		if (record->pClientPtr == &ptr) {
			record->piClient.m_pPointer = nullptr;
			if (index < (int)(UsedSFX.m_pNext - UsedSFX.m_Stack) - 1) {
				// move the last record into the vacated slot
				*record = UsedSFX.m_pNext[-1];
			}
			UsedSFX.m_pNext[-1].piClient.m_pPointer = nullptr;
			UsedSFX.m_pNext = UsedSFX.m_pNext - 1;
			break;
		}
	}
	*FreeSFX.m_pNext = ptr;
	FreeSFX.m_pNext = FreeSFX.m_pNext + 1;
	ptr = nullptr;
}

// 0x3aefe0 CSFXServer::CSFXServer
CSFXServer::CSFXServer() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CSFXServer *ipI;
  bool bVar1;
  int iVar2;
  
  this->m_pI = nullptr;

  iVar2 = 4;
  do {
    bVar1 = iVar2 != -1;
    iVar2 = iVar2 + -1;
  } while (bVar1);
  (this->m_UsedSFXDust).m_pNext = (this->m_UsedSFXDust).m_Stack;
  (this->m_FreeSFXDust).m_pNext = (this->m_FreeSFXDust).m_Stack;
  iVar2 = 4;
  do {
    bVar1 = iVar2 != -1;
    iVar2 = iVar2 + -1;
  } while (bVar1);
  (this->m_UsedSFXLeaves).m_pNext = (this->m_UsedSFXLeaves).m_Stack;
  (this->m_FreeSFXLeaves).m_pNext = (this->m_FreeSFXLeaves).m_Stack;
  iVar2 = 1;
  do {
    bVar1 = iVar2 != -1;
    iVar2 = iVar2 + -1;
  } while (bVar1);
  (this->m_UsedSFXEngineSmoke).m_pNext = (this->m_UsedSFXEngineSmoke).m_Stack;
  (this->m_FreeSFXEngineSmoke).m_pNext = (this->m_FreeSFXEngineSmoke).m_Stack;
  iVar2 = 4;
  do {
    bVar1 = iVar2 != -1;
    iVar2 = iVar2 + -1;
  } while (bVar1);
  (this->m_UsedSFXExhaustSmoke).m_pNext = (this->m_UsedSFXExhaustSmoke).m_Stack;
  (this->m_FreeSFXExhaustSmoke).m_pNext = (this->m_FreeSFXExhaustSmoke).m_Stack;
  iVar2 = 2;
  do {
    bVar1 = iVar2 != -1;
    iVar2 = iVar2 + -1;
  } while (bVar1);
  (this->m_UsedSFXSkidmark).m_pNext = (this->m_UsedSFXSkidmark).m_Stack;
  (this->m_FreeSFXSkidmark).m_pNext = (this->m_FreeSFXSkidmark).m_Stack;
  iVar2 = 4;
  do {
    bVar1 = iVar2 != -1;
    iVar2 = iVar2 + -1;
  } while (bVar1);
  (this->m_UsedSFXWheelSmoke).m_pNext = (this->m_UsedSFXWheelSmoke).m_Stack;
  (this->m_FreeSFXWheelSmoke).m_pNext = (this->m_FreeSFXWheelSmoke).m_Stack;
  (this->m_UsedSFXSparks).m_pNext = (this->m_UsedSFXSparks).m_Stack;
  (this->m_FreeSFXSparks).m_pNext = (this->m_FreeSFXSparks).m_Stack;
  (this->m_UsedSFXSplash).m_pNext = (this->m_UsedSFXSplash).m_Stack;
  (this->m_UsedSFXBulletImpact).m_pNext = (this->m_UsedSFXBulletImpact).m_Stack;
  (this->m_FreeSFXBulletImpact).m_pNext = (this->m_FreeSFXBulletImpact).m_Stack;
  (this->m_UsedSFXExplosion).m_pNext = (this->m_UsedSFXExplosion).m_Stack;
  (this->m_FreeSFXSplash).m_pNext = (this->m_FreeSFXSplash).m_Stack;
  (this->m_UsedSFXGunFire).m_pNext = (this->m_UsedSFXGunFire).m_Stack;
  (this->m_FreeSFXExplosion).m_pNext = (this->m_FreeSFXExplosion).m_Stack;
  (this->m_FreeSFXGunFire).m_pNext = (this->m_FreeSFXGunFire).m_Stack;
  (this->m_FreeSFXDebris).m_pNext = (this->m_FreeSFXDebris).m_Stack;
  (this->m_UsedSFXDebrisSmoke).m_pNext = (this->m_UsedSFXDebrisSmoke).m_Stack;
  (this->m_FreeSFXDebrisSmoke).m_pNext = (this->m_FreeSFXDebrisSmoke).m_Stack;
  (this->m_UsedSFXDebris).m_pNext = (this->m_UsedSFXDebris).m_Stack;
  (this->m_FreeSFXGlassSmash).m_pNext = (this->m_FreeSFXGlassSmash).m_Stack;
  (this->m_UsedSFXGlassSmash).m_pNext = (this->m_UsedSFXGlassSmash).m_Stack;
  iVar2 = -1;
  do {
    bVar1 = iVar2 != -1;
    iVar2 = iVar2 + -1;
  } while (bVar1);
  (this->m_UsedSFXSeaSparkles).m_pNext = (this->m_UsedSFXSeaSparkles).m_Stack;
  (this->m_FreeSFXSeaSparkles).m_pNext = (this->m_FreeSFXSeaSparkles).m_Stack;
  iVar2 = -1;
  do {
    bVar1 = iVar2 != -1;
    iVar2 = iVar2 + -1;
  } while (bVar1);
  (this->m_UsedSFXHelicopterSmoke).m_pNext = (this->m_UsedSFXHelicopterSmoke).m_Stack;
  (this->m_FreeSFXHelicopterSmoke).m_pNext = (this->m_FreeSFXHelicopterSmoke).m_Stack;
  (this->m_UsedSFXBulletShell).m_pNext = (this->m_UsedSFXBulletShell).m_Stack;
  (this->m_FreeSFXBulletShell).m_pNext = (this->m_FreeSFXBulletShell).m_Stack;

  this->m_pI = this;
}

// 0x3af330 ReleaseUnusedFnFFX__H2Z10CSfxSparksi16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v
void ReleaseUnusedFnFFX__H2Z10CSfxSparksi16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(struct cFixedStack_void___16_ &FreeSFX, struct cFixedStack_void___16_ &UsedSFX) {
	for (int index = (int)(UsedSFX.m_pNext - UsedSFX.m_Stack) - 1; index >= 0; index--) {
		CSfxSparks *fx = static_cast<CSfxSparks *>(UsedSFX.m_Stack[index]);
		if (!fx->m_bRunning) {
			// finished: hand it back to the free list and swap the last used entry into its place
			*FreeSFX.m_pNext = UsedSFX.m_Stack[index];
			FreeSFX.m_pNext = FreeSFX.m_pNext + 1;
			UsedSFX.m_Stack[index] = UsedSFX.m_pNext[-1];
			UsedSFX.m_pNext = UsedSFX.m_pNext - 1;
		}
	}
}

// 0x3af3a0 ReleaseUnusedFnFFX__H2Z10CSfxSplashi4__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v
void ReleaseUnusedFnFFX__H2Z10CSfxSplashi4__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(struct cFixedStack_void___4_ &FreeSFX, struct cFixedStack_void___4_ &UsedSFX) {
	for (int index = (int)(UsedSFX.m_pNext - UsedSFX.m_Stack) - 1; index >= 0; index--) {
		CSfxSplash *fx = static_cast<CSfxSplash *>(UsedSFX.m_Stack[index]);
		if (!fx->m_bRunning) {
			// finished: hand it back to the free list and swap the last used entry into its place
			*FreeSFX.m_pNext = UsedSFX.m_Stack[index];
			FreeSFX.m_pNext = FreeSFX.m_pNext + 1;
			UsedSFX.m_Stack[index] = UsedSFX.m_pNext[-1];
			UsedSFX.m_pNext = UsedSFX.m_pNext - 1;
		}
	}
}

// 0x3af410 ReleaseUnusedFnFFX__H2Z16CSfxBulletImpacti16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v
void ReleaseUnusedFnFFX__H2Z16CSfxBulletImpacti16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(struct cFixedStack_void___16_ &FreeSFX, struct cFixedStack_void___16_ &UsedSFX) {
	for (int index = (int)(UsedSFX.m_pNext - UsedSFX.m_Stack) - 1; index >= 0; index--) {
		CSfxBulletImpact *fx = static_cast<CSfxBulletImpact *>(UsedSFX.m_Stack[index]);
		if (!fx->m_bRunning) {
			// finished: hand it back to the free list and swap the last used entry into its place
			*FreeSFX.m_pNext = UsedSFX.m_Stack[index];
			FreeSFX.m_pNext = FreeSFX.m_pNext + 1;
			UsedSFX.m_Stack[index] = UsedSFX.m_pNext[-1];
			UsedSFX.m_pNext = UsedSFX.m_pNext - 1;
		}
	}
}

// 0x3af480 ReleaseUnusedFnFFX__H2Z13CSfxExplosioni6__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v
void ReleaseUnusedFnFFX__H2Z13CSfxExplosioni6__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(struct cFixedStack_void___6_ &FreeSFX, struct cFixedStack_void___6_ &UsedSFX) {
	for (int index = (int)(UsedSFX.m_pNext - UsedSFX.m_Stack) - 1; index >= 0; index--) {
		CSfxExplosion *fx = static_cast<CSfxExplosion *>(UsedSFX.m_Stack[index]);
		if (!fx->m_bRunning) {
			// finished: hand it back to the free list and swap the last used entry into its place
			*FreeSFX.m_pNext = UsedSFX.m_Stack[index];
			FreeSFX.m_pNext = FreeSFX.m_pNext + 1;
			UsedSFX.m_Stack[index] = UsedSFX.m_pNext[-1];
			UsedSFX.m_pNext = UsedSFX.m_pNext - 1;
		}
	}
}

// 0x3af4f0 ReleaseUnusedFnFFX__H2Z12CSfxGunSmokei16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v
void ReleaseUnusedFnFFX__H2Z12CSfxGunSmokei16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(struct cFixedStack_void___16_ &FreeSFX, struct cFixedStack_void___16_ &UsedSFX) {
	for (int index = (int)(UsedSFX.m_pNext - UsedSFX.m_Stack) - 1; index >= 0; index--) {
		CSfxGunSmoke *fx = static_cast<CSfxGunSmoke *>(UsedSFX.m_Stack[index]);
		if (!fx->m_bRunning) {
			// finished: hand it back to the free list and swap the last used entry into its place
			*FreeSFX.m_pNext = UsedSFX.m_Stack[index];
			FreeSFX.m_pNext = FreeSFX.m_pNext + 1;
			UsedSFX.m_Stack[index] = UsedSFX.m_pNext[-1];
			UsedSFX.m_pNext = UsedSFX.m_pNext - 1;
		}
	}
}

// 0x3af560 ReleaseUnusedFnFFX__H2Z10CSfxDebrisi4__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v
void ReleaseUnusedFnFFX__H2Z10CSfxDebrisi4__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(struct cFixedStack_void___4_ &FreeSFX, struct cFixedStack_void___4_ &UsedSFX) {
	for (int index = (int)(UsedSFX.m_pNext - UsedSFX.m_Stack) - 1; index >= 0; index--) {
		CSfxDebris *fx = static_cast<CSfxDebris *>(UsedSFX.m_Stack[index]);
		if (!fx->m_bRunning) {
			// finished: hand it back to the free list and swap the last used entry into its place
			*FreeSFX.m_pNext = UsedSFX.m_Stack[index];
			FreeSFX.m_pNext = FreeSFX.m_pNext + 1;
			UsedSFX.m_Stack[index] = UsedSFX.m_pNext[-1];
			UsedSFX.m_pNext = UsedSFX.m_pNext - 1;
		}
	}
}

// 0x3af5d0 ReleaseUnusedFnFFX__H2Z15CSfxDebrisSmokei1__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v
void ReleaseUnusedFnFFX__H2Z15CSfxDebrisSmokei1__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(struct cFixedStack_void___1_ &FreeSFX, struct cFixedStack_void___1_ &UsedSFX) {
	for (int index = (int)(UsedSFX.m_pNext - UsedSFX.m_Stack) - 1; index >= 0; index--) {
		CSfxDebrisSmoke *fx = static_cast<CSfxDebrisSmoke *>(UsedSFX.m_Stack[index]);
		if (!fx->m_bRunning) {
			// finished: hand it back to the free list and swap the last used entry into its place
			*FreeSFX.m_pNext = UsedSFX.m_Stack[index];
			FreeSFX.m_pNext = FreeSFX.m_pNext + 1;
			UsedSFX.m_Stack[index] = UsedSFX.m_pNext[-1];
			UsedSFX.m_pNext = UsedSFX.m_pNext - 1;
		}
	}
}

// 0x3af640 ReleaseUnusedFnFFX__H2Z15CSfxDebrisGlassi8__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v
void ReleaseUnusedFnFFX__H2Z15CSfxDebrisGlassi8__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(struct cFixedStack_void___8_ &FreeSFX, struct cFixedStack_void___8_ &UsedSFX) {
	for (int index = (int)(UsedSFX.m_pNext - UsedSFX.m_Stack) - 1; index >= 0; index--) {
		CSfxDebrisGlass *fx = static_cast<CSfxDebrisGlass *>(UsedSFX.m_Stack[index]);
		if (!fx->m_bRunning) {
			// finished: hand it back to the free list and swap the last used entry into its place
			*FreeSFX.m_pNext = UsedSFX.m_Stack[index];
			FreeSFX.m_pNext = FreeSFX.m_pNext + 1;
			UsedSFX.m_Stack[index] = UsedSFX.m_pNext[-1];
			UsedSFX.m_pNext = UsedSFX.m_pNext - 1;
		}
	}
}

// 0x3af6b0 ReleaseUnusedFnFFX__H2Z15CSfxBulletShelli16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v
void ReleaseUnusedFnFFX__H2Z15CSfxBulletShelli16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(struct cFixedStack_void___16_ &FreeSFX, struct cFixedStack_void___16_ &UsedSFX) {
	for (int index = (int)(UsedSFX.m_pNext - UsedSFX.m_Stack) - 1; index >= 0; index--) {
		CSfxBulletShell *fx = static_cast<CSfxBulletShell *>(UsedSFX.m_Stack[index]);
		if (fx->GetActiveParticleNumber() == 0) {
			// finished: hand it back to the free list and swap the last used entry into its place
			*FreeSFX.m_pNext = UsedSFX.m_Stack[index];
			FreeSFX.m_pNext = FreeSFX.m_pNext + 1;
			UsedSFX.m_Stack[index] = UsedSFX.m_pNext[-1];
			UsedSFX.m_pNext = UsedSFX.m_pNext - 1;
		}
	}
}

// 0x3af760 ShutdownFnFFXPool__H2Z10CSfxSparksi16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v
void ShutdownFnFFXPool__H2Z10CSfxSparksi16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(struct cFixedStack_void___16_ &FreeSFX, struct cFixedStack_void___16_ &UsedSFX) {
	while (UsedSFX.m_pNext - UsedSFX.m_Stack != 0) {
		CSfxSparks *fx = static_cast<CSfxSparks *>(UsedSFX.m_pNext[-1]);
		if (fx != nullptr) {
			delete fx;
		}
		UsedSFX.m_pNext = UsedSFX.m_pNext - 1;
	}
	while (FreeSFX.m_pNext - FreeSFX.m_Stack != 0) {
		CSfxSparks *fx = static_cast<CSfxSparks *>(FreeSFX.m_pNext[-1]);
		if (fx != nullptr) {
			delete fx;
		}
		FreeSFX.m_pNext = FreeSFX.m_pNext - 1;
	}
}

// 0x3af818 ShutdownFnFFXPool__H2Z10CSfxSplashi4__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v
void ShutdownFnFFXPool__H2Z10CSfxSplashi4__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(struct cFixedStack_void___4_ &FreeSFX, struct cFixedStack_void___4_ &UsedSFX) {
	while (UsedSFX.m_pNext - UsedSFX.m_Stack != 0) {
		CSfxSplash *fx = static_cast<CSfxSplash *>(UsedSFX.m_pNext[-1]);
		if (fx != nullptr) {
			delete fx;
		}
		UsedSFX.m_pNext = UsedSFX.m_pNext - 1;
	}
	while (FreeSFX.m_pNext - FreeSFX.m_Stack != 0) {
		CSfxSplash *fx = static_cast<CSfxSplash *>(FreeSFX.m_pNext[-1]);
		if (fx != nullptr) {
			delete fx;
		}
		FreeSFX.m_pNext = FreeSFX.m_pNext - 1;
	}
}

// 0x3af8d0 ShutdownFnFFXPool__H2Z16CSfxBulletImpacti16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v
void ShutdownFnFFXPool__H2Z16CSfxBulletImpacti16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(struct cFixedStack_void___16_ &FreeSFX, struct cFixedStack_void___16_ &UsedSFX) {
	while (UsedSFX.m_pNext - UsedSFX.m_Stack != 0) {
		CSfxBulletImpact *fx = static_cast<CSfxBulletImpact *>(UsedSFX.m_pNext[-1]);
		if (fx != nullptr) {
			delete fx;
		}
		UsedSFX.m_pNext = UsedSFX.m_pNext - 1;
	}
	while (FreeSFX.m_pNext - FreeSFX.m_Stack != 0) {
		CSfxBulletImpact *fx = static_cast<CSfxBulletImpact *>(FreeSFX.m_pNext[-1]);
		if (fx != nullptr) {
			delete fx;
		}
		FreeSFX.m_pNext = FreeSFX.m_pNext - 1;
	}
}

// 0x3af988 ShutdownFnFFXPool__H2Z13CSfxExplosioni6__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v
void ShutdownFnFFXPool__H2Z13CSfxExplosioni6__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(struct cFixedStack_void___6_ &FreeSFX, struct cFixedStack_void___6_ &UsedSFX) {
	while (UsedSFX.m_pNext - UsedSFX.m_Stack != 0) {
		CSfxExplosion *fx = static_cast<CSfxExplosion *>(UsedSFX.m_pNext[-1]);
		if (fx != nullptr) {
			delete fx;
		}
		UsedSFX.m_pNext = UsedSFX.m_pNext - 1;
	}
	while (FreeSFX.m_pNext - FreeSFX.m_Stack != 0) {
		CSfxExplosion *fx = static_cast<CSfxExplosion *>(FreeSFX.m_pNext[-1]);
		if (fx != nullptr) {
			delete fx;
		}
		FreeSFX.m_pNext = FreeSFX.m_pNext - 1;
	}
}

// 0x3afa40 ShutdownFnFFXPool__H2Z12CSfxGunSmokei16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v
void ShutdownFnFFXPool__H2Z12CSfxGunSmokei16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(struct cFixedStack_void___16_ &FreeSFX, struct cFixedStack_void___16_ &UsedSFX) {
	while (UsedSFX.m_pNext - UsedSFX.m_Stack != 0) {
		CSfxGunSmoke *fx = static_cast<CSfxGunSmoke *>(UsedSFX.m_pNext[-1]);
		if (fx != nullptr) {
			delete fx;
		}
		UsedSFX.m_pNext = UsedSFX.m_pNext - 1;
	}
	while (FreeSFX.m_pNext - FreeSFX.m_Stack != 0) {
		CSfxGunSmoke *fx = static_cast<CSfxGunSmoke *>(FreeSFX.m_pNext[-1]);
		if (fx != nullptr) {
			delete fx;
		}
		FreeSFX.m_pNext = FreeSFX.m_pNext - 1;
	}
}

// 0x3afaf8 ShutdownFnFFXPool__H2Z10CSfxDebrisi4__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v
void ShutdownFnFFXPool__H2Z10CSfxDebrisi4__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(struct cFixedStack_void___4_ &FreeSFX, struct cFixedStack_void___4_ &UsedSFX) {
	while (UsedSFX.m_pNext - UsedSFX.m_Stack != 0) {
		CSfxDebris *fx = static_cast<CSfxDebris *>(UsedSFX.m_pNext[-1]);
		if (fx != nullptr) {
			delete fx;
		}
		UsedSFX.m_pNext = UsedSFX.m_pNext - 1;
	}
	while (FreeSFX.m_pNext - FreeSFX.m_Stack != 0) {
		CSfxDebris *fx = static_cast<CSfxDebris *>(FreeSFX.m_pNext[-1]);
		if (fx != nullptr) {
			delete fx;
		}
		FreeSFX.m_pNext = FreeSFX.m_pNext - 1;
	}
}

// 0x3afbb0 ShutdownFnFFXPool__H2Z15CSfxDebrisSmokei1__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v
void ShutdownFnFFXPool__H2Z15CSfxDebrisSmokei1__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(struct cFixedStack_void___1_ &FreeSFX, struct cFixedStack_void___1_ &UsedSFX) {
	while (UsedSFX.m_pNext - UsedSFX.m_Stack != 0) {
		CSfxDebrisSmoke *fx = static_cast<CSfxDebrisSmoke *>(UsedSFX.m_pNext[-1]);
		if (fx != nullptr) {
			delete fx;
		}
		UsedSFX.m_pNext = UsedSFX.m_pNext - 1;
	}
	while (FreeSFX.m_pNext - FreeSFX.m_Stack != 0) {
		CSfxDebrisSmoke *fx = static_cast<CSfxDebrisSmoke *>(FreeSFX.m_pNext[-1]);
		if (fx != nullptr) {
			delete fx;
		}
		FreeSFX.m_pNext = FreeSFX.m_pNext - 1;
	}
}

// 0x3afc68 ShutdownFnFFXPool__H2Z15CSfxDebrisGlassi8__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v
void ShutdownFnFFXPool__H2Z15CSfxDebrisGlassi8__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(struct cFixedStack_void___8_ &FreeSFX, struct cFixedStack_void___8_ &UsedSFX) {
	while (UsedSFX.m_pNext - UsedSFX.m_Stack != 0) {
		CSfxDebrisGlass *fx = static_cast<CSfxDebrisGlass *>(UsedSFX.m_pNext[-1]);
		if (fx != nullptr) {
			delete fx;
		}
		UsedSFX.m_pNext = UsedSFX.m_pNext - 1;
	}
	while (FreeSFX.m_pNext - FreeSFX.m_Stack != 0) {
		CSfxDebrisGlass *fx = static_cast<CSfxDebrisGlass *>(FreeSFX.m_pNext[-1]);
		if (fx != nullptr) {
			delete fx;
		}
		FreeSFX.m_pNext = FreeSFX.m_pNext - 1;
	}
}

// 0x3afd20 ShutdownFnFFXPool__H2Z15CSfxBulletShelli16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v
void ShutdownFnFFXPool__H2Z15CSfxBulletShelli16__12nSFXServerFXRt11cFixedStack2ZPviY11T1_v(struct cFixedStack_void___16_ &FreeSFX, struct cFixedStack_void___16_ &UsedSFX) {
	while (UsedSFX.m_pNext - UsedSFX.m_Stack != 0) {
		CSfxBulletShell *fx = static_cast<CSfxBulletShell *>(UsedSFX.m_pNext[-1]);
		if (fx != nullptr) {
			delete fx;
		}
		UsedSFX.m_pNext = UsedSFX.m_pNext - 1;
	}
	while (FreeSFX.m_pNext - FreeSFX.m_Stack != 0) {
		CSfxBulletShell *fx = static_cast<CSfxBulletShell *>(FreeSFX.m_pNext[-1]);
		if (fx != nullptr) {
			delete fx;
		}
		FreeSFX.m_pNext = FreeSFX.m_pNext - 1;
	}
}

