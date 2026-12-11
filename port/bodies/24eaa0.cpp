	MAreal MVar2;
	bool bVar3;
	MAv4 MVar4;
	MAreal MVar5;
	MAreal MVar6;
	float fVar7;

	if (piVehicle.m_pPointer == (IVehicle *)nullptr) {
		bVar3 = true;
	}
	else {
		MVar2 = 0.5f;
		MVar4 = ((piVehicle.m_pPointer))->GetVelocity();
		if (g_fVehicleIsStationarySpeedWeight != -3.40282347e+38f) {
			MVar2 = g_fVehicleIsStationarySpeedWeight;
		}
		MVar5 = (this->m_character)->GetMaximumExitVehicleToIdleSpeed();
		MVar6 = (this->m_character)->GetMinimumExitVehicleToBailSpeed();
		fVar7 = MVar2 * MVar5 + (1.0f - MVar2) * MVar6;
		bVar3 = true;
		if (fVar7 * fVar7 <
				AP_F4(MVar4.m_Vector)[0] * AP_F4(MVar4.m_Vector)[0] + AP_F4(MVar4.m_Vector)[1] * AP_F4(MVar4.m_Vector)[1] +
				AP_F4(MVar4.m_Vector)[2] * AP_F4(MVar4.m_Vector)[2] + AP_F4(MVar4.m_Vector)[3] * AP_F4(MVar4.m_Vector)[3]) {
			bVar3 = false;
		}
	}
	return bVar3;
