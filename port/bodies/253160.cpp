	HAnimControl *id;
	void *this_00;
	bool bVar1;
	uint32 uVar2;
	eAnimType anim;
	CharacterData *pCVar4;
	HAnimClip aHStack_70 [4];
	HAnimClip clip;
	uint8_t auStack_50 [16];
	AnimLib__Id IStack_40;
	HAnimClip HStack_3c;
	AnimLib__Id aIStack_38 [2];

	bVar1 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsFinished();
	if (bVar1) {
		uVar2 = GetSpecificHashCode(this->m_data->m_skinGenericAnimType,eAnimType_DieSpecificEnd);
		this_00 = _7hamster_g_aSingletons[0x1a];
		if (uVar2 == 0) {
			pCVar4 = this->m_data;
			anim = DeathEndAnims[pCVar4->m_deathAnim + -1];
			uVar2 = GetBestHashCode(pCVar4->m_characterAnimationType,pCVar4->m_skinGenericAnimType,
															pCVar4->m_animDriveType,pCVar4->m_weaponAnimType,
															pCVar4->m_animPositionType,anim,false);
			bVar1 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
			if (bVar1) {
				((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
				this->m_data->m_fullBodyAnimType = eAnimType_None;
				pCVar4 = this->m_data;
			}
			else {
				pCVar4 = this->m_data;
			}
			id = (pCVar4->m_piAnimControl).m_pPointer;
			new ((void *)(aIStack_38)) AnimLib__Id(uVar2);
			{
				HAnimInstance playedAnim = id->PlayAnimation(*(AnimLib__Id *)(aIStack_38), 0, -1.0f);
				(pCVar4->m_fullBodyAnim).operator=(playedAnim);
			}
			((AnimLib__Id *)(aIStack_38))->~AnimLib__Id();
			bVar1 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
			if (bVar1) {
				this->m_data->m_fullBodyAnimType = eAnimType_Undef;
			}
			else {
				this->m_data->m_fullBodyAnimType = anim;
			}
		}
		else {
			new ((void *)(&IStack_40)) AnimLib__Id(uVar2);
			aHStack_70[0] = ((HAnimSystem *)(this_00))->HAnimSystem::GetClip(IStack_40);
			((AnimLib__Id *)(&IStack_40))->~AnimLib__Id();
			clip.m_piClipIndex = aHStack_70[0].m_piClipIndex;
			bVar1 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
			if (bVar1) {
				((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
				this->m_data->m_fullBodyAnimType = eAnimType_None;
				pCVar4 = this->m_data;
			}
			else {
				pCVar4 = this->m_data;
			}
			HStack_3c.m_piClipIndex = clip.m_piClipIndex;
			{
				HAnimInstance playedAnim = (pCVar4->m_piAnimControl).m_pPointer->PlayAnimation(*(AnimLib__Id *)(clip.m_piClipIndex), None, -1.0f);
				(pCVar4->m_fullBodyAnim).operator=(playedAnim);
			}
			((HAnimClip *)(&HStack_3c))->~HAnimClip();
			bVar1 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
			anim = eAnimType_Undef;
			if (bVar1) {
				pCVar4 = this->m_data;
			}
			else {
				pCVar4 = this->m_data;
				anim = eAnimType_DieSpecificEnd;
			}
			pCVar4->m_fullBodyAnimType = anim;
			((HAnimClip *)(&clip))->~HAnimClip();
			((HAnimClip *)(aHStack_70))->~HAnimClip();
		}
		this->SetVelocityFromAnim(true, true);
		this->m_fullBodyMode = eOnFootFullBodyMode_DeadEndMode;
	}
	return;
