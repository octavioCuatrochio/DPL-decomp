	if (maxreturn == 0) {
		return 0;
	}
	uint count = 0;
	uint remaining = maxreturn - 1;
	list[count++] = (PHbaseObj *)this->m_piHandling.m_pPointer->GetPhysicsObject();
	if (this->m_pDSecs != nullptr && this->m_NumDS > 0 && remaining != 0) {
		for (int i = 0; i < this->m_NumDS; i++) {
			PHobject *phys = this->m_pDSecs->m_DSecs[i].GetPhysics();
			if (phys != nullptr) {
				list[count++] = (PHbaseObj *)phys;
				remaining--;
			}
			if (remaining == 0) {
				break;
			}
		}
	}
	return count;
