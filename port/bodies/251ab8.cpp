	HAnimControl *id;
	void *this_00;
	bool bVar1;
	uint32 hash_code;
	CharacterData *pCVar2;
	float fVar3;
	HAnimClip clip;
	uint8_t auStack_70 [16];
	AnimLib__Id IStack_60;
	HAnimClip HStack_5c;
	AnimLib__Id aIStack_58 [2];

	fVar3 = -1.0f;
	if (!useBlendInTime) {
		fVar3 = 0.0f;
	}
	pCVar2 = this->m_data;
	hash_code = GetBestHashCode(pCVar2->m_characterAnimationType,pCVar2->m_skinGenericAnimType,
															pCVar2->m_animDriveType,pCVar2->m_weaponAnimType,
															eCharPositionType_GenericPosition,anim,true);
	bVar1 = (&this->m_data->m_overlayAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	if (bVar1) {
		((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_overlayAnim);
	}
	this_00 = _7hamster_g_aSingletons[0x1a];
	if (terminal) {
		new ((void *)(&IStack_60)) AnimLib__Id(hash_code);
		clip = ((HAnimSystem *)(this_00))->HAnimSystem::GetClip(IStack_60);
		((AnimLib__Id *)(&IStack_60))->~AnimLib__Id();
		fVar3 = ((HAnimClip *)(&clip))->HAnimClip::GetDuration();
		HStack_5c.m_piClipIndex = clip.m_piClipIndex;
		((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::PlayTerminalAnimation(clip, 1, 1.0f, 0.0f);
		((HAnimClip *)(&HStack_5c))->~HAnimClip();
		(&this->m_data->m_overlayAnim)->__as__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		((HAnimClip *)(&clip))->~HAnimClip();
		pCVar2 = this->m_data;
	}
	else {
		pCVar2 = this->m_data;
		id = (pCVar2->m_piAnimControl).m_pPointer;
		new ((void *)(aIStack_58)) AnimLib__Id(hash_code);
		{
			HAnimInstance playedAnim = id->PlayAnimation(*(AnimLib__Id *)(aIStack_58), 1, fVar3);
			(pCVar2->m_overlayAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(aIStack_58))->~AnimLib__Id();
		clip = ((HAnimInstance *)(&this->m_data->m_overlayAnim))->HAnimInstance::GetClip(0);
		fVar3 = ((HAnimClip *)(&clip))->HAnimClip::GetDuration();
		((HAnimClip *)(&clip))->~HAnimClip();
		pCVar2 = this->m_data;
	}
	pCVar2->m_overlayAnimType = anim;
	return fVar3;
