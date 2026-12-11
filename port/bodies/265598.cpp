	HAnimControl *id;
	bool bVar1;
	uint32 hash_code;
	CharacterData *pCVar2;
	float fBlendInTime;
	HAnimInstance aHStack_60 [2];
	AnimLib__Id aIStack_50 [4];

	fBlendInTime = 0.0f;
	if (bUseBlendTime) {
		fBlendInTime = -1.0f;
	}
	pCVar2 = this->m_data;
	hash_code = GetBestHashCode(pCVar2->m_characterAnimationType,pCVar2->m_skinGenericAnimType,
															pCVar2->m_animDriveType,pCVar2->m_weaponAnimType,
															pCVar2->m_animPositionType,anim,false);
	bVar1 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	if (bVar1) {
		((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
		this->m_data->m_fullBodyAnimType = eAnimType_None;
		pCVar2 = this->m_data;
	}
	else {
		pCVar2 = this->m_data;
	}
	id = (pCVar2->m_piAnimControl).m_pPointer;
	new ((void *)(aIStack_50)) AnimLib__Id(hash_code);
	{
		HAnimInstance playedAnim = id->PlayAnimation(*(AnimLib__Id *)(aIStack_50), 0, fBlendInTime);
		(pCVar2->m_fullBodyAnim).operator=(playedAnim);
	}
	((AnimLib__Id *)(aIStack_50))->~AnimLib__Id();
	bVar1 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
	if (bVar1) {
		this->m_data->m_fullBodyAnimType = eAnimType_Undef;
	}
	else {
		this->m_data->m_fullBodyAnimType = anim;
	}
	return;
