	IVehicleSpecificationInternal *spec = this->m_piSpecification.m_pPointer;
	MAv4 rideHeight;
	if (this->m_pParams == nullptr) {
		rideHeight = spec->m_RideHeight[i];
	} else {
		rideHeight = CVehicleSpecification::GetRideheightAdjust(i, spec->m_htype, this->m_pParams);
	}
	MAv4 position;
	AP_F4(position.m_Vector)[0] = (AP_F4(spec->m_WheelPositions[i].m_Vector)[0] + AP_F4(rideHeight.m_Vector)[0]) - 0.0f;
	AP_F4(position.m_Vector)[1] = (AP_F4(spec->m_WheelPositions[i].m_Vector)[1] + AP_F4(rideHeight.m_Vector)[1]) - spec->m_damagewheelradius;
	AP_F4(position.m_Vector)[2] = (AP_F4(spec->m_WheelPositions[i].m_Vector)[2] + AP_F4(rideHeight.m_Vector)[2]) - 0.0f;
	AP_F4(position.m_Vector)[3] = (AP_F4(spec->m_WheelPositions[i].m_Vector)[3] + AP_F4(rideHeight.m_Vector)[3]) - 0.0f;
	return position;
