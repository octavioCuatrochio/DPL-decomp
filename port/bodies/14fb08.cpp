	for (size_t index = 0; index < m_tPedestrian.m_size; index++) {
		PedestrianClass *pedestrian = m_tPedestrian.m_array[index].m_pPointer;
		if (pedestrian != nullptr) {
			pedestrian->m_CPedestrianRoute.clearBlockages();
		}
	}
	// Let every pedestrian react to the moving objects that are close to it.
	auto dealWithMovingObject = [this](CAutoPtr_const_IMovingObject_int_ movingObject) {
		for (size_t index = 0; index < m_tPedestrian.m_size; index++) {
			PedestrianClass *pedestrian = m_tPedestrian.m_array[index].m_pPointer;
			if (pedestrian == nullptr) {
				continue;
			}
			MAv4 pedestrianPosition = pedestrian->m_pCCharacter.m_pPointer->GetPosition();
			MAv4 objectPosition = movingObject.m_pPointer->GetPosition();
			MAreal radius = movingObject.m_pPointer->GetBoundingRadius();
			float *a = AP_F4(pedestrianPosition.m_Vector);
			float *b = AP_F4(objectPosition.m_Vector);
			float dx = (a[0] - b[0]) * (a[0] - b[0]);
			float dy = (a[1] - b[1]) * (a[1] - b[1]);
			float dz = (a[2] - b[2]) * (a[2] - b[2]);
			float dw = (a[3] - b[3]) * (a[3] - b[3]);
			float distanceSquared = dx + dy + dz + dw;
			if (distanceSquared < (radius + 10.0f) * (radius + 10.0f)) {
				pedestrian->DealWithLocalMovingObject(movingObject);
			}
		}
	};
	bool typesToConciderArray[4] = {false, false, false, true};
	MovingObjectManagerClass *movingObjectManager = static_cast<MovingObjectManagerClass *>(_7hamster_g_aSingletons[ESingletonType_movingObjectManager]);
	fixed_list_node_pointers *end = &movingObjectManager->m_elementList.m_end;
	for (fixed_list_node_pointers *node = end->next; node != end; node = node->next) {
		MovingObjectManagerElementClass &element = static_cast<fixed_node_MovingObjectManagerElementClass_fuz__fixed_list_node_pointers_ *>(node)->value;
		if (typesToConciderArray[element.m_type]) {
			dealWithMovingObject(element.m_ptr);
		}
	}
	typesToConciderArray[0] = false;
	typesToConciderArray[1] = false;
	typesToConciderArray[2] = true;
	typesToConciderArray[3] = false;
	CAutoPtr_const_IMovingObject_int_ m_pLocalMovingObjects[32];
	for (int index = 0; index < 32; index++) {
		m_pLocalMovingObjects[index].m_pPointer = nullptr;
	}
	uint count = movingObjectManager->inCylinder(piPlayer.m_pPointer->GetPosition(), 900.0f, 5.0f, typesToConciderArray, m_pLocalMovingObjects, 0x20);
	for (uint index = 0; index < count; index++) {
		dealWithMovingObject(m_pLocalMovingObjects[index]);
	}
