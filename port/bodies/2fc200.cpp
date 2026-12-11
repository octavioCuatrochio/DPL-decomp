	// Hand-written from the asm (0x2fc200). RemoveVehicle (Network/D4RemoveNetwork.cpp, 0x1eea68) is an
	// empty function on the PS2 and is not declared for the PC: only its argument is still evaluated.
	CAutoPtr_const_IVehicle_int_ rpiVI = rpiVehicle;
	SVehicleData *begin = &this->m_vVehicles.m_array[0];
	SVehicleData *end = begin + this->m_vVehicles.m_size;
	SVehicleData *it = begin;
	while (it != end && (const IVehicle *)it->piVehicle.m_pPointer != rpiVI.m_pPointer) {
		it++;
	}
	if (it == begin + this->m_vVehicles.m_size) {
		return;
	}
	(void)it->piVehicle.m_pPointer->GetNetworkHandle();   // RemoveVehicle(handle): no-op
	IVehicle *gone = it->piVehicle.m_pPointer;
	for (int32 i = (int32)this->m_vHitlist.m_size - 1; i >= 0; i--) {
		if (this->m_vHitlist.m_array[i].m_pPointer == gone) {
			this->m_vHitlist.m_array[i] = this->m_vHitlist.m_array[this->m_vHitlist.m_size - 1];
			this->m_vHitlist.m_size = this->m_vHitlist.m_size - 1;
		}
	}
	CAutoPtr_IHandlingInternal_int_ rpiHandling = it->piHandling;
	if (it->bHasVultures) {
		this->FeedTheVultures(rpiVI);
	}
	// erase: shift the following entries down
	if (it != begin + this->m_vVehicles.m_size) {
		size_t idx = (size_t)(it - begin);
		for (size_t k = idx; k + 1 < this->m_vVehicles.m_size; k++) {
			this->m_vVehicles.m_array[k] = this->m_vVehicles.m_array[k + 1];
		}
	}
	this->m_vVehicles.m_size = this->m_vVehicles.m_size - 1;
	rpiVehicle.m_pPointer = nullptr;
	void_DeleteVehicle_IHandlingInternal__IVehicle_(rpiHandling, rpiVI);
