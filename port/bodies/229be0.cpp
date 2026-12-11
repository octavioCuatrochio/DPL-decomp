	CAutoPtr_IVehicle_int_ enteringVehicle = this->GetEnteringVehicle();
	EVehicleDoor door = this->GetRequestedVehicleDoor();
	if (enteringVehicle.m_pPointer != nullptr) {
		CAutoPtr_IVehicle_int_ vehicle = this->GetVehicle();
		if (vehicle.m_pPointer == nullptr) {
			this->EnterVehicleImmediate(enteringVehicle, door, m_data.m_willEnter.m_sit);
		}
	}
	CAutoPtr_IVehicle_int_ vehicle = this->GetVehicle();
	if (vehicle.m_pPointer == nullptr) {
		return;
	}
	if (this->RunningStateMachine() != eStateMachine_OnBike) {
		if (this->RunningStateMachine() == eStateMachine_InCar) {
			m_data.m_inCarStateMachine.ExitVehicleImmediate(EVehicleDoor_Undef, eCharacterOrientation_Undef, nullptr);
			return;
		}
		vehicle = this->GetVehicle();
		CAutoPtr_const_IVehicleSpecification_int_ specification = vehicle.m_pPointer->GetSpecification();
		if (((CVehicleSpecification *)specification.m_pPointer)->GetHandlingType() != EFactoryType_Bike_Handling) {
			m_data.m_inCarStateMachine.ExitVehicleImmediate(EVehicleDoor_Undef, eCharacterOrientation_Undef, nullptr);
			return;
		}
	}
	m_data.m_onBikeStateMachine.ExitVehicleImmediate(EVehicleDoor_Undef, eCharacterOrientation_Undef, nullptr);
