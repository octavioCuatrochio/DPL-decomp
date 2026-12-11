	// Hand-written from the asm (0x2ff6a0). The vehicle count is re-read every iteration.
	CVehicleManager *mgr = this->m_pI;
	for (size_t i = 0; i < mgr->m_vVehicles.m_size; i++) {
		IVehicle *v = mgr->m_vVehicles.m_array[i].piVehicle.m_pPointer;
		if (v != nullptr && ((CVehicleSpecification *)v->GetSpecification().m_pPointer)->GetVehicleType() == t) {
			return false;
		}
	}
	return true;
