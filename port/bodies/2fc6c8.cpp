	// Hand-written from the asm (0x2fc6c8): pop a free decal bucket; when none is left, the vehicle
	// holding run-time models that is furthest from pos gives one back first.
	cFixedStack_cQuadDecalBucket___16_ &stack = this->m_FreeModels[type];
	// PS2: (bytes >> 2) of the unsigned byte difference, then a signed > 0 test
	auto count = [&stack]() -> int32 { return (int32)((uint32)((stack.m_pNext - stack.m_Stack) * 4) >> 2); };
	if (!(count() > 0)) {
		float best = 0.0f;
		IVehicle *victim = nullptr;
		const float *pp = AP_F4(pos.m_Vector);
		for (size_t k = 0; k < this->m_vVehicles.m_size; k++) {
			IVehicle *v = this->m_vVehicles.m_array[k].piVehicle.m_pPointer;
			if (v == nullptr || v->NumRTModelsHeld() == 0) {
				continue;
			}
			MAv4 vpos = this->m_vVehicles.m_array[k].piVehicle.m_pPointer->GetPosition();
			const float *vp = AP_F4(vpos.m_Vector);
			float d[4] = {vp[0] - pp[0], vp[1] - pp[1], vp[2] - pp[2], vp[3] - pp[3]};
			float d2 = d[0] * d[0] + d[1] * d[1] + d[2] * d[2] + d[3] * d[3];
			if (best < d2) {
				victim = this->m_vVehicles.m_array[k].piVehicle.m_pPointer;
				best = d2;
			}
		}
		if (victim != nullptr) {
			victim->ReleaseRTModel(pos);   // $5 = pos
		}
		if (!(count() > 0)) {
			return nullptr;
		}
	}
	stack.m_pNext = stack.m_pNext - 1;
	cQuadDecalBucket *b = *stack.m_pNext;
	b->m_Next = 0;
	b->m_nQuads = 0;
	return b;
