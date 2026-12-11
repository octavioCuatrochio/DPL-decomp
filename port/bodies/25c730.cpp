	HAnimControl *pHVar1;
	IVehicle *pIVar2;
	CAutoPtr_IVehicle_int_ piVehicle;
	bool bVar5;
	uint32 hash;
	eAnimType eVar7;
	eCharPositionType eVar8;
	CAutoPtr_const_IVehicleSpecification_int_ this_00;
	EFactoryType EVar9;
	MAv4 MVar10;
	CharacterData *pCVar11;
	float fVar12;
	float fVar13;
	float fVar14;
	float fVar15;
	float fVar16;
	float fVar17;
	float fVar18;
	float fVar19;
	float fVar20;
	float fVar21;
	MAm4 m4TurnMatrix;
	MAm4 MStack_90;
	AnimLib__Id IStack_50;
	AnimLib__Id aIStack_4c [3];

	fVar12 = 0.0f;
	fVar13 = 0.0f;
	fVar14 = 0.0f;
	fVar15 = 0.0f;
	((MAm4 *)(&m4TurnMatrix))->MAm4::setYRotation(this->m_data->m_animLinearRotationY * 0.033333335f);
	pCVar11 = this->m_data;
	MStack_90 = pCVar11->m_m4Matrix * m4TurnMatrix;
	(pCVar11->m_m4Matrix) = MStack_90;
	bVar5 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsFinished();
	if (!bVar5) {
		return;
	}
	pCVar11 = this->m_data;
	if (this->m_requestedDoor == pCVar11->m_door) {
		hash = GetBestHashCode(pCVar11->m_characterAnimationType,pCVar11->m_skinGenericAnimType,
														pCVar11->m_animDriveType,pCVar11->m_weaponAnimType,
														pCVar11->m_animPositionType,eAnimType_BailLoop,false);
		bVar5 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar5) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar11 = this->m_data;
		}
		else {
			pCVar11 = this->m_data;
		}
		pHVar1 = (pCVar11->m_piAnimControl).m_pPointer;
		new ((void *)(&IStack_50)) AnimLib__Id(hash);
		{
			HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(&IStack_50), 0, -1.0f);
			(pCVar11->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(&IStack_50))->~AnimLib__Id();
		bVar5 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		eVar7 = eAnimType_Undef;
		if (bVar5) {
			pCVar11 = this->m_data;
		}
		else {
	LAB_0025c988:
			pCVar11 = this->m_data;
			eVar7 = eAnimType_BailLoop;
		}
	}
	else {
		eVar8 = CharacterData::DoorToVehicleAnimationPosition(this->m_requestedDoor);
		this->m_data->m_animPositionType = eVar8;
		this->m_data->m_door = this->m_requestedDoor;
		pCVar11 = this->m_data;
		hash = GetBestHashCode(pCVar11->m_characterAnimationType,pCVar11->m_skinGenericAnimType,
														pCVar11->m_animDriveType,pCVar11->m_weaponAnimType,
														pCVar11->m_animPositionType,eAnimType_BailLoop,false);
		bVar5 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar5) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar11 = this->m_data;
		}
		else {
			pCVar11 = this->m_data;
		}
		pHVar1 = (pCVar11->m_piAnimControl).m_pPointer;
		new ((void *)(aIStack_4c)) AnimLib__Id(hash);
		{
			HAnimInstance playedAnim = pHVar1->PlayAnimation(*(AnimLib__Id *)(aIStack_4c), 0, -1.0f);
			(pCVar11->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(aIStack_4c))->~AnimLib__Id();
		bVar5 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		eVar7 = eAnimType_Undef;
		if (!bVar5) goto LAB_0025c988;
		pCVar11 = this->m_data;
	}
	pCVar11->m_fullBodyAnimType = eVar7;
	pCVar11 = this->m_data;
	if ((pCVar11->m_requestedVehicle).m_pPointer == (IVehicle *)nullptr) {
		pCVar11->m_animDriveType = None;
		goto LAB_0025cb5c;
	}
	pCVar11->m_animDriveType = None;
	pCVar11 = this->m_data;
	fVar16 = AP_F4((pCVar11->m_animLinearVelocity).m_Vector)[0];
	fVar17 = AP_F4((pCVar11->m_animLinearVelocity).m_Vector)[1];
	fVar18 = AP_F4((pCVar11->m_animLinearVelocity).m_Vector)[2];
	fVar19 = AP_F4((pCVar11->m_animLinearVelocity).m_Vector)[3];
	if (9.9999994e-11f <= fVar16 * fVar16 + fVar17 * fVar17 + fVar18 * fVar18 + fVar19 * fVar19) {
		pIVar2 = (pCVar11->m_requestedVehicle).m_pPointer;
		MVar10 = (pIVar2)->GetVelocity();
		for (int i = 0; i < 4; i++) {
			AP_F4((pCVar11->m_additionalVelocity).m_Vector)[i] = AP_F4(MVar10.m_Vector)[i] * 0.85f;
		}
		pCVar11 = this->m_data;
		if (0.0f <= AP_F4((pCVar11->m_additionalVelocity).m_Vector)[1]) {
			pIVar2 = (pCVar11->m_vehicle).m_pPointer;
			this_00 = (pIVar2)->GetSpecification();
			EVar9 = ((CVehicleSpecification *)((CVehicleSpecification *)this_00.m_pPointer))->CVehicleSpecification::GetHandlingType();
			pCVar11 = this->m_data;
			if (EVar9 == EFactoryType_Bike_Handling) {
				AP_F4((pCVar11->m_additionalVelocity).m_Vector)[1] = 0.0f;
				goto LAB_0025ca78;
			}
		}
		else {
			AP_F4((pCVar11->m_additionalVelocity).m_Vector)[1] = 0.0f;
	LAB_0025ca78:
			pCVar11 = this->m_data;
		}
		fVar19 = AP_F4((pCVar11->m_animLinearVelocity).m_Vector)[1];
		fVar20 = AP_F4((pCVar11->m_animLinearVelocity).m_Vector)[2];
		fVar21 = AP_F4((pCVar11->m_animLinearVelocity).m_Vector)[3];
		fVar16 = AP_F4((pCVar11->m_additionalVelocity).m_Vector)[1];
		fVar17 = AP_F4((pCVar11->m_additionalVelocity).m_Vector)[2];
		fVar18 = AP_F4((pCVar11->m_additionalVelocity).m_Vector)[3];
		AP_F4((pCVar11->m_additionalVelocity).m_Vector)[0] =
				AP_F4((pCVar11->m_additionalVelocity).m_Vector)[0] +
				AP_F4((pCVar11->m_animLinearVelocity).m_Vector)[0] * 30.0f;
		AP_F4((pCVar11->m_additionalVelocity).m_Vector)[1] = fVar16 + fVar19 * 30.0f;
		AP_F4((pCVar11->m_additionalVelocity).m_Vector)[2] = fVar17 + fVar20 * 30.0f;
		AP_F4((pCVar11->m_additionalVelocity).m_Vector)[3] = fVar18 + fVar21 * 30.0f;
		pCVar11 = this->m_data;
		AP_F4((pCVar11->m_animLinearVelocity).m_Vector)[0] = fVar12 - fVar12;
		AP_F4((pCVar11->m_animLinearVelocity).m_Vector)[1] = fVar13 - fVar13;
		AP_F4((pCVar11->m_animLinearVelocity).m_Vector)[2] = fVar14 - fVar14;
		AP_F4((pCVar11->m_animLinearVelocity).m_Vector)[3] = fVar15 - fVar15;
		this->m_data->m_animLinearRotationY = 0.0f;
	}
	else {
		pCVar11->m_animLinearRotationY = 0.0f;
	}
	this->m_flying = true;
	piVehicle.m_pPointer = (this->m_data->m_requestedVehicle).m_pPointer;
	if (piVehicle.m_pPointer == (IVehicle *)nullptr) {
	LAB_0025caf8:
		pCVar11 = this->m_data;
	}
	else if (this->m_data->m_enterExitReason == eChangeVehicle_Bail) {
		if (this->m_ignoreDoor == false) {
			this->EnterExitCloseDoor(piVehicle, this->m_doorPart);
			goto LAB_0025caf8;
		}
		pCVar11 = this->m_data;
	}
	else {
		pCVar11 = this->m_data;
	}
	OnFootStateMachine::ExitVehicleDetach(pCVar11, this->m_character, EDetails_OutOfVehicle_FinishedGettingOut);
	pCVar11 = this->m_data;
	AP_F4((pCVar11->m_animatedAttachOffset).m_Vector)[0] = fVar12 - fVar12;
	AP_F4((pCVar11->m_animatedAttachOffset).m_Vector)[1] = fVar13 - fVar13;
	AP_F4((pCVar11->m_animatedAttachOffset).m_Vector)[2] = fVar14 - fVar14;
	AP_F4((pCVar11->m_animatedAttachOffset).m_Vector)[3] = fVar15 - fVar15;
	pCVar11 = this->m_data;
	AP_F4((pCVar11->m_prevAnimatedAttachOffset).m_Vector)[0] = fVar12 - fVar12;
	AP_F4((pCVar11->m_prevAnimatedAttachOffset).m_Vector)[1] = fVar13 - fVar13;
	AP_F4((pCVar11->m_prevAnimatedAttachOffset).m_Vector)[2] = fVar14 - fVar14;
	AP_F4((pCVar11->m_prevAnimatedAttachOffset).m_Vector)[3] = fVar15 - fVar15;
	this->m_data->m_door = EVehicleDoor_None;
	this->m_doorPart = PST_NONE;
	this->m_doorPosition = 0.0f;
	this->m_ignoreDoor = true;
	this->ForceMatrixUpright();
	LAB_0025cb5c:
	this->m_fullBodyMode = eOnFootFullBodyMode_BailWaitLandMode;
	return;
