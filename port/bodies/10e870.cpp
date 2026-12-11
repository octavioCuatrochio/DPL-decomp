	tVehicleModelUID swapType = FindBestSwapMatchBySize(vehicleTypeID);
	if (swapType == tVehicleModelUID_Invalid) {
		return false;
	}
	CVehicleSpecificationManager_Proper *specificationManager = (CVehicleSpecificationManager_Proper *)_7hamster_g_aSingletons[0xc1];
	unsigned int numberOfVehicles = AIManagerNumberOfAIVehicles(vehicleType);
	for (unsigned int index = 0; index < numberOfVehicles; index++) {
		AIVehicleAutoPtrClass aiVehicle = AIManagerAIVehicle(vehicleType, index);
		CAutoPtr_IVehicle_int_ vehicleAutoPtr = aiVehicle->vehicleAutoPtr();
		bool match;
		if (vehicleAutoPtr.m_pPointer == nullptr) {
			tVehicleModelUID currentType = ((CVehicleSpecification *)aiVehicle->GetVirtualVehiclePtr()->m_piVehicleSpecification.m_pPointer)->GetVehicleType();
			match = vehicleTypeID == currentType;
		}
		else {
			CAutoPtr_const_IVehicleSpecification_int_ specification = vehicleAutoPtr.m_pPointer->GetSpecification();
			tVehicleModelUID currentType = ((CVehicleSpecification *)specification.m_pPointer)->GetVehicleType();
			match = false;
			if (vehicleTypeID == currentType) {
				VirtualiseAIVehicle(aiVehicle);
				match = true;
			}
		}
		if (match) {
			unsigned int newTint = FindMatchingTint(vehicleTypeID, aiVehicle->GetVirtualVehiclePtr()->m_i32Tint, swapType);
			CVehicleSpecification *newSpecification = (CVehicleSpecification *)specificationManager->GetVehicleSpecification(swapType).m_pPointer;
			MAreal newRestHeight = newSpecification->GetRestHeight(true);
			MAreal oldRestHeight = ((CVehicleSpecification *)aiVehicle->GetVirtualVehiclePtr()->m_piVehicleSpecification.m_pPointer)->GetRestHeight(true);
			aiVehicle->GetVirtualVehiclePtr()->m_piVehicleSpecification.m_pPointer = (IVehicleSpecification *)specificationManager->GetVehicleSpecification(swapType).m_pPointer;
			aiVehicle->GetVirtualVehiclePtr()->m_i32Tint = newTint;
			aiVehicle->GetVirtualVehiclePtr()->ChangeRestHeight(newRestHeight - oldRestHeight);
		}
	}
	return true;
