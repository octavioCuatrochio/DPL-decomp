	IVehicleSpecificationInternal *spec = this->m_piSpecification.m_pPointer;
	MAv4 rideHeight;
	if (this->m_pParams == nullptr) {
		rideHeight = spec->m_RideHeight[i];
	} else {
		rideHeight = CVehicleSpecification::GetRideheightAdjust(i, spec->m_htype, this->m_pParams);
	}
	MAv4 position;
	for (int lane = 0; lane < 4; lane++) {
		AP_F4(position.m_Vector)[lane] = AP_F4(spec->m_WheelPositions[i].m_Vector)[lane] + AP_F4(rideHeight.m_Vector)[lane];
	}
	return position;
