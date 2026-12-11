	Type__6_7852 TVar2;
	eAnimType animType;
	HAnimControl *id;
	IVehicle *pIVar3;
	bool bVar5;
	uint32 hash_code;
	float fVar7;
	MAv4 MVar6;
	float fVar8;
	CharacterData *pCVar9;
	float fVar10;
	float fVar11;
	MAreal MVar12;
	float fVar13;
	float fVar14;
	float fVar15;
	float fVar16;
	float fVar17;
	uint64_t uStack_70;
	CAutoPtr_SubAnimation_int_ CStack_68;
	CAutoPtr_SubAnimation_int_ CStack_64;
	AnimLib__Id aIStack_60 [4];
	MAv4 velocity;

	fVar17 = 1.0f;
	fVar16 = 0.0f;
	fVar15 = 0.0f;
	fVar14 = 0.0f;
	MVar12 = 0.0f;
	pCVar9 = this->m_data;
	MVar6 = (this->m_character)->GetVelocity();
	fVar10 = GetHitByDamage(pCVar9->m_eRoleInLife,
													SQRT(AP_F4(MVar6.m_Vector)[0] * AP_F4(MVar6.m_Vector)[0] +
															AP_F4(MVar6.m_Vector)[1] * AP_F4(MVar6.m_Vector)[1] +
															AP_F4(MVar6.m_Vector)[2] * AP_F4(MVar6.m_Vector)[2] +
															(fVar17 - fVar17) * (fVar17 - fVar17)),1.0f);
	this->m_bailDamage = fVar10;
	this->m_animsArray[0] = eAnimType_End;
	this->m_animEnterExitArrayIndex = -1;
	TVar2 = this->m_data->m_animDriveType;
	this->m_data->m_animDriveType = None;
	if (TVar2 == SportsBike) {
		MVar12 = 0.225f;
	}
	fVar10 = ((CCharacterManager *)(_7hamster_g_aSingletons[0x71]))->CCharacterManager::GetRandomFloat01();
	pCVar9 = this->m_data;
	animType = HitByCarAnims[(int)(fVar10 * 1.5f)];
	hash_code = GetBestHashCode(pCVar9->m_characterAnimationType,pCVar9->m_skinGenericAnimType,
															pCVar9->m_animDriveType,pCVar9->m_weaponAnimType,
															pCVar9->m_animPositionType,animType,false);
	bVar5 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	if (bVar5) {
		((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
		this->m_data->m_fullBodyAnimType = eAnimType_None;
		pCVar9 = this->m_data;
	}
	else {
		pCVar9 = this->m_data;
	}
	id = (pCVar9->m_piAnimControl).m_pPointer;
	new ((void *)(aIStack_60)) AnimLib__Id(hash_code);
	{
		HAnimInstance playedAnim = id->PlayAnimation(*(AnimLib__Id *)(aIStack_60), 0, -1.0f);
		(pCVar9->m_fullBodyAnim).operator=(playedAnim);
	}
	((AnimLib__Id *)(aIStack_60))->~AnimLib__Id();
	bVar5 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
	if (bVar5) {
		this->m_data->m_fullBodyAnimType = eAnimType_Undef;
	}
	else {
		this->m_data->m_fullBodyAnimType = animType;
	}
	((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::SetClipTime(MVar12);
	this->SetVelocityFromAnim(true, true);
	this->SetRotationFromAnim();
	MVar6 = (this->m_character)->GetHeadingVector();
	fVar10 = AP_F4(MVar6.m_Vector)[0];
	fVar7 = AP_F4(MVar6.m_Vector)[2];
	fVar8 = AP_F4(MVar6.m_Vector)[3];
	pCVar9 = this->m_data;
	fVar11 = AP_F4(MVar6.m_Vector)[1] * 0.1f;
	fVar13 = fVar17 / SQRT(fVar10 * fVar10 + fVar11 * fVar11 + fVar7 * fVar7 + fVar8 * fVar8);
	float uStack_70_x = fVar10 * fVar13;
	float uStack_70_y = fVar11 * fVar13;
	float CStack_68_f = fVar7 * fVar13;
	float CStack_64_f = fVar8 * fVar13;
	pIVar3 = (pCVar9->m_vehicle).m_pPointer;
	AP_F4(velocity.m_Vector)[0] = uStack_70_x;
	AP_F4(velocity.m_Vector)[1] = uStack_70_y;
	AP_F4(velocity.m_Vector)[2] = CStack_68_f;
	AP_F4(velocity.m_Vector)[3] = CStack_64_f;
	MVar12 = (pIVar3)->GetSpeed();
	fVar10 = ABS(MVar12) * 0.75f;
	for (int i = 0; i < 4; i++) {
		AP_F4((pCVar9->m_additionalVelocity).m_Vector)[i] = AP_F4(velocity.m_Vector)[i] * fVar10;
	}
	if (AP_F4((this->m_data->m_additionalVelocity).m_Vector)[1] < 0.0f) {
		AP_F4((this->m_data->m_additionalVelocity).m_Vector)[1] = 0.0f;
	}
	if (3.0f < AP_F4((this->m_data->m_additionalVelocity).m_Vector)[1]) {
		AP_F4((this->m_data->m_additionalVelocity).m_Vector)[1] = 3.0f;
	}
	pCVar9 = this->m_data;
	AP_F4((pCVar9->m_animatedAttachOffset).m_Vector)[0] = fVar14 - fVar14;
	AP_F4((pCVar9->m_animatedAttachOffset).m_Vector)[1] = fVar15 - fVar15;
	AP_F4((pCVar9->m_animatedAttachOffset).m_Vector)[2] = fVar16 - fVar16;
	AP_F4((pCVar9->m_animatedAttachOffset).m_Vector)[3] = fVar17 - fVar17;
	pCVar9 = this->m_data;
	AP_F4((pCVar9->m_prevAnimatedAttachOffset).m_Vector)[0] = fVar14 - fVar14;
	AP_F4((pCVar9->m_prevAnimatedAttachOffset).m_Vector)[1] = fVar15 - fVar15;
	AP_F4((pCVar9->m_prevAnimatedAttachOffset).m_Vector)[2] = fVar16 - fVar16;
	AP_F4((pCVar9->m_prevAnimatedAttachOffset).m_Vector)[3] = fVar17 - fVar17;
	pCVar9 = this->m_data;
	AP_F4((pCVar9->m_requestedCentre).m_Vector)[0] = fVar14 - fVar14;
	AP_F4((pCVar9->m_requestedCentre).m_Vector)[1] = fVar15 - fVar15;
	AP_F4((pCVar9->m_requestedCentre).m_Vector)[2] = fVar16 - fVar16;
	AP_F4((pCVar9->m_requestedCentre).m_Vector)[3] = fVar17 - fVar17;
	pCVar9 = this->m_data;
	AP_F4((pCVar9->m_requestedUp).m_Vector)[0] = fVar14 - fVar14;
	AP_F4((pCVar9->m_requestedUp).m_Vector)[1] = fVar15 - fVar15;
	AP_F4((pCVar9->m_requestedUp).m_Vector)[2] = fVar16 - fVar16;
	AP_F4((pCVar9->m_requestedUp).m_Vector)[3] = fVar17 - fVar17;
	this->m_flying = true;
	OnFootStateMachine::ExitVehicleDetach(this->m_data, this->m_character, EDetails_OutOfVehicle_FinishedGettingOut);
	this->m_requestedDoor = EVehicleDoor_Undef;
	this->m_data->m_door = EVehicleDoor_None;
	this->m_doorPosition = 0.0f;
	this->m_ignoreDoor = true;
	this->m_doorPart = PST_NONE;
	this->ForceMatrixUpright();
	this->m_fullBodyMode = eOnFootFullBodyMode_BikeCrashWaitLandMode;
	return;
