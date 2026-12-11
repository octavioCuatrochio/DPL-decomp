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
