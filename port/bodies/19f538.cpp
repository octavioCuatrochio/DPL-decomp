	// Hand-written from the asm (0x19f538).
	CCharacter *c = this->m_piCharacter.m_pPointer;
	if (c != nullptr) {
		return c->GetVehicle();
	}
	ILifeInstance_Vehicle *v = this->m_vehiclePtr.m_pPointer;
	if (v == nullptr) {
		CAutoPtr_IVehicle_int_ none = {nullptr};
		return none;
	}
	return v->IVehiclePtr();
