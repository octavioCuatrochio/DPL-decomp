	HAnimControl *id;
	bool bVar2;
	uint32 hash_code;
	eAnimType eVar3;
	MAv4 MVar4;
	CharacterData *pCVar5;
	float fVar6;
	float fVar7;
	float fVar8;
	float fVar9;
	uint8_t auStack_d0 [16];
	MAm4 mat;
	AnimLib__Id aIStack_40 [4];

	fVar9 = 1.0f;
	fVar8 = 0.0f;
	fVar7 = 0.0f;
	fVar6 = 0.0f;
	pCVar5 = this->m_data;
	hash_code = GetBestHashCode(pCVar5->m_characterAnimationType,pCVar5->m_skinGenericAnimType,
															pCVar5->m_animDriveType,pCVar5->m_weaponAnimType,
															pCVar5->m_animPositionType,eAnimType_DryOff,false);
	bVar2 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	if (bVar2) {
		((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
		this->m_data->m_fullBodyAnimType = eAnimType_None;
		pCVar5 = this->m_data;
	}
	else {
		pCVar5 = this->m_data;
	}
	id = (pCVar5->m_piAnimControl).m_pPointer;
	new ((void *)(aIStack_40)) AnimLib__Id(hash_code);
	{
		HAnimInstance playedAnim = id->PlayAnimation(*(AnimLib__Id *)(aIStack_40), 0, -1.0f);
		(pCVar5->m_fullBodyAnim).operator=(playedAnim);
	}
	((AnimLib__Id *)(aIStack_40))->~AnimLib__Id();
	bVar2 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
	eVar3 = eAnimType_Undef;
	if (bVar2) {
		pCVar5 = this->m_data;
	}
	else {
		pCVar5 = this->m_data;
		eVar3 = eAnimType_DryOff;
	}
	pCVar5->m_fullBodyAnimType = eVar3;
	this->SetIdleOverlayMode();
	((CCharacterSoundManager *)(_7hamster_g_aSingletons[0x60]))->CCharacterSoundManager::PlayCharacterSound(CAutoPtr_const_CCharacter_int_{this->m_character}, 6);
	this->m_fullBodyMode = eOnFootFullBodyMode_DryOffMode;
	AP_F4(mat.m_Matrix.col[3])[0] = fVar6 * fVar6;
	AP_F4(mat.m_Matrix.col[3])[1] = fVar7 * fVar7;
	AP_F4(mat.m_Matrix.col[3])[2] = fVar8 * fVar8;
	AP_F4(mat.m_Matrix.col[3])[3] = fVar9 * fVar9;
	AP_F4(mat.m_Matrix.col[0])[0] = fVar9;
	AP_F4(mat.m_Matrix.col[0])[1] = fVar6;
	AP_F4(mat.m_Matrix.col[0])[2] = fVar7;
	AP_F4(mat.m_Matrix.col[0])[3] = fVar8;
	AP_F4(mat.m_Matrix.col[1])[0] = fVar8;
	AP_F4(mat.m_Matrix.col[1])[1] = fVar9;
	AP_F4(mat.m_Matrix.col[1])[2] = fVar6;
	AP_F4(mat.m_Matrix.col[1])[3] = fVar7;
	AP_F4(mat.m_Matrix.col[2])[0] = fVar7;
	AP_F4(mat.m_Matrix.col[2])[1] = fVar8;
	AP_F4(mat.m_Matrix.col[2])[2] = fVar9;
	AP_F4(mat.m_Matrix.col[2])[3] = fVar6;
	MVar4 = (this->m_character)->GetPosition();
	AP_F4(mat.m_Matrix.col[3])[0] = AP_F4(MVar4.m_Vector)[0];
	AP_F4(mat.m_Matrix.col[3])[2] = AP_F4(MVar4.m_Vector)[2];
	AP_F4(mat.m_Matrix.col[3])[3] = AP_F4(MVar4.m_Vector)[3];
	AP_F4(mat.m_Matrix.col[3])[1] = AP_F4(MVar4.m_Vector)[1] + 1.0f;
	((CParticleEffectManager *)(_7hamster_g_aSingletons[0x7a]))->AddOneShotParticleEffect((Type)0x168d0a9f, mat);
	return;
