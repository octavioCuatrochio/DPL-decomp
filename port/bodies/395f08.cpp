	AIFelonySystemPatrolVehicleClass *patrol = static_cast<AIFelonySystemPatrolVehicleClass *>(hamster__cage_detail__AllocateCageSlot(ECageType_PatrolVehicle));
	patrol->m_piVehicle.m_pPointer = nullptr;
	patrol->m_bIsStillCiv = true;
	patrol->m_piVehicleDriver.m_pPointer = nullptr;
	patrol->m_piVehiclePassenger.m_pPointer = nullptr;
	patrol->m_bIsBorrowed = false;
	patrol->m_bIsSecondaryVehicleType = false;
	patrol->m_bIsWaitingForPassenger = false;
	return patrol;
