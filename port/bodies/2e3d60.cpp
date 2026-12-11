	IVehicleManager *manager = this->m_piManager.m_pPointer;
	MAv4 position = this->GetPosition();
	sBulletHolder *holder = (sBulletHolder *)((CIVehicleManager *)manager)->CIVehicleManager::GetBulletHolder(position);
	this->m_pBulletHoleMgr = holder;
	if (holder == nullptr) {
		return;
	}
	AP_F4(holder->m_PanelData[0].m_pos.m_Vector)[0] = 0.0f;
	AP_F4(holder->m_PanelData[0].m_pos.m_Vector)[1] = 0.0f;
	AP_F4(holder->m_PanelData[0].m_pos.m_Vector)[2] = 0.0f;
	AP_F4(holder->m_PanelData[0].m_pos.m_Vector)[3] = 1.0f;
	for (int panel = 0; panel < 20; panel++) {
		holder->m_PanelData[panel].Reset();
		if (panel + 1 < 20) {
			AP_F4(holder->m_PanelData[panel + 1].m_pos.m_Vector)[0] = 0.0f;
			AP_F4(holder->m_PanelData[panel + 1].m_pos.m_Vector)[1] = 0.0f;
			AP_F4(holder->m_PanelData[panel + 1].m_pos.m_Vector)[2] = 0.0f;
			AP_F4(holder->m_PanelData[panel + 1].m_pos.m_Vector)[3] = 1.0f;
		}
	}
	memset(holder->m_pBulletModels, 0, 0x500);
	holder->Reset();
	SNewVehicleHierarchyDamagingPart *damagingPart = this->m_pDParts;
	uint numDamagingParts = (uint)(ushort)this->m_pHierarchy->m_uiNumDamagingParts;
	for (uint i = 0; i < numDamagingParts; i++) {
		MAm4 DPTI;
		DPTI.invertRotateTranslate(damagingPart->m_PhysTrans);
		damagingPart++;
		for (int lane = 0; lane < 4; lane++) {
			AP_F4(this->m_pBulletHoleMgr->m_PanelData[i].m_pos.m_Vector)[lane] = AP_F4(DPTI.m_Matrix.col[3])[lane];
		}
	}
