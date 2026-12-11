	this->m_IDBar = 0.0f;
	this->m_BDBar = 0.0f;
	if (this->m_pMulti != nullptr && !this->DissolveMulti(true)) {
		return;
	}
	if (this->m_pDSecs != nullptr) {
		this->m_pDSecs->CVehicle__cDamageSectionHolder::ResetDamage(this, CAutoPtr_const_IVehicleSpecification_int_{(IVehicleSpecification *)this->m_piSpecification.m_pPointer});
	}
	this->ReleaseDamageSectionHolder();
	this->ReleaseBulletHolder();
	for (int wheel = 0; wheel < 8; wheel++) {
		this->m_damagewheels.damagewheel[wheel].bOff = false;
		this->m_damagewheels.damagewheel[wheel].bShot = false;
		this->m_damagewheels.damagewheel[wheel].cdamage = 0.0f;
		this->m_damagewheels.damagewheel[wheel].nocollide = 0.0f;
	}
	this->m_damagewheels.bTouched = false;
	if (this->m_pMParts != nullptr) {
		for (int i = 0; i < 20; i++) {
			sMovingPart &part = this->m_pMParts->m_MParts[i];
			AP_SET4(part.data.m_trans.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
			AP_SET4(part.data.m_trans.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
			AP_SET4(part.data.m_trans.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
			AP_SET4(part.data.m_trans.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
			AP_SET4(part.data.m_prtrans.m_Matrix.col[0], 1.0f, 0.0f, 0.0f, 0.0f);
			AP_SET4(part.data.m_prtrans.m_Matrix.col[1], 0.0f, 1.0f, 0.0f, 0.0f);
			AP_SET4(part.data.m_prtrans.m_Matrix.col[2], 0.0f, 0.0f, 1.0f, 0.0f);
			AP_SET4(part.data.m_prtrans.m_Matrix.col[3], 0.0f, 0.0f, 0.0f, 1.0f);
			part.data.m_bLastIdentity = true;
			part.data.m_bIdentity = true;
			part.data.m_bMiss1Store = false;
			part.data.m_bLastOverride = false;
			part.data.m_bOverride = false;
		}
		this->ReleaseMovingPartHolder();
	}
	for (uint i = 0; i < 20; i++) {
		this->m_Lamps[i].bBroke = false;
	}
	if (this->m_EngineDamage.pEngineSmoke != nullptr) {
		this->m_EngineDamage.pEngineSmoke->m_pSmoke->m_bEmitterIsEmitting = false;
		this->m_EngineDamage.pEngineSmoke->m_pFire->m_bEmitterIsEmitting = false;
		((CISFXServer *)(_7hamster_g_aSingletons[0x6c]))->CISFXServer::ReleaseEngineSmokeFX(this->m_EngineDamage.pEngineSmoke);
	}
	this->m_EngineDamage.engineFireSound = 0.0f;
	this->m_EngineDamage.pEngineSmoke = nullptr;
	this->m_EngineDamage.fuse = 0.0f;
	this->m_EngineDamage.nocollidetime = 0.0f;
	this->m_bExploded = false;
	this->m_bKaboomed = false;
	this->m_bChassisBroken = false;
	this->m_bDead = false;
	this->SetTint((uint32)this->m_TintIdx);
	this->UpdateCrumpleZones(true);
