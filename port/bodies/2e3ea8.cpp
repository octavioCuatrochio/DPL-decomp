	if (this->m_pDSecs != nullptr) {
		return true;
	}
	this->m_pDSecs = (CVehicle__cDamageSectionHolder *)((CIVehicleManager *)this->m_piManager.m_pPointer)->CIVehicleManager::GetDamageSectionHolder(CAutoPtr_IVehicle_int_{(IVehicle *)this});
	if (this->m_pDSecs == nullptr) {
		return false;
	}
	for (int i = 0; i < 20; i++) {
		cDamageSection *dsec = &this->m_pDSecs->m_DSecs[i];
		new ((void *)dsec) cDamageSection;
		dsec->pPhys = nullptr;
		dsec->window.state = (eState__700_30901)0;
		dsec->window.hits = 0;
		dsec->window.pad = 0;
		dsec->Reset();
	}
	int variant = (int)this->m_variant;
	for (uint i = 0; i < (uint)this->m_NumDS; i++) {
		if ((this->m_pParts[this->m_pDPLUT[i]].m_PartFlags & 0x2000000) != 0) {
			cDamageSection &dsec = this->m_pDSecs->m_DSecs[i];
			if (variant == 0) {
				dsec.flags = dsec.flags & 0xffdf;
			} else {
				dsec.flags = dsec.flags | 0x20;
			}
			variant = variant - 1;
		}
	}
	return true;
