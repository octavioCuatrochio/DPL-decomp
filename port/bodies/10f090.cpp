	if (m_AICivilianCarManagerAutoPtr == nullptr || 7 < m_externalAIVehicleList.m_allocator.m_size
		|| 0x1f < m_AICivilianCarManagerAutoPtr->m_AICivilianCarList.m_allocator.m_size) {
		return nullptr;
	}
	{
		AIVehicleClass temporaryVehicle(AIVehicleRandomSeed, 0);
		fixed_list_node_pointers *newNode = m_externalAIVehicleList.m_allocator.m_next_free;
		using ExternalNode = fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_;
		ExternalNode *newExternalNode = static_cast<ExternalNode *>(newNode);
		if (m_externalAIVehicleList.m_allocator.m_num_freed == 0) {
			new (&newExternalNode->value) AIVehicleClass(temporaryVehicle);
			m_externalAIVehicleList.m_allocator.m_next_free = newExternalNode + 1;
		}
		else {
			fixed_list_node_pointers *nextFree = newNode->prev;
			new (&newExternalNode->value) AIVehicleClass(temporaryVehicle);
			size_t numberFreed = m_externalAIVehicleList.m_allocator.m_num_freed;
			m_externalAIVehicleList.m_allocator.m_next_free = nextFree;
			m_externalAIVehicleList.m_allocator.m_num_freed = numberFreed - 1;
		}
		fixed_list_node_pointers *last = m_externalAIVehicleList.m_end.prev;
		m_externalAIVehicleList.m_allocator.m_size = m_externalAIVehicleList.m_allocator.m_size + 1;
		newNode->next = &m_externalAIVehicleList.m_end;
		newNode->prev = last;
		m_externalAIVehicleList.m_end.prev->next = newNode;
		m_externalAIVehicleList.m_end.prev = newNode;
	}
	AIVehicleClass *externalVehicle = &static_cast<fixed_node_AIVehicleClass_fuz__fixed_list_node_pointers_ *>(m_externalAIVehicleList.m_end.prev)->value;
	CAutoPtr_const_IVehicleSpecification_int_ vehicleSpecificationAutoPtr = vehicleAutoPtr.m_pPointer->GetSpecification();
	MAv4 vehiclePosition = vehicleAutoPtr.m_pPointer->GetPosition();
	MAm4 vehicleMatrix = vehicleAutoPtr.m_pPointer->GetMatrix();
	MAv4 vehicleVelocity = vehicleAutoPtr.m_pPointer->GetVelocity();
	uint32 tint = vehicleAutoPtr.m_pPointer->GetTint();
	AIVector3FloatClass position = {AP_F4(vehiclePosition.m_Vector)[0], AP_F4(vehiclePosition.m_Vector)[1], AP_F4(vehiclePosition.m_Vector)[2]};
	AIVector3FloatClass tangentDirectionUnit = {AP_F4(vehicleMatrix.m_Matrix.col[2])[0], AP_F4(vehicleMatrix.m_Matrix.col[2])[1], AP_F4(vehicleMatrix.m_Matrix.col[2])[2]};
	AIVector3FloatClass normalDirectionUnit = {AP_F4(vehicleMatrix.m_Matrix.col[0])[0], AP_F4(vehicleMatrix.m_Matrix.col[0])[1], AP_F4(vehicleMatrix.m_Matrix.col[0])[2]};
	AIVector3FloatClass binormalDirectionUnit = {AP_F4(vehicleMatrix.m_Matrix.col[1])[0], AP_F4(vehicleMatrix.m_Matrix.col[1])[1], AP_F4(vehicleMatrix.m_Matrix.col[1])[2]};
	AIVector3FloatClass velocity = {AP_F4(vehicleVelocity.m_Vector)[0], AP_F4(vehicleVelocity.m_Vector)[1], AP_F4(vehicleVelocity.m_Vector)[2]};
	externalVehicle->AIVehicleInitialise(vehicleAutoPtr, vehicleSpecificationAutoPtr, position, tangentDirectionUnit, normalDirectionUnit, binormalDirectionUnit, velocity, tint, false, false, false);
	return m_AICivilianCarManagerAutoPtr->AICivilianCarManagerAddAIVehicle(externalVehicle, civilianJourney, approximateWheelGroundHeight, useHorn, journeyUpdatesAreRequired);
