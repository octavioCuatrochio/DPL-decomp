	eCharacterOrientation orientation = this->m_data->m_requestedTargetOrientation;
	if (orientation == eCharacterOrientation_Inverted) {
		setupAnimType = this->SetupGetOutInvertedCar(m);
		return true;
	}
	m = this->m_character->GetMatrix();
	setupAnimType = eAnimType_None;
	if (orientation == eCharacterOrientation_OnSide) {
		this->SetupGetOutOnSideCar();
	}
	else {
		this->SetupGetOutUprightCar();
	}
	return false;
