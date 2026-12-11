	HAnimControl *pHVar1;
	bool bVar2;
	EWeapons EVar3;
	uint32 hash;
	eAnimType eVar5;
	CharacterData *pCVar6;
	HAnimInstance aHStack_50 [2];
	AnimLib__Id IStack_40;
	AnimLib__Id aIStack_3c [3];

	bVar2 = this->m_character->CCharacter::ValidWeapon();
	if (bVar2) {
		pCVar6 = this->m_data;
	}
	else {
		Pint("ERROR SetHolsterWeaponMode invalid weapon");
		if (this->m_data->m_fullBodyAnimType == eAnimType_GunOutBreathing) {
			Pint("ERROR was doing gun out breathing");
			pCVar6 = this->m_data;
		}
		else {
			pCVar6 = this->m_data;
		}
		Pint("ERROR m_fullBodyAnimType %d");  // Pint only vsprintf()s into a discarded buffer, varargs dropped
		pCVar6 = this->m_data;
	}
	EVar3 = ((CWeapon *)(&pCVar6->m_realWeapon))->CWeapon::GetWeaponType();
	pCVar6 = this->m_data;
	if (EVar3 == eWeapon00_MiniGun) {
		hash = GetBestHashCode(pCVar6->m_characterAnimationType,pCVar6->m_skinGenericAnimType,
														pCVar6->m_animDriveType,pCVar6->m_weaponAnimType,
														pCVar6->m_animPositionType,eAnimType_ChangeOfStanceHolsterMinigun,false)
		;
		bVar2 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar2) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar6 = this->m_data;
		}
		else {
			pCVar6 = this->m_data;
		}
		pHVar1 = (pCVar6->m_piAnimControl).m_pPointer;
		new ((void *)(&IStack_40)) AnimLib__Id(hash);
		{
			HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(&IStack_40), 0, -1.0f);
			(pCVar6->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(&IStack_40))->~AnimLib__Id();
		bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		eVar5 = eAnimType_Undef;
		if (bVar2) {
			pCVar6 = this->m_data;
		}
		else {
			pCVar6 = this->m_data;
			eVar5 = eAnimType_ChangeOfStanceHolsterMinigun;
		}
	}
	else {
		hash = GetBestHashCode(pCVar6->m_characterAnimationType,pCVar6->m_skinGenericAnimType,
														pCVar6->m_animDriveType,pCVar6->m_weaponAnimType,
														pCVar6->m_animPositionType,eAnimType_ChangeOfStanceHolsterGun,false);
		bVar2 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar2) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar6 = this->m_data;
		}
		else {
			pCVar6 = this->m_data;
		}
		pHVar1 = (pCVar6->m_piAnimControl).m_pPointer;
		new ((void *)(aIStack_3c)) AnimLib__Id(hash);
		{
			HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(aIStack_3c), 0, -1.0f);
			(pCVar6->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(aIStack_3c))->~AnimLib__Id();
		bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		eVar5 = eAnimType_Undef;
		if (bVar2) {
			pCVar6 = this->m_data;
		}
		else {
			pCVar6 = this->m_data;
			eVar5 = eAnimType_ChangeOfStanceHolsterGun;
		}
	}
	pCVar6->m_fullBodyAnimType = eVar5;
	this->SetVelocityFromAnim(true, true);
	this->m_fullBodyMode = eOnFootFullBodyMode_HolsterWeaponMode;
	return;
