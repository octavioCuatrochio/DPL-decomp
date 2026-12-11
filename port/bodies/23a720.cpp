	this->m_character = character;
	this->m_data = data;
	AP_SET4(this->m_v4Vel.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(this->m_v4PrevVel.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	AP_SET4(this->m_v4Accel.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	this->m_bOnBike = false;
	this->m_doorAngle = 0.0f;
	this->m_doorPart = PST_NONE;
	this->m_bdoorTimerOn = false;
	this->m_fdoorTimer = 0.0f;
	this->m_bCloseDoorOn = false;
	this->m_bCloseDoorRequested = false;
	this->m_bSmashWindow = false;
	this->m_bTimerOn = false;
	this->m_fTimer = 0.0f;
	this->m_bOverlayTimerOn = false;
	this->m_fOverlayTimer = 0.0f;
	this->m_bAdditiveTimerOn = false;
	this->m_fAdditiveTimer = 0.0f;
	this->m_fAdditiveTimerTarget = -1.0f;
	this->m_fdoorTimerTarget = -1.0f;
	this->m_fTimerTarget = -1.0f;
	this->m_fOverlayTimerTarget = -1.0f;
	MAreal seed = maRand();
	(this->m_nextWeapon).m_pPointer = nullptr;
	AP_F4(this->m_vAimMinBound)[0] = 1.0f;
	AP_F4(this->m_vAimMinBound)[1] = 1.0f;
	AP_F4(this->m_vAimMaxBound)[0] = 1.0f;
	AP_F4(this->m_vAimMaxBound)[1] = 1.0f;
	this->m_bReload = false;
	this->m_bWeaponTimerOn = false;
	this->m_mode = eMode_None;
	this->m_overlayMode = eOverlayMode_None;
	this->m_fSeed = seed;
	ResetAdditiveModes();

	bool inVehicle = false;
	CAutoPtr_IVehicle_int_ vehicle = this->m_character->GetVehicle();
	if (vehicle.m_pPointer != nullptr) {
		vehicle = this->m_character->GetVehicle();
		CAutoPtr_const_IVehicleSpecification_int_ spec = vehicle.m_pPointer->GetSpecification();
		EFactoryType handling = ((CVehicleSpecification *)spec.m_pPointer)->GetHandlingType();
		inVehicle = handling != EFactoryType_Bike_Handling;
	}
	if (!inVehicle || this->m_data->m_embarkationState != EDriverEmbarkationState_Driving) {
		this->m_additiveMode[0] = eAdditiveMode_None;
		this->m_mode = eMode_None;
		this->m_overlayMode = eOverlayMode_None;
		return;
	}

	vehicle = this->m_character->GetVehicle();
	CAutoPtr_const_IVehicleSpecification_int_ spec = vehicle.m_pPointer->GetSpecification();
	this->m_bOnBike = ((CVehicleSpecification *)spec.m_pPointer)->GetHandlingType() == EFactoryType_Bike_Handling;
	this->m_doorPart = DoorPanelFromPosition(this->m_data->m_animPositionType);
	this->m_doorAngle = 0.0f;
	vehicle = this->m_character->GetVehicle();
	MAv4 v4vel = vehicle.m_pPointer->GetVelocity();
	CharacterData *characterData = this->m_data;
	float *m4 = (float *)&characterData->m_m4Matrix;
	bool validMatrix = false;
	if (m4[3] == 0.0f && m4[7] == 0.0f && m4[11] == 0.0f && m4[15] == 1.0f) {
		validMatrix = characterData->m_m4Matrix.rotationIsOrthonormal(1e-05f);
	}
	if (!validMatrix) {
		AP_SET4(this->m_v4Vel.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(this->m_v4PrevVel.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(this->m_v4Accel.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	} else {
		MAm4 m4InvM;
		m4InvM.invertRotateTranslate(this->m_data->m_m4Matrix);
		float *inv = (float *)&m4InvM;
		float *vel = AP_F4(v4vel.m_Vector);
		float local[4];
		for (int i = 0; i < 4; i++) {
			local[i] = inv[0 + i] * vel[0] + inv[4 + i] * vel[1] + inv[8 + i] * vel[2] + inv[12 + i] * vel[3];
		}
		AP_SET4(this->m_v4PrevVel.m_Vector, local[0], local[1], local[2], local[3]);
		AP_SET4(this->m_v4Accel.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		AP_SET4(this->m_v4Vel.m_Vector, local[0], local[1], local[2], local[3]);
	}

	HAnimControl *animControl = (this->m_data->m_piAnimControl).m_pPointer;
	if (animControl == nullptr) {
		this->m_mode = eMode_None;
		this->m_overlayMode = eOverlayMode_None;
		this->m_additiveMode[0] = eAdditiveMode_None;
	} else {
		animControl->SetSlotBlend(_17InCarStateMachine_s_fullSlot, 1.0f);
		(this->m_data->m_piAnimControl).m_pPointer->SetSlotBlend(_17InCarStateMachine_s_overlaySlot, 1.0f);
		(this->m_data->m_piAnimControl).m_pPointer->SetSlotBlend(_17InCarStateMachine_s_additiveSlot, 1.0f);
		PlayFullBodyAnim(eAnimType_StandardPose, false);
		if (this->m_data->m_fullBodyAnim.__eq__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
			this->m_data->m_lookIdleRequested = true;
			AnimLib__Id baseId = GetIDForAnim(eAnimType_StandardPose, false);
			HAnimClip baseClip = ((HAnimSystem *)(_7hamster_g_aSingletons[0x1a]))->GetClip(baseId);
			eAnimType playedType;
			CharacterData *cd = this->m_data;
			if (baseClip.__ne__9HAnimClipPOQ29HAnimClip8NullType_i()) {
				HAnimClip clipCopy = baseClip;
				HAnimInstance played = (cd->m_piAnimControl).m_pPointer->PlayAnimation(clipCopy, 0, 0.0f);
				cd->m_fullBodyAnim = played;
				playedType = eAnimType_StandardPose;
			} else {
				playedType = eAnimType_Undef;
			}
			cd->m_fullBodyAnimType = playedType;
		}
		if (this->m_data->m_fullBodyAnim.__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
			s_eInitialFullBodyAnim = this->m_data->m_fullBodyAnimType;
		}
		characterData = this->m_data;
		characterData->m_CharacterRendering.Initialise(characterData->m_characterType, characterData->m_piAnimControl);
		s_eInitialOverlayAnim = eAnimType_None;
		CAutoPtr_const_IVehicle_int_ constVehicle;
		constVehicle.m_pPointer = (this->m_data->m_vehicle).m_pPointer;
		MAv2 *bounds = getDoorAnimAimSpaceBounds(constVehicle, this->m_data->m_door);
		if (bounds != nullptr) {
			this->m_vAimMinBound = bounds[0];
			this->m_vAimMaxBound = bounds[1];
		}
		this->m_overlayMode = eOverlayMode_None;
		switch ((this->m_data->m_animState).m_condition) {
		case eACond_None:
		case eACond_Default:
		case eACond_Crouch:
			SetIdleMode(false);
			break;
		case eACond_Sitting:
			if ((this->m_data->m_animState).m_state == eAState_Drive) {
				SetDriveMode(true);
			} else {
				SetIdleMode(true);
			}
			break;
		case eACond_Frozen:
			if ((this->m_data->m_animState).m_state == eAState_Dead) {
				Die();
				if (this->m_data->m_fullBodyAnim.__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
					this->m_data->m_fullBodyAnim.SetClipTime(1.0f);
				}
				this->m_mode = eMode_Dead;
			} else {
				SetIdleMode(false);
			}
			if (this->m_data->m_fullBodyAnim.__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
				this->m_data->m_fullBodyAnim.DisableTimerUpdates();
			}
			break;
		default:
			break;
		}
		if (this->m_data->m_animPositionType == eCharPositionType_Driver && this->m_character->ValidWeapon()) {
			LockDoor();
		}
		bool weaponTimer = false;
		if (this->m_data->m_animPositionType == eCharPositionType_Driver) {
			weaponTimer = this->m_data->m_eRoleInLife == eCharacterRole_Player;
		}
		this->m_bWeaponTimerOn = weaponTimer;
		if ((uint)(this->m_mode - eMode_Idle) < 2 && this->m_character->ValidWeapon()) {
			this->m_bSmashWindow = true;
			SmashWindow(true);
			if (this->m_data->m_animPositionType == eCharPositionType_Driver) {
				PlayFullBodyAnim(eAnimType_SteerForwardsReverse, true);
			} else {
				PlayFullBodyAnim(eAnimType_DrawnGunPose, true);
			}
			if (this->m_data->m_fullBodyAnim.__ne__13HAnimInstancePOQ213HAnimInstance8NullType_i()) {
				this->m_data->m_fullBodyAnim.DisableTimerUpdates();
				this->m_data->m_fullBodyAnim.SetInputDrivenClipTime(0.5f, 0, false);
			}
			this->m_overlayMode = eOverlayMode_None;
			ResetOverlayTimer();
			if (this->m_data->m_requestedAimWeapon == true) {
				if (this->m_data->m_p_target.m_pPointer->IsValid()) {
					TargetWeapon();
				} else {
					AimWeapon();
				}
			}
		}
	}
	eMode mode = this->m_mode;
	if (mode == eMode_None) {
		return;
	}
	StepMode(mode);
	if (this->m_overlayMode != eOverlayMode_None) {
		StepOverlayMode(this->m_overlayMode);
	}
	eAdditiveMode additive = this->m_additiveMode[0];
	if (additive != eAdditiveMode_None) {
		StepAdditiveMode(additive, 0);
	}
