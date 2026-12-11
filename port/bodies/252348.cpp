	HAnimControl *pHVar1;
	bool bVar2;
	uint32 hash;
	eAnimType eVar4;
	CharacterData *pCVar5;
	float fVar6;
	HAnimInstance aHStack_60 [2];
	AnimLib__Id IStack_50;
	AnimLib__Id aIStack_4c [3];

	this->ForceUpright();
	pCVar5 = this->m_data;
	if (((pCVar5->m_weaponAnimType == eWeaponAnimType_None) ||
			(pCVar5->m_overlayAnimType == eAnimType_HolsterGun)) ||
		(pCVar5->m_overlayAnimType == eAnimType_HolsterMinigun)) {
		fVar6 = 0.0f;
		pCVar5 = this->m_data;
		if (!bReset) {
			fVar6 = -1.0f;
		}
		hash = GetBestHashCode(pCVar5->m_characterAnimationType,pCVar5->m_skinGenericAnimType,
														pCVar5->m_animDriveType,pCVar5->m_weaponAnimType,
														pCVar5->m_animPositionType,eAnimType_Breathing,false);
		bVar2 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar2) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar5 = this->m_data;
		}
		else {
			pCVar5 = this->m_data;
		}
		pHVar1 = (pCVar5->m_piAnimControl).m_pPointer;
		new ((void *)(&IStack_50)) AnimLib__Id(hash);
		{
			HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(&IStack_50), 0, fVar6);
			(pCVar5->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(&IStack_50))->~AnimLib__Id();
		bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		eVar4 = eAnimType_Undef;
		if (bVar2) {
			pCVar5 = this->m_data;
		}
		else {
			pCVar5 = this->m_data;
			eVar4 = eAnimType_Breathing;
		}
	}
	else {
		fVar6 = 0.0f;
		if (!bReset) {
			fVar6 = -1.0f;
		}
		hash = GetBestHashCode(pCVar5->m_characterAnimationType,pCVar5->m_skinGenericAnimType,
														pCVar5->m_animDriveType,pCVar5->m_weaponAnimType,
														pCVar5->m_animPositionType,eAnimType_GunOutBreathing,false);
		bVar2 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar2) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar5 = this->m_data;
		}
		else {
			pCVar5 = this->m_data;
		}
		pHVar1 = (pCVar5->m_piAnimControl).m_pPointer;
		new ((void *)(aIStack_4c)) AnimLib__Id(hash);
		{
			HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(aIStack_4c), 0, fVar6);
			(pCVar5->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(aIStack_4c))->~AnimLib__Id();
		bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		eVar4 = eAnimType_Undef;
		if (bVar2) {
			pCVar5 = this->m_data;
		}
		else {
			pCVar5 = this->m_data;
			eVar4 = eAnimType_GunOutBreathing;
		}
	}
	pCVar5->m_fullBodyAnimType = eVar4;
	this->m_overlayRequests = eOnFootOverlayRequests_Idle;
	this->m_idleWeaponAnimType = this->m_data->m_weaponAnimType;
	fVar6 = ((CCharacterManager *)(_7hamster_g_aSingletons[0x71]))->CCharacterManager::GetRandomFloat01();
	this->m_timer0 = (int)(fVar6 * 150.0f) + 0x1c2;
	if (this->m_data->m_weaponAnimType != eWeaponAnimType_None) {
		this->m_timer0 = (int)(fVar6 * 150.0f) + 0x2ee;
	}
	this->m_fullBodyMode = eOnFootFullBodyMode_IdleMode;
	return;
