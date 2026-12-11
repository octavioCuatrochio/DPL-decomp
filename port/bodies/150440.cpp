	CCharacterManager *characterManager = (CCharacterManager *)_7hamster_g_aSingletons[0x71];
	uint32 numberCreated = characterManager->GetNumberCreated(eCreationReason_Walker);
	if (m_ui8PingInAtStart == 0) {
		m_bDoneDisc = true;
		m_pingInCounter = m_pingInCounter + 1;
		if (m_pingInCounter < 0xb) {
			return false;
		}
		m_pingInCounter = 0;
	} else {
		m_ui8PingInAtStart = m_ui8PingInAtStart - 1;
		if (m_ui8DesiredPedestrianNumber <= numberCreated) {
			m_ui8PingInAtStart = 0;
		}
	}
	CLifeSystem *lifeSystem = (CLifeSystem *)_7hamster_g_aSingletons[0xa8];
	IPlayer *player = nullptr;
	if (lifeSystem->GetNumberOfPlayers() != 0) {
		player = lifeSystem->GetPlayer(EPlayer1);
	}
	bool bUsingLongRangePing = false;
	MAreal rActualPingRadiusSquared = 0.0f;
	GetIdealPingDistance(bUsingLongRangePing, rActualPingRadiusSquared);
	float enterResidentAreaRadius = sqrtf(rActualPingRadiusSquared);
	if (rRadiusToUse <= 0.0f) {
		AIManagerSetPedestrianPingInRadius(m_bDoneDisc != false ? enterResidentAreaRadius : 1.0f);
		AIManagerSetPedestrianPingOutRadius(enterResidentAreaRadius + 20.0f);
	} else {
		float pingInRadius = rRadiusToUse - 10.0f;
		if (pingInRadius < 1.0f) {
			pingInRadius = 1.0f;
		}
		AIManagerSetPedestrianPingInRadius(pingInRadius);
		AIManagerSetPedestrianPingOutRadius(rRadiusToUse + 10.0f);
	}
	if (!hasSparePedestrianSlot()) {
		return false;
	}
	if (characterManager->GetMaxCharacterType(eCreationReason_Walker) <= characterManager->GetNumberCreated(eCreationReason_Walker)) {
		return false;
	}
	if (!hasSparePedestrianSlot()) {
		return false;
	}
	bool playerInVehicle = false;
	if (player != nullptr) {
		CCharacter *playerCharacter = player->GetCharacter().m_pPointer;
		if (playerCharacter != nullptr) {
			playerInVehicle = playerCharacter->GetVehicle().m_pPointer != nullptr;
		}
	}
	// the speed based scale factor is always 1.0 here
	float speedScale = 1.0f;
	if (playerInVehicle) {
		player->GetVelocity();
		ui8InCarOnFoot = (uint8)(int)((float)m_ui8DesiredPedestrianNumber * speedScale);
	} else {
		ui8InCarOnFoot = m_ui8DesiredPedestrianNumber;
	}
	if (!(numberCreated < ui8InCarOnFoot)) {
		return false;
	}
	ECharacterType characterType = characterManager->GetCharacterTypeFromCategory(0, 0x800, 4, true, false);
	if ((int)characterType == 0 || (int)characterType == 0x64 || (int)characterType == 0x1d || (int)characterType == 0xa5 || (int)characterType == 4) {
		return false;
	}
	AI__Road__PavementLane__Class *roadPavementLane = nullptr;
	float laneParameter;
	if (!GetPath(roadPavementLane, laneParameter)) {
		return false;
	}
	MAv4 v4Pos = roadPavementLane->position(laneParameter);
	bool directionWith = GetRandomBool();
	MAv4 direction = roadPavementLane->tangentDirectionUnit(laneParameter);
	if (!directionWith) {
		float *d = AP_F4(direction.m_Vector);
		d[0] = 0.0f - d[0];
		d[1] = 0.0f - d[1];
		d[2] = 0.0f - d[2];
		d[3] = (1.0f - d[3]) - 1.0f;
	}
	MovingObjectManagerClass *movingObjectManager = (MovingObjectManagerClass *)_7hamster_g_aSingletons[0x6f];
	bool typesToConciderArray[4] = {false, false, false, true};
	if (movingObjectManager->locationOccupied(v4Pos, direction, 0.0f, 0.35f, 3.6f, 1.0f, typesToConciderArray)) {
		return false;
	}
	MAreal noPingRadius = m_rNoPingRadius;
	if (playerInVehicle) {
		noPingRadius = noPingRadius + (10.0f - noPingRadius) * speedScale;
	}
	if (AnyNeighbours(v4Pos, noPingRadius)) {
		return false;
	}
	MAv4 laneNormal = roadPavementLane->normalDirectionUnit(laneParameter);
	float *n = AP_F4(laneNormal.m_Vector);
	// heading from the lane normal (rotated a quarter turn, direction dependent)
	MAreal heading;
	if (directionWith) {
		heading = maATan2(-n[2], n[0]);
		for (int i = 0; i < 4; i++) {
			n[i] = n[i] * -1.0f;
		}
	} else {
		heading = maATan2(n[2], -n[0]);
	}
	float trackOffset = GetRandomMAreal() * 1.5f - 0.75f;
	MAv4 creationPosition;
	float *c = AP_F4(creationPosition.m_Vector);
	float *p = AP_F4(v4Pos.m_Vector);
	for (int i = 0; i < 4; i++) {
		c[i] = p[i] + n[i] * trackOffset;
	}
	if (!roadPavementLane->roadPtr()->matchesTerrain()) {
		c[1] = GroundHeightCheck(v4Pos);
	}
	CCharacter *character = static_cast<CCharacter *>(characterManager->CreatePingedCharacter(creationPosition, heading, eCharacterRole_Civilian, eCreationReason_Walker, characterType).m_pPointer);
	if (character == nullptr) {
		return false;
	}
	PedestrianClass *pedestrian = createPedestrian(CAutoPtr_CCharacter_int_{character}, CAutoPtr_const_PavementPiece_int_{nullptr}, roadPavementLane, laneParameter, directionWith, trackOffset, 0).m_pPointer;
	if (pedestrian != nullptr) {
		residentAreaGetSingleton()->residentAreaAddResidentAreaDependant(static_cast<ResidentAreaDependantAutoPtrClass>(pedestrian), static_cast<ResidentAreaDependantEventAutoPtrClass>(this), enterResidentAreaRadius + 20.0f, enterResidentAreaRadius, true);
		character->Step();
		return true;
	}
	CAutoPtr_const_ICharacter_int_ characterToDelete;
	characterToDelete.m_pPointer = character;
	((CCharacterManager *)_7hamster_g_aSingletons[0x71])->DeleteObject(characterToDelete);
	return false;
