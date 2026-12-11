	switch (m_data.m_embarkationState) {
	case EDriverEmbarkationState_Driving:
	case EDriverEmbarkationState_Passenger:
	case EDriverEmbarkationState_AttemptingToGetOut: {
		CAutoPtr_const_IVehicle_int_ vehicle = this->GetVehicle__c();
		CAutoPtr_const_IVehicleSpecification_int_ specification = vehicle.m_pPointer->GetSpecification();
		if (((CVehicleSpecification *)specification.m_pPointer)->GetHandlingType() == EFactoryType_Bike_Handling) {
			return eStateMachine_OnBike;
		}
		return eStateMachine_InCar;
	}
	default:
		return eStateMachine_OnFoot;
	}
