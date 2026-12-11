	if (this->RunningStateMachine() != eStateMachine_InCar) {
		return true;
	}
	MAm4 matrix = this->GetMatrix();
	MAv4 &shootOffset = this->GetShootPositionOffset();
	return m_data.m_inCarStateMachine.CanTargetPosition(matrix, target, shootOffset, false);
