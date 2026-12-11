	const char *file = "Z:\\Projects\\Vehicles\\Dev\\Vehicles\\Simulation\\Vehicle\\CVehicleManager.cpp";
	auto setup = [&](cVehicleObjectBuffer &buf, size_t objectsize) {
		buf.m_lowestfree = 0;
		if (buf.m_nobj != 0) {
			buf.m_ObjectInUse = (bool *)operator_new___(buf.m_nobj, const_cast<char *>(file), 0x3d);
			for (uint i = 0; i < buf.m_nobj; i++) {
				buf.m_ObjectInUse[i] = false;
			}
			buf.m_ObjectSize = objectsize;
			buf.m_pObjectBuffer = operator_new___(((objectsize * buf.m_nobj >> 4) + 1) * 0x10, const_cast<char *>(file), 0x41);
			buf.m_BufferSize = ((objectsize * buf.m_nobj >> 4) + 1) * 0x10;
		}
	};
	setup(m_VehicleObjectBuffer, sizeof_cvehicle);
	size_t proxysize = sizeof_catrailer;
	if (proxysize < sizeof_catruck) {
		proxysize = sizeof_catruck;
	}
	if (proxysize < sizeof_CTank) {
		proxysize = sizeof_CTank;
	}
	if (proxysize < sizeof_CTowTruck) {
		proxysize = sizeof_CTowTruck;
	}
	setup(m_VehicleProxyObjectBuffer, proxysize);
	size_t handlingsize = sizeof_ccarhandling;
	if (handlingsize <= sizeof_cbikehandling) {
		handlingsize = sizeof_cbikehandling;
	}
	setup(m_HandlingObjectBuffer, handlingsize);
	setup(m_SpecificationObjectBuffer, sizeof_cvehiclespecification);
	setup(m_SoundSpecificationObjectBuffer, sizeof_cvehiclesoundspecification);
