	if (this->m_pBulletHoleMgr == nullptr) {
		return false;
	}
	MAm4 m4VehicleMatrix = this->GetMatrix();
	return this->m_pBulletHoleMgr->sBulletHolder::ReleaseRTModel(this->m_piSpecification, refpos, m4VehicleMatrix);
