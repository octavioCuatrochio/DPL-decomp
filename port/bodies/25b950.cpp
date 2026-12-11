	HAnimControl *id;
	IVehicle *pIVar3;
	bool bVar6;
	uint32 hash_code;
	eAnimType eVar7;
	CAutoPtr_IVehicle_int_ CVar8;
	CAutoPtr_const_IVehicleSpecification_int_ CVar9;
	HAnimClip clip;
	long lVar11;
	MAv4 MVar12;
	CharacterData *pCVar13;
	MAreal MVar14;
	float fVar15;
	float fVar16;
	float fVar17;
	float fVar18;
	float fVar19;
	float fVar20;
	float fVar21;
	uint8_t auStack_c0 [16];
	AnimLib__Id hijackId;
	HAnimClip hijackClip;
	MAm4 m4Root;
	AnimLib__Id IStack_60;
	HAnimClip HStack_5c;
	HAnimClip aHStack_58 [2];
	MAv4 velocity;

	fVar15 = 0.0f;
	fVar16 = 0.0f;
	fVar17 = 0.0f;
	fVar18 = 0.0f;
	this->m_animsArray[0] = eAnimType_End;
	this->m_animArrayIndex = 0;
	this->m_animEnterExitArrayIndex = -1;
	pCVar13 = this->m_data;
	hash_code = GetBestHashCode(pCVar13->m_characterAnimationType,pCVar13->m_skinGenericAnimType,
															pCVar13->m_animDriveType,pCVar13->m_weaponAnimType,
															pCVar13->m_animPositionType,eAnimType_BikeDie,false);
	bVar6 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	if (bVar6) {
		((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
		this->m_data->m_fullBodyAnimType = eAnimType_None;
		pCVar13 = this->m_data;
	}
	else {
		pCVar13 = this->m_data;
	}
	id = (pCVar13->m_piAnimControl).m_pPointer;
	new ((void *)(&IStack_60)) AnimLib__Id(hash_code);
	{
		HAnimInstance playedAnim = id->PlayAnimation(*(AnimLib__Id *)(&IStack_60), 0, -1.0f);
		(pCVar13->m_fullBodyAnim).operator=(playedAnim);
	}
	((AnimLib__Id *)(&IStack_60))->~AnimLib__Id();
	bVar6 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
	eVar7 = eAnimType_Undef;
	if (bVar6) {
		pCVar13 = this->m_data;
	}
	else {
		pCVar13 = this->m_data;
		eVar7 = eAnimType_BikeDie;
	}
	pCVar13->m_fullBodyAnimType = eVar7;
	((CCharacterSoundManager *)(_7hamster_g_aSingletons[0x60]))->CCharacterSoundManager::Kicked(AP_VEC<MAv4>((this->m_data->m_m4Matrix).m_Matrix.col[3]));
	((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::SetPlaybackSpeed(1.0f);
	this->SetVelocityFromAnim(true, true);
	pCVar13 = this->m_data;
	fVar19 = AP_F4((pCVar13->m_animLinearVelocity).m_Vector)[1];
	fVar20 = AP_F4((pCVar13->m_animLinearVelocity).m_Vector)[2];
	fVar21 = AP_F4((pCVar13->m_animLinearVelocity).m_Vector)[3];
	AP_F4((pCVar13->m_animLinearVelocity).m_Vector)[0] = AP_F4((pCVar13->m_animLinearVelocity).m_Vector)[0] * 1.5f;
	AP_F4((pCVar13->m_animLinearVelocity).m_Vector)[1] = fVar19 * 1.5f;
	AP_F4((pCVar13->m_animLinearVelocity).m_Vector)[2] = fVar20 * 1.5f;
	AP_F4((pCVar13->m_animLinearVelocity).m_Vector)[3] = fVar21 * 1.5f;
	pCVar13 = this->m_data;
	if (pCVar13->m_eRoleInLife == eCharacterRole_Player) {
		AP_F4((pCVar13->m_animatedAttachOffset).m_Vector)[0] = fVar15 - fVar15;
		AP_F4((pCVar13->m_animatedAttachOffset).m_Vector)[1] = fVar16 - fVar16;
		AP_F4((pCVar13->m_animatedAttachOffset).m_Vector)[2] = fVar17 - fVar17;
		AP_F4((pCVar13->m_animatedAttachOffset).m_Vector)[3] = fVar18 - fVar18;
		pCVar13 = this->m_data;
		AP_F4((pCVar13->m_prevAnimatedAttachOffset).m_Vector)[0] = fVar15 - fVar15;
		AP_F4((pCVar13->m_prevAnimatedAttachOffset).m_Vector)[1] = fVar16 - fVar16;
		AP_F4((pCVar13->m_prevAnimatedAttachOffset).m_Vector)[2] = fVar17 - fVar17;
		AP_F4((pCVar13->m_prevAnimatedAttachOffset).m_Vector)[3] = fVar18 - fVar18;
	}
	else {
		CVar8 = (this->m_character)->GetVehicle();
		CVar9 = ((CVar8.m_pPointer))->GetSpecification();
		lVar11 = (long)(CVar9.m_pPointer)->GetDriveType();
		if (lVar11 == 0xd) {
			bVar6 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
			if (bVar6) {
				HStack_5c = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::GetClip(0);
				hijackId.m_hashedName = ((HAnimClip *)(&HStack_5c))->HAnimClip::GetId().m_hashedName;
				((HAnimClip *)(&HStack_5c))->~HAnimClip();
				clip = ((HAnimSystem *)(_7hamster_g_aSingletons[0x1a]))->HAnimSystem::GetClip(hijackId);
				hijackClip.m_piClipIndex = clip.m_piClipIndex;
				aHStack_58[0] = clip;
				MVar14 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::GetClipTime(0);
				m4Root = this->m_character->GetAnimationRootMatrix(clip, MVar14);
				((HAnimClip *)(aHStack_58))->~HAnimClip();
				pCVar13 = this->m_data;
				for (int i = 0; i < 4; i++) {
					AP_F4((pCVar13->m_animatedAttachOffset).m_Vector)[i] = AP_F4(m4Root.m_Matrix.col[3])[i];
				}
				pCVar13 = this->m_data;
				fVar19 = AP_F4((pCVar13->m_animatedAttachOffset).m_Vector)[1];
				fVar20 = AP_F4((pCVar13->m_animatedAttachOffset).m_Vector)[2];
				AP_F4((pCVar13->m_animatedAttachOffset).m_Vector)[0] =
						AP_F4((pCVar13->m_animatedAttachOffset).m_Vector)[0];
				AP_F4((pCVar13->m_animatedAttachOffset).m_Vector)[1] = fVar19;
				AP_F4((pCVar13->m_animatedAttachOffset).m_Vector)[2] = fVar20;
				AP_F4((pCVar13->m_animatedAttachOffset).m_Vector)[3] = fVar18 - fVar18;
				pCVar13 = this->m_data;
				pCVar13->m_prevAnimatedAttachOffset = pCVar13->m_animatedAttachOffset;
				((HAnimClip *)(&hijackClip))->~HAnimClip();
				((AnimLib__Id *)(&hijackId))->~AnimLib__Id();
				pCVar13 = this->m_data;
				goto LAB_0025bc3c;
			}
			pCVar13 = this->m_data;
		}
		else {
			pCVar13 = this->m_data;
		}
		AP_F4((pCVar13->m_animatedAttachOffset).m_Vector)[0] = fVar15 - fVar15;
		AP_F4((pCVar13->m_animatedAttachOffset).m_Vector)[1] = fVar16 - fVar16;
		AP_F4((pCVar13->m_animatedAttachOffset).m_Vector)[2] = fVar17 - fVar17;
		AP_F4((pCVar13->m_animatedAttachOffset).m_Vector)[3] = fVar18 - fVar18;
		pCVar13 = this->m_data;
		AP_F4((pCVar13->m_prevAnimatedAttachOffset).m_Vector)[0] = fVar15 - fVar15;
		AP_F4((pCVar13->m_prevAnimatedAttachOffset).m_Vector)[1] = fVar16 - fVar16;
		AP_F4((pCVar13->m_prevAnimatedAttachOffset).m_Vector)[2] = fVar17 - fVar17;
		AP_F4((pCVar13->m_prevAnimatedAttachOffset).m_Vector)[3] = fVar18 - fVar18;
	}
	pCVar13 = this->m_data;
	LAB_0025bc3c:
	AP_F4((pCVar13->m_requestedCentre).m_Vector)[0] = fVar15 - fVar15;
	AP_F4((pCVar13->m_requestedCentre).m_Vector)[1] = fVar16 - fVar16;
	AP_F4((pCVar13->m_requestedCentre).m_Vector)[2] = fVar17 - fVar17;
	AP_F4((pCVar13->m_requestedCentre).m_Vector)[3] = fVar18 - fVar18;
	MVar12 = (this->m_character)->GetHeadingVector();
	pCVar13 = this->m_data;
	for (int i = 0; i < 4; i++) {
		AP_F4(velocity.m_Vector)[i] = AP_F4(MVar12.m_Vector)[i];
	}
	pIVar3 = (pCVar13->m_vehicle).m_pPointer;
	MVar14 = (pIVar3)->GetSpeed();
	fVar15 = ABS(MVar14);
	for (int i = 0; i < 4; i++) {
		AP_F4((pCVar13->m_additionalVelocity).m_Vector)[i] = AP_F4(velocity.m_Vector)[i] * fVar15 * 0.55f;
	}
	if (AP_F4((this->m_data->m_additionalVelocity).m_Vector)[1] < 0.0f) {
		AP_F4((this->m_data->m_additionalVelocity).m_Vector)[1] = 0.0f;
	}
	this->m_flying = true;
	OnFootStateMachine::ExitVehicleDetach(this->m_data, this->m_character, EDetails_OutOfVehicle_FinishedGettingOut);
	this->m_requestedDoor = EVehicleDoor_Undef;
	this->m_data->m_door = EVehicleDoor_None;
	this->m_doorPosition = 0.0f;
	this->m_ignoreDoor = true;
	this->m_doorPart = PST_NONE;
	this->ForceMatrixUpright();
	this->m_data->m_enterExitReason = eChangeVehicle_ForcedExit;
	this->m_fullBodyMode = eOnFootFullBodyMode_BikeHijackMode;
	return;
