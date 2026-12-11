	CVehicle__cDamageSectionHolder *holder = this->m_pDSecs;
	if (holder == nullptr) {
		return false;
	}
	for (int i = 19; i >= 0; i--) {
		cDamageSection *dsec = &holder->m_DSecs[i];
		if ((short)dsec->state != 0 || dsec->pPhys != nullptr) {
			dsec->Revert(this);
		}
	}
	holder = this->m_pDSecs;
	if (holder != nullptr) {
		for (int i = 19; i >= 0; i--) {
			holder->m_DSecs[i].~cDamageSection();
		}
	}
	void *heldDSecs = this->m_pDSecs;
	((CIVehicleManager *)this->m_piManager.m_pPointer)->CIVehicleManager::ReleaseDamageSectionHolder(heldDSecs);
	this->m_pDSecs = nullptr;
	return true;
