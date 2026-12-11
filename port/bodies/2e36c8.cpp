	cBulletDataReader bullets;
	bullets.m_pHeader = piSpec.m_pPointer->m_pBulletData;
	bullets.m_pBullets = nullptr;
	bullets.FindBullets();
	if (this->m_pBulletModels[panel][material][bucket] != nullptr) {
		((CIVehicleManager *)(_7hamster_g_aSingletons[0xc4]))->CIVehicleManager::ReleaseRuntimeModel(_13sBulletHolder_materials[material], this->m_pBulletModels[panel][material][bucket]);
		this->m_nModels = this->m_nModels - 1;
		this->m_PanelData[panel].numbuckets[material] = this->m_PanelData[panel].numbuckets[material] - 1;
	}
	this->m_PanelData[panel].m_nActive[material][bucket] = 0;
	uint32 firstHole = bullets.m_pHeader[panel + 2];
	uint32 endHole;
	if ((uint)(panel + 1) < bullets.m_pHeader[1]) {
		endHole = bullets.m_pHeader[panel + 3];
	} else {
		endHole = bullets.m_pHeader[0];
	}
	for (int i = (int)(endHole - firstHole) - 1; i >= 0; i--) {
		if ((uint)(bullets.m_pBullets[firstHole + i].m_bIsOnGlass != 0) == (uint)material && (uint)bucket == this->m_BulletHoleBkt[firstHole + i]) {
			this->m_BulletHoleBkt[firstHole + i] = 0xff;
		}
	}
