	AIVehicleClass *aiVehicle = AIVehicleAutoPtr;
	fixed_list_node_pointers *characterListEnd = &m_AIManagerCharacterList.m_end;
	fixed_list_node_pointers *foundCharacterNode = characterListEnd;
	for (fixed_list_node_pointers *node = characterListEnd->next; node != characterListEnd; node = node->next) {
		AIManagerCharacterClass &character = static_cast<fixed_node_AIManagerCharacterClass_fuz__fixed_list_node_pointers_ *>(node)->value;
		if (character.GetAIVehicleAutoPtr().m_pPointer == aiVehicle) {
			foundCharacterNode = node;
			break;
		}
		bool driverIsInVehicle = false;
		CAutoPtr_ICharacter_int_ driver = character.AIManagerCharacterCharacterAutoPtr();
		if (driver.m_pPointer != nullptr) {
			if (driver.m_pPointer->GetVehicle().m_pPointer != nullptr) {
				driverIsInVehicle = driver.m_pPointer->GetVehicle().m_pPointer == aiVehicle->vehicleAutoPtr().m_pPointer;
			}
		}
		if (driverIsInVehicle) {
			foundCharacterNode = node;
			break;
		}
	}
	if (foundCharacterNode != characterListEnd) {
		AIManagerCharacterClass &character = static_cast<fixed_node_AIManagerCharacterClass_fuz__fixed_list_node_pointers_ *>(foundCharacterNode)->value;
		CAutoPtr_ICharacter_int_ characterAutoPtr = character.AIManagerCharacterCharacterAutoPtr();
		if (characterAutoPtr.m_pPointer != nullptr) {
			CAutoPtr_const_ICharacter_int_ felon;
			felon.m_pPointer = character.AIManagerCharacterCharacterAutoPtr().m_pPointer;
			((AIFelonySystemFelonyManagerClass *)_7hamster_g_aSingletons[0x2b])->RemoveFelonySuspect(felon);
		}
		residentAreaGetSingleton()->residentAreaRemoveResidentAreaDependant(static_cast<ResidentAreaDependantAutoPtrClass>(&character), static_cast<ResidentAreaDependantEventAutoPtrClass>(this));
		CAutoPtr_CCharacter_int_ pedestrian;
		pedestrian.m_pPointer = static_cast<CCharacter *>(character.AIManagerCharacterCharacterAutoPtr().m_pPointer);
		if (pedestrian.m_pPointer != nullptr) {
			MovingObjectManagerElementClass element;
			element.m_type = MovingObjectManagerTypeCharacter;
			element.m_ptr.m_pPointer = static_cast<IMovingObject *>(pedestrian.m_pPointer);
			((MovingObjectManagerClass *)_7hamster_g_aSingletons[0x6f])->removeMovingObject(element);
			CAutoPtr_CCharacter_int_ unregisterCharacter = pedestrian;
			((AIPedestrianManager *)_7hamster_g_aSingletons[0x26])->unregisterCharacter(unregisterCharacter);
			character.release();
		}
		fixed_list_node_pointers *previous = foundCharacterNode->prev;
		fixed_list_node_pointers *next = foundCharacterNode->next;
		previous->next = next;
		next->prev = previous;
		character.~AIManagerCharacterClass();
		foundCharacterNode->prev = m_AIManagerCharacterList.m_allocator.m_next_free;
		m_AIManagerCharacterList.m_allocator.m_next_free = foundCharacterNode;
		size_t size = m_AIManagerCharacterList.m_allocator.m_size;
		m_AIManagerCharacterList.m_allocator.m_num_freed = m_AIManagerCharacterList.m_allocator.m_num_freed + 1;
		m_AIManagerCharacterList.m_allocator.m_size = size - 1;
	}
	MovingObjectManagerClass *movingObjectManager = (MovingObjectManagerClass *)_7hamster_g_aSingletons[0x6f];
	MovingObjectManagerElementClass vehicleElement;
	if (aiVehicle->vehicleAutoPtr().m_pPointer == nullptr) {
		vehicleElement.m_ptr.m_pPointer = static_cast<IMovingObject *>(aiVehicle->GetVirtualVehiclePtr());
	}
	else {
		vehicleElement.m_ptr.m_pPointer = static_cast<IMovingObject *>(aiVehicle->vehicleAutoPtr().m_pPointer);
	}
	vehicleElement.m_type = MovingObjectManagerTypeVehicle;
	movingObjectManager->removeMovingObject(vehicleElement);
	m_AICivilianCarManagerAutoPtr->AICivilianCarManagerRemoveAIVehicle(aiVehicle, m_AICivilianRoadMapAutoPtr);
	residentAreaGetSingleton()->residentAreaRemoveResidentAreaDependant(static_cast<ResidentAreaDependantAutoPtrClass>(aiVehicle), static_cast<ResidentAreaDependantEventAutoPtrClass>(this));
	fixed_list_node_pointers *vehicleListEnd = &m_AIVehicleList[vehicleType].m_end;
	fixed_list_node_pointers *vehicleNode = vehicleListEnd->next;
	while (true) {
		if (vehicleNode == vehicleListEnd) {
			return;
		}
		if (&static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(vehicleNode)->value == aiVehicle) {
			break;
		}
		vehicleNode = vehicleNode->next;
	}
	AIVehicleClass *listedVehicle = &static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(vehicleNode)->value;
	if (m_AIManagerCharacterSetGroundInfoAIVehiclePtr == listedVehicle) {
		m_AIManagerCharacterSetGroundInfoAIVehiclePtr = nullptr;
	}
	if (m_acquirableVehicleManagerReturnVehicleAIVehicleAutoPtr == listedVehicle) {
		m_acquirableVehicleManagerReturnVehicleAIVehicleAutoPtr = nullptr;
	}
	if (m_pTheRareVehicle == listedVehicle) {
		m_pTheRareVehicle = nullptr;
	}
	listedVehicle->release();
	fixed_list_node_pointers *previous = vehicleNode->prev;
	fixed_list_node_pointers *next = vehicleNode->next;
	next->prev = previous;
	previous->next = next;
	listedVehicle->~AIVehicleClass();
	vehicleNode->prev = m_AIVehicleList[vehicleType].m_allocator.m_next_free;
	m_AIVehicleList[vehicleType].m_allocator.m_next_free = vehicleNode;
	size_t vehicleListSize = m_AIVehicleList[vehicleType].m_allocator.m_size;
	m_AIVehicleList[vehicleType].m_allocator.m_num_freed = m_AIVehicleList[vehicleType].m_allocator.m_num_freed + 1;
	m_AIVehicleList[vehicleType].m_allocator.m_size = vehicleListSize - 1;
