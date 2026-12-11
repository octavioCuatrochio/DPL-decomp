	HAnimControl *id;
	eWeaponAnimType eVar1;
	bool bVar2;
	uint32 hash_code;
	eAnimType eVar3;
	CharacterData *pCVar4;
	HAnimInstance aHStack_50 [2];
	AnimLib__Id aIStack_40 [4];

	pCVar4 = this->m_data;
	hash_code = GetBestHashCode(pCVar4->m_characterAnimationType,pCVar4->m_skinGenericAnimType,
															pCVar4->m_animDriveType,pCVar4->m_weaponAnimType,
															pCVar4->m_animPositionType,eAnimType_GunOutBreathing,false);
	bVar2 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	if (bVar2) {
		((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
		this->m_data->m_fullBodyAnimType = eAnimType_None;
		pCVar4 = this->m_data;
	}
	else {
		pCVar4 = this->m_data;
	}
	id = (pCVar4->m_piAnimControl).m_pPointer;
	new ((void *)(aIStack_40)) AnimLib__Id(hash_code);
	{
		HAnimInstance playedAnim = id->PlayAnimation(*(AnimLib__Id *)(aIStack_40), 0, -1.0f);
		(pCVar4->m_fullBodyAnim).operator=(playedAnim);
	}
	((AnimLib__Id *)(aIStack_40))->~AnimLib__Id();
	bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
	eVar3 = eAnimType_Undef;
	if (bVar2) {
		pCVar4 = this->m_data;
	}
	else {
		pCVar4 = this->m_data;
		eVar3 = eAnimType_GunOutBreathing;
	}
	pCVar4->m_fullBodyAnimType = eVar3;
	this->m_overlayRequests = eOnFootOverlayRequests_StationaryVerticalAim;
	eVar1 = this->m_data->m_weaponAnimType;
	this->m_fullBodyMode = eOnFootFullBodyMode_StrafeStandMode;
	this->m_idleWeaponAnimType = eVar1;
	return;
