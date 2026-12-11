	HAnimControl *pHVar2;
	void *this_00;
	bool bVar3;
	eAnimType eVar4;
	uint32 hash;
	MAv4 pos;
	CharacterData *pCVar7;
	float fVar8;
	float fVar9;
	float fVar10;
	float fVar11;
	MAv4ref vel;
	float fVar13;
	float fVar14;
	float fVar15;
	float fVar16;
	float fVar17;
	MAm4 m4TurnMatrix;
	MAm4 MStack_c0;
	AnimLib__Id IStack_80;
	AnimLib__Id IStack_7c;
	AnimLib__Id aIStack_78 [2];
	MAv4 v4Vel;
	AnimLib__Id aIStack_60 [4];
	MAv4 v4VelDir;

	fVar17 = 1.0f;
	fVar16 = 0.0f;
	fVar15 = 0.0f;
	fVar14 = 0.0f;
	((MAm4 *)(&m4TurnMatrix))->MAm4::setYRotation(this->m_data->m_animLinearRotationY * 0.033333335f);
	pCVar7 = this->m_data;
	MStack_c0 = pCVar7->m_m4Matrix * m4TurnMatrix;
	(pCVar7->m_m4Matrix) = MStack_c0;
	this->ApplyFrictionAndGravityToVel(1.0f);
	fVar8 = -3.40282347e+38f;
	fVar9 = this->m_groundHeight;
	if (-3.40282347e+38f < fVar9) {
		pCVar7 = this->m_data;
		fVar9 = AP_F4((pCVar7->m_groundNormal).m_Vector)[0];
		fVar10 = AP_F4((pCVar7->m_groundNormal).m_Vector)[1];
		fVar13 = AP_F4((pCVar7->m_groundNormal).m_Vector)[2];
		fVar11 = AP_F4((pCVar7->m_groundNormal).m_Vector)[3];
		if (9.9999994e-11f <= fVar9 * fVar9 + fVar10 * fVar10 + fVar13 * fVar13 + fVar11 * fVar11) {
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
				fVar9 = this->m_groundHeight;
			}
			else {
				fVar9 = this->m_groundHeight;
			}
		}
		else {
			fVar9 = this->m_groundHeight;
		}
	}
	this_00 = _7hamster_g_aSingletons[0x60];
	if ((fVar9 <= -3.40282347e+38f) || (fVar9 + 0.51f <= AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1])) {
		bVar3 = this->IsBailFrozen(this->m_isBailingTumblingTimer);
		if (!bVar3) {
			return;
		}
		this->m_character->CCharacter::SubtractDamage(this->m_bailDamage, false);
		fVar8 = this->m_groundHeight;
		if (fVar8 <= -3.40282347e+38f) {
			this->SetVerticalFallMode(true, true);
			return;
		}
		if (fVar8 <= AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1]) {
			this->SetVerticalFallMode(false, true);
			return;
		}
		AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1] = fVar8;
		pCVar7 = this->m_data;
		AP_F4((pCVar7->m_additionalVelocity).m_Vector)[0] = fVar14 - fVar14;
		AP_F4((pCVar7->m_additionalVelocity).m_Vector)[1] = fVar15 - fVar15;
		AP_F4((pCVar7->m_additionalVelocity).m_Vector)[2] = fVar16 - fVar16;
		AP_F4((pCVar7->m_additionalVelocity).m_Vector)[3] = fVar17 - fVar17;
		bVar3 = (this->m_character)->IsDead();
		if (bVar3) {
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
		pHVar2 = (pCVar7->m_piAnimControl).m_pPointer;
		new ((void *)(aIStack_60)) AnimLib__Id(hash);
		{
			HAnimInstance playedAnim = pHVar2->PlayAnimation(*(AnimLib__Id *)(aIStack_60), 0, -1.0f);
			(pCVar7->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(aIStack_60))->~AnimLib__Id();
		bVar3 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		eVar4 = eAnimType_Undef;
		if (bVar3) {
			pCVar7 = this->m_data;
		}
		else {
			pCVar7 = this->m_data;
			eVar4 = eAnimType_GetUpBack;
		}
		pCVar7->m_fullBodyAnimType = eVar4;
		this->SetVelocityFromAnim(true, true);
		this->SetRotationFromAnim();
		this->m_fullBodyMode = eOnFootFullBodyMode_BailWaitGetUpMode;
		return;
	}
	pos = (this->m_character)->GetPosition();
	((CCharacterSoundManager *)(this_00))->CCharacterSoundManager::Fell(pos);
	this->m_character->CCharacter::SubtractDamage(this->m_bailDamage, false);
	AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1] = this->m_groundHeight;
	this->m_data->m_animDriveType = None;
	this->m_data->m_animPositionType = eCharPositionType_GenericPosition;
	if (this->m_requestedDoor == EVehicleDoor_FrontLeft) {
		pCVar7 = this->m_data;
		hash = GetBestHashCode(pCVar7->m_characterAnimationType,pCVar7->m_skinGenericAnimType,
														pCVar7->m_animDriveType,pCVar7->m_weaponAnimType,
														pCVar7->m_animPositionType,eAnimType_Tumble,false);
		bVar3 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar3) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar7 = this->m_data;
		}
		else {
			pCVar7 = this->m_data;
		}
		pHVar2 = (pCVar7->m_piAnimControl).m_pPointer;
		new ((void *)(&IStack_80)) AnimLib__Id(hash);
		{
			HAnimInstance playedAnim = pHVar2->PlayAnimation(*(AnimLib__Id *)(&IStack_80), 0, -1.0f);
			(pCVar7->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(&IStack_80))->~AnimLib__Id();
		bVar3 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		eVar4 = eAnimType_Undef;
		if (bVar3) {
			pCVar7 = this->m_data;
			goto LAB_0025d72c;
		}
	}
	else {
		pCVar7 = this->m_data;
		if (this->m_requestedDoor == EVehicleDoor_FrontRight) {
			hash = GetBestHashCode(pCVar7->m_characterAnimationType,pCVar7->m_skinGenericAnimType,
															pCVar7->m_animDriveType,pCVar7->m_weaponAnimType,
															pCVar7->m_animPositionType,eAnimType_TumbleRight,false);
			bVar3 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
			if (bVar3) {
				((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
				this->m_data->m_fullBodyAnimType = eAnimType_None;
				pCVar7 = this->m_data;
			}
			else {
				pCVar7 = this->m_data;
			}
			pHVar2 = (pCVar7->m_piAnimControl).m_pPointer;
			new ((void *)(&IStack_7c)) AnimLib__Id(hash);
			{
				HAnimInstance playedAnim = pHVar2->PlayAnimation(*(AnimLib__Id *)(&IStack_7c), 0, -1.0f);
				(pCVar7->m_fullBodyAnim).operator=(playedAnim);
			}
			((AnimLib__Id *)(&IStack_7c))->~AnimLib__Id();
			bVar3 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
			eVar4 = eAnimType_Undef;
			if (bVar3) {
				pCVar7 = this->m_data;
			}
			else {
				pCVar7 = this->m_data;
				eVar4 = eAnimType_TumbleRight;
			}
			goto LAB_0025d72c;
		}
		hash = GetBestHashCode(pCVar7->m_characterAnimationType,pCVar7->m_skinGenericAnimType,
														pCVar7->m_animDriveType,pCVar7->m_weaponAnimType,
														pCVar7->m_animPositionType,eAnimType_Tumble,false);
		bVar3 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar3) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar7 = this->m_data;
		}
		else {
			pCVar7 = this->m_data;
		}
		pHVar2 = (pCVar7->m_piAnimControl).m_pPointer;
		new ((void *)(aIStack_78)) AnimLib__Id(hash);
		{
			HAnimInstance playedAnim = pHVar2->PlayAnimation(*(AnimLib__Id *)(aIStack_78), 0, -1.0f);
			(pCVar7->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(aIStack_78))->~AnimLib__Id();
		bVar3 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		eVar4 = eAnimType_Undef;
		if (bVar3) {
			pCVar7 = this->m_data;
			goto LAB_0025d72c;
		}
	}
	pCVar7 = this->m_data;
	eVar4 = eAnimType_Tumble;
	LAB_0025d72c:
	pCVar7->m_fullBodyAnimType = eVar4;
	pCVar7 = this->m_data;
	this->m_requestedDoor = EVehicleDoor_Undef;
	fVar8 = AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[0];
	fVar9 = AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[1];
	fVar10 = AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[2];
	fVar13 = AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[3];
	if (9.9999994e-11f <= fVar8 * fVar8 + fVar9 * fVar9 + fVar10 * fVar10 + fVar13 * fVar13) {
		this->SetVelocityFromAnim(true, true);
	}
	else {
		this->SetVelocityFromAnim(true, true);
		if (this->m_bEnterExitIsBike == true) {
			pCVar7 = this->m_data;
			fVar8 = AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[0];
			fVar9 = AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[1];
			fVar10 = AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[2];
			fVar13 = AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[3];
			if (9.9999994e-11f <= fVar8 * fVar8 + fVar9 * fVar9 + fVar10 * fVar10 + fVar13 * fVar13) {
				fVar8 = AP_F4((pCVar7->m_additionalVelocity).m_Vector)[0];
				fVar9 = AP_F4((pCVar7->m_additionalVelocity).m_Vector)[1];
				fVar10 = AP_F4((pCVar7->m_additionalVelocity).m_Vector)[2];
				fVar13 = AP_F4((pCVar7->m_additionalVelocity).m_Vector)[3];
				if (9.9999994e-11f <= fVar8 * fVar8 + fVar9 * fVar9 + fVar10 * fVar10 + fVar13 * fVar13) {
					fVar9 = SQRT(fVar8 * fVar8 + 0.0f + fVar10 * fVar10 + (fVar17 - fVar17) * (fVar17 - fVar17)
											);
					if (1e-05f < fVar9) {
						fVar9 = 1.0f / fVar9;
						AP_F4(v4VelDir.m_Vector)[0] = fVar8 * fVar9;
						AP_F4(v4VelDir.m_Vector)[1] = fVar9 * 0.0f;
						AP_F4(v4VelDir.m_Vector)[2] = fVar10 * fVar9;
						AP_F4(v4VelDir.m_Vector)[3] = fVar13 * fVar9;
					}
					else {
						fVar8 = AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[0];
						fVar9 = AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[1];
						fVar10 = AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[2];
						fVar13 = fVar17 / SQRT(fVar8 * fVar8 + fVar9 * fVar9 + fVar10 * fVar10);
						AP_F4(v4VelDir.m_Vector)[0] = fVar8 * fVar13;
						AP_F4(v4VelDir.m_Vector)[1] = fVar9 * fVar13;
						AP_F4(v4VelDir.m_Vector)[2] = fVar10 * fVar13;
						AP_F4(v4VelDir.m_Vector)[3] = AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[3] * fVar13;
					}
					pCVar7 = this->m_data;
					AP_F4(v4Vel.m_Vector)[0] = AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[0];
					AP_F4(v4Vel.m_Vector)[2] = AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[2];
					AP_F4(v4Vel.m_Vector)[3] = AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[3];
					AP_F4(v4Vel.m_Vector)[1] = 0.0f;
					fVar8 = AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[1];
					fVar9 = SQRT(AP_F4(v4Vel.m_Vector)[0] * AP_F4(v4Vel.m_Vector)[0] + 0.0f +
											AP_F4(v4Vel.m_Vector)[2] * AP_F4(v4Vel.m_Vector)[2] + (fVar17 - fVar17) * (fVar17 - fVar17)
											);
					for (int i = 0; i < 4; i++) {
						AP_F4((pCVar7->m_animLinearVelocity).m_Vector)[i] = AP_F4(v4VelDir.m_Vector)[i] * fVar9;
					}
					AP_F4((this->m_data->m_animLinearVelocity).m_Vector)[1] = fVar8;
					pCVar7 = this->m_data;
				}
				else {
					pCVar7 = this->m_data;
				}
			}
			else {
				pCVar7 = this->m_data;
			}
			AP_F4((pCVar7->m_additionalVelocity).m_Vector)[0] = fVar14 - fVar14;
			AP_F4((pCVar7->m_additionalVelocity).m_Vector)[1] = fVar15 - fVar15;
			AP_F4((pCVar7->m_additionalVelocity).m_Vector)[2] = fVar16 - fVar16;
			AP_F4((pCVar7->m_additionalVelocity).m_Vector)[3] = fVar17 - fVar17;
		}
	}
	this->m_isBailingTumblingTimer = -2;
	this->SetRotationFromAnim();
	this->m_fullBodyMode = eOnFootFullBodyMode_BailWaitTumbleMode;
	return;
