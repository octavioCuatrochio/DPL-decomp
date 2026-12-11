	HAnimControl *pHVar2;
	bool bVar3;
	uint32 hash;
	eAnimType eVar5;
	CharacterData *pCVar6;
	float fVar7;
	float fVar8;
	float fVar9;
	float fVar10;
	float fVar11;
	float fVar12;
	float fVar13;
	HAnimInstance aHStack_50 [2];
	AnimLib__Id IStack_40;
	AnimLib__Id aIStack_3c [3];

	fVar7 = 0.0f;
	fVar8 = 0.0f;
	fVar9 = 0.0f;
	fVar10 = 0.0f;
	pCVar6 = this->m_data;
	fVar11 = AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[1];
	fVar12 = AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[2];
	fVar13 = AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[3];
	AP_F4((pCVar6->m_additionalVelocity).m_Vector)[0] = AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[0] * 30.0f;
	AP_F4((pCVar6->m_additionalVelocity).m_Vector)[1] = fVar11 * 30.0f;
	AP_F4((pCVar6->m_additionalVelocity).m_Vector)[2] = fVar12 * 30.0f;
	AP_F4((pCVar6->m_additionalVelocity).m_Vector)[3] = fVar13 * 30.0f;
	bVar3 = (this->m_character)->IsDead();
	if (bVar3 == false) {
		if (landHigh) {
			pCVar6 = this->m_data;
			hash = GetBestHashCode(pCVar6->m_characterAnimationType,pCVar6->m_skinGenericAnimType,
															pCVar6->m_animDriveType,pCVar6->m_weaponAnimType,
															pCVar6->m_animPositionType,eAnimType_LandHigh,false);
			bVar3 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
			if (bVar3) {
				((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
				this->m_data->m_fullBodyAnimType = eAnimType_None;
				pCVar6 = this->m_data;
			}
			else {
				pCVar6 = this->m_data;
			}
			pHVar2 = (pCVar6->m_piAnimControl).m_pPointer;
			new ((void *)(&IStack_40)) AnimLib__Id(hash);
			{
				HAnimInstance playedAnim = pHVar2->PlayAnimation(*(AnimLib__Id *)(&IStack_40), 0, -1.0f);
				(pCVar6->m_fullBodyAnim).operator=(playedAnim);
			}
			((AnimLib__Id *)(&IStack_40))->~AnimLib__Id();
			bVar3 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
			eVar5 = eAnimType_Undef;
			if (bVar3) {
				pCVar6 = this->m_data;
			}
			else {
				pCVar6 = this->m_data;
				eVar5 = eAnimType_LandHigh;
			}
		}
		else {
			pCVar6 = this->m_data;
			hash = GetBestHashCode(pCVar6->m_characterAnimationType,pCVar6->m_skinGenericAnimType,
															pCVar6->m_animDriveType,pCVar6->m_weaponAnimType,
															pCVar6->m_animPositionType,eAnimType_LandLow,false);
			bVar3 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
			if (bVar3) {
				((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
				this->m_data->m_fullBodyAnimType = eAnimType_None;
				pCVar6 = this->m_data;
			}
			else {
				pCVar6 = this->m_data;
			}
			pHVar2 = (pCVar6->m_piAnimControl).m_pPointer;
			new ((void *)(aIStack_3c)) AnimLib__Id(hash);
			{
				HAnimInstance playedAnim = pHVar2->PlayAnimation(*(AnimLib__Id *)(aIStack_3c), 0, -1.0f);
				(pCVar6->m_fullBodyAnim).operator=(playedAnim);
			}
			((AnimLib__Id *)(aIStack_3c))->~AnimLib__Id();
			bVar3 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
			eVar5 = eAnimType_Undef;
			if (bVar3) {
				pCVar6 = this->m_data;
			}
			else {
				pCVar6 = this->m_data;
				eVar5 = eAnimType_LandLow;
			}
		}
		pCVar6->m_fullBodyAnimType = eVar5;
		pCVar6 = this->m_data;
	}
	else {
		pCVar6 = this->m_data;
	}
	((HAnimInstance *)(&pCVar6->m_fullBodyAnim))->HAnimInstance::DisableTimerUpdates();
	this->m_flying = true;
	if (novelocity) {
		pCVar6 = this->m_data;
		AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[0] = fVar7 - fVar7;
		AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[1] = fVar8 - fVar8;
		AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[2] = fVar9 - fVar9;
		AP_F4((pCVar6->m_animLinearVelocity).m_Vector)[3] = fVar10 - fVar10;
	}
	this->SetIdleOverlayMode();
	this->m_fullBodyMode = eOnFootFullBodyMode_VerticalFallWaitLandMode;
	return;
