	CharacterData *data = this->m_data;
	EEnterExitVehicleReason reason = data->m_enterExitReason;
	if (reason != eChangeVehicle_ForcedExit && reason != eChangeVehicle_DieOffBike &&
		this->m_character->IsDead() && this->IsOnFloor()) {
		data = this->m_data;
		CAutoPtr_IVehicle_int_ *vehicle = &data->m_vehicle;
		if (data->m_requestedVehicle.m_pPointer != (IVehicle *)nullptr) {
			vehicle = &data->m_requestedVehicle;
		}
		PHobject *obj = (PHobject *)nullptr;
		if (vehicle->m_pPointer != (IVehicle *)nullptr) {
			obj = (PHobject *)((IHandlingInternal *)vehicle->m_pPointer->GetHandling().m_pPointer)->GetPhysicsObject();
		}
		if (!this->m_character->InsideVehicle(obj, (MAv4 *)nullptr, 0.0f, false) &&
			!this->m_character->InsidePhysicsObject(obj, AP_VEC<MAv4>(this->m_data->m_m4Matrix.m_Matrix.col[3]), true)) {
			OnFootStateMachine::ExitVehicleDetach(this->m_data, this->m_character, EDetails_OutOfVehicle_FinishedGettingOut);
			this->m_requestedDoor = EVehicleDoor_Undef;
			this->m_bEnterExitIsBike = false;
			this->m_animEnterExitArrayIndex = -1;
			this->m_data->m_door = EVehicleDoor_None;
			this->m_doorPosition = 0.0f;
			this->m_doorPart = PST_NONE;
			this->m_ignoreDoor = true;
			this->SetDeadMode();
			return;
		}
	}
	reason = this->m_data->m_enterExitReason;
	if (reason != eChangeVehicle_ForcedExit && reason != eChangeVehicle_DieOffBike && this->IsOnFloor()) {
		CAutoPtr_IVehicle_int_ vehicle;
		vehicle.m_pPointer = this->m_data->m_requestedVehicle.m_pPointer;
		if (!this->m_ignoreDoor && !this->IsEnterExitVehicleStationary(vehicle)) {
			MAv4 velocity = vehicle.m_pPointer->GetVelocity();
			if (this->EnterExitVehicleAbort(velocity, false)) {
				this->m_bEnterExitIsBike = false;
				this->ForceMatrixUpright();
				data = this->m_data;
				data->m_m4PreviousMatrix = data->m_m4Matrix;
				this->SetIdleMode(true);
				this->SetIdleOverlayMode();
				return;
			}
		}
	}
	if (!this->m_data->m_fullBodyAnim.IsFinished()) {
		return;
	}
	MAv4 v4AnimationOffset;
	for (int i = 0; i < 4; i++) {
		AP_F4(v4AnimationOffset.m_Vector)[i] = 0.0f;
	}
	data = this->m_data;
	bool checkDetach = false;
	if (data->m_enterExitReason == eChangeVehicle_OnOwnAccord) {
		if (this->m_animsArray[this->m_animArrayIndex] == eAnimType_Shuffle) {
			if (data->m_door != this->m_requestedDoor) {
				if (data->m_previousDriver.m_pPointer == (ICharacter *)nullptr) {
					CAutoPtr_ICharacter_int_ atDoor =
						this->m_character->GetCharacterAtDoor(data->m_requestedVehicle, this->m_requestedDoor);
					data->m_previousDriver.m_pPointer = atDoor.m_pPointer;
					if (this->m_doorPart == PST_NONE) {
						this->m_ignoreDoor = IgnoreDoorOpen(CAutoPtr_const_IVehicle_int_{this->m_data->m_requestedVehicle.m_pPointer},
															this->m_requestedDoor, this->m_doorPosition, this->m_doorPart, 0.4f);
					}
					if (this->m_data->m_previousDriver.m_pPointer != (ICharacter *)nullptr) {
						this->KickOutPreviousDriver((bool)(this->m_ignoreDoor ^ 1));
						this->m_ignoreDoor = true;
					}
				}
				this->m_data->m_door = this->m_requestedDoor;
				this->m_data->m_animPositionType = CharacterData::DoorToVehicleAnimationPosition(this->m_data->m_door);
				if (this->m_character->IsDead()) {
					this->EnterVehicleImmediate();
				}
				else {
					MAv4 centre;
					if (this->m_data->m_animDriveType == Truck) {
						for (int i = 0; i < 4; i++) {
							AP_F4(centre.m_Vector)[i] = 0.0f;
						}
					}
					else {
						centre = this->m_data->m_requestedTargetCentre;
					}
					int index = this->m_animArrayIndex;
					this->SetupAnimatedGetOutUprightCar(v4AnimationOffset, centre, this->m_requestedDoor,
														this->m_animsArray[index + 1], this->m_animsArray[index + 2], true);
				}
			}
		}
		else {
			CAutoPtr_const_IVehicleSpecification_int_ spec = data->m_requestedVehicle.m_pPointer->GetSpecification();
			if (((CVehicleSpecification *)spec.m_pPointer)->GetHandlingType() != EFactoryType_Bike_Handling) {
				data = this->m_data;
				if (data->m_animDriveType == Truck) {
					int index = this->m_animArrayIndex;
					this->SetupAnimatedGetOutUprightCar(v4AnimationOffset, data->m_requestedTargetCentre, this->m_requestedDoor,
														this->m_animsArray[index + 1], this->m_animsArray[index], false);
				}
				else {
					checkDetach = true;
				}
			}
		}
	}
	else if (data->m_enterExitReason == eChangeVehicle_ForcedExit) {
		CAutoPtr_const_IVehicleSpecification_int_ spec = data->m_requestedVehicle.m_pPointer->GetSpecification();
		if (((CVehicleSpecification *)spec.m_pPointer)->GetHandlingType() != EFactoryType_Bike_Handling) {
			checkDetach = true;
		}
	}
	if (checkDetach) {
		data = this->m_data;
		const float *c = AP_F4(data->m_requestedTargetCentre.m_Vector);
		// PS2: VU0 four-lane dot product, ((x + y) + z) + w
		float lengthSq = ((c[0] * c[0] + c[1] * c[1]) + c[2] * c[2]) + c[3] * c[3];
		if (1.0f - lengthSq < 1e-05f) {
			ExitAnimationDetach(data, this->m_character);
			MAm4 m = this->m_character->GetMatrix();
			this->m_data->m_requestedCentre.m_Vector = m.m_Matrix.col[3];
			m = this->m_character->GetMatrix();
			this->m_data->m_requestedUp.m_Vector = m.m_Matrix.col[1];
			m = this->m_character->GetMatrix();
			this->m_data->m_requestedHeading.m_Vector = m.m_Matrix.col[2];
			for (int i = 0; i < 4; i++) {
				AP_F4(this->m_data->m_requestedTargetCentre.m_Vector)[i] = 0.0f;
			}
		}
	}
	if (this->m_animArrayIndex == this->m_animEnterExitArrayIndex) {
		this->m_animEnterExitArrayIndex = -1;
	}
	this->m_animArrayIndex = this->m_animArrayIndex + 1;
	eAnimType next = this->m_animsArray[this->m_animArrayIndex];
	if (next == eAnimType_End) {
		reason = this->m_data->m_enterExitReason;
		CAutoPtr_IVehicle_int_ inVehicle = this->m_character->GetVehicle();
		if (inVehicle.m_pPointer == (IVehicle *)nullptr) {
			this->ForceMatrixUpright();
		}
		else {
			bool notOnSide = this->m_data->m_requestedTargetOrientation != eCharacterOrientation_OnSide;
			ExitVehicleDone(this->m_data, this->m_character, EDetails_OutOfVehicle_FinishedGettingOut);
			this->m_animEnterExitArrayIndex = -1;
			this->m_requestedDoor = EVehicleDoor_Undef;
			this->m_ignoreDoor = true;
			this->m_bEnterExitIsBike = false;
			this->m_doorPart = PST_NONE;
			this->m_doorPosition = 0.0f;
			if (notOnSide) {
				this->ForceMatrixUpright();
			}
		}
		if (!this->m_character->IsDead()) {
			this->SetIdleMode(false);
			this->SetIdleOverlayMode();
			return;
		}
		if (reason == eChangeVehicle_ForcedExit) {
			this->SetDeadOverlayMode();
			this->m_data->m_animState.m_state = eAState_Dead;
			this->m_data->m_animState.m_condition = eACond_Frozen;
			for (int i = 0; i < 4; i++) {
				AP_F4(this->m_data->m_animLinearVelocity.m_Vector)[i] = 0.0f;
			}
			this->m_fullBodyMode = eOnFootFullBodyMode_DeadFinnishedMode;
			return;
		}
		this->SetDeadMode();
		return;
	}
	if (next == eAnimType_GetUp) {
		ExitVehicleDone(this->m_data, this->m_character, EDetails_OutOfVehicle_FinishedGettingOut);
		this->m_bEnterExitIsBike = false;
		this->m_doorPart = PST_NONE;
		this->m_doorPosition = 0.0f;
		this->m_animEnterExitArrayIndex = -1;
		this->m_requestedDoor = EVehicleDoor_Undef;
		this->m_ignoreDoor = true;
		this->ForceMatrixUpright();
		this->m_data->m_animDriveType = None;
	}
	data = this->m_data;
	eAnimType anim = this->m_animsArray[this->m_animArrayIndex];
	uint32 hash_code = GetBestHashCode(data->m_characterAnimationType, data->m_skinGenericAnimType,
									   data->m_animDriveType, data->m_weaponAnimType,
									   data->m_animPositionType, anim, false);
	if ((&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
		((HAnimControl *)(this->m_data->m_piAnimControl).m_pPointer)->StopAnimation(this->m_data->m_fullBodyAnim);
		this->m_data->m_fullBodyAnimType = eAnimType_None;
	}
	data = this->m_data;
	HAnimControl *control = (data->m_piAnimControl).m_pPointer;
	AnimLib__Id aIStack_50 [4];
	new ((void *)(aIStack_50)) AnimLib__Id(hash_code);
	{
		HAnimInstance playedAnim = control->PlayAnimation(*(AnimLib__Id *)(aIStack_50), 0, -1.0f);
		(data->m_fullBodyAnim).operator=(playedAnim);
	}
	((AnimLib__Id *)(aIStack_50))->~AnimLib__Id();
	if (this->m_data->m_fullBodyAnim.IsUnstarted()) {
		this->m_data->m_fullBodyAnimType = eAnimType_Undef;
	}
	else {
		this->m_data->m_fullBodyAnimType = anim;
	}
	if ((&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
		this->m_data->m_fullBodyAnim.SetPlaybackSpeed(1.0f);
	}
	this->SetVelocityFromAnimWithOffset(v4AnimationOffset, this->m_data->m_bAnimLinearIsWorld, true);
