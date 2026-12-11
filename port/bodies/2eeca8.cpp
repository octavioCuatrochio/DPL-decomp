	this->m_piQueryHandling.m_pPointer = (IHandlingInternal *)piHandling.m_pPointer;
	this->m_piHandling.m_pPointer = (IHandlingInternal *)piHandling.m_pPointer;
	this->m_bInitialised = true;
	this->m_pDSecs = nullptr;
	this->m_pMParts = nullptr;
	this->m_pDoorOpener = nullptr;
	this->m_pMCol = nullptr;
	this->m_pLocalMCol = nullptr;
	this->m_pChav = nullptr;
	this->m_pDamageBuffer = nullptr;
	this->m_Temp = 0.0f;
	this->m_TempDelay = 0.0f;
	this->m_PhysicsState = eDynamic;
	this->m_60Hztimer = 0.0f;
	this->m_30Hztimer = 0.0f;
	this->m_piSpecification.m_pPointer = (IVehicleSpecificationInternal *)piSpecification.m_pPointer;
	this->m_piManager.m_pPointer = (IVehicleManager *)_7hamster_g_aSingletons[0xc4];
	this->m_piDriver.m_pPointer = nullptr;
	this->m_bCanDetachDriver = false;
	this->m_piSFXServer.m_pPointer = (ISFXServer *)_7hamster_g_aSingletons[0x6c];
	this->RetrieveHierarchyData();
	int32 chassis = ((CVehicleSpecification *)piSpecification.m_pPointer)->GetDamagingPartIndex(PT_PANEL, PST_MCHASSIS);
	this->m_bForcePark = true;
	this->m_pMulti = nullptr;
	this->m_eLodHint = ELodHint_Whatever;
	this->m_bExploded = false;
	this->m_bKaboomed = false;
	this->m_bChassisBroken = false;
	this->m_bNitro = false;
	this->m_bDrawVirtualShadow = false;
	this->m_bForcedControl = false;
	this->m_bNoBrakeSound = false;
	this->m_bGlassFrostEvent = false;
	this->m_bGlassShatterEvent = false;
	this->m_bSoundHasSteppedFlag = false;
	this->m_bDead = false;
	this->m_bRecordedVehicle = false;
	this->m_bYoureOnCandidCamera = false;
	this->m_bDoesntBlowUpWhenShotUp = false;
	this->m_bInvincibleTyres = false;
	this->m_bIsBulletProof = false;
	this->m_LodDrawn = LT_NOSHADOW;
	this->m_pBulletHoleMgr = nullptr;
	this->m_pNetworkWrapper = nullptr;
	this->m_variant = 0;
	this->m_RenderingPri = (eVehiclePriority)8;
	this->m_LastPanelClosed = PST_INVALID;
	this->m_bDamageFXEmbargo = 2;
	this->m_PhysicsPri = (eVehiclePriority)8;
	this->m_MChassisDPID = chassis;
	memset(&this->m_wheelDrawData, 0, 0x2c);
	memset(&this->m_previousWheelDrawData, 0, 0x2c);
	// cCameraSpaceInstanceTrail::Reset (inlined): pop every queued entry
	int trailSize = this->m_LampTrail.m_trail.m_size;
	this->m_LampTrail.m_Radius = 0.25f;
	this->m_LampTrail.m_Length = 1.0f;
	this->m_BonnetDetacher = 0.0f;
	this->m_AcceleratorDisabler = 0.0f;
	this->m_AcceleratorDisablerTime = 0.0f;
	this->m_LightFlashTimer = 0.0f;
	this->m_SirenState.state = false;
	this->m_SirenState.debounce = 0.0f;
	this->m_piOverride.m_pPointer = (IVehicle *)this;
	if (0 < trailSize) {
		int t = this->m_LampTrail.m_trail.m_size;
		int d = this->m_LampTrail.m_dtrail.m_size;
		do {
			t = t - 1;
			d = d - 1;
		} while (0 < t);
		this->m_LampTrail.m_trail.m_size = t;
		this->m_LampTrail.m_dtrail.m_size = d;
	}
	for (int i = 0; i < 8; i++) {
		this->m_damagewheels.damagewheel[i].bOff = false;
		this->m_damagewheels.damagewheel[i].bShot = false;
		this->m_damagewheels.damagewheel[i].cdamage = 0.0f;
		this->m_damagewheels.damagewheel[i].nocollide = 0.0f;
	}
	this->m_damagewheels.bTouched = false;
	this->m_ubSpinDebrisCounter = 0;
	this->m_bStepHierarchyFlattened = false;
	this->m_TintIdx = -1;
	for (int i = 0; i < 4; i++) {
		AP_F4(this->m_Tint.m_Vector)[i] = 1.0f;
		AP_F4(this->m_CacheVel.m_Vector)[i] = 0.0f;
		AP_F4(this->m_CacheAV.m_Vector)[i] = 0.0f;
	}
	this->m_BDBar = 0.0f;
	this->m_IDBar = 0.0f;
	float r = maRand();
	this->m_BSoft = 1.0f;
	this->m_CBHandle.piVehicle.m_pPointer = static_cast<IPostCollisionCallBack *>(this);
	this->m_ISoft = 1.0f;
	this->m_ESoft = 1.0f;
	this->m_IFrag = 1.0f;
	this->m_WSoft = 1.0f;
	this->m_HornRand = (0.041667f - r * 0.083333336f) + 1.0f;
	PHobject *pPhys = this->m_piHandling.m_pPointer->GetPhysicsObject();
	// dpl.h declares the callback data as int (a pointer on PS2)
	phObjectPostCollisionCallBackDataSet((PHbaseObj *)pPhys, (int)(intptr_t)&this->m_CBHandle);
	phObjectPreCollisionCallBackDataSet((PHbaseObj *)pPhys, 1);
	this->m_Passengers.passengers.m_pNext = &this->m_Passengers.passengers.m_Stack[0];
	for (int i = 0; i < 6; i++) {
		this->m_Passengers.passengers.m_Stack[i].piChar.m_pPointer = nullptr;
		this->m_Passengers.passengers.m_Stack[i].bCanBeDetached = false;
	}
	this->m_bMultiAllowed = 1;
	this->m_pParams = &((CVehicleSpecification *)piSpecification.m_pPointer)->m_HandlingMagicVals;
	this->m_PhysicalPartCount = 0;
	if (this->m_pDSecs != nullptr) {
		this->m_pDSecs->ResetDamage(this, CAutoPtr_const_IVehicleSpecification_int_{(IVehicleSpecification *)this->m_piSpecification.m_pPointer});
	}
	this->ResetMovingParts();
	for (int i = 0; i < 20; i++) {
		this->m_Lamps[i].alpha = 1.0f;
		this->m_Lamps[i].bItsOn = false;
		this->m_Lamps[i].bBroke = false;
		this->m_Lamps[i].bExternal = false;
		this->m_Lamps[i].iFramesOn = 0;
		this->m_Lamps[i].bCanBlur = false;
	}
	this->CopyCollisionModel(pPhys);
	this->m_HornVolume = 0.0f;
	this->m_fCrumple[0][0] = this->m_HornVolume;
	this->m_fCrumple[1][1] = this->m_HornVolume;
	this->m_fCrumple[1][0] = this->m_HornVolume;
	this->m_fCrumple[0][1] = this->m_HornVolume;
	this->CVehicle::SetPhysicsPriority(this->m_PhysicsPri);
	this->SetTint(0);
	this->m_LampTrail.m_Radius = this->GetBoundingRadius() * 0.875f;
	sLampInfo *info = ((CVehicleSpecification *)this->m_piSpecification.m_pPointer)->GetLampInfo();
	for (uint i = 0; i < 0x14; i++) {
		this->m_Lamps[i].bCanBlur = info[i].canblur;
	}
	this->m_DisconnectTimer = 0.0f;
	this->m_piPartner.m_pPointer = nullptr;
