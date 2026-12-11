	AIVehicleClass *characterVehicle = nullptr;
	bool vehicleFound = false;
	for (unsigned int vehicleType = 0; vehicleType < 9; vehicleType++) {
		fixed_list_node_pointers *listEnd = &m_AIVehicleList[vehicleType].m_end;
		for (fixed_list_node_pointers *node = listEnd->next; node != listEnd; node = node->next) {
			AIVehicleClass &aiVehicle = static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(node)->value;
			CAutoPtr_ICharacter_int_ character = AIManagerCharacter.AIManagerCharacterCharacterAutoPtr();
			CAutoPtr_IVehicle_int_ vehicle = character.m_pPointer->GetVehicle();
			CAutoPtr_const_IVehicle_int_ constVehicle;
			constVehicle.m_pPointer = vehicle.m_pPointer;
			if (aiVehicle.isVehicle(constVehicle)) {
				vehicleFound = true;
				characterVehicle = &aiVehicle;
			}
		}
	}
	residentAreaGetSingleton()->residentAreaRemoveResidentAreaDependant(static_cast<ResidentAreaDependantAutoPtrClass>(&AIManagerCharacter), static_cast<ResidentAreaDependantEventAutoPtrClass>(this));
	CAutoPtr_CCharacter_int_ pedestrian;
	pedestrian.m_pPointer = static_cast<CCharacter *>(AIManagerCharacter.AIManagerCharacterCharacterAutoPtr().m_pPointer);
	if (pedestrian.m_pPointer != nullptr) {
		MovingObjectManagerElementClass element;
		element.m_type = MovingObjectManagerTypeCharacter;
		element.m_ptr.m_pPointer = static_cast<IMovingObject *>(pedestrian.m_pPointer);
		((MovingObjectManagerClass *)_7hamster_g_aSingletons[0x6f])->removeMovingObject(element);
		CAutoPtr_CCharacter_int_ unregisterCharacter = pedestrian;
		((AIPedestrianManager *)_7hamster_g_aSingletons[0x26])->unregisterCharacter(unregisterCharacter);
		AIManagerCharacter.release();
	}
	m_AIManagerCharacterList.remove(AIManagerCharacter);
	if (!vehicleFound || characterVehicle->AIVehicleGetIsBorrowed()) {
		return;
	}
	MovingObjectManagerClass *movingObjectManager = (MovingObjectManagerClass *)_7hamster_g_aSingletons[0x6f];
	MovingObjectManagerElementClass vehicleElement;
	if (characterVehicle->vehicleAutoPtr().m_pPointer == nullptr) {
		vehicleElement.m_ptr.m_pPointer = static_cast<IMovingObject *>(characterVehicle->GetVirtualVehiclePtr());
	}
	else {
		vehicleElement.m_ptr.m_pPointer = static_cast<IMovingObject *>(characterVehicle->vehicleAutoPtr().m_pPointer);
	}
	vehicleElement.m_type = MovingObjectManagerTypeVehicle;
	movingObjectManager->removeMovingObject(vehicleElement);
	m_AICivilianCarManagerAutoPtr->AICivilianCarManagerRemoveAIVehicle(characterVehicle, m_AICivilianRoadMapAutoPtr);
	residentAreaGetSingleton()->residentAreaRemoveResidentAreaDependant(static_cast<ResidentAreaDependantAutoPtrClass>(characterVehicle), static_cast<ResidentAreaDependantEventAutoPtrClass>(this));
	for (unsigned int vehicleType = 0; vehicleType < 9; vehicleType++) {
		fixed_list_node_pointers *listEnd = &m_AIVehicleList[vehicleType].m_end;
		for (fixed_list_node_pointers *node = listEnd->next; node != listEnd; node = node->next) {
			AIVehicleClass *listedVehicle = &static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(node)->value;
			if (listedVehicle == characterVehicle) {
				if (m_AIManagerCharacterSetGroundInfoAIVehiclePtr == characterVehicle) {
					m_AIManagerCharacterSetGroundInfoAIVehiclePtr = nullptr;
				}
				if (m_acquirableVehicleManagerReturnVehicleAIVehicleAutoPtr == listedVehicle) {
					m_acquirableVehicleManagerReturnVehicleAIVehicleAutoPtr = nullptr;
				}
				if (m_pTheRareVehicle == listedVehicle) {
					m_pTheRareVehicle = nullptr;
				}
				listedVehicle->release();
				fixed_list_node_pointers *previous = node->prev;
				fixed_list_node_pointers *next = node->next;
				previous->next = next;
				next->prev = previous;
				listedVehicle->~AIVehicleClass();
				auto &vehicleList = m_AIVehicleList[vehicleType];
				node->prev = vehicleList.m_allocator.m_next_free;
				vehicleList.m_allocator.m_next_free = node;
				vehicleList.m_allocator.m_num_freed = vehicleList.m_allocator.m_num_freed + 1;
				vehicleList.m_allocator.m_size = vehicleList.m_allocator.m_size - 1;
				return;
			}
		}
	}
