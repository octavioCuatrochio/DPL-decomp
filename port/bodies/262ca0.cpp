	HAnimControl *id;
	bool bVar1;
	uint32 hash_code;
	eAnimType eVar2;
	CharacterData *pCVar3;
	HAnimInstance aHStack_50 [2];
	AnimLib__Id aIStack_40 [4];

	if (this->m_overlayIsBusyTimer == 0) {
		this->m_data->m_animDriveType = Truck;
		this->m_data->m_animPositionType = eCharPositionType_BackLeft;
		pCVar3 = this->m_data;
		hash_code = GetBestHashCode(pCVar3->m_characterAnimationType,pCVar3->m_skinGenericAnimType,
																pCVar3->m_animDriveType,pCVar3->m_weaponAnimType,
																pCVar3->m_animPositionType,eAnimType_DisEmbark,false);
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
		new ((void *)(aIStack_40)) AnimLib__Id(hash_code);
		{
			HAnimInstance playedAnim = id->PlayAnimation(*(AnimLib__Id *)(aIStack_40), 0, -1.0f);
			(pCVar3->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(aIStack_40))->~AnimLib__Id();
		bVar1 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		eVar2 = eAnimType_Undef;
		if (bVar1) {
			pCVar3 = this->m_data;
		}
		else {
			pCVar3 = this->m_data;
			eVar2 = eAnimType_DisEmbark;
		}
		pCVar3->m_fullBodyAnimType = eVar2;
		this->SetVelocityFromAnim(true, true);
		this->m_data->m_animDriveType = None;
		this->m_data->m_animPositionType = eCharPositionType_GenericPosition;
		this->m_fullBodyMode = eOnFootFullBodyMode_ExitMissionTruck2Mode;
	}
	return;
