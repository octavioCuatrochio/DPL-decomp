	this->m_overlayMode = eOnFootOverlayMode_NULLMode;
	if ((&this->m_data->m_overlayAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
		((HAnimControl *)(this->m_data->m_piAnimControl).m_pPointer)->RemoveAnimation(this->m_data->m_overlayAnim, 0.2f);
		this->m_data->m_overlayAnimType = eAnimType_None;
	}
	CharacterData *data = this->m_data;
	this->m_ignoreDoor = IgnoreDoorOpen(CAutoPtr_const_IVehicle_int_{data->m_requestedVehicle.m_pPointer}, data->m_door,
										this->m_doorPosition, this->m_doorPart, 0.5f);
	CAutoPtr_const_IVehicleSpecification_int_ spec = (this->m_data->m_requestedVehicle).m_pPointer->GetSpecification();
	Type__6_7852 driveType = VerifyVehicleDriveType(spec);
	data = this->m_data;
	MAv4 worldPosition;
	GetDoorAnimStartPosition(CAutoPtr_const_IVehicle_int_{data->m_requestedVehicle.m_pPointer}, data->m_door,
							 (bool)(this->m_ignoreDoor ^ 1), worldPosition);
	data = this->m_data;
	float delta[4];
	for (int i = 0; i < 4; i++) {
		delta[i] = AP_F4(worldPosition.m_Vector)[i] - AP_F4(data->m_m4Matrix.m_Matrix.col[3])[i];
	}
	float vertical = ABS(delta[1]);
	bool bikeTilted = false;
	spec = data->m_requestedVehicle.m_pPointer->GetSpecification();
	if (((CVehicleSpecification *)spec.m_pPointer)->GetHandlingType() == EFactoryType_Bike_Handling) {
		float cosLimit = vu0_cos(vu0_from_bits(0x4016cbe4));
		MAm4 bikeM = this->m_data->m_requestedVehicle.m_pPointer->GetMatrix();
		if (AP_F4(bikeM.m_Matrix.col[1])[1] < cosLimit) {
			vertical = 0.0f;
			bikeTilted = true;
		}
	}
	delta[1] = 0.0f;
	data = this->m_data;
	if (data->m_eRoleInLife == eCharacterRole_Player) {
		// PS2: VU0 four-lane dot product, ((x + y) + z) + w
		float distSq = ((delta[0] * delta[0] + delta[1] * delta[1]) + delta[2] * delta[2]) + delta[3] * delta[3];
		if (0.09f < distSq || 0.325f < vertical) {
			for (int i = 0; i < 4; i++) {
				AP_F4(data->m_requestedCentre.m_Vector)[i] = 0.0f;
			}
			for (int i = 0; i < 4; i++) {
				AP_F4(this->m_data->m_requestedUp.m_Vector)[i] = 0.0f;
			}
			for (int i = 0; i < 4; i++) {
				AP_F4(this->m_data->m_requestedHeading.m_Vector)[i] = 0.0f;
			}
			data = this->m_data;
			this->m_requestedDoor = data->m_door;
			data->m_embarkationState = EDriverEmbarkationState_AttemptingToGetIn;
			this->SetupForWalk(this->m_dashSpeed);
			this->m_fullBodyMode = eOnFootFullBodyMode_EnterWalkMode;
			return;
		}
	}
	this->m_data->m_embarkationState = EDriverEmbarkationState_OutOfVehicle;
	this->m_character->NotifyObservers(ENotification_StartedAttemptingToGetIn, this->m_data->m_door, EDetails_None);
	this->m_data->m_embarkationState = EDriverEmbarkationState_AttemptingToGetIn;
	this->m_data->m_animDriveType = driveType;
	MAv4 v4AnimationOffset;
	for (int i = 0; i < 4; i++) {
		AP_F4(v4AnimationOffset.m_Vector)[i] = 0.0f;
	}
	this->m_requestedDoor = this->m_data->m_door;
	MAv4 vUp;
	AP_F4(vUp.m_Vector)[0] = 0.0f;
	AP_F4(vUp.m_Vector)[1] = 1.0f;
	AP_F4(vUp.m_Vector)[2] = 0.0f;
	AP_F4(vUp.m_Vector)[3] = 0.0f;
	spec = (this->m_data->m_requestedVehicle).m_pPointer->GetSpecification();
	bool bike = ((CVehicleSpecification *)spec.m_pPointer)->GetHandlingType() == EFactoryType_Bike_Handling;
	// PS2 only fills the heading column of the matrix it passes; the vehicle matrix carries the same heading
	MAm4 vehicleM = this->m_data->m_requestedVehicle.m_pPointer->GetMatrix();
	if (bike && bikeTilted) {
		AP_F4(worldPosition.m_Vector)[1] = AP_F4(this->m_data->m_m4Matrix.m_Matrix.col[3])[1];
	}
	MAm4 matchM = this->m_character->GetMatrixByUpWithHeading(vehicleM, vUp);
	data = this->m_data;
	data->m_m4Matrix = matchM;
	this->m_data->m_m4Matrix.m_Matrix.col[3] = worldPosition.m_Vector;
	data = this->m_data;
	data->m_requestedCentre.m_Vector = data->m_m4Matrix.m_Matrix.col[3];
	data = this->m_data;
	data->m_requestedUp.m_Vector = data->m_m4Matrix.m_Matrix.col[1];
	data = this->m_data;
	data->m_requestedHeading.m_Vector = data->m_m4Matrix.m_Matrix.col[2];
	if (bike) {
		this->SetupGetInBike(v4AnimationOffset, bikeTilted);
		this->m_bEnterExitIsBike = true;
	}
	else {
		this->SetupGetInCar();
		if (this->m_ignoreDoor && !((uint)((int)this->m_eReason - 2) < 2)) {
			this->SetupGetInUprightCar(v4AnimationOffset, this->m_requestedDoor, this->m_animsArray[0], eAnimType_Undef);
		}
		this->m_bEnterExitIsBike = false;
	}
	this->m_animArrayIndex = 0;
	data = this->m_data;
	eAnimType animType = this->m_animsArray[0];
	uint32 hash_code = GetBestHashCode(data->m_characterAnimationType, data->m_skinGenericAnimType,
									   data->m_animDriveType, data->m_weaponAnimType,
									   data->m_animPositionType, animType, false);
	if ((&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
		((HAnimControl *)(this->m_data->m_piAnimControl).m_pPointer)->StopAnimation(this->m_data->m_fullBodyAnim);
		this->m_data->m_fullBodyAnimType = eAnimType_None;
	}
	data = this->m_data;
	HAnimControl *control = (data->m_piAnimControl).m_pPointer;
	AnimLib__Id aIStack_80 [8];
	new ((void *)(aIStack_80)) AnimLib__Id(hash_code);
	{
		HAnimInstance playedAnim = control->PlayAnimation(*(AnimLib__Id *)(aIStack_80), 0, -1.0f);
		(data->m_fullBodyAnim).operator=(playedAnim);
	}
	((AnimLib__Id *)(aIStack_80))->~AnimLib__Id();
	if (this->m_data->m_fullBodyAnim.IsUnstarted()) {
		this->m_data->m_fullBodyAnimType = eAnimType_Undef;
	}
	else {
		this->m_data->m_fullBodyAnimType = animType;
	}
	if ((&this->m_data->m_fullBodyAnim)->__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
		this->m_data->m_fullBodyAnim.SetPlaybackSpeed(1.0f);
	}
	this->SetVelocityFromAnimWithOffset(v4AnimationOffset, this->m_data->m_bAnimLinearIsWorld, true);
	this->SetRotationFromAnim();
	data = this->m_data;
	data->m_enterExitReason = data->m_requestedEnterExitReason;
	this->m_data->m_requestedEnterExitReason = eChangeVehicle_Undef;
	bool hijack = false;
	if ((uint)((int)this->m_eReason - 2) < 2 || this->m_data->m_previousDriver.m_pPointer != (ICharacter *)nullptr) {
		hijack = true;
	}
	else if (this->m_data->m_willEnter.m_drive != 0 && this->m_requestedDoor == EVehicleDoor_FrontRight) {
		CAutoPtr_ICharacter_int_ driver = this->m_data->m_requestedVehicle.m_pPointer->GetDriver();
		hijack = driver.m_pPointer != (ICharacter *)nullptr;
	}
	this->m_character->NotifyObservers(ENotification_StartedGettingIn, this->m_data->m_door, (EDetails)hijack);
	this->m_data->m_embarkationState = EDriverEmbarkationState_GettingIn;
	this->m_fullBodyMode = eOnFootFullBodyMode_EnterVehicleMode;
