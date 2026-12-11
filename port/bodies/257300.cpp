	HAnimControl *id;
	void *pvVar1;
	bool bVar2;
	uint32 uVar3;
	uint32 hash_code;
	uint32 hash_code_00;
	HAnimClip clip;
	HAnimClip clip_00;
	eAnimType eVar4;
	CharacterData *pCVar5;
	HAnimClip runClip;
	HAnimClip runClip__s4;
	HAnimClip runClip__s8;
	HAnimInstance aHStack_70 [2];
	AnimLib__Id IStack_60;
	AnimLib__Id IStack_5c;
	AnimLib__Id IStack_58;
	AnimLib__Id IStack_54;
	HAnimClip HStack_50;
	HAnimClip HStack_4c;
	HAnimClip aHStack_48 [2];

	this->m_walkSpeedMultiplier = 1.0f;
	this->m_actualCurrentWalkSpeed = startSpeed;
	this->m_desiredCurrentWalkSpeed = startSpeed;
	this->m_walkToRunBlending = false;
	this->m_runToWalkBlending = false;
	pCVar5 = this->m_data;
	uVar3 = GetBestHashCode(pCVar5->m_characterAnimationType,pCVar5->m_skinGenericAnimType,
													pCVar5->m_animDriveType,pCVar5->m_weaponAnimType,
													eCharPositionType_GenericPosition,eAnimType_Run,false);
	pCVar5 = this->m_data;
	hash_code = GetBestHashCode(pCVar5->m_characterAnimationType,pCVar5->m_skinGenericAnimType,
															pCVar5->m_animDriveType,pCVar5->m_weaponAnimType,
															eCharPositionType_GenericPosition,eAnimType_Dash,false);
	pCVar5 = this->m_data;
	hash_code_00 = GetBestHashCode(pCVar5->m_characterAnimationType,pCVar5->m_skinGenericAnimType,
																pCVar5->m_animDriveType,pCVar5->m_weaponAnimType,
																eCharPositionType_GenericPosition,eAnimType_CrouchWalk,false);
	pvVar1 = _7hamster_g_aSingletons[0x1a];
	new ((void *)(&IStack_60)) AnimLib__Id(uVar3);
	runClip = ((HAnimSystem *)(pvVar1))->HAnimSystem::GetClip(IStack_60);
	((AnimLib__Id *)(&IStack_60))->~AnimLib__Id();
	pvVar1 = _7hamster_g_aSingletons[0x1a];
	new ((void *)(&IStack_5c)) AnimLib__Id(hash_code);
	clip = ((HAnimSystem *)(pvVar1))->HAnimSystem::GetClip(IStack_5c);
	((AnimLib__Id *)(&IStack_5c))->~AnimLib__Id();
	pvVar1 = _7hamster_g_aSingletons[0x1a];
	new ((void *)(&IStack_58)) AnimLib__Id(hash_code_00);
	clip_00 = ((HAnimSystem *)(pvVar1))->HAnimSystem::GetClip(IStack_58);
	((AnimLib__Id *)(&IStack_58))->~AnimLib__Id();
	pCVar5 = this->m_data;
	uVar3 = GetBestHashCode(pCVar5->m_characterAnimationType,pCVar5->m_skinGenericAnimType,
													pCVar5->m_animDriveType,pCVar5->m_weaponAnimType,
													pCVar5->m_animPositionType,eAnimType_Walk,false);
	bVar2 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	if (bVar2) {
		((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
		this->m_data->m_fullBodyAnimType = eAnimType_None;
		pCVar5 = this->m_data;
	}
	else {
		pCVar5 = this->m_data;
	}
	id = (pCVar5->m_piAnimControl).m_pPointer;
	new ((void *)(&IStack_54)) AnimLib__Id(uVar3);
	{
		HAnimInstance playedAnim = id->PlayAnimation(*(AnimLib__Id *)(&IStack_54), 0, -1.0f);
		(pCVar5->m_fullBodyAnim).operator=(playedAnim);
	}
	((AnimLib__Id *)(&IStack_54))->~AnimLib__Id();
	bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
	eVar4 = eAnimType_Undef;
	if (bVar2) {
		pCVar5 = this->m_data;
	}
	else {
		pCVar5 = this->m_data;
		eVar4 = eAnimType_Walk;
	}
	pCVar5->m_fullBodyAnimType = eVar4;
	HStack_50.m_piClipIndex = runClip.m_piClipIndex;
	((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::AddClip(runClip);
	((HAnimClip *)(&HStack_50))->~HAnimClip();
	HStack_4c = clip;
	((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::AddClip(clip);
	((HAnimClip *)(&HStack_4c))->~HAnimClip();
	aHStack_48[0] = clip_00;
	((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::AddClip(clip_00);
	((HAnimClip *)(aHStack_48))->~HAnimClip();
	((HAnimClip *)(&runClip__s8))->~HAnimClip();
	((HAnimClip *)(&runClip__s4))->~HAnimClip();
	((HAnimClip *)(&runClip))->~HAnimClip();
	return;
