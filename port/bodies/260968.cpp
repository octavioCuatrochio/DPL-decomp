	HAnimControl *id;
	bool bVar1;
	uint32 hash_code;
	eAnimType eVar2;
	float fVar3;
	float fVar4;
	float fVar5;
	CharacterData *pCVar6;
	float fVar7;
	HAnimInstance aHStack_50 [2];
	AnimLib__Id aIStack_40 [4];

	fVar3 = 0.0f;
	fVar4 = 0.0f;
	fVar5 = 0.0f;
	fVar7 = 0.0f;
	pCVar6 = this->m_data;
	g_AverageSlideVel = 3.0f;
	g_PrevHeight = AP_F4((pCVar6->m_m4Matrix).m_Matrix.col[3])[1];
	g_SlideTimer = 0;
	hash_code = GetBestHashCode(pCVar6->m_characterAnimationType,pCVar6->m_skinGenericAnimType,
															pCVar6->m_animDriveType,pCVar6->m_weaponAnimType,
															pCVar6->m_animPositionType,eAnimType_LandHigh,false);
	bVar1 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	if (bVar1) {
		((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
		this->m_data->m_fullBodyAnimType = eAnimType_None;
		pCVar6 = this->m_data;
	}
	else {
		pCVar6 = this->m_data;
	}
	id = (pCVar6->m_piAnimControl).m_pPointer;
	new ((void *)(aIStack_40)) AnimLib__Id(hash_code);
	{
		HAnimInstance playedAnim = id->PlayAnimation(*(AnimLib__Id *)(aIStack_40), 0, -1.0f);
		(pCVar6->m_fullBodyAnim).operator=(playedAnim);
	}
	((AnimLib__Id *)(aIStack_40))->~AnimLib__Id();
	bVar1 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
	eVar2 = eAnimType_Undef;
	if (bVar1) {
		pCVar6 = this->m_data;
	}
	else {
		pCVar6 = this->m_data;
		eVar2 = eAnimType_LandHigh;
	}
	pCVar6->m_fullBodyAnimType = eVar2;
	((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::DisableTimerUpdates();
	pCVar6 = this->m_data;
	AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[0] = fVar3 - fVar3;
	AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[1] = fVar4 - fVar4;
	AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[2] = fVar5 - fVar5;
	AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[3] = fVar7 - fVar7;
	pCVar6 = this->m_data;
	fVar3 = AP_F4((pCVar6->m_groundNormal).m_Vector)[1];
	fVar4 = AP_F4((pCVar6->m_groundNormal).m_Vector)[2];
	fVar5 = AP_F4((pCVar6->m_groundNormal).m_Vector)[3];
	AP_F4((pCVar6->m_additionalVelocity).m_Vector)[0] = AP_F4((pCVar6->m_groundNormal).m_Vector)[0];
	AP_F4((pCVar6->m_additionalVelocity).m_Vector)[1] = fVar3;
	AP_F4((pCVar6->m_additionalVelocity).m_Vector)[2] = fVar4;
	AP_F4((pCVar6->m_additionalVelocity).m_Vector)[3] = fVar5;
	AP_F4((this->m_data->m_additionalVelocity).m_Vector)[1] =
			-AP_F4((this->m_data->m_additionalVelocity).m_Vector)[1];
	this->SetIdleOverlayMode();
	this->m_fullBodyMode = eOnFootFullBodyMode_SlideMode;
	return;
