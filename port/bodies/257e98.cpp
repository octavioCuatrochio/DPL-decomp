	IWeapon *pIVar1;
	HAnimControl *id;
	bool bVar3;
	WeaponData *pWVar4;
	CharacterData *pCVar5;
	uint32 hash_code;
	eAnimType eVar6;
	HAnimInstance aHStack_50 [2];
	AnimLib__Id aIStack_40 [4];

	(this->m_copyOfRequestedDrawWeapon).m_pPointer = (this->m_data->m_requestedDrawWeapon).m_pPointer;
	pIVar1 = (this->m_data->m_requestedDrawWeapon).m_pPointer;
	pWVar4 = (pIVar1)->GetWeaponData();
	this->m_data->m_weaponAnimType = pWVar4->m_eWeaponAnimType;
	if (this->m_data->m_weaponAnimType == eWeaponAnimType_None) {
		Pint("ERROR SetDrawWeaponMode weapon type none");
		pCVar5 = this->m_data;
	}
	else {
		pCVar5 = this->m_data;
	}
	hash_code = GetBestHashCode(pCVar5->m_characterAnimationType,pCVar5->m_skinGenericAnimType,
															pCVar5->m_animDriveType,pCVar5->m_weaponAnimType,
															pCVar5->m_animPositionType,eAnimType_ChangeOfStanceDrawGun,false);
	bVar3 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	if (bVar3) {
		((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
		this->m_data->m_fullBodyAnimType = eAnimType_None;
		pCVar5 = this->m_data;
	}
	else {
		pCVar5 = this->m_data;
	}
	id = (pCVar5->m_piAnimControl).m_pPointer;
	new ((void *)(aIStack_40)) AnimLib__Id(hash_code);
	{
		HAnimInstance playedAnim = id->PlayAnimation(*(AnimLib__Id *)(aIStack_40), 0, -1.0f);
		(pCVar5->m_fullBodyAnim).operator=(playedAnim);
	}
	((AnimLib__Id *)(aIStack_40))->~AnimLib__Id();
	bVar3 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
	eVar6 = eAnimType_Undef;
	if (bVar3) {
		pCVar5 = this->m_data;
	}
	else {
		pCVar5 = this->m_data;
		eVar6 = eAnimType_ChangeOfStanceDrawGun;
	}
	pCVar5->m_fullBodyAnimType = eVar6;
	this->SetVelocityFromAnim(true, true);
	this->m_fullBodyMode = eOnFootFullBodyMode_DrawWeaponMode;
	return;
