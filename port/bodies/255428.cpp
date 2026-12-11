	HAnimControl *pHVar1;
	void *this_00;
	bool bVar2;
	uint32 uVar3;
	eAnimType eVar4;
	CharacterData *pCVar5;
	MAreal newAlpha;
	HAnimInstance aHStack_70 [2];
	HAnimClip additionalClip;
	AnimLib__Id IStack_5c;
	AnimLib__Id IStack_58;
	AnimLib__Id IStack_54;
	AnimLib__Id IStack_50;
	AnimLib__Id IStack_4c;
	HAnimClip aHStack_48 [2];

	newAlpha = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::GetClipTime(0);
	uVar3 = 0;
	if (sector == 1) {
		pCVar5 = this->m_data;
		uVar3 = GetBestHashCode(pCVar5->m_characterAnimationType,pCVar5->m_skinGenericAnimType,
														pCVar5->m_animDriveType,pCVar5->m_weaponAnimType,
														pCVar5->m_animPositionType,eAnimType_AimTwoStart,false);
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
		new ((void *)(&IStack_58)) AnimLib__Id(uVar3);
		{
			HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(&IStack_58), 0, -1.0f);
			(pCVar5->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(&IStack_58))->~AnimLib__Id();
		bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		eVar4 = eAnimType_Undef;
		if (bVar2) {
			pCVar5 = this->m_data;
		}
		else {
			pCVar5 = this->m_data;
			eVar4 = eAnimType_AimTwoStart;
		}
		pCVar5->m_fullBodyAnimType = eVar4;
		pCVar5 = this->m_data;
		eVar4 = eAnimType_AimTwoEnd;
	}
	else if (sector < 2) {
		if (sector != 0) goto LAB_00255880;
		pCVar5 = this->m_data;
		uVar3 = GetBestHashCode(pCVar5->m_characterAnimationType,pCVar5->m_skinGenericAnimType,
														pCVar5->m_animDriveType,pCVar5->m_weaponAnimType,
														pCVar5->m_animPositionType,eAnimType_AimOneStart,false);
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
		new ((void *)(&IStack_5c)) AnimLib__Id(uVar3);
		{
			HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(&IStack_5c), 0, -1.0f);
			(pCVar5->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(&IStack_5c))->~AnimLib__Id();
		bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		eVar4 = eAnimType_Undef;
		if (bVar2) {
			pCVar5 = this->m_data;
		}
		else {
			pCVar5 = this->m_data;
			eVar4 = eAnimType_AimOneStart;
		}
		pCVar5->m_fullBodyAnimType = eVar4;
		pCVar5 = this->m_data;
		eVar4 = eAnimType_AimOneEnd;
	}
	else if (sector == 2) {
		pCVar5 = this->m_data;
		uVar3 = GetBestHashCode(pCVar5->m_characterAnimationType,pCVar5->m_skinGenericAnimType,
														pCVar5->m_animDriveType,pCVar5->m_weaponAnimType,
														pCVar5->m_animPositionType,eAnimType_AimThreeStart,false);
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
		new ((void *)(&IStack_54)) AnimLib__Id(uVar3);
		{
			HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(&IStack_54), 0, -1.0f);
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
			eVar4 = eAnimType_AimThreeStart;
		}
		pCVar5->m_fullBodyAnimType = eVar4;
		pCVar5 = this->m_data;
		eVar4 = eAnimType_AimThreeEnd;
	}
	else {
		if (sector != 3) goto LAB_00255880;
		pCVar5 = this->m_data;
		uVar3 = GetBestHashCode(pCVar5->m_characterAnimationType,pCVar5->m_skinGenericAnimType,
														pCVar5->m_animDriveType,pCVar5->m_weaponAnimType,
														pCVar5->m_animPositionType,eAnimType_AimFourStart,false);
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
		new ((void *)(&IStack_50)) AnimLib__Id(uVar3);
		{
			HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(&IStack_50), 0, -1.0f);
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
			eVar4 = eAnimType_AimFourStart;
		}
		pCVar5->m_fullBodyAnimType = eVar4;
		pCVar5 = this->m_data;
		eVar4 = eAnimType_AimFourEnd;
	}
	uVar3 = GetBestHashCode(pCVar5->m_characterAnimationType,pCVar5->m_skinGenericAnimType,
													pCVar5->m_animDriveType,pCVar5->m_weaponAnimType,
													eCharPositionType_GenericPosition,eVar4,false);
	LAB_00255880:
	this_00 = _7hamster_g_aSingletons[0x1a];
	new ((void *)(&IStack_4c)) AnimLib__Id(uVar3);
	additionalClip = ((HAnimSystem *)(this_00))->HAnimSystem::GetClip(IStack_4c);
	((AnimLib__Id *)(&IStack_4c))->~AnimLib__Id();
	aHStack_48[0].m_piClipIndex = additionalClip.m_piClipIndex;
	((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::AddClip(additionalClip);
	((HAnimClip *)(aHStack_48))->~HAnimClip();
	((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::SetClipTime(newAlpha);
	((HAnimClip *)(&additionalClip))->~HAnimClip();
	return;
