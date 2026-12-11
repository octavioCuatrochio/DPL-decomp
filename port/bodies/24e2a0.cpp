	eCharPositionType positionType = eCharPositionType_GenericPosition;
	Type__6_7852 driveType = None;
	if (bKeepAnimationTypes) {
		driveType = this->m_data->m_animDriveType;
		positionType = this->m_data->m_animPositionType;
	}
	OnFootStateMachine::ExitVehicleDetach(this->m_data, this->m_character, exitDetails);
	this->m_data->m_animPositionType = positionType;
	this->m_data->m_animDriveType = driveType;
	CharacterData *data = this->m_data;
	for (int i = 0; i < 4; i++) {
		AP_F4((data->m_animatedAttachOffset).m_Vector)[i] = 0.0f;
	}
	data = this->m_data;
	for (int i = 0; i < 4; i++) {
		AP_F4((data->m_prevAnimatedAttachOffset).m_Vector)[i] = 0.0f;
	}
	this->m_requestedDoor = this->m_data->m_door;
	this->m_data->m_door = EVehicleDoor_None;
	this->m_doorPart = PST_NONE;
	this->m_doorPosition = 0.0f;
	this->m_ignoreDoor = true;
	if (-3.40282347e+38f < this->m_groundHeight) {
		this->m_flying = !(AP_F4((this->m_data->m_m4Matrix).m_Matrix.col[3])[1] <= this->m_groundHeight);
	}
	else {
		this->m_flying = true;
	}
