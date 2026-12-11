	HAnimControl *pHVar1;
	bool bVar2;
	CharacterData *pCVar3;
	eOnFootOverlayRequests eVar4;
	uint32 hash;
	eAnimType eVar6;
	float fVar7;
	float fVar8;
	float fVar9;
	float fVar10;
	float fVar11;
	float fVar12;
	float fVar13;
	float fVar14;
	MAv4ref normalisedDestinationVector;
	float fVar15;
	float fVar16;
	HAnimInstance aHStack_60 [2];
	AnimLib__Id IStack_50;
	AnimLib__Id aIStack_4c [3];

	fVar7 = 0.0f;
	fVar9 = 0.0f;
	fVar10 = 0.0f;
	fVar11 = 0.0f;
	bVar2 = this->CheckToDoMeleeAttack();
	if (bVar2) {
		pCVar3 = this->m_data;
	LAB_00253f74:
		AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[0] = fVar7 - fVar7;
		AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[1] = fVar9 - fVar9;
		AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[2] = fVar10 - fVar10;
		AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[3] = fVar11 - fVar11;
		this->SetMeleeMode();
		return;
	}
	bVar2 = this->CheckMeleeRequested(true);
	if (bVar2) {
		pCVar3 = this->m_data;
		goto LAB_00253f74;
	}
	if (this->m_overlayRequests == eOnFootOverlayRequests_Aim ||
			this->m_overlayRequests == eOnFootOverlayRequests_CockShotgunAfterShoot) {
		pCVar3 = this->m_data;
	}
	else {
		eVar4 = eOnFootOverlayRequests_CrouchHold;
		if (this->m_crouchBlend != 1.0f) {
			eVar4 = eOnFootOverlayRequests_WalkHold;
		}
		this->m_overlayRequests = eVar4;
		pCVar3 = this->m_data;
	}
	fVar8 = 0.0f;
	if (pCVar3->m_useStrafing == false) {
		pCVar3 = this->m_data;
	LAB_00254048:
		fVar8 = AP_F4((pCVar3->m_requestedWalkVelocity).m_Vector)[0];
		fVar12 = AP_F4((pCVar3->m_requestedWalkVelocity).m_Vector)[1];
		fVar13 = AP_F4((pCVar3->m_requestedWalkVelocity).m_Vector)[2];
		fVar14 = AP_F4((pCVar3->m_requestedWalkVelocity).m_Vector)[3];
		fVar8 = SQRT(fVar8 * fVar8 + fVar12 * fVar12 + fVar13 * fVar13 + fVar14 * fVar14);
	}
	else {
		if (pCVar3->m_weaponAnimType == eWeaponAnimType_None) {
			pCVar3 = this->m_data;
			goto LAB_00254048;
		}
		this->FaceTarget();
		pCVar3 = this->m_data;
		fVar13 = AP_F4((pCVar3->m_m4Matrix).m_Matrix.col[2])[0];
		fVar14 = AP_F4((pCVar3->m_m4Matrix).m_Matrix.col[2])[1];
		fVar15 = AP_F4((pCVar3->m_m4Matrix).m_Matrix.col[2])[2];
		fVar16 = AP_F4((pCVar3->m_m4Matrix).m_Matrix.col[2])[3];
		fVar12 = AP_F4((pCVar3->m_requestedWalkVelocity).m_Vector)[0] * fVar13 +
						AP_F4((pCVar3->m_requestedWalkVelocity).m_Vector)[1] * fVar14 +
						AP_F4((pCVar3->m_requestedWalkVelocity).m_Vector)[2] * fVar15 +
						AP_F4((pCVar3->m_requestedWalkVelocity).m_Vector)[3] * fVar16;
		AP_F4((pCVar3->m_requestedWalkVelocity).m_Vector)[0] = fVar13 * fVar12;
		AP_F4((pCVar3->m_requestedWalkVelocity).m_Vector)[1] = fVar14 * fVar12;
		AP_F4((pCVar3->m_requestedWalkVelocity).m_Vector)[2] = fVar15 * fVar12;
		AP_F4((pCVar3->m_requestedWalkVelocity).m_Vector)[3] = fVar16 * fVar12;
		if (0.0f < fVar12) {
			pCVar3 = this->m_data;
			goto LAB_00254048;
		}
	}
	pCVar3 = this->m_data;
	if (pCVar3->m_crouchRequested == false) {
		if (fVar8 < 0.3f) {
			AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[0] = fVar7 - fVar7;
			AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[1] = fVar9 - fVar9;
			AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[2] = fVar10 - fVar10;
			AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[3] = fVar11 - fVar11;
			this->SetIdleMode(false);
			return;
		}
		fVar7 = this->m_crouchBlend - 0.1f;
	}
	else {
		if (fVar8 < 0.3f) {
			AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[0] = fVar7 - fVar7;
			AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[1] = fVar9 - fVar9;
			AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[2] = fVar10 - fVar10;
			AP_F4((pCVar3->m_animLinearVelocity).m_Vector)[3] = fVar11 - fVar11;
			pCVar3 = this->m_data;
			if (pCVar3->m_crouchCowerRequested != false) {
				bVar2 = this->m_character->CCharacter::ValidWeapon();
				pCVar3 = this->m_data;
				if (!bVar2) {
					hash = GetBestHashCode(pCVar3->m_characterAnimationType,pCVar3->m_skinGenericAnimType,
																	pCVar3->m_animDriveType,pCVar3->m_weaponAnimType,
																	pCVar3->m_animPositionType,eAnimType_Cower,false);
					bVar2 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
					if (bVar2) {
						((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
						this->m_data->m_fullBodyAnimType = eAnimType_None;
						pCVar3 = this->m_data;
					}
					else {
						pCVar3 = this->m_data;
					}
					pHVar1 = (pCVar3->m_piAnimControl).m_pPointer;
					new ((void *)(&IStack_50)) AnimLib__Id(hash);
					{
						HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(&IStack_50), 0, -1.0f);
						(pCVar3->m_fullBodyAnim).operator=(playedAnim);
					}
					((AnimLib__Id *)(&IStack_50))->~AnimLib__Id();
					bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
					eVar6 = eAnimType_Undef;
					if (bVar2) {
						pCVar3 = this->m_data;
					}
					else {
						pCVar3 = this->m_data;
						eVar6 = eAnimType_Cower;
					}
					goto LAB_0025427c;
				}
			}
			hash = GetBestHashCode(pCVar3->m_characterAnimationType,pCVar3->m_skinGenericAnimType,
															pCVar3->m_animDriveType,pCVar3->m_weaponAnimType,
															pCVar3->m_animPositionType,eAnimType_CrouchBreathing,false);
			bVar2 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
			if (bVar2) {
				((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
				this->m_data->m_fullBodyAnimType = eAnimType_None;
				pCVar3 = this->m_data;
			}
			else {
				pCVar3 = this->m_data;
			}
			pHVar1 = (pCVar3->m_piAnimControl).m_pPointer;
			new ((void *)(aIStack_4c)) AnimLib__Id(hash);
			{
				HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(aIStack_4c), 0, -1.0f);
				(pCVar3->m_fullBodyAnim).operator=(playedAnim);
			}
			((AnimLib__Id *)(aIStack_4c))->~AnimLib__Id();
			bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
			eVar6 = eAnimType_Undef;
			if (bVar2) {
				pCVar3 = this->m_data;
			}
			else {
				pCVar3 = this->m_data;
				eVar6 = eAnimType_CrouchBreathing;
			}
	LAB_0025427c:
			pCVar3->m_fullBodyAnimType = eVar6;
			this->m_fullBodyMode = eOnFootFullBodyMode_CrouchBreathingMode;
			return;
		}
		fVar7 = this->m_crouchBlend + 0.1f;
	}
	this->m_crouchBlend = fVar7;
	if (this->m_crouchBlend <= 1.0f) {
		if (0.0f <= this->m_crouchBlend) {
			fVar7 = this->m_crouchBlend;
			goto LAB_00254338;
		}
		this->m_crouchBlend = 0.0f;
	}
	else {
		this->m_crouchBlend = 1.0f;
	}
	fVar7 = this->m_crouchBlend;
	LAB_00254338:
	if (fVar7 == 0.0f) {
		this->m_fullBodyMode = eOnFootFullBodyMode_WalkMode;
		this->m_overlayRequests = eOnFootOverlayRequests_WalkHold;
		return;
	}
	pCVar3 = this->m_data;
	fVar8 = 1.0f / fVar8;
	AP_F4(normalisedDestinationVector.m_Vector)[1] = AP_F4((pCVar3->m_requestedWalkVelocity).m_Vector)[1] * fVar8;
	AP_F4(normalisedDestinationVector.m_Vector)[0] = AP_F4((pCVar3->m_requestedWalkVelocity).m_Vector)[0] * fVar8;
	AP_F4(normalisedDestinationVector.m_Vector)[2] = AP_F4((pCVar3->m_requestedWalkVelocity).m_Vector)[2] * fVar8;
	AP_F4(normalisedDestinationVector.m_Vector)[3] = AP_F4((pCVar3->m_requestedWalkVelocity).m_Vector)[3] * fVar8;
	this->TurnTowardsVector(normalisedDestinationVector, 0.20400001f);
	this->ConvertWalkSpeedToBlendsCoefsAndSetVel(this->m_crouchBlend);
	this->CheckAimWeapon();
	return;
