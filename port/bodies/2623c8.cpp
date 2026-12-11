	HAnimControl *pHVar1;
	bool bVar2;
	eAnimType eVar3;
	uint32 hash;
	CharacterData *pCVar5;
	float r;
	HAnimInstance aHStack_50 [2];
	AnimLib__Id IStack_40;
	AnimLib__Id IStack_3c;
	AnimLib__Id IStack_38;
	AnimLib__Id IStack_34;

	r = ((CCharacterManager *)(_7hamster_g_aSingletons[0x71]))->CCharacterManager::GetRandomFloat01();
	pCVar5 = this->m_data;
	if (pCVar5->m_requestedGetOutOfTheWayLeft == false) {
		if (r < 0.5f) {
			hash = GetBestHashCode(pCVar5->m_characterAnimationType,pCVar5->m_skinGenericAnimType,
															pCVar5->m_animDriveType,pCVar5->m_weaponAnimType,
															pCVar5->m_animPositionType,eAnimType_OutOfTheWayRight,false);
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
			new ((void *)(&IStack_38)) AnimLib__Id(hash);
			{
				HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(&IStack_38), 0, -1.0f);
				(pCVar5->m_fullBodyAnim).operator=(playedAnim);
			}
			((AnimLib__Id *)(&IStack_38))->~AnimLib__Id();
			bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
			eVar3 = eAnimType_Undef;
			if (bVar2) {
				pCVar5 = this->m_data;
			}
			else {
				pCVar5 = this->m_data;
				eVar3 = eAnimType_OutOfTheWayRight;
			}
		}
		else {
			hash = GetBestHashCode(pCVar5->m_characterAnimationType,pCVar5->m_skinGenericAnimType,
															pCVar5->m_animDriveType,pCVar5->m_weaponAnimType,
															pCVar5->m_animPositionType,eAnimType_OutOfTheWayRight2,false);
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
			new ((void *)(&IStack_34)) AnimLib__Id(hash);
			{
				HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(&IStack_34), 0, -1.0f);
				(pCVar5->m_fullBodyAnim).operator=(playedAnim);
			}
			((AnimLib__Id *)(&IStack_34))->~AnimLib__Id();
			bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
			eVar3 = eAnimType_Undef;
			if (bVar2) {
				pCVar5 = this->m_data;
			}
			else {
				pCVar5 = this->m_data;
				eVar3 = eAnimType_OutOfTheWayRight2;
			}
		}
	}
	else if (r < 0.5f) {
		hash = GetBestHashCode(pCVar5->m_characterAnimationType,pCVar5->m_skinGenericAnimType,
														pCVar5->m_animDriveType,pCVar5->m_weaponAnimType,
														pCVar5->m_animPositionType,eAnimType_OutOfTheWayLeft,false);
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
		new ((void *)(&IStack_40)) AnimLib__Id(hash);
		{
			HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(&IStack_40), 0, -1.0f);
			(pCVar5->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(&IStack_40))->~AnimLib__Id();
		bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		eVar3 = eAnimType_Undef;
		if (bVar2) {
			pCVar5 = this->m_data;
		}
		else {
			pCVar5 = this->m_data;
			eVar3 = eAnimType_OutOfTheWayLeft;
		}
	}
	else {
		hash = GetBestHashCode(pCVar5->m_characterAnimationType,pCVar5->m_skinGenericAnimType,
														pCVar5->m_animDriveType,pCVar5->m_weaponAnimType,
														pCVar5->m_animPositionType,eAnimType_OutOfTheWayLeft2,false);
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
		new ((void *)(&IStack_3c)) AnimLib__Id(hash);
		{
			HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(&IStack_3c), 0, -1.0f);
			(pCVar5->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(&IStack_3c))->~AnimLib__Id();
		bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		eVar3 = eAnimType_Undef;
		if (bVar2) {
			pCVar5 = this->m_data;
		}
		else {
			pCVar5 = this->m_data;
			eVar3 = eAnimType_OutOfTheWayLeft2;
		}
	}
	pCVar5->m_fullBodyAnimType = eVar3;
	this->SetVelocityFromAnim(true, true);
	this->SetRotationFromAnim();
	this->m_fullBodyMode = eOnFootFullBodyMode_GetOutWayMode;
	return;
