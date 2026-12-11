	if (this->m_pBulletHoleMgr == nullptr) {
		return 0;
	}
	uint total = 0;
	for (int panel = 0; panel < 20; panel++) {
		for (int material = 0; material < 2; material++) {
			for (int bucket = 0; bucket < 8; bucket++) {
				total = total + this->m_pBulletHoleMgr->m_PanelData[panel].m_nActive[material][bucket];
			}
		}
	}
	return total;
