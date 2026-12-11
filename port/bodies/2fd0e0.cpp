	// Hand-written from the asm (0x2fd0e0): take the lowest free object of the pool; when the pool is
	// full, ask vehicles of lower physics priority to release theirs until one comes free.
	auto alloc = [this]() -> void * {
		cVehicleObjectBuffer &pool = this->m_AnimatingPanelManagers;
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
	eVehicleControl pri = piApplicant.m_pPointer->GetPhysicsPriority();
	for (size_t k = 0; k < this->m_vVehicles.m_size && ptr == nullptr; k++) {
		IVehicle *v = this->m_vVehicles.m_array[k].piVehicle.m_pPointer;
		if (v == nullptr) {
			continue;
		}
		if ((uint32)pri < (uint32)v->GetPhysicsPriority() && this->m_vVehicles.m_array[k].piVehicle.m_pPointer->ReleaseAnimatingPanelManager()) {
			ptr = alloc();
		}
	}
	return ptr;
