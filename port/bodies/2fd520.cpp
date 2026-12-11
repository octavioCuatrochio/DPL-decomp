	// Hand-written from the asm (0x2fd520): take the lowest free object of the wheel-pair pool and
	// construct its two HAwheel members.
	cVehicleObjectBuffer &pool = this->m_WheelPairs;
	sWheelPair *result = nullptr;
	if (pool.m_pObjectBuffer != nullptr) {
		uint i = pool.m_lowestfree;
		char *obj = (char *)pool.m_pObjectBuffer + (size_t)i * pool.m_ObjectSize;
		uint n = pool.m_nobj;
		for (; i < n; i++, obj += pool.m_ObjectSize) {
			if (!pool.m_ObjectInUse[i]) {
				pool.m_ObjectInUse[i] = true;
				pool.m_lowestfree = i + 1;
				result = (sWheelPair *)obj;
				break;
			}
		}
	}
	if (result != nullptr) {
		for (int k = 0; k < 2; k++) {
			::new ((void *)&result->wheel[k]) HAwheel();
		}
	}
	return result;
