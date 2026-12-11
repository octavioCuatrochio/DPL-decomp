	float CStack_74_f, CStack_78_f, uStack_80_x, uStack_80_y;
	HAnimControl *pHVar1;
	eWeaponAnimType weaponAnimType;
	bool bVar2;
	uint32 hash;
	eAnimType eVar4;
	eOnFootFullBodyMode eVar5;
	CharacterData *pCVar6;
	float fVar7;
	float fVar8;
	float fVar9;
	float fVar10;
	float fVar11;
	float fVar12;
	float fVar13;
	uint64_t uStack_80;
	CAutoPtr_SubAnimation_int_ CStack_78;
	CAutoPtr_SubAnimation_int_ CStack_74;
	AnimLib__Id IStack_70;
	AnimLib__Id IStack_6c;
	AnimLib__Id aIStack_68 [2];
	MAv4 flatZ;
	AnimLib__Id aIStack_50 [4];

	fVar13 = 1.0f;
	pCVar6 = this->m_data;
	if (pCVar6->m_crouchRequested == false) {
		hash = GetBestHashCode(pCVar6->m_characterAnimationType,pCVar6->m_skinGenericAnimType,
														pCVar6->m_animDriveType,pCVar6->m_weaponAnimType,
														pCVar6->m_animPositionType,eAnimType_Stand,false);
		bVar2 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar2) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar6 = this->m_data;
		}
		else {
			pCVar6 = this->m_data;
		}
		pHVar1 = (pCVar6->m_piAnimControl).m_pPointer;
		new ((void *)(&IStack_70)) AnimLib__Id(hash);
		{
			HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(&IStack_70), 0, -1.0f);
			(pCVar6->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(&IStack_70))->~AnimLib__Id();
		bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		if (bVar2) {
			eVar4 = eAnimType_Undef;
		}
		else {
			eVar4 = eAnimType_Stand;
		}
		this->m_data->m_fullBodyAnimType = eVar4;
		this->SetVelocityFromAnim(true, true);
		eVar5 = eOnFootFullBodyMode_CrouchStandMode;
		goto LAB_00253eac;
	}
	bVar2 = this->CheckToDoMeleeAttack();
	if ((bVar2) || (bVar2 = this->CheckMeleeRequested(true), bVar2)) {
		this->SetMeleeMode();
		return;
	}
	this->m_overlayRequests = eOnFootOverlayRequests_CrouchHold;
	this->CheckAimWeapon();
	pCVar6 = this->m_data;
	weaponAnimType = pCVar6->m_weaponAnimType;
	bVar2 = false;
	if (weaponAnimType != eWeaponAnimType_None) {
		bVar2 = pCVar6->m_fullBodyAnimType == eAnimType_Cower;
	}
	if (bVar2) {
		hash = GetBestHashCode(pCVar6->m_characterAnimationType,pCVar6->m_skinGenericAnimType,
														pCVar6->m_animDriveType,weaponAnimType,pCVar6->m_animPositionType,
														eAnimType_CrouchBreathing,false);
		bVar2 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar2) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar6 = this->m_data;
		}
		else {
			pCVar6 = this->m_data;
		}
		pHVar1 = (pCVar6->m_piAnimControl).m_pPointer;
		new ((void *)(&IStack_6c)) AnimLib__Id(hash);
		{
			HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(&IStack_6c), 0, -1.0f);
			(pCVar6->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(&IStack_6c))->~AnimLib__Id();
		bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		eVar4 = eAnimType_Undef;
		if (bVar2) {
			pCVar6 = this->m_data;
		}
		else {
			pCVar6 = this->m_data;
			eVar4 = eAnimType_CrouchBreathing;
		}
	LAB_00253c7c:
		pCVar6->m_fullBodyAnimType = eVar4;
		pCVar6 = this->m_data;
	}
	else if (pCVar6->m_crouchCowerRequested == false) {
		pCVar6 = this->m_data;
	}
	else if (weaponAnimType == eWeaponAnimType_None) {
		if (pCVar6->m_fullBodyAnimType == eAnimType_CrouchBreathing) {
			hash = GetBestHashCode(pCVar6->m_characterAnimationType,pCVar6->m_skinGenericAnimType,
															pCVar6->m_animDriveType,eWeaponAnimType_None,
															pCVar6->m_animPositionType,eAnimType_Cower,false);
			bVar2 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
			if (bVar2) {
				((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
				this->m_data->m_fullBodyAnimType = eAnimType_None;
				pCVar6 = this->m_data;
			}
			else {
				pCVar6 = this->m_data;
			}
			pHVar1 = (pCVar6->m_piAnimControl).m_pPointer;
			new ((void *)(aIStack_68)) AnimLib__Id(hash);
			{
				HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(aIStack_68), 0, -1.0f);
				(pCVar6->m_fullBodyAnim).operator=(playedAnim);
			}
			((AnimLib__Id *)(aIStack_68))->~AnimLib__Id();
			bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
			eVar4 = eAnimType_Undef;
			if (bVar2) {
				pCVar6 = this->m_data;
			}
			else {
				pCVar6 = this->m_data;
				eVar4 = eAnimType_Cower;
			}
			goto LAB_00253c7c;
		}
		pCVar6 = this->m_data;
	}
	else {
		pCVar6 = this->m_data;
	}
	fVar8 = 0.0f;
	if (pCVar6->m_useStrafing == false) {
		fVar8 = AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[0];
		fVar9 = AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[1];
		fVar10 = AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[2];
		fVar11 = AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[3];
	LAB_00253cf8:
		fVar8 = SQRT(fVar8 * fVar8 + fVar9 * fVar9 + fVar10 * fVar10 + fVar11 * fVar11);
	}
	else {
		if (pCVar6->m_weaponAnimType == eWeaponAnimType_None) {
			fVar8 = AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[0];
			fVar9 = AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[1];
			fVar10 = AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[2];
			fVar11 = AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[3];
			goto LAB_00253cf8;
		}
		this->FaceTarget();
		pCVar6 = this->m_data;
		fVar10 = AP_F4((pCVar6->m_m4Matrix).m_Matrix.col[2])[0];
		fVar11 = AP_F4((pCVar6->m_m4Matrix).m_Matrix.col[2])[1];
		fVar7 = AP_F4((pCVar6->m_m4Matrix).m_Matrix.col[2])[2];
		fVar12 = AP_F4((pCVar6->m_m4Matrix).m_Matrix.col[2])[3];
		fVar9 = AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[0] * fVar10 +
						AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[1] * fVar11 +
						AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[2] * fVar7 +
						AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[3] * fVar12;
		AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[0] = fVar10 * fVar9;
		AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[1] = fVar11 * fVar9;
		AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[2] = fVar7 * fVar9;
		AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[3] = fVar12 * fVar9;
		if (0.0f < fVar9) {
			pCVar6 = this->m_data;
			fVar8 = AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[0];
			fVar9 = AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[1];
			fVar10 = AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[2];
			fVar11 = AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[3];
			goto LAB_00253cf8;
		}
	}
	if (fVar8 <= 0.3f) {
		return;
	}
	pCVar6 = this->m_data;
	fVar9 = AP_F4((pCVar6->m_m4Matrix).m_Matrix.col[2])[0];
	fVar10 = AP_F4((pCVar6->m_m4Matrix).m_Matrix.col[2])[2];
	fVar11 = AP_F4((pCVar6->m_m4Matrix).m_Matrix.col[2])[3];
	fVar7 = 1.0f / fVar8;
	fVar13 = fVar13 / SQRT(fVar9 * fVar9 + 0.0f + fVar10 * fVar10 + fVar11 * fVar11);
	uStack_80_x = fVar9 * fVar13;
	uStack_80_y = fVar13 * 0.0f;
	CStack_78_f = fVar10 * fVar13;
	CStack_74_f = fVar11 * fVar13;
	AP_F4(flatZ.m_Vector)[0] = uStack_80_x;
	AP_F4(flatZ.m_Vector)[1] = uStack_80_y;
	AP_F4(flatZ.m_Vector)[2] = CStack_78_f;
	AP_F4(flatZ.m_Vector)[3] = CStack_74_f;
	if (-0.7f <= uStack_80_x * AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[0] * fVar7 +
							uStack_80_y * AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[1] * fVar7 +
							CStack_78_f * AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[2] * fVar7 +
							CStack_74_f * AP_F4((pCVar6->m_requestedWalkVelocity).m_Vector)[3] * fVar7) {
		if (fVar8 <= 0.3f) {
			return;
		}
		if (this->m_data->m_onMissionTruck == false) {
			this->SetupForWalk(this->m_walkSpeed);
			this->ConvertWalkSpeedToBlendsCoefsAndSetVel(1.0f);
			this->m_fullBodyMode = eOnFootFullBodyMode_CrouchWalkMode;
			return;
		}
		return;
	}
	hash = GetBestHashCode(pCVar6->m_characterAnimationType,pCVar6->m_skinGenericAnimType,
													pCVar6->m_animDriveType,pCVar6->m_weaponAnimType,
													pCVar6->m_animPositionType,eAnimType_CrouchTurn,false);
	bVar2 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	if (bVar2) {
		((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
		this->m_data->m_fullBodyAnimType = eAnimType_None;
		pCVar6 = this->m_data;
	}
	else {
		pCVar6 = this->m_data;
	}
	pHVar1 = (pCVar6->m_piAnimControl).m_pPointer;
	new ((void *)(aIStack_50)) AnimLib__Id(hash);
	{
		HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(aIStack_50), 0, -1.0f);
		(pCVar6->m_fullBodyAnim).operator=(playedAnim);
	}
	((AnimLib__Id *)(aIStack_50))->~AnimLib__Id();
	bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
	eVar4 = eAnimType_Undef;
	if (bVar2) {
		pCVar6 = this->m_data;
	}
	else {
		pCVar6 = this->m_data;
		eVar4 = eAnimType_CrouchTurn;
	}
	pCVar6->m_fullBodyAnimType = eVar4;
	this->SetRotationFromAnim();
	eVar5 = eOnFootFullBodyMode_CrouchTurnMode;
	LAB_00253eac:
	this->m_fullBodyMode = eVar5;
	this->m_overlayRequests = eOnFootOverlayRequests_Idle;
	return;
