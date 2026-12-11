	// Hand-written from the asm (0x2fedf0). The vehicle count is re-read every iteration.
	CVehicleManager *mgr = this->m_pI;
	for (size_t i = 0; i < mgr->m_vVehicles.m_size; i++) {
		IVehicle *v = mgr->m_vVehicles.m_array[i].piVehicle.m_pPointer;
		if (v != nullptr) {
			v->PostPhysicsStep();
		}
	}
	nVehicleCollisionRecords__ResetCollisionRecords();
