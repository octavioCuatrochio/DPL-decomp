	IVehicle *pIVar2;
	float fVar5;
	MAreal MVar6;
	bool bVar7;
	CAutoPtr_IVehicle_int_ CVar8;
	Type__6_7852 TVar9;
	MAv4 *offset_00;
	eCharPositionType eVar10;
	ELodHint EVar11;
	CAutoPtr_const_IVehicleSpecification_int_ CVar12;
	EFactoryType EVar13;
	CharacterData *pCVar14;
	CCharacter *pCVar16;
	uint8_t uVar17;
	float fVar18;
	float fVar19;
	float fVar20;
	float fVar21;
	float fVar22;
	float fVar23;
	MAv4 offset;
	sSimpleInstruction_eMsgDriverEnterVehicle_ msg;

	fVar23 = 1.0f;
	fVar22 = 0.0f;
	fVar21 = 0.0f;
	fVar20 = 0.0f;
	if ((this->m_data != (CharacterData *)nullptr) &&
		(pCVar16 = this->m_character, pCVar16 != (CCharacter *)nullptr)) {
		CVar8 = (pCVar16)->GetVehicle();
		pCVar16 = this->m_character;
		if (CVar8.m_pPointer != (IVehicle *)nullptr) {
			CVar8 = (pCVar16)->GetEnteringVehicle();
			if (CVar8.m_pPointer == (IVehicle *)nullptr) {
				pCVar16 = this->m_character;
			}
			else {
				if (this->m_data->m_embarkationState == EDriverEmbarkationState_Driving) {
					this->m_character->CCharacter::ReleaseEnteringVehicle(true);
					return;
				}
				pCVar16 = this->m_character;
			}
		}
		CVar8 = (pCVar16)->GetEnteringVehicle();
		if (CVar8.m_pPointer != (IVehicle *)nullptr) {
			pCVar14 = this->m_data;
			if (pCVar14->m_embarkationState == EDriverEmbarkationState_AttemptingToGetIn) {
				if (this->m_data->m_requestedEnterExitReason != eChangeVehicle_Undef) {
					this->m_data->m_embarkationState = EDriverEmbarkationState_OutOfVehicle;
					this->m_data->m_animDriveType = None;
				}
				pCVar14 = this->m_data;
			}
			pCVar14->m_requestedEnterExitReason = eChangeVehicle_Teleport;
			pCVar14 = this->m_data;
			if (pCVar14->m_embarkationState == EDriverEmbarkationState_OutOfVehicle) {
				if (pCVar14->m_enterExitReason == eChangeVehicle_Undef) {
					(this->m_character)->NotifyObservers(ENotification_StartedAttemptingToGetIn, pCVar14->m_door, EDetails_None);
					pCVar14 = this->m_data;
				}
				else {
					pCVar14->m_enterExitReason = eChangeVehicle_Undef;
					pCVar14 = this->m_data;
				}
				pCVar14->m_embarkationState = EDriverEmbarkationState_AttemptingToGetIn;
				CVar8 = (this->m_character)->GetEnteringVehicle();
				CVar12 = ((CVar8.m_pPointer))->GetSpecification();
				TVar9 = VerifyVehicleDriveType(CVar12);
				this->m_data->m_animDriveType = TVar9;
				pCVar14 = this->m_data;
			}
			else {
				pCVar14 = this->m_data;
			}
			if (pCVar14->m_embarkationState == EDriverEmbarkationState_AttemptingToGetIn) {
				pCVar14->m_enterExitReason = pCVar14->m_requestedEnterExitReason;
				this->m_data->m_requestedEnterExitReason = eChangeVehicle_Undef;
				(this->m_character)->NotifyObservers(ENotification_StartedGettingIn, this->m_data->m_door, EDetails_None);
				this->m_data->m_embarkationState = EDriverEmbarkationState_GettingIn;
				pCVar14 = this->m_data;
			}
			else {
				pCVar14 = this->m_data;
			}
			pCVar14->m_requestedEnterExitReason = eChangeVehicle_Undef;
			this->m_data->m_enterExitReason = eChangeVehicle_None;
			pCVar14 = this->m_data;
			pCVar14->m_bAnimLinearIsWorld = true;
			pCVar14->m_bAnimateRootInWorld = true;
			pCVar14 = this->m_data;
			AP_F4((pCVar14->m_animLinearVelocity).m_Vector)[0] = fVar20 - fVar20;
			AP_F4((pCVar14->m_animLinearVelocity).m_Vector)[1] = fVar21 - fVar21;
			AP_F4((pCVar14->m_animLinearVelocity).m_Vector)[2] = fVar22 - fVar22;
			AP_F4((pCVar14->m_animLinearVelocity).m_Vector)[3] = fVar23 - fVar23;
			pCVar14 = this->m_data;
			AP_F4((pCVar14->m_animatedAttachOffset).m_Vector)[0] = fVar20 - fVar20;
			AP_F4((pCVar14->m_animatedAttachOffset).m_Vector)[1] = fVar21 - fVar21;
			AP_F4((pCVar14->m_animatedAttachOffset).m_Vector)[2] = fVar22 - fVar22;
			AP_F4((pCVar14->m_animatedAttachOffset).m_Vector)[3] = fVar23 - fVar23;
			pCVar14 = this->m_data;
			AP_F4((pCVar14->m_prevAnimatedAttachOffset).m_Vector)[0] = fVar20 - fVar20;
			AP_F4((pCVar14->m_prevAnimatedAttachOffset).m_Vector)[1] = fVar21 - fVar21;
			AP_F4((pCVar14->m_prevAnimatedAttachOffset).m_Vector)[2] = fVar22 - fVar22;
			AP_F4((pCVar14->m_prevAnimatedAttachOffset).m_Vector)[3] = fVar23 - fVar23;
			this->m_requestedDoor = EVehicleDoor_Undef;
			this->m_eReason = eChangeVehicle_Undef;
			CVar8 = (this->m_character)->GetEnteringVehicle();
			GetSeatedOffset(CAutoPtr_const_IVehicle_int_{CVar8.m_pPointer},this->m_data->m_door, offset);
			CVar8 = (this->m_character)->GetEnteringVehicle();
			{
				// upcast (PS2: +4 to the IGetMatrix base, null stays null)
				IGetMatrix *attach = CVar8.m_pPointer;
				(this->m_data->m_piAttachMatrix).m_pPointer = attach;
			}
			pCVar14 = this->m_data;
			for (int i = 0; i < 4; i++) {
				AP_F4((pCVar14->m_v4AttachOffset).m_Vector)[i] = AP_F4(offset.m_Vector)[i];
			}
			MVar6 = -3.40282347e+38f;
			pCVar14 = this->m_data;
			fVar19 = AP_F4((pCVar14->m_qAttachOffset).m_Quaternion)[3];
			AP_F4((pCVar14->m_qAttachOffset).m_Quaternion)[0] = fVar20 + 0.0f;
			AP_F4((pCVar14->m_qAttachOffset).m_Quaternion)[1] = fVar21 + 0.0f;
			AP_F4((pCVar14->m_qAttachOffset).m_Quaternion)[2] = fVar22 + 0.0f;
			AP_F4((pCVar14->m_qAttachOffset).m_Quaternion)[3] = fVar19;
			pCVar14 = this->m_data;
			fVar19 = AP_F4((pCVar14->m_qAttachOffset).m_Quaternion)[1];
			fVar18 = AP_F4((pCVar14->m_qAttachOffset).m_Quaternion)[2];
			AP_F4((pCVar14->m_qAttachOffset).m_Quaternion)[0] = AP_F4((pCVar14->m_qAttachOffset).m_Quaternion)[0];
			AP_F4((pCVar14->m_qAttachOffset).m_Quaternion)[1] = fVar19;
			AP_F4((pCVar14->m_qAttachOffset).m_Quaternion)[2] = fVar18;
			AP_F4((pCVar14->m_qAttachOffset).m_Quaternion)[3] = fVar23 * 0.0f;
			this->m_data->m_fRootTimer = 0.0f;
			this->m_data->m_fRootDuration = MVar6;
			pCVar14 = this->m_data;
			AP_F4((pCVar14->m_qAnimatedRoot).m_Quaternion)[0] = fVar20 * fVar20;
			AP_F4((pCVar14->m_qAnimatedRoot).m_Quaternion)[1] = fVar21 * fVar21;
			AP_F4((pCVar14->m_qAnimatedRoot).m_Quaternion)[2] = fVar22 * fVar22;
			AP_F4((pCVar14->m_qAnimatedRoot).m_Quaternion)[3] = fVar23 * fVar23;
			pCVar14 = this->m_data;
			fVar19 = AP_F4((pCVar14->m_qAnimatedRoot).m_Quaternion)[1];
			fVar18 = AP_F4((pCVar14->m_qAnimatedRoot).m_Quaternion)[2];
			fVar5 = AP_F4((pCVar14->m_qAnimatedRoot).m_Quaternion)[3];
			AP_F4((pCVar14->m_qPrevAnimatedRoot).m_Quaternion)[0] = AP_F4((pCVar14->m_qAnimatedRoot).m_Quaternion)[0];
			AP_F4((pCVar14->m_qPrevAnimatedRoot).m_Quaternion)[1] = fVar19;
			AP_F4((pCVar14->m_qPrevAnimatedRoot).m_Quaternion)[2] = fVar18;
			AP_F4((pCVar14->m_qPrevAnimatedRoot).m_Quaternion)[3] = fVar5;
			pCVar14 = this->m_data;
			AP_F4((pCVar14->m_qStartRoot).m_Quaternion)[0] = fVar20 * fVar20;
			AP_F4((pCVar14->m_qStartRoot).m_Quaternion)[1] = fVar21 * fVar21;
			AP_F4((pCVar14->m_qStartRoot).m_Quaternion)[2] = fVar22 * fVar22;
			AP_F4((pCVar14->m_qStartRoot).m_Quaternion)[3] = fVar23 * fVar23;
			pCVar14 = this->m_data;
			fVar20 = AP_F4((pCVar14->m_qStartRoot).m_Quaternion)[1];
			fVar21 = AP_F4((pCVar14->m_qStartRoot).m_Quaternion)[2];
			fVar22 = AP_F4((pCVar14->m_qStartRoot).m_Quaternion)[3];
			AP_F4((pCVar14->m_qEndRoot).m_Quaternion)[0] = AP_F4((pCVar14->m_qStartRoot).m_Quaternion)[0];
			AP_F4((pCVar14->m_qEndRoot).m_Quaternion)[1] = fVar20;
			AP_F4((pCVar14->m_qEndRoot).m_Quaternion)[2] = fVar21;
			AP_F4((pCVar14->m_qEndRoot).m_Quaternion)[3] = fVar22;
			if (this->m_data->m_embarkationState == EDriverEmbarkationState_GettingIn) {
				CVar8 = (this->m_character)->GetEnteringVehicle();
				this->m_character->CCharacter::SetVehicle(CVar8);
				this->m_character->CCharacter::ReleaseEnteringVehicle(true);
				pCVar14 = this->m_data;
			}
			else {
				this->m_character->CCharacter::RemoveCharacterFromVehicle();
				this->m_character->CCharacter::ReleaseVehicle(true);
				CVar8 = (this->m_character)->GetEnteringVehicle();
				this->m_character->CCharacter::SetVehicle(CVar8);
				this->m_character->CCharacter::ReleaseEnteringVehicle(true);
				pCVar14 = this->m_data;
			}
			((CCharacterLineOfSight *)(&pCVar14->m_cLineOfSight))->CCharacterLineOfSight::Initialise(0.40142575f);
			offset_00 = &CharacterData::VehicleToShootOffset(this->m_data->m_animDriveType,this->m_data->m_animPositionType);
			this->m_character->CCharacter::SetShootPositionOffset(*offset_00);
			(this->m_data->m_previousDriver).m_pPointer = (ICharacter *)nullptr;
			eVar10 = CharacterData::DoorToVehicleAnimationPosition(this->m_data->m_door);
			this->m_data->m_animPositionType = eVar10;
			pIVar2 = (this->m_data->m_vehicle).m_pPointer;
			if (this->m_data->m_animPositionType == eCharPositionType_Driver) {
				(pIVar2)->SetDriver(CAutoPtr_ICharacter_int_{(ICharacter *)this->m_character}, true);
				msg.msgid = eMsgDriverEnterVehicle;
				pIVar2 = (this->m_data->m_vehicle).m_pPointer;
				(pIVar2)->SendVehicleMessage(*(IVehicleMessage *)&msg);
				pCVar14 = this->m_data;
			}
			else {
				(pIVar2)->AddPassenger(CAutoPtr_ICharacter_int_{(ICharacter *)this->m_character}, true);
				pCVar14 = this->m_data;
			}
			if (pCVar14->m_embarkationState == EDriverEmbarkationState_GettingIn) {
				uVar17 = pCVar14->m_animPositionType != eCharPositionType_Driver;
			}
			else {
				uVar17 = 3;
				if (pCVar14->m_animPositionType == eCharPositionType_Driver) {
					uVar17 = 2;
				}
			}
			this->m_data->m_embarkationState = EDriverEmbarkationState_Driving;
			(this->m_character)->NotifyObservers(ENotification_InVehicle, this->m_data->m_door, (EDetails)uVar17);
			pCVar14 = this->m_data;
			if (pCVar14->m_eRoleInLife == eCharacterRole_Player) {
				pCVar14->m_eLodHint = ELodHint_AlwaysHigh;
			}
			else {
				pIVar2 = (pCVar14->m_vehicle).m_pPointer;
				EVar11 = (pIVar2)->GetLodHint();
				pCVar14->m_eLodHint = EVar11;
			}
			bVar7 = (&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
			if (bVar7) {
				((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_fullBodyAnim);
				this->m_data->m_fullBodyAnimType = eAnimType_None;
				pCVar14 = this->m_data;
			}
			else {
				pCVar14 = this->m_data;
			}
			bVar7 = (&pCVar14->m_overlayAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
			if (bVar7) {
				((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_overlayAnim);
				this->m_data->m_overlayAnimType = eAnimType_None;
				pCVar14 = this->m_data;
			}
			else {
				pCVar14 = this->m_data;
			}
			bVar7 = (&pCVar14->m_additiveAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
			if (bVar7) {
				((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_additiveAnim);
				this->m_data->m_additiveAnimType = eAnimType_None;
				pCVar14 = this->m_data;
			}
			else {
				pCVar14 = this->m_data;
			}
			bVar7 = (&pCVar14->m_breatheAdditiveAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
			if (bVar7) {
				((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_breatheAdditiveAnim);
				this->m_data->m_breatheAdditiveAnimType = eAnimType_None;
				pCVar14 = this->m_data;
			}
			else {
				pCVar14 = this->m_data;
			}
			bVar7 = (&pCVar14->m_turnAdditiveAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i();
			if (bVar7) {
				((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::StopAnimation(this->m_data->m_turnAdditiveAnim);
				this->m_data->m_turnAdditiveAnimType = eAnimType_None;
				pCVar14 = this->m_data;
			}
			else {
				pCVar14 = this->m_data;
			}
			((HAnimControl *)((pCVar14->m_piAnimControl).m_pPointer))->HAnimControl::SetSlotBlend(0, 1.0f);
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::SetSlotBlend(1, 1.0f);
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::SetSlotBlend(2, 1.0f);
			((HAnimControl *)((this->m_data->m_piAnimControl).m_pPointer))->HAnimControl::SetSlotBlend(3, 1.0f);
			bVar7 = IgnoreDoorOpen(CAutoPtr_const_IVehicle_int_{(this->m_data->m_vehicle).m_pPointer},this->m_data->m_door,
														this->m_doorPosition, this->m_doorPart,1.0f);
			this->m_ignoreDoor = bVar7;
			if (!bVar7) {
				this->CloseDoor(this->m_data->m_vehicle, this->m_doorPart, false);
			}
			this->m_doorPart = PST_NONE;
			this->m_ignoreDoor = true;
			this->m_doorPosition = 0.0f;
			pIVar2 = (this->m_data->m_vehicle).m_pPointer;
			CVar12 = (pIVar2)->GetSpecification();
			EVar13 = ((CVehicleSpecification *)((CVehicleSpecification *)CVar12.m_pPointer))->CVehicleSpecification::GetHandlingType();
			if (EVar13 == EFactoryType_Bike_Handling) {
				((OnBikeStateMachine *)(&this->m_data->m_onBikeStateMachine))->OnBikeStateMachine::EnteredVehicle(true);
			}
			else {
				((InCarStateMachine *)(&this->m_data->m_inCarStateMachine))->InCarStateMachine::EnteredVehicle(false, true);
			}
			this->SetMode(eOnFootFullBodyMode_NULLMode);
			this->SetOverlayMode(eOnFootOverlayMode_NULLMode);
		}
	}
	return;
