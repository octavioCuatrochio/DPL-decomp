	HAnimControl *pHVar1;
	CCharacter *pCVar2;
	void *this_00;
	bool bVar3;
	uint32 hash;
	eAnimType eVar5;
	MAv4 pos;
	float fVar6;
	float fVar7;
	float fVar8;
	CharacterData *pCVar9;
	float fVar10;
	float fVar11;
	float fVar12;
	uint64_t uStack_60;
	CAutoPtr_SubAnimation_int_ CStack_58;
	CAutoPtr_SubAnimation_int_ CStack_54;
	MAv4 flatZ;
	AnimLib__Id IStack_40;
	AnimLib__Id aIStack_3c [3];

	if (g_MeleeAttackedCharacter.m_pPointer != (CCharacter *)nullptr) {
		pCVar9 = this->m_data;
		fVar6 = AP_F4(((g_MeleeAttackedCharacter.m_pPointer)->m_data).m_m4Matrix.m_Matrix.col[3])[0] -
						AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[3])[0];
		fVar7 = AP_F4(((g_MeleeAttackedCharacter.m_pPointer)->m_data).m_m4Matrix.m_Matrix.col[3])[2] -
						AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[3])[2];
		fVar8 = AP_F4(((g_MeleeAttackedCharacter.m_pPointer)->m_data).m_m4Matrix.m_Matrix.col[3])[3] -
						AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[3])[3];
		fVar12 = 1.0f / SQRT(fVar6 * fVar6 + 0.0f + fVar7 * fVar7 + fVar8 * fVar8);
		AP_F4(flatZ.m_Vector)[0] = fVar6 * fVar12;
		AP_F4(flatZ.m_Vector)[1] = fVar12 * 0.0f;
		AP_F4(flatZ.m_Vector)[2] = fVar7 * fVar12;
		AP_F4(flatZ.m_Vector)[3] = fVar8 * fVar12;
		for (int i = 0; i < 4; i++) {
			AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[2])[i] = AP_F4(flatZ.m_Vector)[i];
		}
		pCVar9 = this->m_data;
		AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[1])[0] = 0.0f;
		AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[1])[1] = 1.0f;
		AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[1])[2] = 0.0f;
		AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[1])[3] = 0.0f;
		pCVar9 = this->m_data;
		fVar6 = AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[1])[0];
		fVar7 = AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[1])[1];
		fVar8 = AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[1])[2];
		float CStack_54_f = AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[1])[3];
		fVar12 = AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[2])[0];
		fVar10 = AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[2])[1];
		fVar11 = AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[2])[2];
		float uStack_60_x = fVar7 * fVar11 - fVar10 * fVar8;
		float uStack_60_y = fVar8 * fVar12 - fVar11 * fVar6;
		float CStack_58_f = fVar6 * fVar10 - fVar12 * fVar7;
		AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[0])[0] = uStack_60_x;
		AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[0])[1] = uStack_60_y;
		AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[0])[2] = CStack_58_f;
		AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[0])[3] = 0.0f;
	}
	pCVar9 = this->m_data;
	if (pCVar9->m_eRoleInLife == eCharacterRole_Player) {
		hash = GetBestHashCode(pCVar9->m_characterAnimationType,pCVar9->m_skinGenericAnimType,
														pCVar9->m_animDriveType,pCVar9->m_weaponAnimType,
														pCVar9->m_animPositionType,eAnimType_MeleeAttack,false);
		bVar3 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar3) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar9 = this->m_data;
		}
		else {
			pCVar9 = this->m_data;
		}
		pHVar1 = (pCVar9->m_piAnimControl).m_pPointer;
		new ((void *)(&IStack_40)) AnimLib__Id(hash);
		{
			HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(&IStack_40), 0, -1.0f);
			(pCVar9->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(&IStack_40))->~AnimLib__Id();
		bVar3 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		eVar5 = eAnimType_Undef;
		if (bVar3) {
			pCVar9 = this->m_data;
		}
		else {
			pCVar9 = this->m_data;
			eVar5 = eAnimType_MeleeAttack;
		}
		pCVar9->m_fullBodyAnimType = eVar5;
		if (g_MeleeAttackedCharacter.m_pPointer == (CCharacter *)nullptr) {
			pCVar2 = this->m_character;
		}
		else {
			fVar6 = AP_F4(((g_MeleeAttackedCharacter.m_pPointer)->m_data).m_m4Matrix.m_Matrix.col[3])[1];
			fVar7 = AP_F4(((g_MeleeAttackedCharacter.m_pPointer)->m_data).m_m4Matrix.m_Matrix.col[3])[2];
			fVar8 = AP_F4(((g_MeleeAttackedCharacter.m_pPointer)->m_data).m_m4Matrix.m_Matrix.col[3])[3];
			pCVar9 = this->m_data;
			AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[3])[0] =
					AP_F4(((g_MeleeAttackedCharacter.m_pPointer)->m_data).m_m4Matrix.m_Matrix.col[3])[0];
			AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[3])[1] = fVar6;
			AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[3])[2] = fVar7;
			AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[3])[3] = fVar8;
			pCVar9 = this->m_data;
			fVar12 = AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[2])[1];
			fVar10 = AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[2])[2];
			fVar11 = AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[2])[3];
			fVar6 = AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[3])[1];
			fVar7 = AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[3])[2];
			fVar8 = AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[3])[3];
			AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[3])[0] =
					AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[3])[0] - AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[2])[0] * 1.01f;
			AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[3])[1] = fVar6 - fVar12 * 1.01f;
			AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[3])[2] = fVar7 - fVar10 * 1.01f;
			AP_F4((pCVar9->m_m4Matrix).m_Matrix.col[3])[3] = fVar8 - fVar11 * 1.01f;
			pCVar2 = this->m_character;
		}
		this_00 = _7hamster_g_aSingletons[0x60];
		pos = (pCVar2)->GetPosition();
		((CCharacterSoundManager *)(this_00))->CCharacterSoundManager::Melee(pos);
	}
	else {
		hash = GetBestHashCode(pCVar9->m_characterAnimationType,pCVar9->m_skinGenericAnimType,
														pCVar9->m_animDriveType,pCVar9->m_weaponAnimType,
														pCVar9->m_animPositionType,eAnimType_PushAway,false);
		bVar3 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar3) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar9 = this->m_data;
		}
		else {
			pCVar9 = this->m_data;
		}
		pHVar1 = (pCVar9->m_piAnimControl).m_pPointer;
		new ((void *)(aIStack_3c)) AnimLib__Id(hash);
		{
			HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(aIStack_3c), 0, -1.0f);
			(pCVar9->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(aIStack_3c))->~AnimLib__Id();
		bVar3 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		eVar5 = eAnimType_Undef;
		if (bVar3) {
			pCVar9 = this->m_data;
		}
		else {
			pCVar9 = this->m_data;
			eVar5 = eAnimType_PushAway;
		}
		pCVar9->m_fullBodyAnimType = eVar5;
	}
	if ((g_MeleeAttackedCharacter.m_pPointer != (CCharacter *)nullptr) &&
		(this->m_character != (CCharacter *)nullptr)) {
		((AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b])->MeleePedCallback(CAutoPtr_const_ICharacter_int_{this->m_character}, CAutoPtr_const_ICharacter_int_{g_MeleeAttackedCharacter.m_pPointer});
	}
	g_MeleeAttackedCharacter.m_pPointer = (CCharacter *)nullptr;
	this->m_overlayRequests = eOnFootOverlayRequests_Idle;
	this->m_fullBodyMode = eOnFootFullBodyMode_MeleeMode;
	return;
