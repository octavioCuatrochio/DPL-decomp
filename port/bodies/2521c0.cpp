	CharacterData *pCVar1;
	HAnimControl *id;
	void *this_00;
	bool bVar2;
	uint32 hash_code;
	float duration;
	HAnimClip clip;
	uint8_t auStack_70 [16];
	AnimLib__Id IStack_60;
	AnimLib__Id aIStack_5c [3];

	duration = 1.0f;
	pCVar1 = this->m_data;
	hash_code = GetBestHashCode(pCVar1->m_characterAnimationType,pCVar1->m_skinGenericAnimType,
															pCVar1->m_animDriveType,pCVar1->m_weaponAnimType,
															pCVar1->m_animPositionType,anim,true);
	bVar2 = (&this->m_data->m_turnAdditiveAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	if (bVar2) {
		((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_turnAdditiveAnim);
		this->m_data->m_turnAdditiveAnimType = eAnimType_None;
	}
	this_00 = _7hamster_g_aSingletons[0x1a];
	new ((void *)(&IStack_60)) AnimLib__Id(hash_code);
	clip = ((HAnimSystem *)(this_00))->HAnimSystem::GetClip(IStack_60);
	((AnimLib__Id *)(&IStack_60))->~AnimLib__Id();
	bVar2 = (&clip)->__ne__9HAnimClipPOQ29HAnimClip8NullType_i();
	if (bVar2) {
		duration = ((HAnimClip *)(&clip))->HAnimClip::GetDuration();
		pCVar1 = this->m_data;
		id = (pCVar1->m_piAnimControl).m_pPointer;
		new ((void *)(aIStack_5c)) AnimLib__Id(hash_code);
		{
			HAnimInstance playedAnim = id->PlayAnimation(*(AnimLib__Id *)(aIStack_5c), 3, -1.0f);
			(pCVar1->m_turnAdditiveAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(aIStack_5c))->~AnimLib__Id();
		this->m_data->m_turnAdditiveAnimType = anim;
	}
	((HAnimClip *)(&clip))->~HAnimClip();
	return duration;
