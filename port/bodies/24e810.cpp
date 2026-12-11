	EDriverEmbarkationState EVar1;
	bool bVar3;
	CharacterData *pCVar4;
	bool bVar5;
	MAreal MVar6;
	float fVar7;
	float fVar8;
	float fVar9;
	float fVar10;

	fVar7 = 0.0f;
	fVar8 = 0.0f;
	fVar9 = 0.0f;
	fVar10 = 0.0f;
	bVar5 = false;
	bVar3 = this->IsOnFloor();
	if (bVar3) {
		pCVar4 = this->m_data;
		EVar1 = pCVar4->m_embarkationState;
		if ((EVar1 == EDriverEmbarkationState_AttemptingToGetIn) ||
			(EVar1 == EDriverEmbarkationState_GettingIn)) {
			MVar6 = (this->m_character)->GetMaximumExitVehicleToIdleSpeed();
			if (AP_F4(abortVelocity.m_Vector)[0] * AP_F4(abortVelocity.m_Vector)[0] +
					AP_F4(abortVelocity.m_Vector)[1] * AP_F4(abortVelocity.m_Vector)[1] +
					AP_F4(abortVelocity.m_Vector)[2] * AP_F4(abortVelocity.m_Vector)[2] +
					AP_F4(abortVelocity.m_Vector)[3] * AP_F4(abortVelocity.m_Vector)[3] <= MVar6 * MVar6) {
				return false;
			}
			if (EVar1 == EDriverEmbarkationState_GettingIn) {
				pCVar4 = this->m_data;
			}
			else if (EVar1 == EDriverEmbarkationState_AttemptingToGetIn) {
				this->m_data->m_enterExitReason = this->m_data->m_requestedEnterExitReason;
				this->m_data->m_requestedEnterExitReason = eChangeVehicle_Undef;
				this->m_data->m_embarkationState = EDriverEmbarkationState_GettingIn;
				pCVar4 = this->m_data;
			}
			else {
				pCVar4 = this->m_data;
			}
			bVar5 = true;
			this->EnterExitCloseDoor(CAutoPtr_IVehicle_int_{(decltype(CAutoPtr_IVehicle_int_::m_pPointer))((pCVar4->m_requestedVehicle).m_pPointer)}, this->m_doorPart);
			ExitVehicleDone(this->m_data,this->m_character,EDetails_OutOfVehicle_AbortedGettingIn);
			pCVar4 = this->m_data;
			AP_F4((pCVar4->m_animatedAttachOffset).m_Vector)[0] = fVar7 - fVar7;
			AP_F4((pCVar4->m_animatedAttachOffset).m_Vector)[1] = fVar8 - fVar8;
			AP_F4((pCVar4->m_animatedAttachOffset).m_Vector)[2] = fVar9 - fVar9;
			AP_F4((pCVar4->m_animatedAttachOffset).m_Vector)[3] = fVar10 - fVar10;
			pCVar4 = this->m_data;
			AP_F4((pCVar4->m_prevAnimatedAttachOffset).m_Vector)[0] = fVar7 - fVar7;
			AP_F4((pCVar4->m_prevAnimatedAttachOffset).m_Vector)[1] = fVar8 - fVar8;
			AP_F4((pCVar4->m_prevAnimatedAttachOffset).m_Vector)[2] = fVar9 - fVar9;
			AP_F4((pCVar4->m_prevAnimatedAttachOffset).m_Vector)[3] = fVar10 - fVar10;
			this->m_requestedDoor = EVehicleDoor_Undef;
			this->m_data->m_door = EVehicleDoor_None;
			this->m_ignoreDoor = true;
			this->m_doorPart = PST_NONE;
			this->m_doorPosition = 0.0f;
		}
		else if (EVar1 - EDriverEmbarkationState_GettingOut < 2) {
			if (EVar1 == EDriverEmbarkationState_AttemptingToGetOut) {
				if (pCVar4->m_enterExitReason == eChangeVehicle_None) {
					pCVar4->m_enterExitReason = pCVar4->m_requestedEnterExitReason;
					this->m_data->m_requestedEnterExitReason = eChangeVehicle_Undef;
					(this->m_character)->NotifyObservers(ENotification_StartedGettingOut, this->m_data->m_door, EDetails_None);
					pCVar4 = this->m_data;
				}
				else {
					pCVar4 = this->m_data;
				}
				pCVar4->m_embarkationState = EDriverEmbarkationState_GettingOut;
				pCVar4 = this->m_data;
			}
			else {
				pCVar4 = this->m_data;
			}
			bVar5 = true;
			this->EnterExitCloseDoor(CAutoPtr_IVehicle_int_{(decltype(CAutoPtr_IVehicle_int_::m_pPointer))((pCVar4->m_requestedVehicle).m_pPointer)}, this->m_doorPart);
			OnFootStateMachine::ExitVehicleDetach(this->m_data, this->m_character, EDetails_OutOfVehicle_FinishedGettingOut);
			pCVar4 = this->m_data;
			AP_F4((pCVar4->m_animLinearVelocity).m_Vector)[0] = fVar7 - fVar7;
			AP_F4((pCVar4->m_animLinearVelocity).m_Vector)[1] = fVar8 - fVar8;
			AP_F4((pCVar4->m_animLinearVelocity).m_Vector)[2] = fVar9 - fVar9;
			AP_F4((pCVar4->m_animLinearVelocity).m_Vector)[3] = fVar10 - fVar10;
			this->m_data->m_animLinearRotationY = 0.0f;
			pCVar4 = this->m_data;
			AP_F4((pCVar4->m_animatedAttachOffset).m_Vector)[0] = fVar7 - fVar7;
			AP_F4((pCVar4->m_animatedAttachOffset).m_Vector)[1] = fVar8 - fVar8;
			AP_F4((pCVar4->m_animatedAttachOffset).m_Vector)[2] = fVar9 - fVar9;
			AP_F4((pCVar4->m_animatedAttachOffset).m_Vector)[3] = fVar10 - fVar10;
			pCVar4 = this->m_data;
			AP_F4((pCVar4->m_prevAnimatedAttachOffset).m_Vector)[0] = fVar7 - fVar7;
			AP_F4((pCVar4->m_prevAnimatedAttachOffset).m_Vector)[1] = fVar8 - fVar8;
			AP_F4((pCVar4->m_prevAnimatedAttachOffset).m_Vector)[2] = fVar9 - fVar9;
			AP_F4((pCVar4->m_prevAnimatedAttachOffset).m_Vector)[3] = fVar10 - fVar10;
			this->m_requestedDoor = EVehicleDoor_Undef;
			this->m_data->m_door = EVehicleDoor_None;
			this->m_ignoreDoor = true;
			this->m_doorPart = PST_NONE;
			this->m_doorPosition = 0.0f;
			(this->m_data->m_animState).m_condition = eACond_Default;
			(this->m_data->m_animState).m_state = eAState_Default;
		}
	}
	if ((bVar5 == true) && (bState)) {
		this->SetIdleMode(true);
		this->SetIdleOverlayMode();
	}
	return bVar5;
