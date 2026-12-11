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
	float fVar12;
	MAm4 m4TurnMatrix;
	MAm4 MStack_90;
	AnimLib__Id aIStack_50 [4];

	fVar6 = 0.0f;
	fVar7 = 0.0f;
	fVar8 = 0.0f;
	fVar9 = 0.0f;
	bVar1 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsFinished();
	if (!bVar1) {
		((MAm4 *)(&m4TurnMatrix))->MAm4::setYRotation(this->m_data->m_animLinearRotationY * 0.033333335f);
		pCVar3 = this->m_data;
		MStack_90 = pCVar3->m_m4Matrix * m4TurnMatrix;
		(pCVar3->m_m4Matrix) = MStack_90;
	}
	this->ApplyFrictionAndGravityToVel(1.0f);
	fVar4 = this->m_groundHeight;
	fVar5 = AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1];
	if (-3.40282347e+38f < fVar4) {
		if (fVar5 <= fVar4) {
			AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1] = fVar4;
			AP_F4((this->m_data->m_additionalVelocity).m_Vector)[1] = 0.0f;
		}
		else {
			this->m_flying = true;
		}
	}
	bVar1 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsFinished();
	if (bVar1) {
		fVar4 = this->m_groundHeight;
	}
	else {
		pCVar3 = this->m_data;
		fVar4 = AP_F4((pCVar3->m_additionalVelocity).m_Vector)[0];
		fVar10 = AP_F4((pCVar3->m_additionalVelocity).m_Vector)[1];
		fVar11 = AP_F4((pCVar3->m_additionalVelocity).m_Vector)[2];
		fVar12 = AP_F4((pCVar3->m_additionalVelocity).m_Vector)[3];
		if (0.001f < fVar4 * fVar4 + fVar10 * fVar10 + fVar11 * fVar11 + fVar12 * fVar12) {
			return;
		}
		fVar4 = this->m_groundHeight;
	}
	if (fVar5 <= fVar4 + 0.51f) {
		AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1] = fVar4;
		pCVar3 = this->m_data;
		hash_code = GetBestHashCode(pCVar3->m_characterAnimationType,pCVar3->m_skinGenericAnimType,
																pCVar3->m_animDriveType,pCVar3->m_weaponAnimType,
																pCVar3->m_animPositionType,eAnimType_HitByCarEnd,false);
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
		new ((void *)(aIStack_50)) AnimLib__Id(hash_code);
		{
			HAnimInstance playedAnim = id->PlayAnimation(*(AnimLib__Id *)(aIStack_50), 0, -1.0f);
			(pCVar3->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(aIStack_50))->~AnimLib__Id();
		bVar1 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		eVar2 = eAnimType_Undef;
		if (bVar1) {
			pCVar3 = this->m_data;
		}
		else {
			pCVar3 = this->m_data;
			eVar2 = eAnimType_HitByCarEnd;
		}
		pCVar3->m_fullBodyAnimType = eVar2;
		this->SetVelocityFromAnim(true, true);
		this->SetRotationFromAnim();
		this->SetDeadOverlayMode();
		(this->m_data->m_animState).m_state = eAState_Dead;
		(this->m_data->m_animState).m_condition = eACond_Frozen;
		pCVar3 = this->m_data;
		AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[0] = fVar6 - fVar6;
		AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[1] = fVar7 - fVar7;
		AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[2] = fVar8 - fVar8;
		AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[3] = fVar9 - fVar9;
		this->m_fullBodyMode = eOnFootFullBodyMode_DeadFinnishedMode;
	}
	return;
