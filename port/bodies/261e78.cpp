	CCharacter *pCVar1;
	HAnimControl *pHVar2;
	void *this_00;
	bool bVar4;
	uint32 hash;
	eAnimType eVar6;
	MAv4 pos;
	CharacterData *pCVar7;
	float fVar8;
	float fVar9;
	float fVar10;
	float fVar11;
	float fVar12;
	float fVar13;
	float fVar14;
	float fVar15;
	float fVar16;
	float fVar17;
	uint64_t uStack_60;
	CAutoPtr_SubAnimation_int_ CStack_58;
	CAutoPtr_SubAnimation_int_ CStack_54;
	MAv4 flatZ;
	AnimLib__Id IStack_40;
	AnimLib__Id aIStack_3c [3];

	fVar17 = 1.0f;
	fVar16 = 0.0f;
	fVar15 = 0.0f;
	fVar14 = 0.0f;
	((CCharacterSoundManager *)(_7hamster_g_aSingletons[0x60]))->CCharacterSoundManager::StopCharacterSound(CAutoPtr_const_IMovingObject_int_{(decltype(CAutoPtr_const_IMovingObject_int_::m_pPointer))((IMovingObject *)this->m_character)});
	if ((this->m_data->m_requestedHitByMeleeFromCharacter->m_data).m_eRoleInLife ==
			eCharacterRole_Player) {
		this->m_character->CCharacter::SubtractDamage(0.25f, true);
		pCVar7 = this->m_data;
	}
	else {
		this->m_character->CCharacter::SubtractDamage(0.05f, true);
		pCVar7 = this->m_data;
	}
	pCVar1 = pCVar7->m_requestedHitByMeleeFromCharacter;
	fVar8 = AP_F4((pCVar1->m_data).m_m4Matrix.m_Matrix.col[3])[0] - AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[0];
	fVar9 = AP_F4((pCVar1->m_data).m_m4Matrix.m_Matrix.col[3])[2] - AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[2];
	fVar10 = AP_F4((pCVar1->m_data).m_m4Matrix.m_Matrix.col[3])[3] - AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[3];
	fVar13 = fVar17 / SQRT(fVar8 * fVar8 + 0.0f + fVar9 * fVar9 + fVar10 * fVar10);
	AP_F4(flatZ.m_Vector)[0] = fVar8 * fVar13;
	AP_F4(flatZ.m_Vector)[1] = fVar13 * 0.0f;
	AP_F4(flatZ.m_Vector)[2] = fVar9 * fVar13;
	AP_F4(flatZ.m_Vector)[3] = fVar10 * fVar13;
	for (int i = 0; i < 4; i++) {
		AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[2])[i] = AP_F4(flatZ.m_Vector)[i];
	}
	pCVar7 = this->m_data;
	AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[1])[0] = 0.0f;
	AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[1])[1] = 1.0f;
	AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[1])[2] = 0.0f;
	AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[1])[3] = 0.0f;
	pCVar7 = this->m_data;
	fVar8 = AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[1])[0];
	fVar9 = AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[1])[1];
	fVar10 = AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[1])[2];
	float CStack_54_f = AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[1])[3];
	fVar13 = AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[2])[0];
	fVar11 = AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[2])[1];
	fVar12 = AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[2])[2];
	float uStack_60_x = fVar9 * fVar12 - fVar11 * fVar10;
	float uStack_60_y = fVar10 * fVar13 - fVar12 * fVar8;
	float CStack_58_f = fVar8 * fVar11 - fVar13 * fVar9;
	AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[0])[0] = uStack_60_x;
	AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[0])[1] = uStack_60_y;
	AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[0])[2] = CStack_58_f;
	AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[0])[3] = fVar17 - fVar17;
	pCVar7 = this->m_data;
	if ((pCVar7->m_requestedHitByMeleeFromCharacter->m_data).m_fullBodyAnimType ==
			eAnimType_MeleeAttack) {
		hash = GetBestHashCode(pCVar7->m_characterAnimationType,pCVar7->m_skinGenericAnimType,
														pCVar7->m_animDriveType,pCVar7->m_weaponAnimType,
														pCVar7->m_animPositionType,eAnimType_ReceiveMeleeAttack,false);
		bVar4 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar4) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar7 = this->m_data;
		}
		else {
			pCVar7 = this->m_data;
		}
		pHVar2 = (pCVar7->m_piAnimControl).m_pPointer;
		new ((void *)(&IStack_40)) AnimLib__Id(hash);
		{
			HAnimInstance playedAnim = pHVar2->PlayAnimation(*(AnimLib__Id *)(&IStack_40), 0, -1.0f);
			(pCVar7->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(&IStack_40))->~AnimLib__Id();
		bVar4 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		if (bVar4) {
			this->m_data->m_fullBodyAnimType = eAnimType_Undef;
		}
		else {
			this->m_data->m_fullBodyAnimType = eAnimType_ReceiveMeleeAttack;
		}
	}
	else {
		hash = GetBestHashCode(pCVar7->m_characterAnimationType,pCVar7->m_skinGenericAnimType,
														pCVar7->m_animDriveType,pCVar7->m_weaponAnimType,
														pCVar7->m_animPositionType,eAnimType_PushedAway,false);
		bVar4 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar4) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar7 = this->m_data;
		}
		else {
			pCVar7 = this->m_data;
		}
		pHVar2 = (pCVar7->m_piAnimControl).m_pPointer;
		new ((void *)(aIStack_3c)) AnimLib__Id(hash);
		{
			HAnimInstance playedAnim = pHVar2->PlayAnimation(*(AnimLib__Id *)(aIStack_3c), 0, -1.0f);
			(pCVar7->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(aIStack_3c))->~AnimLib__Id();
		bVar4 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		eVar6 = eAnimType_Undef;
		if (bVar4) {
			pCVar7 = this->m_data;
		}
		else {
			pCVar7 = this->m_data;
			eVar6 = eAnimType_PushedAway;
		}
		pCVar7->m_fullBodyAnimType = eVar6;
		pCVar7 = this->m_data;
		pCVar1 = pCVar7->m_requestedHitByMeleeFromCharacter;
		fVar8 = AP_F4((pCVar1->m_data).m_m4Matrix.m_Matrix.col[3])[1];
		fVar9 = AP_F4((pCVar1->m_data).m_m4Matrix.m_Matrix.col[3])[2];
		fVar10 = AP_F4((pCVar1->m_data).m_m4Matrix.m_Matrix.col[3])[3];
		AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[0] = AP_F4((pCVar1->m_data).m_m4Matrix.m_Matrix.col[3])[0];
		AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[1] = fVar8;
		AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[2] = fVar9;
		AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[3] = fVar10;
		pCVar7 = this->m_data;
		fVar13 = AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[2])[1];
		fVar11 = AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[2])[2];
		fVar12 = AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[2])[3];
		fVar8 = AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[1];
		fVar9 = AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[2];
		fVar10 = AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[3];
		AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[0] =
				AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[0] - AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[2])[0] * 1.01f;
		AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[1] = fVar8 - fVar13 * 1.01f;
		AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[2] = fVar9 - fVar11 * 1.01f;
		AP_F4((pCVar7->m_m4Matrix).m_Matrix.col[3])[3] = fVar10 - fVar12 * 1.01f;
		this_00 = _7hamster_g_aSingletons[0x60];
		pos = (this->m_character)->GetPosition();
		((CCharacterSoundManager *)(this_00))->CCharacterSoundManager::Kicked(pos);
	}
	this->SetRotationFromAnim();
	this->SetVelocityFromAnim(true, true);
	pCVar7 = this->m_data;
	AP_F4((pCVar7->m_additionalVelocity).m_Vector)[0] = fVar14 - fVar14;
	AP_F4((pCVar7->m_additionalVelocity).m_Vector)[1] = fVar15 - fVar15;
	AP_F4((pCVar7->m_additionalVelocity).m_Vector)[2] = fVar16 - fVar16;
	AP_F4((pCVar7->m_additionalVelocity).m_Vector)[3] = fVar17 - fVar17;
	this->SetIdleOverlayMode();
	this->m_fullBodyMode = eOnFootFullBodyMode_ReceiveMeleeMode;
	return;
