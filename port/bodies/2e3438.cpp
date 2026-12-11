	if (panel >= 20) {
		return;
	}
	if (fabsf(DSec.damage[0] - this->m_PanelData[panel].damage[0]) <= 0.125f) {
		if (fabsf(DSec.damage[1] - this->m_PanelData[panel].damage[1]) <= 0.125f) {
			return;
		}
	}
	DSec.window.hits = 0;
	memset(this->m_PanelData[panel].m_nActive, 0, 0x40);
	this->m_PanelData[panel].damage[1] = 0.0f;
	this->m_PanelData[panel].damage[0] = 0.0f;
	memset(this->m_PanelData[panel].numbuckets, 0, 8);
	this->m_PanelData[panel].damage[0] = DSec.damage[0];
	this->m_PanelData[panel].damage[1] = DSec.damage[1];
	for (int material = 0; material < 2; material++) {
		for (int bucket = 0; bucket < 8; bucket++) {
			cQuadDecalBucket *model = this->m_pBulletModels[panel][material][bucket];
			if (model != nullptr) {
				model->m_nQuads = 0;
				model->m_Next = 0;
			}
		}
	}
	for (uint material = 0; material < 2; material++) {
		for (int bucket = 0; bucket < 8; bucket++) {
			if (this->m_pBulletModels[panel][material][bucket] != nullptr) {
				uint32 *header = bullets.m_pHeader;
				uint holeEnd;
				if (panel + 1 < header[1]) {
					holeEnd = header[panel + 3];
				} else {
					holeEnd = header[0];
				}
				for (uint holeindex = header[panel + 2]; holeindex < holeEnd; holeindex++) {
					unsigned char *slot = &this->m_BulletHoleBkt[holeindex];
					if ((uint)bucket == *slot) {
						*slot = 0xff;
						this->AddBulletHole(holeindex, panel, &DSec, bullets, pri, nullptr, m4VehicleMatrix, pOwner);
					}
				}
			}
		}
	}
