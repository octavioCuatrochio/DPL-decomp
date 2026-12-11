	using VehicleNode = fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_;
	for (unsigned int vehicleType = Civilian; vehicleType < NumberOf; vehicleType++) {
		fixed_list_node_pointers *listEnd = &m_AIVehicleList[vehicleType].m_end;
		for (fixed_list_node_pointers *node = listEnd->next; node != listEnd; node = node->next) {
			AIVehicleClass *aiVehicle = &static_cast<VehicleNode *>(node)->value;
			if (static_cast<ResidentAreaDependantAutoPtrClass>(aiVehicle) != residentAreaDependantAutoPtr) {
				continue;
			}
			if (aiVehicle->AIVehicleGetIsBorrowed()) {
				return;
			}
			CAutoPtr_ICharacter_int_ driver;
			driver.m_pPointer = nullptr;
			if (aiVehicle->vehicleAutoPtr().m_pPointer != nullptr) {
				driver = aiVehicle->vehicleAutoPtr().m_pPointer->GetDriver();
			}
			CAutoPtr_ICharacter_int_ passenger;
			passenger.m_pPointer = nullptr;
			if (aiVehicle->vehicleAutoPtr().m_pPointer != nullptr) {
				passenger = aiVehicle->vehicleAutoPtr().m_pPointer->GetPassenger(EVehicleDoor_FrontRight);
			}
			bool canDelete = true;
			if (driver.m_pPointer != nullptr) {
				canDelete = driver.m_pPointer->GetEnteringVehicle().m_pPointer == nullptr;
			}
			if (passenger.m_pPointer != nullptr && passenger.m_pPointer->GetEnteringVehicle().m_pPointer != nullptr) {
				canDelete = false;
			}
			if (canDelete) {
				AIVehicleAutoPtrClass vehicleToDelete = aiVehicle;
				AIManagerAIVehicleDelete(vehicleToDelete, (Enum)vehicleType);
			}
			return;
		}
	}
	fixed_list_node_pointers *characterListEnd = &m_AIManagerCharacterList.m_end;
	for (fixed_list_node_pointers *node = characterListEnd->next; node != characterListEnd; node = node->next) {
		AIManagerCharacterClass &character = static_cast<fixed_node_AIManagerCharacterClass_fuz__fixed_list_node_pointers_ *>(node)->value;
		if (static_cast<ResidentAreaDependantAutoPtrClass>(&character) != residentAreaDependantAutoPtr) {
			continue;
		}
		bool canDelete = true;
		for (unsigned int vehicleType = 0; vehicleType < 9; vehicleType++) {
			fixed_list_node_pointers *listEnd = &m_AIVehicleList[vehicleType].m_end;
			for (fixed_list_node_pointers *vehicleNode = listEnd->next; vehicleNode != listEnd; vehicleNode = vehicleNode->next) {
				AIVehicleClass &aiVehicle = static_cast<VehicleNode *>(vehicleNode)->value;
				if (character.AIManagerCharacterCharacterAutoPtr().m_pPointer != nullptr) {
					CAutoPtr_IVehicle_int_ vehicle = character.AIManagerCharacterCharacterAutoPtr().m_pPointer->GetVehicle();
					CAutoPtr_const_IVehicle_int_ constVehicle;
					constVehicle.m_pPointer = vehicle.m_pPointer;
					if (aiVehicle.isVehicle(constVehicle) && aiVehicle.AIVehicleGetIsBorrowed()) {
						canDelete = false;
					}
				}
			}
		}
		if (canDelete) {
			AIManagerCharacterDelete(character);
		}
		return;
	}
