	IVehicle *pIVar1;
	HAnimControl *pHVar4;
	bool bVar5;
	CAutoPtr_const_IVehicleSpecification_int_ this_00;
	EFactoryType EVar6;
	eAnimType eVar7;
	eCharPositionType eVar8;
	CAutoPtr_IHandling_int_ CVar9;
	uint32 hash;
	CharacterData *pCVar11;
	float fVar12;
	MAreal MVar13;
	float fVar14;
	float fVar15;
	float fVar16;
	float fVar17;
	HAnimInstance aHStack_50 [2];
	AnimLib__Id IStack_40;
	AnimLib__Id IStack_3c;
	AnimLib__Id aIStack_38 [2];

	fVar14 = 0.0f;
	fVar15 = 0.0f;
	fVar16 = 0.0f;
	fVar17 = 0.0f;
	pIVar1 = (this->m_data->m_vehicle).m_pPointer;
	MVar13 = (pIVar1)->GetSpeed();
	fVar12 = ABS(MVar13);
	if (fVar12 < 5.81152f) {
		this->m_bailDamage = 0.0f;
	}
	else if (8.940801f <= fVar12) {
		if (17.881601f <= fVar12) {
			if (fVar12 < 26.822401f) {
				this->m_bailDamage = 0.1f;
			}
			else {
				this->m_bailDamage = 0.25f;
			}
		}
		else {
			this->m_bailDamage = 0.05f;
		}
	}
	else {
		this->m_bailDamage = 0.025f;
	}
	this->m_animsArray[0] = eAnimType_End;
	this->m_isBailingTumblingTimer = -2;
	this->m_animArrayIndex = 0;
	pIVar1 = (this->m_data->m_vehicle).m_pPointer;
	this_00 = (pIVar1)->GetSpecification();
	EVar6 = ((CVehicleSpecification *)((CVehicleSpecification *)this_00.m_pPointer))->CVehicleSpecification::GetHandlingType();
	if (EVar6 != EFactoryType_Bike_Handling) {
		pCVar11 = this->m_data;
		hash = GetBestHashCode(pCVar11->m_characterAnimationType,pCVar11->m_skinGenericAnimType,
														pCVar11->m_animDriveType,pCVar11->m_weaponAnimType,
														pCVar11->m_animPositionType,eAnimType_Bail,false);
		bVar5 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar5) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar11 = this->m_data;
		}
		else {
			pCVar11 = this->m_data;
		}
		pHVar4 = (pCVar11->m_piAnimControl).m_pPointer;
		new ((void *)(aIStack_38)) AnimLib__Id(hash);
		{
			HAnimInstance playedAnim = pHVar4->PlayAnimation(*(AnimLib__Id *)(aIStack_38), 0, -1.0f);
			(pCVar11->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(aIStack_38))->~AnimLib__Id();
		bVar5 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		if (bVar5) {
			this->m_data->m_fullBodyAnimType = eAnimType_Undef;
		}
		else {
			this->m_data->m_fullBodyAnimType = eAnimType_Bail;
		}
		goto LAB_0025c69c;
	}
	if (this->m_requestedDoor == EVehicleDoor_FrontLeft) {
		pCVar11 = this->m_data;
		hash = GetBestHashCode(pCVar11->m_characterAnimationType,pCVar11->m_skinGenericAnimType,
														pCVar11->m_animDriveType,pCVar11->m_weaponAnimType,
														pCVar11->m_animPositionType,eAnimType_BikeBailLeft,false);
		bVar5 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar5) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar11 = this->m_data;
		}
		else {
			pCVar11 = this->m_data;
		}
		pHVar4 = (pCVar11->m_piAnimControl).m_pPointer;
		new ((void *)(&IStack_40)) AnimLib__Id(hash);
		{
			HAnimInstance playedAnim = pHVar4->PlayAnimation(*(AnimLib__Id *)(&IStack_40), 0, -1.0f);
			(pCVar11->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(&IStack_40))->~AnimLib__Id();
		bVar5 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		if (bVar5) {
			pCVar11 = this->m_data;
	LAB_0025c558:
			pCVar11->m_fullBodyAnimType = eAnimType_Undef;
		}
		else {
			pCVar11 = this->m_data;
			eVar7 = eAnimType_BikeBailLeft;
	LAB_0025c564:
			pCVar11->m_fullBodyAnimType = eVar7;
		}
	}
	else if (this->m_requestedDoor == EVehicleDoor_FrontRight) {
		pCVar11 = this->m_data;
		hash = GetBestHashCode(pCVar11->m_characterAnimationType,pCVar11->m_skinGenericAnimType,
														pCVar11->m_animDriveType,pCVar11->m_weaponAnimType,
														pCVar11->m_animPositionType,eAnimType_BikeBailRight,false);
		bVar5 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar5) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar11 = this->m_data;
		}
		else {
			pCVar11 = this->m_data;
		}
		pHVar4 = (pCVar11->m_piAnimControl).m_pPointer;
		new ((void *)(&IStack_3c)) AnimLib__Id(hash);
		{
			HAnimInstance playedAnim = pHVar4->PlayAnimation(*(AnimLib__Id *)(&IStack_3c), 0, -1.0f);
			(pCVar11->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(&IStack_3c))->~AnimLib__Id();
		bVar5 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		if (!bVar5) {
			pCVar11 = this->m_data;
			eVar7 = eAnimType_BikeBailRight;
			goto LAB_0025c564;
		}
		pCVar11 = this->m_data;
		goto LAB_0025c558;
	}
	eVar8 = CharacterData::DoorToVehicleAnimationPosition(this->m_requestedDoor);
	this->m_data->m_animPositionType = eVar8;
	this->m_data->m_door = this->m_requestedDoor;
	pIVar1 = (this->m_data->m_vehicle).m_pPointer;
	CVar9 = (pIVar1)->GetHandling();
	((CVar9.m_pPointer))->MsgBikeRiderBailed();
	LAB_0025c69c:
	this->SetVelocityFromAnim(true, true);
	this->SetRotationFromAnim();
	CharacterData::GetAnimationEventTime(this->m_data,this->m_data->m_fullBodyAnimType,0x90);
	this->m_animEnterExitArrayIndex = -1;
	pCVar11 = this->m_data;
	AP_F4((pCVar11->m_animatedAttachOffset).m_Vector)[0] = fVar14 - fVar14;
	AP_F4((pCVar11->m_animatedAttachOffset).m_Vector)[1] = fVar15 - fVar15;
	AP_F4((pCVar11->m_animatedAttachOffset).m_Vector)[2] = fVar16 - fVar16;
	AP_F4((pCVar11->m_animatedAttachOffset).m_Vector)[3] = fVar17 - fVar17;
	pCVar11 = this->m_data;
	AP_F4((pCVar11->m_prevAnimatedAttachOffset).m_Vector)[0] = fVar14 - fVar14;
	AP_F4((pCVar11->m_prevAnimatedAttachOffset).m_Vector)[1] = fVar15 - fVar15;
	AP_F4((pCVar11->m_prevAnimatedAttachOffset).m_Vector)[2] = fVar16 - fVar16;
	AP_F4((pCVar11->m_prevAnimatedAttachOffset).m_Vector)[3] = fVar17 - fVar17;
	pCVar11 = this->m_data;
	AP_F4((pCVar11->m_requestedCentre).m_Vector)[0] = fVar14 - fVar14;
	AP_F4((pCVar11->m_requestedCentre).m_Vector)[1] = fVar15 - fVar15;
	AP_F4((pCVar11->m_requestedCentre).m_Vector)[2] = fVar16 - fVar16;
	AP_F4((pCVar11->m_requestedCentre).m_Vector)[3] = fVar17 - fVar17;
	this->m_fullBodyMode = eOnFootFullBodyMode_BailMode;
	return;
