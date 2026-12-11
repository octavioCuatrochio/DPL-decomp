	eStateMachine runningStateMachine = this->RunningStateMachine();
	if (runningStateMachine != eStateMachine_InCar) {
		return true;
	}
	CAutoPtr_IVehicle_int_ targetVehicle = target.m_pPointer->GetVehicle();
	CAutoPtr_const_IVehicle_int_ ownVehicle = this->GetVehicle__c();
	if (targetVehicle.m_pPointer == ownVehicle.m_pPointer) {
		return false;
	}
	MAm4 matrix = this->GetMatrix();
	MAv4 targetPosition = target.m_pPointer->GetPosition();
	MAv4 &shootOffset = this->GetShootPositionOffset();
	return m_data.m_inCarStateMachine.CanTargetPosition(matrix, targetPosition, shootOffset, false);
