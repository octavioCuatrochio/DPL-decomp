	if (((CVehicleSpecification *)(this->m_piSpecification.m_pPointer))->CVehicleSpecification::VehicleWheelsAreUndetachable()) {
		return;
	}
	bool indestructible = false;
	if (this->m_PhysicsPri == eVehicleControlHighestPlayer) {
		indestructible = ((CProfileSettings *)(_7hamster_g_aSingletons[0xa1]))->CProfileSettings::IsCheatActive(eCheat_IndestructableCars);
	}
	if (indestructible) {
		return;
	}
	float hitStrength = impulseL * this->m_ISoft * this->m_WSoft *
	                    BITCAST(float, this->m_pParams->m_TweakVals[0x8b].data) *
	                    BITCAST(float, this->m_pParams->m_TweakVals[0xbd].data) * 0.01f;
	hitStrength = hitStrength < 1.0f ? hitStrength : 1.0f;
	if (hitStrength < 0.25f) {
		return;
	}
	int hitWheel = -1;
	float bestDistSq = 4.0f;
	SNewVehicleHierarchyPart *hitWheelPart = nullptr;
	for (sVisitNode *node = this->m_pWheelsVL; node->part != 0xffffffff; node++) {
		SNewVehicleHierarchyPart *part = this->m_pParts + node->part;
		if (part->m_eType != 2) {
			continue;
		}
		int wheelIndex;
		switch (part->m_eSubType) {
		case 0x1b: wheelIndex = 2; break;
		case 0x1c: wheelIndex = 0; break;
		case 0x1d: wheelIndex = 3; break;
		case 0x1e: wheelIndex = 1; break;
		case 0x2a: wheelIndex = 5; break;
		case 0x2b: wheelIndex = 4; break;
		case 0x89: wheelIndex = 6; break;
		case 0x8a: wheelIndex = 7; break;
		default: wheelIndex = 0; break;
		}
		IVehicleSpecificationInternal *spec = this->m_piSpecification.m_pPointer;
		MAv4 rideHeight;
		if (this->m_pParams == nullptr) {
			rideHeight = spec->m_RideHeight[wheelIndex];
		} else {
			rideHeight = CVehicleSpecification::GetRideheightAdjust((eWheelIndex)wheelIndex, spec->m_htype, this->m_pParams);
		}
		float distSq = 0.0f;
		for (int lane = 0; lane < 4; lane++) {
			float diff = (AP_F4(spec->m_WheelPositions[wheelIndex].m_Vector)[lane] + AP_F4(rideHeight.m_Vector)[lane]) - AP_F4(colpoint.m_Vector)[lane];
			distSq = distSq + diff * diff;
		}
		if (distSq < bestDistSq) {
			hitWheel = wheelIndex;
			bestDistSq = distSq;
			hitWheelPart = part;
		}
	}
	if (hitWheel != -1 && this->m_damagewheels.damagewheel[hitWheel].bOff == false) {
		CVehicle__sDamageWheelHolder__sDamageWheel &wheel = this->m_damagewheels.damagewheel[hitWheel];
		if (wheel.nocollide <= 0.0f) {
			wheel.cdamage = wheel.cdamage + hitStrength;
			wheel.nocollide = 0.25f;
			if (1.5f <= wheel.cdamage) {
				this->DetachWheel(*hitWheelPart, m4VehicleMatrix);
				if (((CVehicleSpecification *)(this->m_piSpecification.m_pPointer))->CVehicleSpecification::VehicleBreaksDownWhenWheelLost()) {
					this->m_IDBar = 1.0f;
				}
			}
		}
	}
