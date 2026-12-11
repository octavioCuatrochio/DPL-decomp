	returnAIRoadPavemetLanePtr = nullptr;
	AI__Road__Class *road = nullptr;
	AI__Road__Lane__Class *lane = nullptr;
	AI__Road__NormalLane__Class *normalLane = nullptr;
	AI__Road__Class *parkingLane = nullptr;
	AIDirectionEnum laneDirection;
	bool found;
	if (!m_bDoneDisc) {
		found = AIManagerGenerateDiscPingLocation(AICivilianRoadMapAIPingTypePedestrian, AICivilianRoadMapLanePavement, road, lane, normalLane, returnAIRoadPavemetLanePtr, parkingLane, laneDirection, laneParameter, &m_randomNumberGenerator);
	} else {
		found = AIManagerGenerateDoughnutPingLocation(AICivilianRoadMapAIPingTypePedestrian, AICivilianRoadMapLanePavement, road, lane, normalLane, returnAIRoadPavemetLanePtr, parkingLane, laneDirection, laneParameter, &m_randomNumberGenerator);
	}
	return found && returnAIRoadPavemetLanePtr != nullptr;
