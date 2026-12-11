	// Hand-written from the asm (0x2fc898): pop a free bullet holder; when none is left, the vehicle
	// with the fewest bullet holes gives its holder back (if it has fewer than 64), else the one
	// furthest from pos.
	cFixedStack_void___3_ &stack = this->m_FreeHolders;
	auto count = [&stack]() -> int32 { return (int32)((uint32)((stack.m_pNext - stack.m_Stack) * 4) >> 2); };
	if (!(count() > 0)) {
		float best = 0.0f;
		IVehicle *far = nullptr;
		IVehicle *least = nullptr;
		uint minHeld = 0xffffffffu;
		const float *pp = AP_F4(pos.m_Vector);
		for (size_t k = 0; k < this->m_vVehicles.m_size; k++) {
			IVehicle *v = this->m_vVehicles.m_array[k].piVehicle.m_pPointer;
			if (v == nullptr || v->BulletHolder() == nullptr) {
				continue;
			}
			MAv4 vpos = this->m_vVehicles.m_array[k].piVehicle.m_pPointer->GetPosition();
			const float *vp = AP_F4(vpos.m_Vector);
			float d[4] = {vp[0] - pp[0], vp[1] - pp[1], vp[2] - pp[2], vp[3] - pp[3]};
			float d2 = d[0] * d[0] + d[1] * d[1] + d[2] * d[2] + d[3] * d[3];
			if (best < d2) {
				far = this->m_vVehicles.m_array[k].piVehicle.m_pPointer;
				best = d2;
			}
			uint held = this->m_vVehicles.m_array[k].piVehicle.m_pPointer->BulletsHeld();
			if (held < minHeld) {
				least = this->m_vVehicles.m_array[k].piVehicle.m_pPointer;
				minHeld = held;
			}
		}
		if (least != nullptr && minHeld < 0x40) {
			least->ReleaseBulletHolder();
		} else if (far != nullptr) {
			far->ReleaseBulletHolder();
		}
		if (!(count() > 0)) {
			return nullptr;
		}
	}
	stack.m_pNext = stack.m_pNext - 1;
	return *stack.m_pNext;
