	HAnimControl *pHVar1;
	bool bVar2;
	uint32 hash;
	eAnimType eVar4;
	CharacterData *pCVar5;
	float fVar6;
	float fVar7;
	float fVar8;
	float fVar9;
	MAm4 m4TurnMatrix;
	MAm4 MStack_80;
	AnimLib__Id IStack_40;
	AnimLib__Id aIStack_3c [3];

	fVar6 = 0.0f;
	fVar7 = 0.0f;
	fVar8 = 0.0f;
	fVar9 = 0.0f;
	((MAm4 *)(&m4TurnMatrix))->MAm4::setYRotation(this->m_data->m_animLinearRotationY * 0.033333335f);
	pCVar5 = this->m_data;
	MStack_80 = pCVar5->m_m4Matrix * m4TurnMatrix;
	(pCVar5->m_m4Matrix) = MStack_80;
	bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsFinished();
	if (!bVar2) {
		return;
	}
	this->m_data->m_animLinearRotationY = 0.0f;
	pCVar5 = this->m_data;
	AP_F4((pCVar5->m_animLinearVelocity).m_Vector)[0] = fVar6 - fVar6;
	AP_F4((pCVar5->m_animLinearVelocity).m_Vector)[1] = fVar7 - fVar7;
	AP_F4((pCVar5->m_animLinearVelocity).m_Vector)[2] = fVar8 - fVar8;
	AP_F4((pCVar5->m_animLinearVelocity).m_Vector)[3] = fVar9 - fVar9;
	this->m_overlayRequests = eOnFootOverlayRequests_CrouchHold;
	pCVar5 = this->m_data;
	if (pCVar5->m_crouchCowerRequested != false) {
		bVar2 = this->m_character->CCharacter::ValidWeapon();
		pCVar5 = this->m_data;
		if (!bVar2) {
			hash = GetBestHashCode(pCVar5->m_characterAnimationType,pCVar5->m_skinGenericAnimType,
															pCVar5->m_animDriveType,pCVar5->m_weaponAnimType,
															pCVar5->m_animPositionType,eAnimType_Cower,false);
			bVar2 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
			if (bVar2) {
				((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
				this->m_data->m_fullBodyAnimType = eAnimType_None;
				pCVar5 = this->m_data;
			}
			else {
				pCVar5 = this->m_data;
			}
			pHVar1 = (pCVar5->m_piAnimControl).m_pPointer;
			new ((void *)(&IStack_40)) AnimLib__Id(hash);
			{
				HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(&IStack_40), 0, -1.0f);
				(pCVar5->m_fullBodyAnim).operator=(playedAnim);
			}
			((AnimLib__Id *)(&IStack_40))->~AnimLib__Id();
			bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
			eVar4 = eAnimType_Undef;
			if (bVar2) {
				pCVar5 = this->m_data;
			}
			else {
				pCVar5 = this->m_data;
				eVar4 = eAnimType_Cower;
			}
			goto LAB_00254644;
		}
	}
	hash = GetBestHashCode(pCVar5->m_characterAnimationType,pCVar5->m_skinGenericAnimType,
													pCVar5->m_animDriveType,pCVar5->m_weaponAnimType,
													pCVar5->m_animPositionType,eAnimType_CrouchBreathing,false);
	bVar2 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	if (bVar2) {
		((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
		this->m_data->m_fullBodyAnimType = eAnimType_None;
		pCVar5 = this->m_data;
	}
	else {
		pCVar5 = this->m_data;
	}
	pHVar1 = (pCVar5->m_piAnimControl).m_pPointer;
	new ((void *)(aIStack_3c)) AnimLib__Id(hash);
	{
		HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(aIStack_3c), 0, -1.0f);
		(pCVar5->m_fullBodyAnim).operator=(playedAnim);
	}
	((AnimLib__Id *)(aIStack_3c))->~AnimLib__Id();
	bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
	eVar4 = eAnimType_Undef;
	if (bVar2) {
		pCVar5 = this->m_data;
	}
	else {
		pCVar5 = this->m_data;
		eVar4 = eAnimType_CrouchBreathing;
	}
	LAB_00254644:
	pCVar5->m_fullBodyAnimType = eVar4;
	this->m_fullBodyMode = eOnFootFullBodyMode_CrouchBreathingMode;
	return;
