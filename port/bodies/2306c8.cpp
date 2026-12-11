	MAv4 velocity;
	if (this->RunningStateMachine() == eStateMachine_OnFoot) {
		velocity = m_data.m_onFootStateMachine.GetDesiredWalkVelocity();
	} else {
		AP_SET4(velocity.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	}
	return velocity;
