	ShutdownVehicleSpooling();
	if (m_vVehicles.m_size != 0) {
		size_t i = 0;
		do {
			SVehicleData &data = m_vVehicles.m_array[i];
			if (data.bHasVultures) {
				FeedTheVultures(CAutoPtr_const_IVehicle_int_{data.piVehicle.m_pPointer});
			}
			void_DeleteVehicle_IHandlingInternal__IVehicle_(data.piHandling, data.piVehicle);
			i++;
		} while (i != m_vVehicles.m_size);
	}
	while (m_FreeHolders.m_pNext - m_FreeHolders.m_Stack != 0) {
		void *holder = m_FreeHolders.m_pNext[-1];
		if (holder != nullptr) {
			__builtin_vec_delete(holder);
		}
		m_FreeHolders.m_pNext--;
	}
	for (int i = 0; i < 2; i++) {
		while (m_FreeModels[i].m_pNext - m_FreeModels[i].m_Stack != 0) {
			cQuadDecalBucket *bucket = m_FreeModels[i].m_pNext[-1];
			if (bucket != nullptr) {
				bucket->~cQuadDecalBucket();
				__builtin_delete(bucket);
			}
			m_FreeModels[i].m_pNext--;
		}
		if (m_piVRTMMC[i].m_pPointer != nullptr) {
			CDeleteRuntimeModelContainer *task = (CDeleteRuntimeModelContainer *)operator_new(sizeof(CDeleteRuntimeModelContainer), const_cast<char *>("z:/Projects/Vehicles/Dev/Vehicles/Simulation/Vehicle/CVehicleManager.cpp"), 0x5b8);
			IModelContainer *container = m_piVRTMMC[i].m_pPointer;
			new (task) CDeleteRuntimeModelContainer();
			task->m_piContainer.m_pPointer = container;
			container->UnRegisterData();
			((CTaskManager *)_7hamster_g_aSingletons[9])->AddTask(CAutoPtr_ITask_int_{task});
			m_piVRTMMC[i].m_pPointer = nullptr;
		}
	}
	if (_7hamster_g_aSingletons[0x6c] != nullptr) {
		((CISFXServer *)_7hamster_g_aSingletons[0x6c])->CISFXServer::VehicleManagerShutdownNotice();
	}
	m_pref.SetPushingVehicle(tVehicleModelUID_Invalid);
	m_WheelPairs.Shutdown();
	m_AnimatingPanelManagers.Shutdown();
	m_CollisionShapeHolders.Shutdown();
	m_MovingPartHolders.Shutdown();
	m_DamageSectionHolders.Shutdown();
