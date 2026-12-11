	CAutoPtr_const_IVehicle_int_ vehicle = this->GetVehicle__c();
	EVehicleDoor door = EVehicleDoor_Undef;
	if (vehicle.m_pPointer != nullptr) {
		door = m_data.m_door;
	}
	return door;
