	if (pVehicle->m_piSpecification.m_pPointer->m_pBulletData == nullptr) {
		return false;
	}
	sBulletHolder *bulletHoles = pVehicle->m_pBulletHoleMgr;
	if (bulletHoles == nullptr) {
		return false;
	}
	uint totalHoles = 0;
	for (int panel = 0; panel < 20; panel++) {
		uint panelHoles = 0;
		this->holes[panel] = 0;
		for (int bucket = 0; bucket < 8; bucket++) {
			for (int material = 0; material < 2; material++) {
				panelHoles = panelHoles + bulletHoles->m_PanelData[panel].m_nActive[material][bucket];
			}
		}
		totalHoles = totalHoles + panelHoles;
		this->holes[panel] = (unsigned char)(panelHoles < 0x100 ? panelHoles : 0xff);
	}
	return 0x10 < totalHoles;
