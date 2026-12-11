	// Hand-written from the asm (0x2fc548): at most two multibodies at once; when none is free, a
	// vehicle of lower physics priority is asked to dissolve its own.
	if (this->m_bMultiLock) {
		return nullptr;
	}
	eVehicleControl pri = piVehicle.m_pPointer->GetPhysicsPriority();
	PHmulti *pMulti = nullptr;
	if (this->m_MultisInUse < 2) {
		phObjectMakeMulti(pObj, &pMulti);
	}
	if (pMulti != nullptr) {
		this->m_MultisInUse = this->m_MultisInUse + 1;
		return pMulti;
	}
	for (size_t i = 0; i < this->m_vVehicles.m_size; i++) {
		IVehicle *v = this->m_vVehicles.m_array[i].piVehicle.m_pPointer;
		if (v == nullptr) {
			continue;
		}
		if ((uint32)pri < (uint32)v->GetPhysicsPriority() && v->DissolveMulti(false)) {
			break;
		}
	}
	if (this->m_MultisInUse < 2) {
		phObjectMakeMulti(pObj, &pMulti);
	}
	if (pMulti == nullptr) {
		return nullptr;
	}
	this->m_MultisInUse = this->m_MultisInUse + 1;
	return pMulti;
