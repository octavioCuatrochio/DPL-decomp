	HAnimControl *id;
	bool bVar1;
	uint32 hash_code;
	eAnimType eVar2;
	CharacterData *pCVar3;
	float characterHeight;
	HAnimInstance aHStack_60 [2];
	AnimLib__Id aIStack_50 [4];

	bVar1 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsFinished();
	if (bVar1) {
		this->ApplyFrictionAndGravityToVel(1.0f);
		pCVar3 = this->m_data;
	}
	else {
		pCVar3 = this->m_data;
	}
	characterHeight = AP_F4((pCVar3->m_m4Matrix).m_Matrix.col[3])[1];
	bVar1 = ((HAnimInstance *)(&pCVar3->m_fullBodyAnim))->HAnimInstance::IsFinished();
	if ((bVar1) && (characterHeight <= this->m_groundHeight + 0.51f)) {
		AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1] = this->m_groundHeight;
		pCVar3 = this->m_data;
		hash_code = GetBestHashCode(pCVar3->m_characterAnimationType,pCVar3->m_skinGenericAnimType,
																pCVar3->m_animDriveType,pCVar3->m_weaponAnimType,
																pCVar3->m_animPositionType,eAnimType_HitByCarEnd,false);
		bVar1 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar1) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar3 = this->m_data;
		}
		else {
			pCVar3 = this->m_data;
		}
		id = (pCVar3->m_piAnimControl).m_pPointer;
		new ((void *)(aIStack_50)) AnimLib__Id(hash_code);
		{
			HAnimInstance playedAnim = id->PlayAnimation(*(AnimLib__Id *)(aIStack_50), 0, -1.0f);
			(pCVar3->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(aIStack_50))->~AnimLib__Id();
		bVar1 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		eVar2 = eAnimType_Undef;
		if (bVar1) {
			pCVar3 = this->m_data;
		}
		else {
			pCVar3 = this->m_data;
			eVar2 = eAnimType_HitByCarEnd;
		}
		pCVar3->m_fullBodyAnimType = eVar2;
		this->SetVelocityFromAnim(true, true);
		this->m_fullBodyMode = eOnFootFullBodyMode_BikeHijackWaitLandMode;
	}
	return;
