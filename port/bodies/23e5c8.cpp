	if (this->m_data == nullptr || this->m_character == nullptr) {
		return;
	}
	CAutoPtr_IVehicle_int_ piVehicle = this->m_character->GetVehicle();
	if (piVehicle.m_pPointer == nullptr) {
		piVehicle = this->m_character->GetEnteringVehicle();
	} else {
		// stop the vehicle: handbrake on, everything else released
		SVehicleManipulationPacket packet;
		packet.fHornVolume = 0.0f;
		packet.bHandbrake = true;
		packet.bNitro = false;
		packet.bAction1 = false;
		packet.bBrakeIsPressed = false;
		packet.fThrust = 0.0f;
		packet.fBurnout = 0.0f;
		packet.fSteerValue = 0.0f;
		packet.fLeanFB = 0.0f;
		piVehicle.m_pPointer->SendManipulationPacket(packet);
		if (this->m_data->m_animPositionType == eCharPositionType_Driver) {
			sSimpleInstruction_eMsgDriverExitVehicle_ msg;
			msg.msgid = eMsgDriverExitVehicle;
			piVehicle.m_pPointer->SendVehicleMessage(msg);
		}
	}
	if (piVehicle.m_pPointer == nullptr) {
		return;
	}

	this->m_data->m_requestedEnterExitReason = eChangeVehicle_Teleport;
	CharacterData *data = this->m_data;
	EDriverEmbarkationState embarkation = data->m_embarkationState;
	if (embarkation == EDriverEmbarkationState_Driving) {
		if (data->m_enterExitReason == eChangeVehicle_None) {
			this->m_character->NotifyObservers(ENotification_StartedAttemptingToGetOut, data->m_door, EDetails_None);
		}
		CAutoPtr_IVehicle_int_ entering = this->m_character->GetEnteringVehicle();
		if (entering.m_pPointer == nullptr) {
			this->m_character->SetEnteringVehicle(piVehicle, EVehicleDoor_Undef);
		} else {
			entering = this->m_character->GetEnteringVehicle();
			if (entering.m_pPointer != piVehicle.m_pPointer) {
				this->m_character->ReleaseEnteringVehicle(true);
				this->m_character->SetEnteringVehicle(piVehicle, EVehicleDoor_Undef);
			}
		}
		this->m_data->m_embarkationState = EDriverEmbarkationState_AttemptingToGetOut;
		data = this->m_data;
		AP_SET4(data->m_requestedUp.m_Vector, 0.0f, 1.0f, 0.0f, 0.0f);
		data = this->m_data;
		AP_SET4(data->m_requestedOffset.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		data = this->m_data;
		embarkation = data->m_embarkationState;
	}
	if (embarkation == EDriverEmbarkationState_AttemptingToGetOut) {
		if (data->m_enterExitReason == eChangeVehicle_None) {
			data->m_enterExitReason = data->m_requestedEnterExitReason;
			this->m_data->m_requestedEnterExitReason = eChangeVehicle_Undef;
			this->m_character->NotifyObservers(ENotification_StartedGettingOut, this->m_data->m_door, EDetails_None);
			data = this->m_data;
		}
		data->m_embarkationState = EDriverEmbarkationState_GettingOut;
	} else {
		data->m_enterExitReason = data->m_requestedEnterExitReason;
		this->m_data->m_requestedEnterExitReason = eChangeVehicle_Undef;
	}
	this->m_character->InvalidateLookAt(true);
	this->m_data->m_requestedReloadWeapon = false;
	this->m_data->m_requestedHolsterWeapon = false;
	this->m_data->m_requestedShootWeapon = false;
	this->m_data->m_requestedAimWeapon = false;
	this->m_character->InvalidateWeapon();
	this->m_data->m_weaponAnimType = eWeaponAnimType_None;
	this->m_data->m_weaponPropLocator = (uint32)_13CharacterData_s_idPropNone;
	this->m_character->NotifyObservers(ENotification_OutOfVehicle, this->m_data->m_door, EDetails_None);
	this->m_data->m_enterExitReason = eChangeVehicle_Undef;
	this->m_data->m_animDriveType = None;
	this->m_data->m_animPositionType = eCharPositionType_GenericPosition;
	this->m_data->m_embarkationState = EDriverEmbarkationState_OutOfVehicle;
	this->m_bOnBike = false;
	this->m_bSmashWindow = false;
	CAutoPtr_const_IVehicle_int_ constVehicle;
	constVehicle.m_pPointer = (this->m_data->m_vehicle).m_pPointer;
	MAv2 *bounds = getDoorAnimAimSpaceBounds(constVehicle, this->m_data->m_door);
	if (bounds != nullptr) {
		this->m_vAimMinBound = bounds[0];
		this->m_vAimMaxBound = bounds[1];
	}
	UnlockDoor();
	this->m_bWeaponTimerOn = false;
	ResetOverlayTimer();
	ResetTimer();
	ResetOverlayTimer();
	ResetAdditiveTimer();
	ResetDoorTimer();
	this->m_bCloseDoorOn = false;
	this->m_bCloseDoorRequested = false;
	(this->m_nextWeapon).m_pPointer = nullptr;
	this->m_bReload = false;
	ResetBreatheAdditiveAnim();
	ResetAdditiveAnim();
	ResetOverlayAnim();
	StopFullBodyAnim();
	(this->m_data->m_piAnimControl).m_pPointer->SetSlotBlend(_17InCarStateMachine_s_fullSlot, 1.0f);
	(this->m_data->m_piAnimControl).m_pPointer->SetSlotBlend(_17InCarStateMachine_s_overlaySlot, 1.0f);
	(this->m_data->m_piAnimControl).m_pPointer->SetSlotBlend(_17InCarStateMachine_s_additiveSlot, 1.0f);
	data = this->m_data;
	this->m_mode = eMode_None;
	this->m_overlayMode = eOverlayMode_None;
	this->m_additiveMode[0] = eAdditiveMode_None;
	this->m_additiveMode[1] = eAdditiveMode_None;
	(data->m_animState).m_condition = eACond_None;
	eAnimState state = eAState_Dead;
	if ((this->m_data->m_animState).m_state != eAState_Dead) {
		state = eAState_None;
	}
	(this->m_data->m_animState).m_state = state;
	this->m_data->m_onFootStateMachine.ExitedVehicle(pExitM);
	(this->m_data->m_piAttachMatrix).m_pPointer = nullptr;
	data = this->m_data;
	AP_SET4(data->m_v4AttachOffset.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
