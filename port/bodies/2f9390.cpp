	cVehicleObjectBuffer *buffers[] = {
		&m_VehicleObjectBuffer,
		&m_VehicleProxyObjectBuffer,
		&m_HandlingObjectBuffer,
		&m_SpecificationObjectBuffer,
		&m_SoundSpecificationObjectBuffer,
	};
	for (cVehicleObjectBuffer *buf : buffers) {
		uint8_t *base = (uint8_t *)buf->m_pObjectBuffer;
		uint8_t *ptr = (uint8_t *)pObj;
		if (base == nullptr || ptr < base || ptr > base + buf->m_BufferSize || buf->m_ObjectSize == 0) {
			continue;
		}
		uint i = (uint)((ptr - base) / buf->m_ObjectSize);
		uint8_t *elem = base + (size_t)i * buf->m_ObjectSize;
		while (i < buf->m_nobj) {
			if (elem <= ptr && ptr < elem + buf->m_ObjectSize) {
				buf->m_ObjectInUse[i] = false;
				if (i < buf->m_lowestfree) {
					buf->m_lowestfree = i;
				}
				return;
			}
			i++;
			elem += buf->m_ObjectSize;
		}
	}
