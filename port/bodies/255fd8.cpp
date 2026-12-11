	ICharacter *pIVar1;
	HAnimControl *pHVar2;
	IVehicle *pIVar4;
	eAnimType animType;
	bool bVar6;
	MAv4ref v4Offset;
	bool bVar7;
	bool bVar8;
	int hash;
	eCharPositionType eVar10;
	CAutoPtr_IVehicle_int_ CVar11;
	CAutoPtr_IVehicle_int_ CVar12;
	CAutoPtr_ICharacter_int_ CVar13;
	EEnterExitVehicleReason EVar14;
	MAv4 *pMVar15;
	CAutoPtr_const_IVehicleSpecification_int_ CVar16;
	EFactoryType EVar17;
	uint32 hash_code;
	ulong uVar19;
	MAv4 abortVelocity;
	CCharacter *pCVar24;
	EVehicleDoor door;
	float fVar25;
	float fVar26;
	float fVar27;
	float fVar28;
	float fVar29;
	float fVar30;
	float fVar31;
	float fVar32;
	float fVar33;
	float fVar34;
	float fVar35;
	CharacterData *pCVar37;
	bool bNoWeapon;
	MAreal MVar38;
	float fVar39;
	float fVar40;
	float fVar41;
	float fVar42;
	MAm4 vehicleMat;
	MAv4 offset;
	sSimpleInstruction_eMsgDriverEnterVehicle_ msg;
	MAv4 v4AnimationOffset;
	AnimLib__Id aIStack_60 [4];

	fVar42 = 1.0f;
	fVar41 = 0.0f;
	fVar40 = 0.0f;
	fVar39 = 0.0f;
	bVar7 = (&this->m_data->m_overlayAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	if (bVar7) {
		bVar7 = ((HAnimInstance *)(&this->m_data->m_overlayAnim))->HAnimInstance::IsFinished();
		if (bVar7) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::RemoveAnimation(this->m_data->m_overlayAnim, 0.2f);
			this->m_data->m_overlayAnimType = eAnimType_None;
			pCVar24 = this->m_character;
		}
		else {
			pCVar24 = this->m_character;
		}
	}
	else {
		pCVar24 = this->m_character;
	}
	bVar7 = (pCVar24)->IsDead();
	if ((bVar7) && (bVar7 = this->IsOnFloor(), bVar7)) {
		OnFootStateMachine::ExitVehicleDetach(this->m_data, this->m_character, EDetails_OutOfVehicle_AbortedGettingIn);
		this->m_requestedDoor = EVehicleDoor_Undef;
		this->m_animEnterExitArrayIndex = -1;
		this->m_data->m_door = EVehicleDoor_None;
		this->m_doorPart = PST_NONE;
		this->m_doorPosition = 0.0f;
		this->m_ignoreDoor = true;
		this->SetDeadMode();
		return;
	}
	bVar7 = this->IsOnFloor();
	if (bVar7) {
		CVar11.m_pPointer = (this->m_data->m_requestedVehicle).m_pPointer;
		bVar7 = this->IsEnterExitVehicleStationary(CVar11);
		if (bVar7) {
			pCVar37 = this->m_data;
		}
		else {
			abortVelocity =
					((CVar11.m_pPointer))->GetVelocity();
			bVar7 = this->EnterExitVehicleAbort(abortVelocity, false);
			if (bVar7) {
				this->ForceMatrixUpright();
				pCVar37 = this->m_data;
				bVar7 = true;
				fVar25 = AP_F4((pCVar37->m_m4Matrix).m_Matrix.col[0])[1];
				fVar26 = AP_F4((pCVar37->m_m4Matrix).m_Matrix.col[0])[2];
				fVar27 = AP_F4((pCVar37->m_m4Matrix).m_Matrix.col[0])[3];
				fVar28 = AP_F4((pCVar37->m_m4Matrix).m_Matrix.col[1])[0];
				fVar29 = AP_F4((pCVar37->m_m4Matrix).m_Matrix.col[1])[1];
				fVar30 = AP_F4((pCVar37->m_m4Matrix).m_Matrix.col[1])[2];
				fVar31 = AP_F4((pCVar37->m_m4Matrix).m_Matrix.col[1])[3];
				fVar32 = AP_F4((pCVar37->m_m4Matrix).m_Matrix.col[2])[0];
				fVar33 = AP_F4((pCVar37->m_m4Matrix).m_Matrix.col[2])[1];
				fVar34 = AP_F4((pCVar37->m_m4Matrix).m_Matrix.col[2])[2];
				fVar35 = AP_F4((pCVar37->m_m4Matrix).m_Matrix.col[2])[3];
				fVar39 = AP_F4((pCVar37->m_m4Matrix).m_Matrix.col[3])[0];
				fVar40 = AP_F4((pCVar37->m_m4Matrix).m_Matrix.col[3])[1];
				fVar41 = AP_F4((pCVar37->m_m4Matrix).m_Matrix.col[3])[2];
				fVar42 = AP_F4((pCVar37->m_m4Matrix).m_Matrix.col[3])[3];
				AP_F4((pCVar37->m_m4PreviousMatrix).m_Matrix.col[0])[0] = AP_F4((pCVar37->m_m4Matrix).m_Matrix.col[0])[0];
				AP_F4((pCVar37->m_m4PreviousMatrix).m_Matrix.col[0])[1] = fVar25;
				AP_F4((pCVar37->m_m4PreviousMatrix).m_Matrix.col[0])[2] = fVar26;
				AP_F4((pCVar37->m_m4PreviousMatrix).m_Matrix.col[0])[3] = fVar27;
				AP_F4((pCVar37->m_m4PreviousMatrix).m_Matrix.col[3])[0] = fVar39;
				AP_F4((pCVar37->m_m4PreviousMatrix).m_Matrix.col[3])[1] = fVar40;
				AP_F4((pCVar37->m_m4PreviousMatrix).m_Matrix.col[3])[2] = fVar41;
				AP_F4((pCVar37->m_m4PreviousMatrix).m_Matrix.col[3])[3] = fVar42;
				AP_F4((pCVar37->m_m4PreviousMatrix).m_Matrix.col[1])[0] = fVar28;
				AP_F4((pCVar37->m_m4PreviousMatrix).m_Matrix.col[1])[1] = fVar29;
				AP_F4((pCVar37->m_m4PreviousMatrix).m_Matrix.col[1])[2] = fVar30;
				AP_F4((pCVar37->m_m4PreviousMatrix).m_Matrix.col[1])[3] = fVar31;
				AP_F4((pCVar37->m_m4PreviousMatrix).m_Matrix.col[2])[0] = fVar32;
				AP_F4((pCVar37->m_m4PreviousMatrix).m_Matrix.col[2])[1] = fVar33;
				AP_F4((pCVar37->m_m4PreviousMatrix).m_Matrix.col[2])[2] = fVar34;
				AP_F4((pCVar37->m_m4PreviousMatrix).m_Matrix.col[2])[3] = fVar35;
				goto LAB_00256b38;
			}
			pCVar37 = this->m_data;
		}
	}
	else {
		pCVar37 = this->m_data;
	}
	bVar7 = ((HAnimInstance *)(&pCVar37->m_fullBodyAnim))->HAnimInstance::IsFinished();
	if (!bVar7) {
		return;
	}
	hash = this->m_animArrayIndex + 1;
	this->m_animArrayIndex = hash;
	if (this->m_animEnterExitArrayIndex == hash) {
		MVar38 = CharacterData::GetAnimationEventTime(this->m_data,this->m_animsArray[this->m_animEnterExitArrayIndex],0x90);
		if ((MVar38 < 0.0f) || (0.5f < MVar38)) {
			this->m_animEnterExitArrayIndex = -1;
			goto LAB_002561e0;
		}
		hash = this->m_animArrayIndex;
	}
	else {
	LAB_002561e0:
		hash = this->m_animArrayIndex;
	}
	if (this->m_animsArray[hash] == eAnimType_Shuffle) {
		pCVar37 = this->m_data;
		if ((pCVar37->m_previousDriver).m_pPointer == (ICharacter *)nullptr) {
			if ((pCVar37->m_willEnter.m_drive != 0) && (this->m_requestedDoor == EVehicleDoor_FrontRight)) {
				pIVar4 = (pCVar37->m_requestedVehicle).m_pPointer;
				CVar13 = (pIVar4)->GetDriver()
				;
				(this->m_data->m_previousDriver).m_pPointer = CVar13.m_pPointer;
			}
		}
		else {
			pIVar4 = (pCVar37->m_requestedVehicle).m_pPointer;
			CVar13 = (pIVar4)->GetDriver();
			if (CVar13.m_pPointer != (this->m_data->m_previousDriver).m_pPointer) {
				(this->m_data->m_previousDriver).m_pPointer = CVar13.m_pPointer;
			}
		}
		this->KickOutPreviousDriver(true);
		if (this->m_data->m_health == 0.0f) {
			hash = this->m_animArrayIndex;
			if (this->m_data->m_eRoleInLife == eCharacterRole_Player) {
				this->m_animsArray[hash] = eAnimType_End;
				pCVar37 = this->m_data;
				pCVar37->m_willEnter.m_drive = 0;
				hash = this->m_animArrayIndex;
			}
		}
		else {
			hash = this->m_animArrayIndex;
		}
	}
	else {
		hash = this->m_animArrayIndex;
	}
	if (this->m_animsArray[hash] != eAnimType_End) {
		AP_F4(v4AnimationOffset.m_Vector)[0] = fVar39 - fVar39;
		AP_F4(v4AnimationOffset.m_Vector)[1] = fVar40 - fVar40;
		AP_F4(v4AnimationOffset.m_Vector)[2] = fVar41 - fVar41;
		AP_F4(v4AnimationOffset.m_Vector)[3] = fVar42 - fVar42;
		pIVar4 = (this->m_data->m_requestedVehicle).m_pPointer;
		CVar16 = (pIVar4)->GetSpecification();
		EVar17 = ((CVehicleSpecification *)((CVehicleSpecification *)CVar16.m_pPointer))->CVehicleSpecification::GetHandlingType();
		if (EVar17 == EFactoryType_Bike_Handling) {
			if ((uint)(this->m_animsArray[this->m_animArrayIndex] + ~eAnimType_Hijack) < 2) {
				this->SetupGetInUprightBike(v4AnimationOffset, this->m_animsArray[this->m_animArrayIndex]);
			}
			hash = this->m_animArrayIndex;
		}
		else {
			hash = this->m_animArrayIndex;
			if ((this->m_animsArray[hash + 1] == eAnimType_End) ||
				(this->m_animsArray[hash + 1] == eAnimType_Shuffle)) {
				door = EVehicleDoor_FrontLeft;
				if (this->m_animsArray[hash] != eAnimType_Shuffle) {
					door = this->m_requestedDoor;
				}
				this->SetupGetInUprightCar(v4AnimationOffset, door, this->m_animsArray[hash], eAnimType_Undef)
				;
				hash = this->m_animArrayIndex;
			}
			else {
				hash = this->m_animArrayIndex;
			}
		}
		pCVar37 = this->m_data;
		animType = this->m_animsArray[hash];
		hash_code = GetBestHashCode(pCVar37->m_characterAnimationType,pCVar37->m_skinGenericAnimType,
																pCVar37->m_animDriveType,pCVar37->m_weaponAnimType,
																pCVar37->m_animPositionType,animType,false);
		bVar7 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar7) {
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
			this->m_data->m_fullBodyAnimType = eAnimType_None;
			pCVar37 = this->m_data;
		}
		else {
			pCVar37 = this->m_data;
		}
		pHVar2 = (pCVar37->m_piAnimControl).m_pPointer;
		new ((void *)(aIStack_60)) AnimLib__Id(hash_code);
		{
			HAnimInstance playedAnim = pHVar2->PlayAnimation(*(AnimLib__Id *)(aIStack_60), 0, -1.0f);
			(pCVar37->m_fullBodyAnim).operator=(playedAnim);
		}
		((AnimLib__Id *)(aIStack_60))->~AnimLib__Id();
		bVar7 = ((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::IsUnstarted();
		if (bVar7) {
			this->m_data->m_fullBodyAnimType = eAnimType_Undef;
		}
		else {
			this->m_data->m_fullBodyAnimType = animType;
		}
		bVar7 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
		if (bVar7) {
			((HAnimInstance *)(&this->m_data->m_fullBodyAnim))->HAnimInstance::SetPlaybackSpeed(1.0f);
			pCVar37 = this->m_data;
		}
		else {
			pCVar37 = this->m_data;
		}
		AP_F4(v4Offset.m_Vector)[1] = AP_F4(v4AnimationOffset.m_Vector)[1];
		AP_F4(v4Offset.m_Vector)[0] = AP_F4(v4AnimationOffset.m_Vector)[0];
		AP_F4(v4Offset.m_Vector)[2] = AP_F4(v4AnimationOffset.m_Vector)[2];
		AP_F4(v4Offset.m_Vector)[3] = AP_F4(v4AnimationOffset.m_Vector)[3];
		this->SetVelocityFromAnimWithOffset(v4Offset, pCVar37->m_bAnimLinearIsWorld, true);
		this->SetRotationFromAnim();
		return;
	}
	pCVar37 = this->m_data;
	pIVar1 = (pCVar37->m_previousDriver).m_pPointer;
	bVar7 = false;
	if (pIVar1 != (ICharacter *)nullptr) {
		bVar7 = (pIVar1)->IsDead();
		pCVar37 = this->m_data;
	}
	bVar6 = false;
	(pCVar37->m_previousDriver).m_pPointer = (ICharacter *)nullptr;
	bNoWeapon = true;
	this->m_ignoreDoor = true;
	this->m_doorPart = PST_NONE;
	this->m_doorPosition = 0.0f;
	this->m_animEnterExitArrayIndex = -1;
	this->m_animArrayIndex = -1;
	pCVar37 = this->m_data;
	AP_F4((pCVar37->m_animLinearVelocity).m_Vector)[0] = fVar39 - fVar39;
	AP_F4((pCVar37->m_animLinearVelocity).m_Vector)[1] = fVar40 - fVar40;
	AP_F4((pCVar37->m_animLinearVelocity).m_Vector)[2] = fVar41 - fVar41;
	AP_F4((pCVar37->m_animLinearVelocity).m_Vector)[3] = fVar42 - fVar42;
	pCVar37 = this->m_data;
	AP_F4((pCVar37->m_animatedAttachOffset).m_Vector)[0] = fVar39 - fVar39;
	AP_F4((pCVar37->m_animatedAttachOffset).m_Vector)[1] = fVar40 - fVar40;
	AP_F4((pCVar37->m_animatedAttachOffset).m_Vector)[2] = fVar41 - fVar41;
	AP_F4((pCVar37->m_animatedAttachOffset).m_Vector)[3] = fVar42 - fVar42;
	pCVar37 = this->m_data;
	AP_F4((pCVar37->m_prevAnimatedAttachOffset).m_Vector)[0] = fVar39 - fVar39;
	AP_F4((pCVar37->m_prevAnimatedAttachOffset).m_Vector)[1] = fVar40 - fVar40;
	AP_F4((pCVar37->m_prevAnimatedAttachOffset).m_Vector)[2] = fVar41 - fVar41;
	AP_F4((pCVar37->m_prevAnimatedAttachOffset).m_Vector)[3] = fVar42 - fVar42;
	pCVar37 = this->m_data;
	AP_F4((pCVar37->m_requestedOffset).m_Vector)[0] = fVar39 - fVar39;
	AP_F4((pCVar37->m_requestedOffset).m_Vector)[1] = fVar40 - fVar40;
	AP_F4((pCVar37->m_requestedOffset).m_Vector)[2] = fVar41 - fVar41;
	AP_F4((pCVar37->m_requestedOffset).m_Vector)[3] = fVar42 - fVar42;
	pCVar37 = this->m_data;
	AP_F4((pCVar37->m_requestedUp).m_Vector)[0] = fVar39 - fVar39;
	AP_F4((pCVar37->m_requestedUp).m_Vector)[1] = fVar40 - fVar40;
	AP_F4((pCVar37->m_requestedUp).m_Vector)[2] = fVar41 - fVar41;
	AP_F4((pCVar37->m_requestedUp).m_Vector)[3] = fVar42 - fVar42;
	pCVar37 = this->m_data;
	AP_F4((pCVar37->m_requestedHeading).m_Vector)[0] = fVar39 - fVar39;
	AP_F4((pCVar37->m_requestedHeading).m_Vector)[1] = fVar40 - fVar40;
	AP_F4((pCVar37->m_requestedHeading).m_Vector)[2] = fVar41 - fVar41;
	AP_F4((pCVar37->m_requestedHeading).m_Vector)[3] = fVar42 - fVar42;
	pCVar37 = this->m_data;
	AP_F4((pCVar37->m_requestedCentre).m_Vector)[0] = fVar39 - fVar39;
	AP_F4((pCVar37->m_requestedCentre).m_Vector)[1] = fVar40 - fVar40;
	AP_F4((pCVar37->m_requestedCentre).m_Vector)[2] = fVar41 - fVar41;
	AP_F4((pCVar37->m_requestedCentre).m_Vector)[3] = fVar42 - fVar42;
	this->m_eReason = eChangeVehicle_None;
	this->m_bEnterExitIsBike = false;
	pCVar37 = this->m_data;
	if ((pCVar37->m_willEnter.m_drive != 0) && (this->m_requestedDoor == EVehicleDoor_FrontRight)) {
		pCVar37->m_door = EVehicleDoor_FrontLeft;
		bVar6 = true;
		eVar10 = CharacterData::DoorToVehicleAnimationPosition(this->m_data->m_door);
		this->m_data->m_animPositionType = eVar10;
		pCVar37 = this->m_data;
	}
	this->m_requestedDoor = EVehicleDoor_Undef;
	pHVar2 = (pCVar37->m_piAnimControl).m_pPointer;
	bVar8 = (&pCVar37->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()
	;
	if (bVar8) {
		((HAnimControl *)(pHVar2))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
		this->m_data->m_fullBodyAnimType = eAnimType_None;
		pCVar37 = this->m_data;
	}
	else {
		pCVar37 = this->m_data;
	}
	bVar8 = (&pCVar37->m_overlayAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	if (bVar8) {
		bNoWeapon = this->m_data->m_overlayAnimType != eAnimType_HolsterGun;
		if (bNoWeapon) {
			((HAnimControl *)(pHVar2))->HAnimControl::RemoveAnimation(this->m_data->m_overlayAnim, 0.2f);
			this->m_data->m_overlayAnimType = eAnimType_None;
		}
		pCVar37 = this->m_data;
	}
	else {
		pCVar37 = this->m_data;
	}
	bVar8 = (&pCVar37->m_additiveAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()
	;
	if (bVar8) {
		((HAnimControl *)(pHVar2))->HAnimControl::RemoveAnimation(this->m_data->m_additiveAnim, 0.2f);
		this->m_data->m_additiveAnimType = eAnimType_None;
		pCVar37 = this->m_data;
	}
	else {
		pCVar37 = this->m_data;
	}
	bVar8 = (&pCVar37->m_breatheAdditiveAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	if (bVar8) {
		((HAnimControl *)(pHVar2))->HAnimControl::RemoveAnimation(this->m_data->m_breatheAdditiveAnim, 0.2f);
		this->m_data->m_breatheAdditiveAnimType = eAnimType_None;
		pCVar37 = this->m_data;
	}
	else {
		pCVar37 = this->m_data;
	}
	bVar8 = (&pCVar37->m_turnAdditiveAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
	if (bVar8) {
		((HAnimControl *)(pHVar2))->HAnimControl::RemoveAnimation(this->m_data->m_turnAdditiveAnim, 0.2f);
		this->m_data->m_turnAdditiveAnimType = eAnimType_None;
		pCVar37 = this->m_data;
	}
	else {
		pCVar37 = this->m_data;
	}
	((HAnimControl *)((pCVar37->m_piAnimControl).m_pPointer))->HAnimControl::SetSlotBlend(0, 1.0f);
	((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::SetSlotBlend(1, 1.0f);
	((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::SetSlotBlend(2, 1.0f);
	CVar11 = (this->m_character)->GetEnteringVehicle();
	pCVar37 = this->m_data;
	if (pCVar37->m_willEnter.m_sit == 0) {
		OnFootStateMachine::ExitVehicleDetach(pCVar37, this->m_character, EDetails_OutOfVehicle_AbortedGettingIn);
		pCVar37 = this->m_data;
	}
	else {
		pCVar37->m_bAnimLinearIsWorld = true;
		pCVar37->m_bAnimateRootInWorld = true;
		CVar12 = (this->m_character)->GetEnteringVehicle();
		GetSeatedOffset(CAutoPtr_const_IVehicle_int_{CVar12.m_pPointer},this->m_data->m_door, offset);
		CVar12 = (this->m_character)->GetEnteringVehicle();
		{
			// upcast (PS2: +4 to the IGetMatrix base, null stays null)
			IGetMatrix *attach = CVar12.m_pPointer;
			(this->m_data->m_piAttachMatrix).m_pPointer = attach;
		}
		pCVar37 = this->m_data;
		for (int i = 0; i < 4; i++) {
			AP_F4((pCVar37->m_v4AttachOffset).m_Vector)[i] = AP_F4(offset.m_Vector)[i];
		}
		MVar38 = -3.40282347e+38f;
		pCVar37 = this->m_data;
		fVar25 = AP_F4((pCVar37->m_qAttachOffset).m_Quaternion)[3];
		AP_F4((pCVar37->m_qAttachOffset).m_Quaternion)[0] = fVar39 + 0.0f;
		AP_F4((pCVar37->m_qAttachOffset).m_Quaternion)[1] = fVar40 + 0.0f;
		AP_F4((pCVar37->m_qAttachOffset).m_Quaternion)[2] = fVar41 + 0.0f;
		AP_F4((pCVar37->m_qAttachOffset).m_Quaternion)[3] = fVar25;
		pCVar37 = this->m_data;
		fVar25 = AP_F4((pCVar37->m_qAttachOffset).m_Quaternion)[1];
		fVar26 = AP_F4((pCVar37->m_qAttachOffset).m_Quaternion)[2];
		AP_F4((pCVar37->m_qAttachOffset).m_Quaternion)[0] = AP_F4((pCVar37->m_qAttachOffset).m_Quaternion)[0];
		AP_F4((pCVar37->m_qAttachOffset).m_Quaternion)[1] = fVar25;
		AP_F4((pCVar37->m_qAttachOffset).m_Quaternion)[2] = fVar26;
		AP_F4((pCVar37->m_qAttachOffset).m_Quaternion)[3] = fVar42 * 0.0f;
		this->m_data->m_fRootTimer = 0.0f;
		this->m_data->m_fRootDuration = MVar38;
		pCVar37 = this->m_data;
		AP_F4((pCVar37->m_qAnimatedRoot).m_Quaternion)[0] = fVar39 * fVar39;
		AP_F4((pCVar37->m_qAnimatedRoot).m_Quaternion)[1] = fVar40 * fVar40;
		AP_F4((pCVar37->m_qAnimatedRoot).m_Quaternion)[2] = fVar41 * fVar41;
		AP_F4((pCVar37->m_qAnimatedRoot).m_Quaternion)[3] = fVar42 * fVar42;
		pCVar37 = this->m_data;
		fVar25 = AP_F4((pCVar37->m_qAnimatedRoot).m_Quaternion)[1];
		fVar26 = AP_F4((pCVar37->m_qAnimatedRoot).m_Quaternion)[2];
		fVar27 = AP_F4((pCVar37->m_qAnimatedRoot).m_Quaternion)[3];
		AP_F4((pCVar37->m_qPrevAnimatedRoot).m_Quaternion)[0] = AP_F4((pCVar37->m_qAnimatedRoot).m_Quaternion)[0];
		AP_F4((pCVar37->m_qPrevAnimatedRoot).m_Quaternion)[1] = fVar25;
		AP_F4((pCVar37->m_qPrevAnimatedRoot).m_Quaternion)[2] = fVar26;
		AP_F4((pCVar37->m_qPrevAnimatedRoot).m_Quaternion)[3] = fVar27;
		pCVar37 = this->m_data;
		AP_F4((pCVar37->m_qStartRoot).m_Quaternion)[0] = fVar39 * fVar39;
		AP_F4((pCVar37->m_qStartRoot).m_Quaternion)[1] = fVar40 * fVar40;
		AP_F4((pCVar37->m_qStartRoot).m_Quaternion)[2] = fVar41 * fVar41;
		AP_F4((pCVar37->m_qStartRoot).m_Quaternion)[3] = fVar42 * fVar42;
		pCVar37 = this->m_data;
		fVar25 = AP_F4((pCVar37->m_qStartRoot).m_Quaternion)[1];
		fVar26 = AP_F4((pCVar37->m_qStartRoot).m_Quaternion)[2];
		fVar27 = AP_F4((pCVar37->m_qStartRoot).m_Quaternion)[3];
		AP_F4((pCVar37->m_qEndRoot).m_Quaternion)[0] = AP_F4((pCVar37->m_qStartRoot).m_Quaternion)[0];
		AP_F4((pCVar37->m_qEndRoot).m_Quaternion)[1] = fVar25;
		AP_F4((pCVar37->m_qEndRoot).m_Quaternion)[2] = fVar26;
		AP_F4((pCVar37->m_qEndRoot).m_Quaternion)[3] = fVar27;
		this->m_data->m_embarkationState = EDriverEmbarkationState_Driving;
		this->m_data->m_enterExitReason = eChangeVehicle_None;
		this->m_data->m_requestedEnterExitReason = eChangeVehicle_Undef;
		CVar12 = (this->m_character)->GetEnteringVehicle();
		this->m_character->CCharacter::SetVehicle(CVar12);
		this->m_character->CCharacter::ReleaseEnteringVehicle(true);
		(this->m_character)->NotifyObservers(ENotification_InVehicle, this->m_data->m_door, (EDetails)(this->m_data->m_animPositionType != eCharPositionType_Driver));
		pCVar37 = this->m_data;
	}
	if (pCVar37->m_willEnter.m_sit != 0) {
		pIVar4 = (pCVar37->m_vehicle).m_pPointer;
		if (pCVar37->m_animPositionType == eCharPositionType_Driver) {
			(pIVar4)->SetDriver(CAutoPtr_ICharacter_int_{(ICharacter *)this->m_character}, true);
			msg.msgid = eMsgDriverEnterVehicle;
			pIVar4 = (this->m_data->m_vehicle).m_pPointer;
			(pIVar4)->SendVehicleMessage(*(IVehicleMessage *)&msg);
		}
		else {
			(pIVar4)->AddPassenger(CAutoPtr_ICharacter_int_{(ICharacter *)this->m_character}, true);
		}
		pCVar37 = this->m_data;
		if (bVar6) {
			CVar13 = ((CCharacterManager *)(_7hamster_g_aSingletons[0x71]))->CCharacterManager::FindEnterExitCharacterInVehicle(pCVar37->m_vehicle, pCVar37->m_door);
			if (CVar13.m_pPointer == (ICharacter *)nullptr) {
				pCVar37 = this->m_data;
			}
			else {
				EVar14 = ((CVar13.m_pPointer))->GetEnterExitReason();
				if (EVar14 < eChangeVehicle_OnOwnAccord) {
					EVar14 = ((CVar13.m_pPointer))->GetRequestedEnterExitReason();
				}
				bVar7 = EVar14 == eChangeVehicle_ForcedExit;
				pCVar37 = this->m_data;
			}
		}
		if (pCVar37->m_willEnter.m_sit != 0) {
			((CCharacterLineOfSight *)(&pCVar37->m_cLineOfSight))->CCharacterLineOfSight::Initialise(0.40142575f);
			pMVar15 = &CharacterData::VehicleToShootOffset(this->m_data->m_animDriveType,this->m_data->m_animPositionType);
			this->m_character->CCharacter::SetShootPositionOffset(*pMVar15);
			pIVar4 = (this->m_data->m_vehicle).m_pPointer;
			CVar16 = (pIVar4)->GetSpecification();
			EVar17 = ((CVehicleSpecification *)((CVehicleSpecification *)CVar16.m_pPointer))->CVehicleSpecification::GetHandlingType();
			if (EVar17 == EFactoryType_Bike_Handling) {
				((OnBikeStateMachine *)(&this->m_data->m_onBikeStateMachine))->OnBikeStateMachine::EnteredVehicle(bNoWeapon);
				this->m_fullBodyMode = eOnFootFullBodyMode_NULLMode;
			}
			else {
				bVar8 = false;
				if (bVar7 != false) {
					bVar8 = bVar6;
				}
				((InCarStateMachine *)(&this->m_data->m_inCarStateMachine))->InCarStateMachine::EnteredVehicle(bVar8, bNoWeapon);
				this->m_fullBodyMode = eOnFootFullBodyMode_NULLMode;
			}
			this->m_overlayMode = eOnFootOverlayMode_NULLMode;
			return;
		}
	}
	pCVar37->m_onMissionTruck = true;
	(this->m_character)->NotifyObservers(ENotification_StartedAttemptingToGetOut, this->m_data->m_door, EDetails_None);
	(this->m_character)->NotifyObservers(ENotification_StartedGettingOut, this->m_data->m_door, EDetails_None);
	(this->m_character)->NotifyObservers(ENotification_OutOfVehicle, this->m_data->m_door, EDetails_None);
	this->m_character->CCharacter::ReleaseEnteringVehicle(true);
	((CCharacterLineOfSight *)(&this->m_data->m_cLineOfSight))->CCharacterLineOfSight::Initialise(_21CCharacterLineOfSight_MaxLOSAngle);
	pMVar15 = &CharacterData::VehicleToShootOffset(None,eCharPositionType_GenericPosition);
	this->m_character->CCharacter::SetShootPositionOffset(*pMVar15);
	this->m_data->m_animDriveType = None;
	this->m_data->m_animPositionType = eCharPositionType_GenericPosition;
	(this->m_data->m_animState).m_condition = eACond_Default;
	(this->m_data->m_animState).m_state = eAState_Default;
	{
		MAm4 vehicleM = CVar11.m_pPointer->GetMatrix();
		// attach offset = transpose(rotation of vehicleM) * (position - vehicleM.col3)
		const float *c0 = AP_F4(vehicleM.m_Matrix.col[0]);
		const float *c1 = AP_F4(vehicleM.m_Matrix.col[1]);
		const float *c2 = AP_F4(vehicleM.m_Matrix.col[2]);
		const float *c3 = AP_F4(vehicleM.m_Matrix.col[3]);
		float t0[4] = {c0[0], c1[0], c2[0], c0[3]};
		float t1[4] = {c0[1], c1[1], c2[1], c1[3]};
		float t2[4] = {c0[2], c1[2], c2[2], c2[3]};
		CharacterData *data = this->m_data;
		float d[4];
		for (int i = 0; i < 4; i++) {
			d[i] = AP_F4(data->m_m4Matrix.m_Matrix.col[3])[i] - c3[i];
		}
		for (int i = 0; i < 4; i++) {
			AP_F4(data->m_v4AttachOffset.m_Vector)[i] = ((t0[i] * d[0] + t1[i] * d[1]) + t2[i] * d[2]) + c3[i] * d[3];
		}
		AP_F4(this->m_data->m_v4AttachOffset.m_Vector)[3] = 1.0f;
		{
			// upcast (PS2: +4 to the IGetMatrix base, null stays null)
			IGetMatrix *attach = CVar11.m_pPointer;
			(this->m_data->m_piAttachMatrix).m_pPointer = attach;
		}
		// PS2: xyz = 0 + 0, w = 1 * 0
		for (int i = 0; i < 4; i++) {
			AP_F4(this->m_data->m_qAttachOffset.m_Quaternion)[i] = 0.0f;
		}
		this->m_data->m_fRootTimer = 0.0f;
		this->m_data->m_fRootDuration = -3.40282347e+38f;
		data = this->m_data;
		AP_F4(data->m_qStartRoot.m_Quaternion)[0] = 0.0f;
		AP_F4(data->m_qStartRoot.m_Quaternion)[1] = 0.0f;
		AP_F4(data->m_qStartRoot.m_Quaternion)[2] = 0.0f;
		AP_F4(data->m_qStartRoot.m_Quaternion)[3] = 1.0f;
		data = this->m_data;
		data->m_qEndRoot = data->m_qStartRoot;
		data = this->m_data;
		AP_F4(data->m_qAnimatedRoot.m_Quaternion)[0] = 0.0f;
		AP_F4(data->m_qAnimatedRoot.m_Quaternion)[1] = 0.0f;
		AP_F4(data->m_qAnimatedRoot.m_Quaternion)[2] = 0.0f;
		AP_F4(data->m_qAnimatedRoot.m_Quaternion)[3] = 1.0f;
		data = this->m_data;
		data->m_qPrevAnimatedRoot = data->m_qAnimatedRoot;
	}
	bVar7 = false;
	LAB_00256b38:
	this->SetIdleMode(bVar7);
	this->SetIdleOverlayMode();
	return;
