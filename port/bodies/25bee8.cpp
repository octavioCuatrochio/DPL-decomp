	HAnimControl *id;
	bool bVar1;
	uint32 hash_code;
	eAnimType eVar2;
	CharacterData *pCVar3;
	float fVar4;
	float fVar5;
	float fVar6;
	float fVar7;
	float fVar8;
	float fVar9;
	float fVar10;
	float fVar11;
	HAnimInstance aHStack_50 [2];
	AnimLib__Id aIStack_40 [4];

	fVar4 = 0.0f;
	fVar5 = 0.0f;
	fVar6 = 0.0f;
	fVar7 = 0.0f;
	bVar1 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsFinished();
	if (bVar1) {
		this->ApplyFrictionAndGravityToVel(1.0f);
		pCVar3 = this->m_data;
	}
	else {
		pCVar3 = this->m_data;
	}
	bVar1 = ((HAnimInstance *)(&pCVar3->m_fullBodyAnim))->HAnimInstance::IsFinished();
	if ((bVar1) &&
		(pCVar3 = this->m_data, fVar8 = AP_F4((pCVar3->m_additionalVelocity).m_Vector)[0],
		fVar9 = AP_F4((pCVar3->m_additionalVelocity).m_Vector)[1],
		fVar10 = AP_F4((pCVar3->m_additionalVelocity).m_Vector)[2],
		fVar11 = AP_F4((pCVar3->m_additionalVelocity).m_Vector)[3],
		fVar8 * fVar8 + fVar9 * fVar9 + fVar10 * fVar10 + fVar11 * fVar11 <= 0.001f)) {
		this->m_flying = false;
		AP_F4((pCVar3->m_additionalVelocity).m_Vector)[0] = fVar4 - fVar4;
		AP_F4((pCVar3->m_additionalVelocity).m_Vector)[1] = fVar5 - fVar5;
		AP_F4((pCVar3->m_additionalVelocity).m_Vector)[2] = fVar6 - fVar6;
		AP_F4((pCVar3->m_additionalVelocity).m_Vector)[3] = fVar7 - fVar7;
		pCVar3 = this->m_data;
		if (pCVar3->m_health == 0.0f) {
			this->SetDeadOverlayMode();
			(this->m_data->m_animState).m_state = eAState_Dead;
			(this->m_data->m_animState).m_condition = eACond_Frozen;
			pCVar3 = this->m_data;
			AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[0] = fVar4 - fVar4;
			AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[1] = fVar5 - fVar5;
			AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[2] = fVar6 - fVar6;
			AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[3] = fVar7 - fVar7;
			this->m_fullBodyMode = eOnFootFullBodyMode_DeadFinnishedMode;
		}
		else {
			hash_code = GetBestHashCode(pCVar3->m_characterAnimationType,pCVar3->m_skinGenericAnimType,
																	pCVar3->m_animDriveType,pCVar3->m_weaponAnimType,
																	pCVar3->m_animPositionType,eAnimType_GetUp,false);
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
				eVar2 = eAnimType_GetUp;
			}
			pCVar3->m_fullBodyAnimType = eVar2;
			this->SetVelocityFromAnim(true, true);
			this->SetRotationFromAnim();
			this->m_fullBodyMode = eOnFootFullBodyMode_BailWaitGetUpMode;
		}
	}
	return;
