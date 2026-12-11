	IVehicle *pIVar1;
	HAnimControl *id;
	bool bVar5;
	CAutoPtr_IHandling_int_ CVar6;
	uint32 hash_code;
	eAnimType eVar7;
	MAv4 MVar8;
	CharacterData *pCVar9;
	MAreal MVar10;
	float fVar11;
	float fVar12;
	float fVar13;
	float fVar14;
	float fVar15;
	HAnimInstance aHStack_70 [2];
	AnimLib__Id aIStack_60 [4];
	MAv4 velocity;

	fVar12 = 0.0f;
	fVar13 = 0.0f;
	fVar14 = 0.0f;
	fVar15 = 0.0f;
	this->m_animsArray[0] = eAnimType_End;
	this->m_animEnterExitArrayIndex = -1;
	pIVar1 = (this->m_data->m_vehicle).m_pPointer;
	CVar6 = (pIVar1)->GetHandling();
	((CVar6.m_pPointer))->MsgBikeRiderBailed();
	pCVar9 = this->m_data;
	hash_code = GetBestHashCode(pCVar9->m_characterAnimationType,pCVar9->m_skinGenericAnimType,
															pCVar9->m_animDriveType,pCVar9->m_weaponAnimType,
															pCVar9->m_animPositionType,eAnimType_BikeDie,false);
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
	eVar7 = eAnimType_Undef;
	if (bVar5) {
		pCVar9 = this->m_data;
	}
	else {
		pCVar9 = this->m_data;
		eVar7 = eAnimType_BikeDie;
	}
	pCVar9->m_fullBodyAnimType = eVar7;
	this->SetVelocityFromAnim(true, true);
	this->SetRotationFromAnim();
	MVar8 = (this->m_character)->GetHeadingVector();
	pCVar9 = this->m_data;
	for (int i = 0; i < 4; i++) {
		AP_F4(velocity.m_Vector)[i] = AP_F4(MVar8.m_Vector)[i];
	}
	pIVar1 = (pCVar9->m_vehicle).m_pPointer;
	MVar10 = (pIVar1)->GetSpeed();
	fVar11 = ABS(MVar10);
	for (int i = 0; i < 4; i++) {
		AP_F4((pCVar9->m_additionalVelocity).m_Vector)[i] = AP_F4(velocity.m_Vector)[i] * fVar11 * 0.55f;
	}
	if (AP_F4((this->m_data->m_additionalVelocity).m_Vector)[1] < 0.0f) {
		AP_F4((this->m_data->m_additionalVelocity).m_Vector)[1] = 0.0f;
	}
	pCVar9 = this->m_data;
	AP_F4((pCVar9->m_animatedAttachOffset).m_Vector)[0] = fVar12 - fVar12;
	AP_F4((pCVar9->m_animatedAttachOffset).m_Vector)[1] = fVar13 - fVar13;
	AP_F4((pCVar9->m_animatedAttachOffset).m_Vector)[2] = fVar14 - fVar14;
	AP_F4((pCVar9->m_animatedAttachOffset).m_Vector)[3] = fVar15 - fVar15;
	pCVar9 = this->m_data;
	AP_F4((pCVar9->m_prevAnimatedAttachOffset).m_Vector)[0] = fVar12 - fVar12;
	AP_F4((pCVar9->m_prevAnimatedAttachOffset).m_Vector)[1] = fVar13 - fVar13;
	AP_F4((pCVar9->m_prevAnimatedAttachOffset).m_Vector)[2] = fVar14 - fVar14;
	AP_F4((pCVar9->m_prevAnimatedAttachOffset).m_Vector)[3] = fVar15 - fVar15;
	pCVar9 = this->m_data;
	AP_F4((pCVar9->m_requestedCentre).m_Vector)[0] = fVar12 - fVar12;
	AP_F4((pCVar9->m_requestedCentre).m_Vector)[1] = fVar13 - fVar13;
	AP_F4((pCVar9->m_requestedCentre).m_Vector)[2] = fVar14 - fVar14;
	AP_F4((pCVar9->m_requestedCentre).m_Vector)[3] = fVar15 - fVar15;
	this->m_flying = true;
	OnFootStateMachine::ExitVehicleDetach(this->m_data, this->m_character, EDetails_OutOfVehicle_FinishedGettingOut);
	this->m_requestedDoor = EVehicleDoor_Undef;
	this->m_data->m_door = EVehicleDoor_None;
	this->m_doorPosition = 0.0f;
	this->m_ignoreDoor = true;
	this->m_doorPart = PST_NONE;
	this->ForceMatrixUpright();
	this->m_data->m_enterExitReason = eChangeVehicle_DieOffBike;
	this->m_fullBodyMode = eOnFootFullBodyMode_BikeDieMode;
	return;
