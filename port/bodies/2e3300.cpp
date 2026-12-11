	CIVehicleManager *vehicleMgr = (CIVehicleManager *)_7hamster_g_aSingletons[0xc4];
	for (int panel = 0; panel < 20; panel++) {
		for (int material = 0; material < 2; material++) {
			for (int bucket = 0; bucket < 8; bucket++) {
				this->m_PanelData[panel].m_nActive[material][bucket] = 0;
				if (this->m_pBulletModels[panel][material][bucket] != nullptr) {
					vehicleMgr->CIVehicleManager::ReleaseRuntimeModel(_13sBulletHolder_materials[material], this->m_pBulletModels[panel][material][bucket]);
				}
			}
		}
	}
