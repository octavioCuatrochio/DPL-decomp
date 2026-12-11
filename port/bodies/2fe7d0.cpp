	// Hand-written from the asm (0x2fe7d0). PublishVehicle (Network/D4RemoveNetwork.cpp, 0x1eea60) is an
	// empty function on the PS2 (jr ra) and is not declared for the PC, so the loop only walks the list.
	for (size_t i = 0; i < this->m_vVehicles.m_size; i++) {
		if (this->m_vVehicles.m_array[i].piVehicle.m_pPointer != nullptr) {
			// PublishVehicle(this->m_vVehicles.m_array[i].piVehicle): no-op
		}
	}
