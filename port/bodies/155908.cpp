	CAutoPtr_PedestrianClass_int_ pedestrian;
	pedestrian.m_pPointer = nullptr;
	if (pInCharacter.m_pPointer == nullptr) {
		return pedestrian;
	}
	// is the character one of the level-of-detail pedestrians waiting to be promoted?
	bool isLodPedestrian = false;
	uint lodSlot = 0;
	for (; lodSlot < 0x20; lodSlot++) {
		if (pInCharacter.m_pPointer == m_pCCharacterLODPedestrians[lodSlot].m_pPointer) {
			isLodPedestrian = true;
			break;
		}
	}
	CAutoPtr_const_CCharacter_int_ constCharacter;
	constCharacter.m_pPointer = pInCharacter.m_pPointer;
	pedestrian = GetPedestrianFromCCharacter(constCharacter);
	if (pedestrian.m_pPointer != nullptr) {
		// already a pedestrian
		if (isLodPedestrian) {
			m_pCCharacterLODPedestrians[lodSlot].m_pPointer = nullptr;
		}
		return pedestrian;
	}
	CAutoPtr_PedestrianClass_int_ none;
	none.m_pPointer = nullptr;
	if (!isLodPedestrian) {
		return none;
	}

	// find the pavement lane nearest to the character, or invent a straight section when none is close
	CAutoPtr_const_PavementPiece_int_ pavementSegment;
	pavementSegment.m_pPointer = nullptr;
	MAv4 currentPosition = pInCharacter.m_pPointer->GetPosition();
	MAreal parameterOnRoad;
	MAreal distanceSquared;
	MAv4 positionOnRoad;
	AI__Road__Class *nearestLane = AI__Game__driver4Ptr()->m_AIAtlas.closestRoadPavementLanePtr(currentPosition, parameterOnRoad, distanceSquared, positionOnRoad);
	if (1.0f < distanceSquared) {
		StraightSection *segment = (StraightSection *)hamster__CreateObject(EFactoryType_StraightSegment);
		if (segment != nullptr) {
			segment->initialise(currentPosition, positionOnRoad);
			parameterOnRoad = 0.0f;
			pavementSegment.m_pPointer = segment;
		}
	}
	MAreal laneParameter = parameterOnRoad;
	bool directionWith = GetRandomBool();
	MAreal trackOffset = GetRandomMAreal() * 1.5f - 0.75f;
	pedestrian = createPedestrian(pInCharacter, pavementSegment, (AI__Road__PavementLane__Class *)nearestLane, laneParameter, directionWith, trackOffset, 1);
	if (pedestrian.m_pPointer != nullptr) {
		bool usingLongRangePing = false;
		MAreal pingRadiusSquared = 0.0f;
		GetIdealPingDistance(usingLongRangePing, pingRadiusSquared);
		float enterResidentAreaRadius = sqrtf(pingRadiusSquared);
		residentAreaGetSingleton()->residentAreaAddResidentAreaDependant(pedestrian.m_pPointer, this, enterResidentAreaRadius + 20.0f, enterResidentAreaRadius, true);
		pedestrian.m_pPointer->m_ui16StateOfMind = 4;
		pedestrian.m_pPointer->ActionReaction(eREACT_GOTO_NEAREST_ROAD, 0);
		pedestrian.m_pPointer->m_eEndOfPavement = EndOfPavementNone;
		m_pCCharacterLODPedestrians[lodSlot].m_pPointer = nullptr;
		return pedestrian;
	}
	if (pavementSegment.m_pPointer != nullptr) {
		void_hamster__SHamsterDelete deleter;
		deleter((PavementPiece *)pavementSegment.m_pPointer);
	}
	return none;
