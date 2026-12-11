	static const ushort containerIDs[2] = {0x43d, 0x43e};
	const char *managerFile = "z:/Projects/Vehicles/Dev/Vehicles/Simulation/Vehicle/CVehicleManager.cpp";
	const char *bufferFile = "z:/Projects/Vehicles/Dev/Vehicles/Simulation/Vehicle/cVehicleObjectBuffer.h";
	VehicleDayNightCycleStubs__Reset();
	nVehicleCollisionRecords__ResetCollisionRecords();
	m_PanelMultiTokens = 10;
	m_pref.m_pushee = tVehicleModelUID_Invalid;
	m_HighRequests.list.m_pNext = m_HighRequests.list.m_Stack;
	m_LowRequests.list.m_pNext = m_LowRequests.list.m_Stack;
	m_Available.list.m_pNext = m_Available.list.m_Stack;
	m_pref.m_state = eWaiting;
	m_pref.m_timer = 0.0f;
	m_MultisInUse = 0;
	m_bMultiLock = false;
	m_DrawHigh = 0;
	m_Rand.m_index = 0;
	int seed = 1;
	for (int i = 0; i < 17; i++) {
		m_Rand.m_state[i] = seed;
		seed = seed * 0x1e0f3 + 0x23ec4e;
	}
	for (int i = 0; i < 20; i++) {
		m_Rand.asInt32();
	}
	for (int i = 0; i < 3; i++) {
		void *holder = operator_new___(((sizeof_sbulletholder >> 4) + 1) * 0x10, const_cast<char *>(managerFile), 0x631);
		*m_FreeHolders.m_pNext = holder;
		m_FreeHolders.m_pNext++;
	}
	auto setup = [&](cVehicleObjectBuffer &buf, size_t objectsize) {
		buf.m_lowestfree = 0;
		if (buf.m_nobj != 0) {
			buf.m_ObjectInUse = (bool *)operator_new___(buf.m_nobj, const_cast<char *>(bufferFile), 0x3d);
			for (uint i = 0; i < buf.m_nobj; i++) {
				buf.m_ObjectInUse[i] = false;
			}
			buf.m_ObjectSize = objectsize;
			buf.m_pObjectBuffer = operator_new___(((objectsize * buf.m_nobj >> 4) + 1) * 0x10, const_cast<char *>(bufferFile), 0x41);
			buf.m_BufferSize = ((objectsize * buf.m_nobj >> 4) + 1) * 0x10;
		}
	};
	setup(m_DamageSectionHolders, sizeof_cdamagesectionholder);
	setup(m_MovingPartHolders, sizeof_cmovingpartholder);
	setup(m_CollisionShapeHolders, sizeof_cmutablecollisionshape);
	setup(m_AnimatingPanelManagers, sizeof_canimatingpanelmanager);
	setup(m_WheelPairs, sizeof(sWheelPair));
	IRenderer *renderer = (IRenderer *)_7hamster_g_aSingletons[4];
	for (int i = 0; i < 2; i++) {
		SRTModel createmodel;
		m_piVRTMMC[i].m_pPointer = nullptr;
		m_FreeModels[i].m_pNext = m_FreeModels[i].m_Stack;
		createmodel.nNumRTModels = i == 1 ? 4 : 0x10;
		createmodel.eType = ST_QUAD_LIST;
		createmodel.nModelContainerID = containerIDs[i];
		createmodel.nNumVerticesPerRTModel = 0x40;
		createmodel.hMaterial.handle_m = i == 0 ? 0x3b000a : 0x3b000c;
		PI_MATERIAL_HANDLE hMat = createmodel.hMaterial;
		m_piVRTMMC[i].m_pPointer = renderer->CreateModelContainer(MC_RUNTIMEGEOM, &createmodel).m_pPointer;
		if (m_piVRTMMC[i].m_pPointer != nullptr) {
			int numModels = i == 1 ? 4 : 0x10;
			for (int n = 0; n < numModels; n++) {
				PI_MODEL_HANDLE hModel;
				hModel.handle_m = (uint)containerIDs[i] << 0x10 | n;
				void *mem = operator_new(sizeof(cQuadDecalBucket), const_cast<char *>(managerFile), 0x691);
				cQuadDecalBucket *bucket = new (mem) cQuadDecalBucket(0x10, hModel, hMat, m_piVRTMMC[i], nullptr);
				*m_FreeModels[i].m_pNext = bucket;
				m_FreeModels[i].m_pNext++;
			}
		}
	}
	StartupVehicleSpooling();
