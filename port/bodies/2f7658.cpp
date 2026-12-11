	if (this->m_pMParts == nullptr) {
		return false;
	}
	for (int i = 19; i >= 0; i--) {
		this->m_pMParts->m_MParts[i].~sMovingPart();
	}
	void *heldMParts = this->m_pMParts;
	((CIVehicleManager *)this->m_piManager.m_pPointer)->CIVehicleManager::ReleaseMovingPartHolder(heldMParts);
	this->m_pMParts = nullptr;
	return true;
