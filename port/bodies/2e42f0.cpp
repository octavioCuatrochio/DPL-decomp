	if (this->m_pLocalMCol == nullptr) {
		return false;
	}
	bool override = true;
	if (this->m_pLocalMCol == this->m_pMCol) {
		bool skip = false;
		if (this->m_bExploded != false) {
			override = false;
			if (this->m_bChassisBroken != false) {
				skip = true;
			}
		}
		if (!skip) {
			PHobject *pPhys = this->m_piHandling.m_pPointer->GetPhysicsObject();
			PHcollisionModel *model = ((CVehicleSpecification *)(this->m_piSpecification.m_pPointer))->CVehicleSpecification::GetCollisionModel();
			phObjectModelSet((OBobject *)pPhys, model);
			override = false;
		}
	}
	this->m_pLocalMCol->~cMutableCollisionShape();
	void *heldShape = this->m_pLocalMCol;
	((CIVehicleManager *)this->m_piManager.m_pPointer)->CIVehicleManager::ReleaseMutableCollisionShape(heldShape);
	this->m_pLocalMCol = nullptr;
	if (!override) {
		this->m_pMCol = nullptr;
	}
	return true;
