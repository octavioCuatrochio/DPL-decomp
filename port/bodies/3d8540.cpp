	// Hand-written from the asm (0x3d8540): walk the vulture list backwards; every vulture waiting on
	// this vehicle is told (DeletionNotification) and removed by moving the last entry into its slot.
	sVultureData *begin = &this->m_vVultures.m_array[0];
	sVultureData *it = begin + this->m_vVultures.m_size;
	while (it != begin) {
		sVultureData *e = it - 1;
		if (e->piVehicle.m_pPointer == piOutgoing.m_pPointer && e->piVulture.m_pPointer != nullptr) {
			e->piVulture.m_pPointer->DeletionNotification(e->IODid);
			*e = this->m_vVultures.m_array[this->m_vVultures.m_size - 1];
			this->m_vVultures.m_size = this->m_vVultures.m_size - 1;
		}
		it = e;
	}
