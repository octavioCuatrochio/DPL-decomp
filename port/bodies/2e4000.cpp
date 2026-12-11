	if (this->m_pMParts != nullptr) {
		return true;
	}
	this->m_pMParts = (CVehicle__cMovingPartHolder *)((CIVehicleManager *)this->m_piManager.m_pPointer)->CIVehicleManager::GetMovingPartHolder(CAutoPtr_IVehicle_int_{(IVehicle *)this});
	if (this->m_pMParts == nullptr) {
		return false;
	}
	for (int i = 0; i < 20; i++) {
		new ((void *)&this->m_pMParts->m_MParts[i]) sMovingPart;
		this->m_pMParts->m_MParts[i].Reset();
	}
	return true;
