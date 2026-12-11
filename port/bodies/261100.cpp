	HAnimControl *id;
	void *this_00;
	unsigned __int128 auVar2;
	bool bVar3;
	uint32 hash_code;
	eAnimType eVar4;
	MAv4 MVar5;
	CharacterData *pCVar6;
	MAm4 m4TurnMatrix;
	MAm4 MStack_80;
	AnimLib__Id aIStack_40 [4];

	auVar2 = (unsigned __int128)0x0;
	this->ApplyFrictionAndGravityToVel(0.5f);
	bVar3 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsFinished();
	this_00 = _7hamster_g_aSingletons[0x60];
	if (bVar3) {
		if (this->m_flying == false) {
			MVar5 = (this->m_character)->GetPosition();
			((CCharacterSoundManager *)(this_00))->CCharacterSoundManager::Fell(MVar5);
			pCVar6 = this->m_data;
			hash_code = GetBestHashCode(pCVar6->m_characterAnimationType,pCVar6->m_skinGenericAnimType,
																	pCVar6->m_animDriveType,pCVar6->m_weaponAnimType,
																	pCVar6->m_animPositionType,eAnimType_HitByCarEnd,false);
			bVar3 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
			if (bVar3) {
				((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
				this->m_data->m_fullBodyAnimType = eAnimType_None;
				pCVar6 = this->m_data;
			}
			else {
				pCVar6 = this->m_data;
			}
			id = (pCVar6->m_piAnimControl).m_pPointer;
			new ((void *)(aIStack_40)) AnimLib__Id(hash_code);
			{
				HAnimInstance playedAnim = id->PlayAnimation(*(AnimLib__Id *)(aIStack_40), 0, -1.0f);
				(pCVar6->m_fullBodyAnim).operator=(playedAnim);
			}
			((AnimLib__Id *)(aIStack_40))->~AnimLib__Id();
			bVar3 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
			eVar4 = eAnimType_Undef;
			if (bVar3) {
				pCVar6 = this->m_data;
			}
			else {
				pCVar6 = this->m_data;
				eVar4 = eAnimType_HitByCarEnd;
			}
			pCVar6->m_fullBodyAnimType = eVar4;
			this->SetVelocityFromAnim(true, true);
			this->m_fullBodyMode = eOnFootFullBodyMode_HitByCar2Mode;
		}
	}
	else {
		((MAm4 *)(&m4TurnMatrix))->MAm4::setYRotation(this->m_data->m_animLinearRotationY * 0.033333335f);
		pCVar6 = this->m_data;
		MStack_80 = pCVar6->m_m4Matrix * m4TurnMatrix;
		(pCVar6->m_m4Matrix) = MStack_80;
	}
	return;
