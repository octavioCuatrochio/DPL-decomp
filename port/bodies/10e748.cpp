	for (int vehicleType = Civilian; vehicleType < NumberOf; vehicleType++) {
		bool deleted;
		do {
			deleted = false;
			unsigned int numberOfVehicles = AIManagerNumberOfAIVehicles((Enum)vehicleType);
			for (unsigned int index = 0; index < numberOfVehicles; index++) {
				AIVehicleAutoPtrClass aiVehicle = AIManagerAIVehicle((Enum)vehicleType, index);
				CAutoPtr_IVehicle_int_ vehicleAutoPtr = aiVehicle->vehicleAutoPtr();
				CAutoPtr_const_IVehicleSpecification_int_ specification;
				if (vehicleAutoPtr.m_pPointer == nullptr) {
					specification.m_pPointer = aiVehicle->GetVirtualVehiclePtr()->m_piVehicleSpecification.m_pPointer;
				}
				else {
					specification = vehicleAutoPtr.m_pPointer->GetSpecification();
				}
				if (vehicleTypeID == ((CVehicleSpecification *)specification.m_pPointer)->GetVehicleType()) {
					deleted = true;
					AIManagerAIVehicleDelete(aiVehicle, (Enum)vehicleType);
					break;
				}
			}
		} while (deleted);
	}
