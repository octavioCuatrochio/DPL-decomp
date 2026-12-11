	AIManagerNumberOfAttractorPtrs[0] = 0;
	unsigned int seed = hamsterRandomSeed | 1;
	AIManagerNumberOfAttractorPtrs[1] = 0;
	AIManagerSingletonExists = true;
	m_hamsterRandom.m_index = 0;
	for (int i = 0; i < 17; i++) {
		m_hamsterRandom.m_state[i] = seed;
		seed = seed * 0x1e0f3 + 0x23ec4e;
	}
	for (int i = 0; i < 20; i++) {
		m_hamsterRandom.asInt32();
	}
	for (int i = 0; i < 9; i++) {
		m_recprocalVehicleDensityArray[i] = 0.0f;
		m_allowVehiclePingArray[i] = false;
	}
	m_allowVehiclePingArray[1] = true;
	m_recprocalVehicleDensityArray[1] = 2.0f;
	m_recprocalVehicleDensityArray[0] = 2.0f;
	m_allowVehiclePingArray[0] = true;
	AIManagerSetMaximumNumberOfAIVehicles(Civilian, maximumNumberOfAIVehicles);
	AIManagerSetMaximumNumberOfAIVehicles(CivilianParked, maximumNumberOfParkedAIVehicles);
	AIManagerSetMaximumNumberOfAIVehicles(CivilianParkedAttractedCar, maximumNumberOfParkedAttractedCarAIVehicles);
	AIManagerSetMaximumNumberOfAIVehicles(CivilianParkedAttractedBus, maximumNumberOfParkedAttractedBusAIVehicles);
	AIManagerSetMaximumNumberOfAIVehicles(CivilianParkedAttractedBoat, maximumNumberOfParkedAttractedBoatAIVehicles);
	AIManagerSetMaximumNumberOfAIVehicles(CivilianParkedAttractedBike, maximumNumberOfParkedAttractedBikeAIVehicles);
	AIManagerSetMaximumNumberOfAIVehicles(CivilianParkedAttractedLorry, maximumNumberOfParkedAttractedLorryAIVehicles);
	AIManagerSetMaximumNumberOfAIVehicles(CivilianParkedAttractedTaxi, maximumNumberOfParkedAttractedTaxiAIVehicles);
	AIManagerSetMaximumNumberOfAIVehicles(CivilianParkedAttractedGoKart, maximumNumberOfParkedAttractedGoKartAIVehicles);
	m_AICivilianRoadMapAutoPtr = AICivilianRoadMapNew(realVehiclePingInRadius, pedestrianPingInRadius, atlas);
	m_realVehiclePingInRadius = realVehiclePingInRadius;
	m_reciprocalRealVehiclePingInRadius = (1e-05f < fabsf(realVehiclePingInRadius)) ? 1.0f / realVehiclePingInRadius : 0.0f;
	if (m_AICivilianRoadMapAutoPtr != nullptr) {
		m_AICivilianRoadMapAutoPtr->setMaximumRadius(AICivilianRoadMapAIPingTypeCivilianCar, realVehiclePingInRadius);
	}
	m_realVehiclePingOutRadius = realVehiclePingOutRadius;
	m_reciprocalRealVehiclePingOutRadius = (1e-05f < fabsf(realVehiclePingOutRadius)) ? 1.0f / realVehiclePingOutRadius : 0.0f;
	m_pedestrianPingInRadius = pedestrianPingInRadius;
	m_reciprocalPedestrianPingInRadius = (1e-05f < fabsf(pedestrianPingInRadius)) ? 1.0f / pedestrianPingInRadius : 0.0f;
	if (m_AICivilianRoadMapAutoPtr != nullptr) {
		m_AICivilianRoadMapAutoPtr->setMaximumRadius(AICivilianRoadMapAIPingTypePedestrian, pedestrianPingInRadius);
	}
	m_pedestrianPingOutRadius = pedestrianPingOutRadius;
	m_reciprocalPedestrianPingOutRadius = (1e-05f < fabsf(pedestrianPingOutRadius)) ? 1.0f / pedestrianPingOutRadius : 0.0f;
	residentAreaGetSingleton()->residentAreaAddResidentAreaChangedEvent(static_cast<ResidentAreaChangedEventAutoPtrClass>(m_AICivilianRoadMapAutoPtr));
	residentAreaGetSingleton()->residentAreaAddResidentAreaChangedEvent(static_cast<ResidentAreaChangedEventAutoPtrClass>(this));
	m_AICivilianCarManagerAutoPtr = AICivilianCarManagerNew();
