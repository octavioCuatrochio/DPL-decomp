	bool result;
	if (bEnter) {
		if (this->IsOnFloor()) {
			return this->GetEnteringVehicle().m_pPointer == nullptr;
		}
		if (m_data.m_embarkationState == EDriverEmbarkationState_GettingIn) {
			return false;
		}
	} else {
		if (!this->IsOnFloor()) {
			return this->GetVehicle().m_pPointer == nullptr;
		}
		if (m_data.m_embarkationState == EDriverEmbarkationState_GettingOut) {
			return false;
		}
	}
	result = false;
	if (this->RunningStateMachine() == eStateMachine_OnFoot && requestedEnterExitReason == eChangeVehicle_OnOwnAccord) {
		ICharacter *previousDriver = m_data.m_previousDriver.m_pPointer;
		result = false;
		if (previousDriver == nullptr || previousDriver->GetEmbarkationState() == EDriverEmbarkationState_Driving) {
			float brakeSpeed = this->GetMaximumExitVehicleBrakeSpeed();
			MAv4 heading = this->GetHeadingVector();
			MAv4 abortVelocity;
			for (int lane = 0; lane < 4; lane++) {
				AP_F4(abortVelocity.m_Vector)[lane] = AP_F4(heading.m_Vector)[lane] * brakeSpeed;
			}
			result = m_data.m_onFootStateMachine.EnterExitVehicleAbort(abortVelocity, true);
		}
		if (result) {
			MAv4 headingDirection = this->GetHeadingVector();
			this->FaceDirection(headingDirection);
			result = true;
		} else {
			result = false;
		}
	}
	return result;
