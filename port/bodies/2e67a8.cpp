	MAm4 id;
	AP_F4(id.m_Matrix.col[3])[0] = 0.0f;
	AP_F4(id.m_Matrix.col[3])[1] = 0.0f;
	AP_F4(id.m_Matrix.col[3])[2] = 0.0f;
	AP_F4(id.m_Matrix.col[3])[3] = 1.0f;
	AP_F4(id.m_Matrix.col[0])[0] = 1.0f;
	AP_F4(id.m_Matrix.col[0])[1] = 0.0f;
	AP_F4(id.m_Matrix.col[0])[2] = 0.0f;
	AP_F4(id.m_Matrix.col[0])[3] = 0.0f;
	AP_F4(id.m_Matrix.col[2])[0] = 0.0f;
	AP_F4(id.m_Matrix.col[2])[1] = 0.0f;
	AP_F4(id.m_Matrix.col[2])[2] = 1.0f;
	AP_F4(id.m_Matrix.col[2])[3] = 0.0f;
	AP_F4(id.m_Matrix.col[1])[0] = 0.0f;
	AP_F4(id.m_Matrix.col[1])[1] = 1.0f;
	AP_F4(id.m_Matrix.col[1])[2] = 0.0f;
	AP_F4(id.m_Matrix.col[1])[3] = 0.0f;
	this->DSstatechange(eNormal, pOwner, id, true, nullptr, false);
	if (this->state != eNormal || this->pPhys != nullptr) {
		if (this->state == eLoose) {
			int index = (int)(this - &pOwner->m_pDSecs->m_DSecs[0]);
			pOwner->DetachLinkedPhysicalChildren(this, pOwner->m_pParts[pOwner->m_pDPLUT[index]], id, true);
			this->MultiUnlink(pOwner);
		}
		if (this->pPhys != nullptr) {
			this->MakeUnPhysical();
		}
		this->state = eNormal;
	}
