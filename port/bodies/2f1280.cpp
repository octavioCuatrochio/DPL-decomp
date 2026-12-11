	if (this->m_bExploded != false || this->m_bKaboomed != false) {
		return;
	}
	MAv4 position = this->GetPosition();
	if (this->m_ESoft == 0.0f) {
		this->m_ESoft = 0.1f;
	}
	float randomX = ((CIVehicleManager *)this->m_piManager.m_pPointer)->CIVehicleManager::GetRandom() - 0.5f;
	randomX = randomX + randomX;
	float randomZ = ((CIVehicleManager *)this->m_piManager.m_pPointer)->CIVehicleManager::GetRandom() - 0.5f;
	float invLength = 1.0f / sqrtf(randomX * randomX + 0.0f + randomZ * randomZ + 0.0f);
	float boundsX = this->m_piSpecification.m_pPointer->m_Bounds[0];
	MAv3 blastPosition;
	AP_F4(blastPosition.m_Vector)[0] = AP_F4(position.m_Vector)[0] + randomX * invLength * boundsX;
	AP_F4(blastPosition.m_Vector)[1] = AP_F4(position.m_Vector)[1] + -0.75f;
	AP_F4(blastPosition.m_Vector)[2] = AP_F4(position.m_Vector)[2] + randomZ * invLength * boundsX;
	AP_F4(blastPosition.m_Vector)[3] = 0.0f;
	((Ckillkillkill *)(_7hamster_g_aSingletons[0x6b]))->Explosion(blastPosition, 4.0f, 8.5f, (EWeapons)6, (tCSfxExplosionType)2, CAutoPtr_const_IVehicle_int_{nullptr});
	if (this->m_bExploded == false) {
		this->Explode();
	}
	this->m_bKaboomed = true;
