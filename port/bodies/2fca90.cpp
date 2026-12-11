	// Hand-written from the asm (0x2fca90): take the lowest free damage-section holder; when the pool
	// is full, take one from the damaged vehicle furthest from the camera (behind the camera counts as
	// 500 further) among those of at least the applicant's priority, and remember it on the hit list.
	auto alloc = [this]() -> void * {
		cVehicleObjectBuffer &pool = this->m_DamageSectionHolders;
		if (pool.m_pObjectBuffer == nullptr) {
			return nullptr;
		}
		uint i = pool.m_lowestfree;
		char *obj = (char *)pool.m_pObjectBuffer + (size_t)i * pool.m_ObjectSize;
		uint n = pool.m_nobj;
		for (; i < n; i++, obj += pool.m_ObjectSize) {
			if (!pool.m_ObjectInUse[i]) {
				pool.m_ObjectInUse[i] = true;
				pool.m_lowestfree = i + 1;
				return obj;
			}
		}
		return nullptr;
	};
	void *ptr = alloc();
	if (ptr != nullptr) {
		return ptr;
	}
	IVehicle *victim = nullptr;
	uint32 pri = (uint32)piApplicant.m_pPointer->GetPhysicsPriority();
	MAm4 cam = Game_GetCameraMatrix();
	const float *campos = AP_F4(cam.m_Matrix.col[3]);
	const float *camfwd = AP_F4(cam.m_Matrix.col[2]);
	MAv4 apos = piApplicant.m_pPointer->GetPosition();
	const float *ap = AP_F4(apos.m_Vector);
	float best;
	{
		float d[4] = {campos[0] - ap[0], campos[1] - ap[1], campos[2] - ap[2], campos[3] - ap[3]};
		best = __builtin_sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2] + d[3] * d[3]);
	}
	for (size_t k = 0; k < this->m_vVehicles.m_size; k++) {
		IVehicle *v = this->m_vVehicles.m_array[k].piVehicle.m_pPointer;
		if (v == nullptr) {
			continue;
		}
		uint32 p = (uint32)v->GetPhysicsPriority();
		if (p == 6 || p == 1 || p < pri) {
			continue;
		}
		if (v->GetDamagePart(0) == nullptr) {   // $5 = 0 in the delay slot
			continue;
		}
		MAv4 vpos = this->m_vVehicles.m_array[k].piVehicle.m_pPointer->GetPosition();
		const float *vp = AP_F4(vpos.m_Vector);
		float d[4] = {campos[0] - vp[0], campos[1] - vp[1], campos[2] - vp[2], 0.0f};
		float dist = __builtin_sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2] + d[3] * d[3]);
		if (1e-05f < __builtin_fabsf(dist)) {
			float inv = 1.0f / dist;
			for (int c = 0; c < 4; c++) {
				d[c] = d[c] * inv;
			}
		}
		float dot = d[0] * camfwd[0] + d[1] * camfwd[1] + d[2] * camfwd[2] + d[3] * camfwd[3];
		if (dot <= 0.5f && 10.0f < dist) {
			dist = dist + 500.0f;
		}
		if (best < dist) {
			victim = this->m_vVehicles.m_array[k].piVehicle.m_pPointer;
			best = dist;
		}
	}
	if (victim != nullptr && victim->ReleaseDamageSectionHolder()) {
		ptr = alloc();
	}
	if (ptr != nullptr && victim != nullptr && this->m_vHitlist.m_size < 32) {
		this->m_vHitlist.m_array[this->m_vHitlist.m_size].m_pPointer = victim;
		this->m_vHitlist.m_size = this->m_vHitlist.m_size + 1;
	}
	return ptr;
