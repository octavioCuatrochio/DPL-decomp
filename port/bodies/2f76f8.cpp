	bool hadOpener = this->m_pDoorOpener != nullptr;
	if (hadOpener) {
		void *heldDoorOpener = this->m_pDoorOpener;
		((CIVehicleManager *)this->m_piManager.m_pPointer)->CIVehicleManager::ReleaseAnimatingPanelManager(heldDoorOpener);
		this->m_pDoorOpener = nullptr;
	}
	return hadOpener;
