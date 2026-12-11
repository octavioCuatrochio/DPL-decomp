	this->m_character->InvalidateWeapon();
	this->m_data->m_weaponAnimType = eWeaponAnimType_None;
	this->m_data->m_weaponPropLocator = ((uint32)(_13CharacterData_s_idPropNone));
	((CTarget *)(this->m_data->m_p_target).m_pPointer)->Invalidate();
	this->m_groundHeight = -3.40282347e+38f;
	this->m_data->m_embarkationState = EDriverEmbarkationState_GettingOut;
	CAutoPtr_const_IVehicleSpecification_int_ spec = (this->m_data->m_vehicle).m_pPointer->GetSpecification();
	bool bike = ((CVehicleSpecification *)spec.m_pPointer)->GetHandlingType() == EFactoryType_Bike_Handling;
	bool detached = false;
	if (bike) {
		this->SetupGetOutBike();
		this->m_bEnterExitIsBike = true;
		EEnterExitVehicleReason reason = this->m_data->m_enterExitReason;
		if (reason == eChangeVehicle_Crashed) {
			this->SetBikeCrashedMode();
			return;
		}
		if (reason == eChangeVehicle_DieOffBike) {
			this->SetBikeDieMode();
			return;
		}
		if (reason == eChangeVehicle_ForcedExit) {
			this->SetBikeHijackMode();
			return;
		}
	}
	else {
		eAnimType getoutSetupAnimType = eAnimType_Undef;
		MAm4 m4Matrix;
		detached = this->SetupGetOutCar(m4Matrix, getoutSetupAnimType);
		this->m_bEnterExitIsBike = false;
		if (detached) {
			CharacterData *data = this->m_data;
			data->m_m4Matrix = m4Matrix;
			data = this->m_data;
			data->m_m4PreviousMatrix = data->m_m4Matrix;
			if (getoutSetupAnimType < 0) {
				this->m_animEnterExitArrayIndex = -1;
				OnFootStateMachine::ExitVehicleDetach(this->m_data, this->m_character, EDetails_OutOfVehicle_FinishedGettingOut);
				this->m_requestedDoor = EVehicleDoor_Undef;
				this->m_data->m_door = EVehicleDoor_None;
				this->m_ignoreDoor = detached;
				this->m_doorPart = PST_NONE;
				this->m_doorPosition = 0.0f;
				this->SetIdleOverlayMode();
				this->SetIdleMode(true);
				return;
			}
			ExitAnimationDetach(this->m_data, this->m_character);
			data = this->m_data;
			data->m_requestedCentre.m_Vector = data->m_m4Matrix.m_Matrix.col[3];
			data = this->m_data;
			data->m_requestedUp.m_Vector = data->m_m4Matrix.m_Matrix.col[1];
			data = this->m_data;
			data->m_requestedHeading.m_Vector = data->m_m4Matrix.m_Matrix.col[2];
		}
	}
	CharacterData *data = this->m_data;
	if (data->m_enterExitReason == eChangeVehicle_Bail) {
		if (bike) {
			AP_F4(data->m_requestedUp.m_Vector)[0] = 0.0f;
			AP_F4(data->m_requestedUp.m_Vector)[1] = 1.0f;
			AP_F4(data->m_requestedUp.m_Vector)[2] = 0.0f;
			AP_F4(data->m_requestedUp.m_Vector)[3] = 0.0f;
		}
		this->SetBailMode();
		return;
	}
	if (data->m_requestedTargetOrientation <= eCharacterOrientation_None) {
		data->m_animLinearRotationY = 0.0f;
		for (int i = 0; i < 4; i++) {
			AP_F4(this->m_data->m_animatedAttachOffset.m_Vector)[i] = 0.0f;
		}
		for (int i = 0; i < 4; i++) {
			AP_F4(this->m_data->m_prevAnimatedAttachOffset.m_Vector)[i] = 0.0f;
		}
	}
	MAv4 v4AnimationOffset;
	MAv4 zero;
	for (int i = 0; i < 4; i++) {
		AP_F4(v4AnimationOffset.m_Vector)[i] = 0.0f;
		AP_F4(zero.m_Vector)[i] = 0.0f;
	}
	if (!bike) {
		data = this->m_data;
		EVehicleDoor door = data->m_door;
		if (door == this->m_requestedDoor) {
			if (data->m_enterExitReason == eChangeVehicle_OnOwnAccord) {
				eCharacterOrientation orientation = data->m_requestedTargetOrientation;
				if (orientation == eCharacterOrientation_Upright || orientation == eCharacterOrientation_Tilted) {
					if (data->m_animDriveType == Truck) {
						this->SetupAnimatedGetOutUprightCar(v4AnimationOffset, zero, door, this->m_animsArray[0], this->m_animsArray[1], true);
					}
					else {
						this->SetupAnimatedGetOutUprightCar(v4AnimationOffset, data->m_requestedTargetCentre, door, this->m_animsArray[0], this->m_animsArray[1], true);
					}
				}
			}
			else if (data->m_enterExitReason == eChangeVehicle_ForcedExit) {
				this->SetupAnimatedGetOutUprightCar(v4AnimationOffset, data->m_requestedTargetCentre, door, this->m_animsArray[0], eAnimType_None, true);
			}
		}
		else if (this->m_animsArray[0] == eAnimType_Shuffle) {
			this->SetupAnimatedGetOutShuffle(v4AnimationOffset, zero, door, this->m_requestedDoor, eAnimType_Shuffle, true);
		}
	}
	else {
		data = this->m_data;
		if ((uint)((int)data->m_fullBodyAnimType - 0x9d) < 2) {
			MAm4 m = this->m_character->GetMatrixByUpWithHeading(data->m_m4Matrix, data->m_requestedUp);
			data = this->m_data;
			// attach offset (w = 0) into world space, then back through the transpose of m
			float a[4];
			for (int i = 0; i < 4; i++) {
				a[i] = AP_F4(data->m_v4AttachOffset.m_Vector)[i];
			}
			a[3] = 0.0f;
			float w[4];
			for (int i = 0; i < 4; i++) {
				w[i] = ((AP_F4(data->m_m4Matrix.m_Matrix.col[0])[i] * a[0] + AP_F4(data->m_m4Matrix.m_Matrix.col[1])[i] * a[1]) +
						AP_F4(data->m_m4Matrix.m_Matrix.col[2])[i] * a[2]) + AP_F4(data->m_m4Matrix.m_Matrix.col[3])[i] * a[3];
			}
			const float *c0 = AP_F4(m.m_Matrix.col[0]);
			const float *c1 = AP_F4(m.m_Matrix.col[1]);
			const float *c2 = AP_F4(m.m_Matrix.col[2]);
			const float *c3 = AP_F4(m.m_Matrix.col[3]);
			float t0[4] = {c0[0], c1[0], c2[0], c0[3]};
			float t1[4] = {c0[1], c1[1], c2[1], c1[3]};
			float t2[4] = {c0[2], c1[2], c2[2], c2[3]};
			for (int i = 0; i < 4; i++) {
				AP_F4(data->m_requestedOffset.m_Vector)[i] = ((t0[i] * w[0] + t1[i] * w[1]) + t2[i] * w[2]) + c3[i] * w[3];
			}
		}
	}
	eAnimType anim = this->m_animsArray[0];
	this->m_animArrayIndex = 0;
	if (anim == eAnimType_End) {
		if ((&this->m_data->m_fullBodyAnim)->__eq__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
			this->SetIdleOverlayMode();
			this->SetIdleMode(true);
			return;
		}
		this->m_fullBodyMode = eOnFootFullBodyMode_ExitVehicleMode;
		return;
	}
	float startTime = detached ? 0.0f : -1.0f;
	data = this->m_data;
	uint32 hash = GetBestHashCode(data->m_characterAnimationType, data->m_skinGenericAnimType,
								  data->m_animDriveType, data->m_weaponAnimType,
								  data->m_animPositionType, anim, false);
	if ((&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
		((HAnimControl *)(this->m_data->m_piAnimControl).m_pPointer)->StopAnimation(this->m_data->m_fullBodyAnim);
		this->m_data->m_fullBodyAnimType = eAnimType_None;
	}
	data = this->m_data;
	HAnimControl *control = (data->m_piAnimControl).m_pPointer;
	AnimLib__Id aIStack_60 [4];
	new ((void *)(aIStack_60)) AnimLib__Id(hash);
	{
		HAnimInstance playedAnim = control->PlayAnimation(*(AnimLib__Id *)(aIStack_60), 0, startTime);
		(data->m_fullBodyAnim).operator=(playedAnim);
	}
	((AnimLib__Id *)(aIStack_60))->~AnimLib__Id();
	if (this->m_data->m_fullBodyAnim.IsUnstarted()) {
		this->m_data->m_fullBodyAnimType = eAnimType_Undef;
	}
	else {
		this->m_data->m_fullBodyAnimType = anim;
	}
	if ((&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
		this->m_data->m_fullBodyAnim.SetPlaybackSpeed(1.0f);
	}
	data = this->m_data;
	if (data->m_door == this->m_requestedDoor) {
		this->SetVelocityFromAnimWithOffset(v4AnimationOffset, data->m_bAnimLinearIsWorld, true);
	}
	else if (data->m_fullBodyAnimType == eAnimType_Shuffle) {
		data->m_fullBodyAnim.PlayBackwards();
		this->SetVelocityFromAnimWithOffset(v4AnimationOffset, this->m_data->m_bAnimLinearIsWorld, false);
	}
	this->m_fullBodyMode = eOnFootFullBodyMode_ExitVehicleMode;
