	HAnimControl *pHVar1;
	bool bVar3;
	bool bVar4;
	uint32 hash;
	eAnimType eVar6;
	CharacterData *pCVar7;
	float fVar8;
	float fVar9;
	float fVar10;
	float fVar11;
	float fVar12;
	MAv4ref vel;
	unsigned __int128 auVar13;
	float fVar14;
	float fVar15;
	float fVar16;
	float fVar17;
	MAm4 m4TurnMatrix;
	MAm4 MStack_a0;
	AnimLib__Id IStack_60;
	AnimLib__Id IStack_5c;
	AnimLib__Id IStack_58;
	AnimLib__Id IStack_54;
	AnimLib__Id aIStack_50 [4];

	fVar17 = 1.0f;
	fVar16 = 0.0f;
	fVar15 = 0.0f;
	fVar14 = 0.0f;
	bVar3 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsFinished();
	if (!bVar3) {
		((MAm4 *)(&m4TurnMatrix))->MAm4::setYRotation(this->m_data->m_animLinearRotationY * 0.033333335f);
		pCVar7 = this->m_data;
		MStack_a0 = pCVar7->m_m4Matrix * m4TurnMatrix;
		(pCVar7->m_m4Matrix) = MStack_a0;
	}
	this->ApplyFrictionAndGravityToVel(1.0f);
	fVar8 = -3.40282347e+38f;
	if (-3.40282347e+38f < this->m_groundHeight) {
		pCVar7 = this->m_data;
		fVar9 = AP_F4((pCVar7->m_groundNormal).m_Vector)[0];
		fVar10 = AP_F4((pCVar7->m_groundNormal).m_Vector)[1];
		fVar11 = AP_F4((pCVar7->m_groundNormal).m_Vector)[2];
		fVar12 = AP_F4((pCVar7->m_groundNormal).m_Vector)[3];
		if (9.9999994e-11f <= fVar9 * fVar9 + fVar10 * fVar10 + fVar11 * fVar11 + fVar12 * fVar12) {
			if (pCVar7->m_floorObject == (PHobject *)nullptr) {
				if (ABS(AP_F4((pCVar7->m_groundNormal).m_Vector)[1]) <= vu0_cos(vu0_from_bits(0x3fbde44f))) {
					AP_F4(vel.m_Vector)[1] =
							AP_F4((pCVar7->m_additionalVelocity).m_Vector)[1] +
							AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[1] * 30.0f;
					AP_F4(vel.m_Vector)[0] =
							AP_F4((pCVar7->m_additionalVelocity).m_Vector)[0] +
							AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[0] * 30.0f;
					AP_F4(vel.m_Vector)[2] =
							AP_F4((pCVar7->m_additionalVelocity).m_Vector)[2] +
							AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[2] * 30.0f;
					AP_F4(vel.m_Vector)[3] =
							AP_F4((pCVar7->m_additionalVelocity).m_Vector)[3] +
							AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[3] * 30.0f;
					this->SetBailVerticalMode(vel, true);
					this->m_groundHeight = fVar8;
					this->m_flying = true;
				}
				goto LAB_0025dcf8;
			}
			pCVar7 = this->m_data;
		}
		else {
			pCVar7 = this->m_data;
		}
	}
	else {
	LAB_0025dcf8:
		pCVar7 = this->m_data;
	}
	fVar8 = this->m_groundHeight;
	bVar3 = pCVar7->m_fullBodyAnimType == eAnimType_HitByCarEnd;
	if (-3.40282347e+38f < fVar8) {
		if (bVar3) {
			if (AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[1] <= fVar8) {
				AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[1] = fVar8;
				AP_F4((this->m_data->m_additionalVelocity).m_Vector)[1] = 0.0f;
				goto LAB_0025dd94;
			}
			pCVar7 = this->m_data;
		}
		else {
			if (AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[1] <= fVar8) {
				AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[1] = fVar8;
				AP_F4((this->m_data->m_additionalVelocity).m_Vector)[1] = 0.0f;
				AP_F4((this->m_data->m_animLinearVelocity).m_Vector)[1] = 0.0f;
				goto LAB_0025dd94;
			}
			pCVar7 = this->m_data;
		}
	}
	else {
	LAB_0025dd94:
		pCVar7 = this->m_data;
	}
	if (pCVar7->m_fullBodyAnimType == eAnimType_BailLoop) {
		if (this->m_groundHeight < AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[1]) {
			bVar3 = this->IsBailFrozen(this->m_isBailingTumblingTimer);
			if (!bVar3) {
				this->m_flying = true;
				return;
			}
			fVar8 = this->m_groundHeight;
			if (fVar8 <= -3.40282347e+38f) {
				bVar3 = true;
	LAB_0025e494:
				this->SetVerticalFallMode(bVar3, true);
				return;
			}
			if (fVar8 < AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1]) {
				bVar3 = false;
				goto LAB_0025e494;
			}
			AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1] = fVar8;
			pCVar7 = this->m_data;
			AP_F4((pCVar7->m_additionalVelocity).m_Vector)[0] = fVar14 - fVar14;
			AP_F4((pCVar7->m_additionalVelocity).m_Vector)[1] = fVar15 - fVar15;
			AP_F4((pCVar7->m_additionalVelocity).m_Vector)[2] = fVar16 - fVar16;
			AP_F4((pCVar7->m_additionalVelocity).m_Vector)[3] = fVar17 - fVar17;
			bVar3 = (this->m_character)->IsDead();
			if (bVar3) goto LAB_0025e34c;
			pCVar7 = this->m_data;
			hash = GetBestHashCode(pCVar7->m_characterAnimationType,pCVar7->m_skinGenericAnimType,
															pCVar7->m_animDriveType,pCVar7->m_weaponAnimType,
															pCVar7->m_animPositionType,eAnimType_GetUpBack,false);
			bVar3 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
			if (bVar3) {
				((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
				this->m_data->m_fullBodyAnimType = eAnimType_None;
				pCVar7 = this->m_data;
			}
			else {
				pCVar7 = this->m_data;
			}
			pHVar1 = (pCVar7->m_piAnimControl).m_pPointer;
			new ((void *)(aIStack_50)) AnimLib__Id(hash);
			{
				HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(aIStack_50), 0, -1.0f);
				(pCVar7->m_fullBodyAnim).operator=(playedAnim);
			}
			((AnimLib__Id *)(aIStack_50))->~AnimLib__Id();
			bVar3 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
			eVar6 = eAnimType_Undef;
			if (bVar3) {
				pCVar7 = this->m_data;
				goto LAB_0025e45c;
			}
		}
		else {
			if ((pCVar7->m_requestedVehicle).m_pPointer != (IVehicle *)nullptr) {
				OnFootStateMachine::ExitVehicleDetach(pCVar7, this->m_character, EDetails_OutOfVehicle_FinishedGettingOut);
				pCVar7 = this->m_data;
				AP_F4((pCVar7->m_animatedAttachOffset).m_Vector)[0] = fVar14 - fVar14;
				AP_F4((pCVar7->m_animatedAttachOffset).m_Vector)[1] = fVar15 - fVar15;
				AP_F4((pCVar7->m_animatedAttachOffset).m_Vector)[2] = fVar16 - fVar16;
				AP_F4((pCVar7->m_animatedAttachOffset).m_Vector)[3] = fVar17 - fVar17;
				pCVar7 = this->m_data;
				AP_F4((pCVar7->m_prevAnimatedAttachOffset).m_Vector)[0] = fVar14 - fVar14;
				AP_F4((pCVar7->m_prevAnimatedAttachOffset).m_Vector)[1] = fVar15 - fVar15;
				AP_F4((pCVar7->m_prevAnimatedAttachOffset).m_Vector)[2] = fVar16 - fVar16;
				AP_F4((pCVar7->m_prevAnimatedAttachOffset).m_Vector)[3] = fVar17 - fVar17;
				this->m_data->m_door = EVehicleDoor_None;
				this->m_ignoreDoor = true;
				this->m_doorPart = PST_NONE;
				this->m_doorPosition = 0.0f;
			}
			AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1] = this->m_groundHeight;
			this->m_flying = false;
			pCVar7 = this->m_data;
			AP_F4((pCVar7->m_additionalVelocity).m_Vector)[0] = fVar14 - fVar14;
			AP_F4((pCVar7->m_additionalVelocity).m_Vector)[1] = fVar15 - fVar15;
			AP_F4((pCVar7->m_additionalVelocity).m_Vector)[2] = fVar16 - fVar16;
			AP_F4((pCVar7->m_additionalVelocity).m_Vector)[3] = fVar17 - fVar17;
			pCVar7 = this->m_data;
			if (pCVar7->m_health == 0.0f) {
	LAB_0025e34c:
				this->SetDeadOverlayMode();
				(this->m_data->m_animState).m_state = eAState_Dead;
				(this->m_data->m_animState).m_condition = eACond_Frozen;
				pCVar7 = this->m_data;
				AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[0] = fVar14 - fVar14;
				AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[1] = fVar15 - fVar15;
				AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[2] = fVar16 - fVar16;
				AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[3] = fVar17 - fVar17;
				this->m_fullBodyMode = eOnFootFullBodyMode_DeadFinnishedMode;
				return;
			}
			if (bVar3) {
				hash = GetBestHashCode(pCVar7->m_characterAnimationType,pCVar7->m_skinGenericAnimType,
																pCVar7->m_animDriveType,pCVar7->m_weaponAnimType,
																pCVar7->m_animPositionType,eAnimType_GetUp,false);
				bVar3 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
				if (bVar3) {
					((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
					this->m_data->m_fullBodyAnimType = eAnimType_None;
					pCVar7 = this->m_data;
				}
				else {
					pCVar7 = this->m_data;
				}
				pHVar1 = (pCVar7->m_piAnimControl).m_pPointer;
				new ((void *)(&IStack_54)) AnimLib__Id(hash);
				{
					HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(&IStack_54), 0, -1.0f);
					(pCVar7->m_fullBodyAnim).operator=(playedAnim);
				}
				((AnimLib__Id *)(&IStack_54))->~AnimLib__Id();
				bVar3 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
				eVar6 = eAnimType_Undef;
				if (bVar3) {
					pCVar7 = this->m_data;
				}
				else {
					pCVar7 = this->m_data;
					eVar6 = eAnimType_GetUp;
				}
				goto LAB_0025e45c;
			}
			hash = GetBestHashCode(pCVar7->m_characterAnimationType,pCVar7->m_skinGenericAnimType,
															pCVar7->m_animDriveType,pCVar7->m_weaponAnimType,
															pCVar7->m_animPositionType,eAnimType_GetUpBack,false);
			bVar3 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
			if (bVar3) {
				((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
				this->m_data->m_fullBodyAnimType = eAnimType_None;
				pCVar7 = this->m_data;
			}
			else {
				pCVar7 = this->m_data;
			}
			pHVar1 = (pCVar7->m_piAnimControl).m_pPointer;
			new ((void *)(&IStack_58)) AnimLib__Id(hash);
			{
				HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(&IStack_58), 0, -1.0f);
				(pCVar7->m_fullBodyAnim).operator=(playedAnim);
			}
			((AnimLib__Id *)(&IStack_58))->~AnimLib__Id();
			bVar3 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
			eVar6 = eAnimType_Undef;
			if (bVar3) {
				pCVar7 = this->m_data;
				goto LAB_0025e45c;
			}
		}
	}
	else {
		bVar4 = ((HAnimInstance *)(&pCVar7->m_fullBodyAnim))->HAnimInstance::IsFinished();
		if (!bVar4) {
			return;
		}
		fVar8 = this->m_groundHeight;
		if (fVar8 < AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1]) {
			if (fVar8 <= -3.40282347e+38f) {
				return;
			}
			this->m_flying = true;
			return;
		}
		AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1] = fVar8;
		pCVar7 = this->m_data;
		fVar8 = AP_F4((pCVar7->m_additionalVelocity).m_Vector)[0];
		fVar9 = AP_F4((pCVar7->m_additionalVelocity).m_Vector)[1];
		fVar10 = AP_F4((pCVar7->m_additionalVelocity).m_Vector)[2];
		fVar11 = AP_F4((pCVar7->m_additionalVelocity).m_Vector)[3];
		if (0.001f < fVar8 * fVar8 + fVar9 * fVar9 + fVar10 * fVar10 + fVar11 * fVar11) {
			return;
		}
		this->m_flying = false;
		AP_F4((pCVar7->m_additionalVelocity).m_Vector)[0] = fVar14 - fVar14;
		AP_F4((pCVar7->m_additionalVelocity).m_Vector)[1] = fVar15 - fVar15;
		AP_F4((pCVar7->m_additionalVelocity).m_Vector)[2] = fVar16 - fVar16;
		AP_F4((pCVar7->m_additionalVelocity).m_Vector)[3] = fVar17 - fVar17;
		pCVar7 = this->m_data;
		if (pCVar7->m_health == 0.0f) {
			this->SetDeadOverlayMode();
			(this->m_data->m_animState).m_state = eAState_Dead;
			(this->m_data->m_animState).m_condition = eACond_Frozen;
			pCVar7 = this->m_data;
			AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[0] = fVar14 - fVar14;
			AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[1] = fVar15 - fVar15;
			AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[2] = fVar16 - fVar16;
			AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[3] = fVar17 - fVar17;
			this->m_fullBodyMode = eOnFootFullBodyMode_DeadFinnishedMode;
			return;
		}
		if (bVar3) {
			hash = GetBestHashCode(pCVar7->m_characterAnimationType,pCVar7->m_skinGenericAnimType,
															pCVar7->m_animDriveType,pCVar7->m_weaponAnimType,
															pCVar7->m_animPositionType,eAnimType_GetUp,false);
			bVar3 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
			if (bVar3) {
				((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
				this->m_data->m_fullBodyAnimType = eAnimType_None;
				pCVar7 = this->m_data;
			}
			else {
				pCVar7 = this->m_data;
			}
			pHVar1 = (pCVar7->m_piAnimControl).m_pPointer;
			new ((void *)(&IStack_5c)) AnimLib__Id(hash);
			{
				HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(&IStack_5c), 0, -1.0f);
				(pCVar7->m_fullBodyAnim).operator=(playedAnim);
			}
			((AnimLib__Id *)(&IStack_5c))->~AnimLib__Id();
			bVar3 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
			eVar6 = eAnimType_Undef;
			if (bVar3) {
				pCVar7 = this->m_data;
			}
			else {
				pCVar7 = this->m_data;
				eVar6 = eAnimType_GetUp;
			}
			goto LAB_0025e45c;
		}
		hash = GetBestHashCode(pCVar7->m_characterAnimationType,pCVar7->m_skinGenericAnimType,
														pCVar7->m_animDriveType,pCVar7->m_weaponAnimType,
														pCVar7->m_animPositionType,eAnimType_GetUpBack,false);
		bVar3 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar3) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar7 = this->m_data;
		}
		else {
			pCVar7 = this->m_data;
		}
		pHVar1 = (pCVar7->m_piAnimControl).m_pPointer;
		new ((void *)(&IStack_60)) AnimLib__Id(hash);
		{
			HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(&IStack_60), 0, -1.0f);
			(pCVar7->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(&IStack_60))->~AnimLib__Id();
		bVar3 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		eVar6 = eAnimType_Undef;
		if (bVar3) {
			pCVar7 = this->m_data;
			goto LAB_0025e45c;
		}
	}
	pCVar7 = this->m_data;
	eVar6 = eAnimType_GetUpBack;
	LAB_0025e45c:
	pCVar7->m_fullBodyAnimType = eVar6;
	this->SetVelocityFromAnim(true, true);
	this->SetRotationFromAnim();
	this->m_fullBodyMode = eOnFootFullBodyMode_BailWaitGetUpMode;
	return;
