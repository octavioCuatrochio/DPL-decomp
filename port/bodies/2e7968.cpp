	if (!this->GetDamageSectionHolderIfNecessary()) {
		return;
	}
	float cdamagePerPart = nVDmg.cdamage / (float)(ushort)this->m_pHierarchy->m_uiNumDamagingParts;
	float fcdd[2][2];
	memset(fcdd, 0, 0x10);
	float sumSide0 = nVDmg.damage[0][0] + nVDmg.damage[1][0];
	float sumSide1 = nVDmg.damage[0][1] + nVDmg.damage[1][1];
	if (sumSide0 != 0.0f) {
		float scale = 2.0f / sumSide0;
		fcdd[1][0] = nVDmg.damage[1][0] * scale;
		fcdd[0][0] = nVDmg.damage[0][0] * scale;
	}
	if (sumSide1 != 0.0f) {
		float scale = 2.0f / sumSide1;
		fcdd[0][1] = nVDmg.damage[0][1] * scale;
		fcdd[1][1] = nVDmg.damage[1][1] * scale;
	}
	for (int i = 0; i < (int)(uint)(ushort)this->m_pHierarchy->m_uiNumDamagingParts; i++) {
		cDamageSection &dsec = this->m_pDSecs->m_DSecs[i];
		if (i < 0x20) {
			if ((nVDmg.detach >> (i & 0x1f) & 1) != 0) {
				dsec.state = eDetached;
				continue;
			}
			if ((nVDmg.window[0] >> (i & 0x1f) & 1) != 0) {
				dsec.SetWindowState(eFrosty, this, false);
			}
			if ((nVDmg.window[1] >> (i & 0x1f) & 1) != 0) {
				dsec.SetWindowState(eSmashed, this, true);
			}
		}
		MAm4 DPTI;
		DPTI.invertRotateTranslate(this->m_pDParts[i].m_PhysTrans);
		float t = 0.5f - AP_F4(DPTI.m_Matrix.col[3])[2] / this->m_piSpecification.m_pPointer->m_Bounds[2];
		if (!(t < 1.0f)) {
			t = 1.0f;
		}
		if (!(0.0f < t)) {
			t = 0.0f;
		}
		float inv = 1.0f - t;
		dsec.damage[0] = nVDmg.damage[0][0] * t + nVDmg.damage[1][0] * inv;
		dsec.damage[1] = nVDmg.damage[0][1] * t + nVDmg.damage[1][1] * inv;
		float lateral = 0.5f - AP_F4(DPTI.m_Matrix.col[3])[0] / this->m_piSpecification.m_pPointer->m_Bounds[0];
		dsec.Cdamage = cdamagePerPart * ((fcdd[0][0] * t + fcdd[1][0] * inv) * lateral +
		                                 (fcdd[0][1] * t + fcdd[1][1] * inv) * (1.0f - lateral));
	}
