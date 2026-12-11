	HAnimControl *id;
	bool bVar1;
	int hash;
	uint32 hash_code;
	eAnimType eVar3;
	CharacterData *pCVar4;
	float fVar5;
	float fVar6;
	float fVar7;
	float fVar8;
	HAnimInstance aHStack_50 [2];
	AnimLib__Id aIStack_40 [4];

	fVar5 = 0.0f;
	fVar6 = 0.0f;
	fVar7 = 0.0f;
	fVar8 = 0.0f;
	pCVar4 = this->m_data;
	if (pCVar4->m_eRoleInLife == eCharacterRole_Player) {
		g_PlayerMeleedTimer = 0;
		hash = this->m_timer0;
	}
	else {
		hash = this->m_timer0;
	}
	this->m_timer0 = hash + -1;
	if (hash + -1 == 0) {
		if (pCVar4->m_eRoleInLife == eCharacterRole_Player) {
			this->SetIdleMode(false);
		}
		else if (pCVar4->m_health == 0.0f) {
			this->SetDeadOverlayMode();
			(this->m_data->m_animState).m_state = eAState_Dead;
			(this->m_data->m_animState).m_condition = eACond_Frozen;
			pCVar4 = this->m_data;
			AP_F4((pCVar4->m_animLinearVelocity).m_Vector)[0] = fVar5 - fVar5;
			AP_F4((pCVar4->m_animLinearVelocity).m_Vector)[1] = fVar6 - fVar6;
			AP_F4((pCVar4->m_animLinearVelocity).m_Vector)[2] = fVar7 - fVar7;
			AP_F4((pCVar4->m_animLinearVelocity).m_Vector)[3] = fVar8 - fVar8;
			this->m_fullBodyMode = eOnFootFullBodyMode_DeadFinnishedMode;
		}
		else {
			hash_code = GetBestHashCode(pCVar4->m_characterAnimationType,pCVar4->m_skinGenericAnimType,
																	pCVar4->m_animDriveType,pCVar4->m_weaponAnimType,
																	pCVar4->m_animPositionType,eAnimType_GetUpBack,false);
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
			new ((void *)(aIStack_40)) AnimLib__Id(hash_code);
			{
				HAnimInstance playedAnim = id->PlayAnimation(*(AnimLib__Id *)(aIStack_40), 0, -1.0f);
				(pCVar4->m_fullBodyAnim).operator=(playedAnim);
			}
			((AnimLib__Id *)(aIStack_40))->~AnimLib__Id();
			bVar1 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
			eVar3 = eAnimType_Undef;
			if (bVar1) {
				pCVar4 = this->m_data;
			}
			else {
				pCVar4 = this->m_data;
				eVar3 = eAnimType_GetUpBack;
			}
			pCVar4->m_fullBodyAnimType = eVar3;
			this->m_fullBodyMode = eOnFootFullBodyMode_ReceiveMeleeGetUpMode;
		}
	}
	return;
