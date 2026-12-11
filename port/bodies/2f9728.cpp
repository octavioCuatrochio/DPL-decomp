	// Take the first free slot of a buffer (searching from m_lowestfree) and mark it in use.
	auto allocSlot = [](cVehicleObjectBuffer &buf) -> void * {
		if (buf.m_pObjectBuffer == nullptr) {
			return nullptr;
		}
		uint i = buf.m_lowestfree;
		uint8_t *slot = (uint8_t *)buf.m_pObjectBuffer + (size_t)i * buf.m_ObjectSize;
		while (i < buf.m_nobj) {
			if (!buf.m_ObjectInUse[i]) {
				buf.m_ObjectInUse[i] = true;
				buf.m_lowestfree = i + 1;
				return slot;
			}
			i++;
			slot += buf.m_ObjectSize;
		}
		return nullptr;
	};
	// Proxy objects (trailers, trucks...) are only handed out while a vehicle slot is still free.
	auto allocProxy = [&]() -> void * {
		bool vehicleSlotFree = false;
		if (m_VehicleObjectBuffer.m_pObjectBuffer != nullptr) {
			for (uint i = 0; i < m_VehicleObjectBuffer.m_nobj; i++) {
				if (!m_VehicleObjectBuffer.m_ObjectInUse[i]) {
					vehicleSlotFree = true;
					break;
				}
			}
		}
		if (!vehicleSlotFree) {
			return nullptr;
		}
		return allocSlot(m_VehicleProxyObjectBuffer);
	};
	void *pmemory = nullptr;
	switch (type) {
	case EFactoryType_VehicleSpecification:
		pmemory = allocSlot(m_SpecificationObjectBuffer);
		if (pmemory != nullptr) {
			CreateInPlace_CVehicleSpecification(pmemory);
		}
		break;
	case EFactoryType_Bike_Handling:
		pmemory = allocSlot(m_HandlingObjectBuffer);
		if (pmemory != nullptr) {
			CreateInPlace_CBikeHandling(pmemory);
		}
		break;
	case EFactoryType_VehicleSoundSpecification:
		pmemory = allocSlot(m_SoundSpecificationObjectBuffer);
		if (pmemory != nullptr) {
			CreateInPlace_CVehicleSoundSpecification(pmemory);
		}
		break;
	case EFactoryType_Vehicle:
		pmemory = allocSlot(m_VehicleObjectBuffer);
		if (pmemory != nullptr) {
			CreateInPlace_CVehicle(pmemory);
		}
		break;
	case EFactoryType_Car_Handling:
		pmemory = allocSlot(m_HandlingObjectBuffer);
		if (pmemory != nullptr) {
			CreateInPlace_CCarHandling(pmemory);
		}
		break;
	case EFactoryType_ATrailer:
		pmemory = allocProxy();
		if (pmemory != nullptr) {
			CreateInPlace_CATrailer(pmemory);
		}
		break;
	case EFactoryType_ATruck:
		pmemory = allocProxy();
		if (pmemory != nullptr) {
			CreateInPlace_CATruck(pmemory);
		}
		break;
	case EFactoryType_TowTruck:
		pmemory = allocProxy();
		if (pmemory != nullptr) {
			CreateInPlace_CTowTruck(pmemory);
		}
		break;
	case EFactoryType_Tank:
		pmemory = allocProxy();
		if (pmemory != nullptr) {
			CreateInPlace_CTank(pmemory);
		}
		break;
	default:
		break;
	}
	return pmemory;
