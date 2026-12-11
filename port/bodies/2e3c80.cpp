	if (this->m_PhysicalPartCount > 8) {
		return false;
	}
	bool canMakePhysical = false;
	if (this->m_bMultiAllowed != 0 && this->m_piPartner.m_pPointer == nullptr) {
		bool blockedByCop = false;
		if ((uint)(this->m_PhysicsPri - 6) < 2) {
			blockedByCop = ((CVehicleSpecification *)(this->m_piSpecification.m_pPointer))->CVehicleSpecification::VehicleIsACop();
		}
		if (!blockedByCop) {
			if (this->m_PhysicsPri != eVehicleControlScripted && this->m_PhysicsState == eDynamic &&
			    this->m_piHandling.m_pPointer->GetPhysicsState() == eNormal) {
				canMakePhysical = true;
			}
		}
	}
	if (!canMakePhysical) {
		return false;
	}
	this->m_PhysicalPartCount = this->m_PhysicalPartCount + 1;
	if (this->m_PhysicalPartCount == 1) {
		this->MakeMulti();
	}
	return true;
