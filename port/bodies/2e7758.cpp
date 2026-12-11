	if (this->m_bInitialised != false) {
		if (this->m_piPartner.m_pPointer != nullptr) {
			this->m_piPartner.m_pPointer->TruckUnHook();
		}
		if (this->m_pDamageBuffer != nullptr) {
			this->SaveCreationData(this->m_pDamageBuffer, 0x80, 1);
		}
		if (this->m_EngineDamage.pEngineSmoke != nullptr) {
			this->m_EngineDamage.pEngineSmoke->m_pSmoke->m_bEmitterIsEmitting = false;
			this->m_EngineDamage.pEngineSmoke->m_pFire->m_bEmitterIsEmitting = false;
			((CISFXServer *)(_7hamster_g_aSingletons[0x6c]))->CISFXServer::ReleaseEngineSmokeFX(this->m_EngineDamage.pEngineSmoke);
		}
		this->ReleaseDamageSectionHolder();
		if (this->m_pBulletHoleMgr != nullptr) {
			this->m_pBulletHoleMgr->sBulletHolder::FreeModels();
			sBulletHolder *pbh = this->m_pBulletHoleMgr;
			this->m_pBulletHoleMgr = nullptr;
			((CIVehicleManager *)this->m_piManager.m_pPointer)->CIVehicleManager::ReleaseBulletHolder(pbh);
		}
		if (this->m_pMParts != nullptr) {
			for (int i = 19; i >= 0; i--) {
				this->m_pMParts->m_MParts[i].~sMovingPart();
			}
			void *heldMParts = this->m_pMParts;
			((CIVehicleManager *)this->m_piManager.m_pPointer)->CIVehicleManager::ReleaseMovingPartHolder(heldMParts);
			this->m_pMParts = nullptr;
		}
		if (this->m_pDoorOpener != nullptr) {
			void *heldDoorOpener = this->m_pDoorOpener;
			((CIVehicleManager *)this->m_piManager.m_pPointer)->CIVehicleManager::ReleaseAnimatingPanelManager(heldDoorOpener);
			this->m_pDoorOpener = nullptr;
		}
		this->ReleaseCollisionShape();
	}
	this->m_EngineDamage.CVehicle__sEngineDamage::Shutdown();
