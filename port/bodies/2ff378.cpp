	// Hand-written from the asm (0x2ff378): give an object back to its fixed-size pool.
	cVehicleObjectBuffer &pool = this->m_pI->m_AnimatingPanelManagers;
	char *p = (char *)ptr;
	char *buf = (char *)pool.m_pObjectBuffer;
	bool freed = false;
	if (buf != nullptr && !(p < buf) && !(buf + pool.m_BufferSize < p)) {
		size_t size = pool.m_ObjectSize;
		uint i = size != 0 ? (uint)((size_t)(p - buf) / size) : 0xffffffffu;   // divu by 0: LO = -1
		char *obj = buf + (size_t)i * size;
		uint n = pool.m_nobj;
		for (; i < n; i++, obj += size) {
			if (!(p < obj) && p < obj + size) {
				freed = true;
				pool.m_ObjectInUse[i] = false;
				if (i < pool.m_lowestfree) {
					pool.m_lowestfree = i;
				}
				break;
			}
		}
	}
	if (freed) {
		ptr = nullptr;
	}
