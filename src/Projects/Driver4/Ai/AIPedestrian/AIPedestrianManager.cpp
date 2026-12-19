// STATUS: PORTED untested: 0x14fb08(PS2 null crash) 0x150080(PS2 null crash) 0x153590(PS2 null crash) 0x153810(PS2 null crash) 0x155f28(PS2 crash on garbage map list); tester gaps: 0x14fa08 initialise seed from COP0 Count, 0x14f820/0x151348 garbage non-pointer args to mocks (port 0xffffffff), 0x1519b0 step SwapSkin reads uninitialised out-param when mocked GetClosestLoadedCharacter leaves it, 0x156930/0x1569d8 garbage m_size write lands in PS2 test world but segfaults on PC; 0x152a28 GetSuccessorPavement dpl.h ConnectorClass::ptr returns AI__Road__Class* for a PavementLane | untested 0x14fb08/0x150080/0x153590/0x153810/0x155f28 asm-reviewed line by line 2026-12-12 (Corridor: fixed final vadd association)
// note (retest 2026-12-11, ticked per policy): random state seeded from the EE COP0 Count timer (not reproducible); remaining crashes/1-trial FAILs come from garbage inputs; ~AIPedestrianManager crashes are in the tester object setup (real ctor -> hamster::CreateObject through an unset creator slot), not in the port
// bucket: broken   PS2 file: Projects/Driver4/Ai/AIPedestrian/AIPedestrianManager.cpp
// Bodies: python3 -I tools/agent.py body Projects/Driver4/Ai/AIPedestrian/AIPedestrianManager.cpp
#include "dpl.h"
#include "vu0_vec.h"
#include "autoport.h"
#include "autoport_extra.h"
#include "ps2_stub.h"
#include "vu0_math.h"
#include <new>

// attractor::AccessorObject<attractor::pred::AlwaysTrue> (inlined on the PS2): forwards every result
struct AIPedestrianManagerAlwaysTrueAccessor : public AccessorObjectBase {
	ICollector &m_collector;
	explicit AIPedestrianManagerAlwaysTrueAccessor(ICollector &collector) : m_collector(collector) {
		__vtable = nullptr;
	}
	void AddResult(struct attractor__Base &attractor, float distSq) override {
		m_collector.AddResult(attractor, distSq);
	}
};

// 0x14f600 AIPedestrianManager::AIPedestrianManager
AIPedestrianManager::AIPedestrianManager() {
	// locals in the PS2 build (incl. inlined callees):
	// uint128_t t1;
	// uint128_t t2;
	// creator_function_return_type p;
	// uint index;
  bool bVar1;
  int iVar2;
  ResidentAreaAutoPtrClass this_00;
  CAutoPtr_CCharacter_int_ *pCVar3;
  float *t22;
  uint uVar5;
  float *pfVar6;
  CAutoPtr_PedestrianClass_int_ *pCVar7;

  ((HamsterRandomClass *)(&this->m_randomNumberGenerator))->seed(0x1e22b);
  (this->m_tPedestrian).m_size = 0;
  (this->m_tShotRegister).m_size = 0;
  iVar2 = 0x1e;
  do {
    bVar1 = iVar2 != -1;
    iVar2 = iVar2 + -1;
  } while (bVar1);
  pfVar6 = this->m_rSequentialAudioTime;
  iVar2 = 1;
  do {
    bVar1 = iVar2 != -1;
    iVar2 = iVar2 + -1;
  } while (bVar1);
  iVar2 = 0x1e;
  do {
    bVar1 = iVar2 != -1;
    iVar2 = iVar2 + -1;
  } while (bVar1);
  this->m_bPathMatchesTerrain = false;
  this->m_Crouch = false;
  this->m_ui8DesiredPedestrianNumber = '\0';
  this->m_ui8InternalStepdownTimer = '\0';
  this->m_bStepCountFrequencyBy2 = false;
  this->m_bStepCountFrequencyBy4 = false;
  this->m_bStepCountFrequencyBy8 = false;
  this->m_bAgressivePedestriansAllowed = false;
  this->m_bGangWarefareEnabled = false;
  this->m_bPopulateStreets = false;
  AP_SET4((this->m_v4Target).m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
  this->m_HeadingChangePerGameStep = 0.0f;
  this->m_rGroundHeight = -999999.0f;
  this->m_rNoPingRadius = 3.0f;
  this->ui8InCarOnFoot = '\x01';
  AP_SET4((this->m_InitialPosition).m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
  this->m_rParrallelAudioTime = 0.0f;
  this->m_InitialHeading = 0.0f;
  this->m_bAllowPlayingAudio = true;
  AP_SET4((this->m_PositionChangeDirectionUnit).m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
  hamster__CreateCageObject(ECageType_CurveSegment,0x20);
  hamster__CreateCageObject(ECageType_StraightSegment,0x40);
  hamster__CreateCageObject(ECageType_GenericPavement,0xa0);
  hamster__CreateCageObject(ECageType_AIPedestrianCage,0x20);
  _7hamster_g_aSingletons[ESingletonType_AIPersonalityManager] = hamster__CreateObject(ESingletonType_AIPersonalityManager);
  ((PersonalityClass *)(_7hamster_g_aSingletons[ESingletonType_AIPersonalityManager]))->initialise();
  this_00 = residentAreaGetSingleton();
  ((ResidentAreaClass *)(this_00))->residentAreaAddResidentAreaChangedEvent((ResidentAreaChangedEventAutoPtrClass)this);
  uVar5 = 0;
  pCVar3 = this->m_pCCharacterLODPedestrians;
  do {
    pCVar3->m_pPointer = nullptr;
    uVar5 = uVar5 + 1;
    pCVar3 = pCVar3 + 1;
  } while (uVar5 < 0x20);
  pCVar7 = this->m_pPedestriansPlayingAudioArray;
  t22 = pfVar6;
  do {
    pCVar7->m_pPointer = nullptr;
    t22 = t22 + 1;
    *pfVar6 = 0.0f;
    pCVar7 = pCVar7 + 1;
    pfVar6 = pfVar6 + 1;
  } while (t22 < &this->m_rParrallelAudioTime);
}

// 0x14f820 AIPedestrianManager::~AIPedestrianManager
AIPedestrianManager::~AIPedestrianManager() {
	ResidentAreaAutoPtrClass residentArea = residentAreaGetSingleton();
	residentArea->residentAreaRemoveResidentAreaChangedEvent(static_cast<ResidentAreaChangedEventAutoPtrClass>(this));
	for (size_t index = 0; index < (m_tPedestrian.m_size & 0x3fffffff); index++) {
		PedestrianClass *pedestrian = m_tPedestrian.m_array[index].m_pPointer;
		if (pedestrian != nullptr) {
			residentArea->residentAreaRemoveResidentAreaDependant(static_cast<ResidentAreaDependantAutoPtrClass>(pedestrian), static_cast<ResidentAreaDependantEventAutoPtrClass>(this));
			pedestrian->release();
			void_hamster__SHamsterDelete d;
			d(pedestrian);
		}
	}
	hamster__DeleteCageObject(ECageType_CurveSegment);
	hamster__DeleteCageObject(ECageType_StraightSegment);
	hamster__DeleteCageObject(ECageType_GenericPavement);
	hamster__DeleteCageObject(ECageType_AIPedestrianCage);
	void_hamster__DeleteSingletonObjectVar_PersonalityClass_(ESingletonType_AIPersonalityManager);
	for (uint index = 0; index < 32; index++) {
		m_pCCharacterLODPedestrians[index].m_pPointer = nullptr;
	}
	for (uint index = 0; index < 3; index++) {
		m_pPedestriansPlayingAudioArray[index].m_pPointer = nullptr;
	}
}

// 0x14fa08 AIPedestrianManager::initialise
void AIPedestrianManager::initialise() {
	pPreviousTargetedPedestrian.m_pPointer = nullptr;
	m_randomNumberGenerator.m_index = 0;
	// seeded from the CPU cycle counter (the PS2 code reads COP0 Count)
	// asm: subu $2,$2,$3 with $3 a stale caller register (not a source variable); assumed 0
	int32 count = (int32)AP_COP0_COUNT();
	uint32 seed = (uint32)(int32)((float)count * BITCAST(float, 0x31690453u) * 34521.0f) | 1;
	for (int i = 0; i < 17; i++) {
		m_randomNumberGenerator.m_state[i] = (int)seed;
		seed = seed * 0x1e0f3 + 0x23ec4e;
	}
	for (int i = 0; i < 20; i++) {
		m_randomNumberGenerator.asInt32();
	}
	m_tannerOnlyOverrideOn = false;
	m_tannerOptionIndex = -1;
	SetPedestrianDensity(1.0f);
	m_bPopulateStreets = true;
	ui8InCarOnFoot = ' ';
	m_ui8DesiredPedestrianNumber = ' ';
}

// 0x14fb08 AIPedestrianManager::updatePavementBlockages
void AIPedestrianManager::updatePavementBlockages(struct CAutoPtr_IPlayer_int_ piPlayer) {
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
}

// 0x14fe88 AIPedestrianManager::CheckCharacterSeeWeapon
void AIPedestrianManager::CheckCharacterSeeWeapon(struct CAutoPtr_IPlayer_int_ piPlayer, struct CAutoPtr_PedestrianClass_int_ pPedestrian) {
	CCharacter *character = piPlayer.m_pPointer->GetCharacter().m_pPointer;
	if (!character->IsCharacterHoldingWeapon()) {
		return;
	}
	MAv4 playerPosition = character->GetPosition();
	CCharacter *pedestrianCharacter = pPedestrian.m_pPointer->m_pCCharacter.m_pPointer;
	MAv4 pedestrianPosition = pedestrianCharacter->GetPosition();
	float *p = AP_F4(playerPosition.m_Vector);
	float *q = AP_F4(pedestrianPosition.m_Vector);
	float dx = p[0] - q[0];
	float dy = p[1] - q[1];
	float dz = p[2] - q[2];
	float dw = p[3] - q[3];
	float distance = sqrtf(dx * dx + dy * dy + dz * dz + dw * dw);
	if (!(distance < 13.0f)) {
		return;
	}
	float reciprocalDistance = 1.0f / distance;
	float heading = pPedestrian.m_pPointer->m_pCCharacter.m_pPointer->GetHeading();
	float headingCos = vu0_cos(heading);
	float headingSin = vu0_sin(heading);
	// facing test: dot product of the direction to the player with the pedestrian's heading vector
	float facing = headingSin * (dx * reciprocalDistance) + (dy * reciprocalDistance) * 0.0f
	             + headingCos * (dz * reciprocalDistance) + (dw * reciprocalDistance) * 0.0f;
	if (!(-0.25f < facing)) {
		return;
	}
	PedestrianClass *pedestrian = pPedestrian.m_pPointer;
	CTarget *target = pedestrian->m_pCCharacter.m_pPointer->GetActualTarget().m_pPointer;
	target->SetAsCharacter(CAutoPtr_ICharacter_int_{character});
	uint16 stateOfMind = pedestrian->m_ui16StateOfMind;
	uint16 newStateOfMind = stateOfMind | 0x400;
	pedestrian->m_ui16StateOfMind = newStateOfMind;
	if (stateOfMind != newStateOfMind) {
		pedestrian->m_rGossipTime = (float)((CGameTime *)_7hamster_g_aSingletons[0x25])->m_nGameFrame * 0.008333334f;
		pedestrian->ActionReaction(eREACT_NONE, 0);
		AdjustPingTime(-200, 0);
	}
}

// 0x150080 AIPedestrianManager::CheckCharacterHeardWeapon
void AIPedestrianManager::CheckCharacterHeardWeapon(struct CAutoPtr_PedestrianClass_int_ pPedestrian) {
	PedestrianClass *pedestrian = pPedestrian.m_pPointer;
	MAv4 pedestrianPosition = pedestrian->m_pCCharacter.m_pPointer->GetPosition();
	for (size_t index = 0; index < m_tShotRegister.m_size; index++) {
		MAv4 shotPosition;
		memcpy(&shotPosition, &m_tShotRegister.m_array[index], sizeof(MAv4));
		float *s = AP_F4(shotPosition.m_Vector);
		float *p = AP_F4(pedestrianPosition.m_Vector);
		float dx = s[0] - p[0];
		float dz = s[2] - p[2];
		float dw = s[3] - p[3];
		// the vertical difference is ignored (y is cleared)
		if (sqrtf(dx * dx + 0.0f * 0.0f + dz * dz + dw * dw) < 25.0f) {
			CTarget *target = pedestrian->m_pCCharacter.m_pPointer->GetActualTarget().m_pPointer;
			target->SetAsPosition(shotPosition);
			uint16 stateOfMind = pedestrian->m_ui16StateOfMind;
			pedestrian->m_ui16StateOfMind = stateOfMind | 0x800;
			if (stateOfMind != pedestrian->m_ui16StateOfMind) {
				pedestrian->m_rGossipTime = (float)((CGameTime *)_7hamster_g_aSingletons[0x25])->m_nGameFrame * 0.008333334f;
				pedestrian->ActionReaction(eREACT_NONE, 0);
			}
			return;
		}
	}
}

// 0x1501d8 AIPedestrianManager::AnyNeighbours
bool AIPedestrianManager::AnyNeighbours(struct MAv4 &checkPosition, MAreal radius) {
	CCharacterManager *characterManager = (CCharacterManager *)_7hamster_g_aSingletons[0x71];
	for (int role = eCharacterRole_Player; role < 6; role++) {
		// the PS2 code fetches the vector twice: once for end(), once for begin()
		auto &charactersForEnd = characterManager->GetCharacters((ECharacterRoles)role);
		auto *end = &charactersForEnd.m_array[0] + charactersForEnd.m_size;
		auto &characters = characterManager->GetCharacters((ECharacterRoles)role);
		for (auto *it = &characters.m_array[0]; it != end; it++) {
			MAv4 position = it->m_pPointer->GetPosition();
			float *p = AP_F4(position.m_Vector);
			float *c = AP_F4(checkPosition.m_Vector);
			float dx = p[0] - c[0];
			float dy = p[1] - c[1];
			float dz = p[2] - c[2];
			float dw = p[3] - c[3];
			if (dx * dx + dy * dy + dz * dz + dw * dw < radius * radius) {
				return true;
			}
		}
	}
	return false;
}

// 0x1502e8 AIPedestrianManager::GetIdealPingDistance
void AIPedestrianManager::GetIdealPingDistance(bool &RETURNbUsingCameraDistance, MAreal &RETURNrMAXCameraDistanceORPingRadiusSquared) {
	RETURNbUsingCameraDistance = false;
	RETURNrMAXCameraDistanceORPingRadiusSquared = 4356.0f;
	CLifeSystem *lifeSystem = (CLifeSystem *)_7hamster_g_aSingletons[0xa8];
	IPlayer *player = nullptr;
	if (lifeSystem->GetNumberOfPlayers() != 0) {
		player = lifeSystem->GetPlayer(EPlayer1);
	}
	GameCamera *camera = GameCamera::GetInstance();
	float distanceSquared = 0.0f;
	if (camera != nullptr && player != nullptr) {
		MAm4 cameraMatrix = camera->GetCameraMatrix();
		MAv4 playerPosition = player->GetPosition();
		float *p = AP_F4(playerPosition.m_Vector);
		float *c = AP_F4(cameraMatrix.m_Matrix.col[3]);
		float dx = p[0] - c[0];
		float dy = p[1] - c[1];
		float dz = p[2] - c[2];
		float dw = p[3] - c[3];
		distanceSquared = dx * dx + dy * dy + dz * dz + dw * dw + 64.0f;
	}
	if (4356.0f < distanceSquared && m_bDoneDisc != false && distanceSquared < 60000.0f) {
		RETURNbUsingCameraDistance = true;
		RETURNrMAXCameraDistanceORPingRadiusSquared = distanceSquared;
	}
}

// 0x150440 AIPedestrianManager::PingInPedestrians
bool AIPedestrianManager::PingInPedestrians(MAreal rRadiusToUse) {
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
	uint32 numberCreatedNow = characterManager->GetNumberCreated(eCreationReason_Walker);
	if (!(numberCreatedNow < characterManager->GetMaxCharacterType(eCreationReason_Walker))) {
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
}

// 0x1509f8 AIPedestrianManager::pingInPedestrianAttractor
void AIPedestrianManager::pingInPedestrianAttractor(struct MAv4 v4Location) {
	// locals in the PS2 build (incl. inlined callees):
	// bool bUsingLongRangePing;
	// MAreal rActualPingRadiusSquared;
	// uint AIPedestrianManagerNumberOfAttractorPtrs;
	// MAreal x;
	// struct Search search;
	// struct attractor__ArrayInserter_SAttractorParkedPed_ attractorInserter;
	// uint128_t t2;
	// uint128_t t1;
	// MAreal result;
	// struct SAttractorParkedPed **array;
	// struct attractor__AccessorObject_attractor__pred__AlwaysTrue_ accessor;
	// uint index;
	// struct SAttractorParkedPed *pPedAttractor;
	// struct MAv4 v4Position;
	// bool typesToConciderArray[4];
	// uint32 categoryInclude;
	// MAreal outParameterOnRoad;
	// MAreal outDistanceSquared;
	// struct MAv4 outPositionOnRoadMAv4;
	// struct AI__Road__PavementLane__Class *pAIRoadPavementLane;
	// struct CAutoPtr_const_PavementPiece_int_ pPavementSegment;
	// struct CAutoPtr_PedestrianClass_int_ pPedestrian;
	// creator_function_return_type p;
	// struct CAutoPtr_const_ICharacter_int_ pICharacter;
	// struct void_hamster__SHamsterDelete d;
	CCharacterManager *characterManager = (CCharacterManager *)_7hamster_g_aSingletons[0x71];
	auto canCreate = [&]() -> bool {
		uint32 numberCreated = characterManager->GetNumberCreated(eCreationReason_Walker);
		if (!(numberCreated < characterManager->GetMaxCharacterType(eCreationReason_Walker))) {
			return false;
		}
		return hasSparePedestrianSlot();
	};
	if (!canCreate()) {
		return;
	}
	bool bUsingLongRangePing = false;
	MAreal rActualPingRadiusSquared = 0.0f;
	GetIdealPingDistance(bUsingLongRangePing, rActualPingRadiusSquared);
	uint AIPedestrianManagerNumberOfAttractorPtrs = 0;
	float enterResidentAreaRadius = sqrtf(rActualPingRadiusSquared);
	float *location = AP_F4(v4Location.m_Vector);
	if (canCreate()) {
		Search search;
		AP_SET4(search.m_where.m_Vector, location[0], 0.0f, location[2], 1.0f);
		search.m_type = EAttractorType_ParkedPed;
		search.m_radius = enterResidentAreaRadius + 20.0f;
		search.m_search_static_structures = true;
		search.m_search_runtime_structures = false;
		// the PS2 inlines the (empty) destructor: build in raw storage so the PC does not call it
		alignas(attractor__ArrayInserter_SAttractorParkedPed_) unsigned char attractorInserterStorage[sizeof(attractor__ArrayInserter_SAttractorParkedPed_)];
		attractor__ArrayInserter_SAttractorParkedPed_ &attractorInserter = *new (attractorInserterStorage) attractor__ArrayInserter_SAttractorParkedPed_();
		attractorInserter.m_array = AIPedestrianManagerAttractorPtrArray;
		attractorInserter.m_num_elements = 0;
		attractorInserter.m_max_elements = 0x10;
		AIPedestrianManagerAlwaysTrueAccessor accessor(attractorInserter);
		((AttractorManager *)_7hamster_g_aSingletons[0x30])->FindAttractors(search, accessor);
		AIPedestrianManagerNumberOfAttractorPtrs = attractorInserter.m_num_elements;
	}
	for (uint index = 0; index < AIPedestrianManagerNumberOfAttractorPtrs; index++) {
		if (!canCreate()) {
			return;
		}
		SAttractorParkedPed *pPedAttractor = AIPedestrianManagerAttractorPtrArray[index];
		MAv4 v4Position = pPedAttractor->m_base.GetPosition();
		uint attractorType = (uint)pPedAttractor->m_base.m_flags >> 10;
		EAttractorSubType subType = pPedAttractor->m_base.GetSubType();
		MAv4 direction = pPedAttractor->m_direction.GetDirection();
		float *d = AP_F4(direction.m_Vector);
		// facing = -direction
		float facing[4] = {0.0f - d[0], 0.0f - d[1], 0.0f - d[2], (1.0f - d[3]) - 1.0f};
		if (attractorType != 0xf) {
			continue;
		}
		float *p = AP_F4(v4Position.m_Vector);
		float dx = p[0] - location[0];
		float dy = 0.0f - 0.0f;
		float dz = p[2] - location[2];
		float dw = 1.0f - 1.0f;
		if (!(rActualPingRadiusSquared < dx * dx + dy * dy + dz * dz + dw * dw)) {
			continue;
		}
		MovingObjectManagerClass *movingObjectManager = (MovingObjectManagerClass *)_7hamster_g_aSingletons[0x6f];
		bool typesToConciderArray[4];
		memset(typesToConciderArray, 0, 4);
		typesToConciderArray[3] = true;
		MAv4 facingDirection;
		AP_SET4(facingDirection.m_Vector, facing[0], facing[1], facing[2], facing[3]);
		if (movingObjectManager->locationOccupied(v4Position, facingDirection, 0.0f, 0.35f, 3.6f, 1.0f, typesToConciderArray)) {
			continue;
		}
		if (AnyNeighbours(v4Position, 0.35f)) {
			continue;
		}
		uint32 categoryInclude;
		switch (subType) {
		case EAttractorSubType_ParkedPed_Cop: categoryInclude = 0x4; break;
		case EAttractorSubType_ParkedPed_Armed: categoryInclude = 0x8; break;
		case EAttractorSubType_ParkedPed_CarDriver: categoryInclude = 0x10; break;
		case EAttractorSubType_ParkedPed_SportsCarDriver: categoryInclude = 0x20; break;
		case EAttractorSubType_ParkedPed_TruckDriver: categoryInclude = 0x40; break;
		case EAttractorSubType_ParkedPed_BikeRider: categoryInclude = 0x80; break;
		case EAttractorSubType_ParkedPed_Hooker: categoryInclude = 0x100; break;
		case EAttractorSubType_ParkedPed_BarrelFire: categoryInclude = 0x200; break;
		case EAttractorSubType_ParkedPed_FoodVendor: categoryInclude = 0x400; break;
		default: categoryInclude = 0x3; break;
		}
		ECharacterType characterType = characterManager->GetCharacterTypeFromCategory(0, categoryInclude, 0, true, false);
		if ((int)characterType == 0 || (int)characterType == 0x64 || (int)characterType == 0x1d || (int)characterType == 0xa5 || (int)characterType == 4) {
			continue;
		}
		MAreal heading = maATan2(facing[0], facing[2]);
		CCharacter *character = static_cast<CCharacter *>(characterManager->CreatePingedCharacter(v4Position, heading, eCharacterRole_Civilian, eCreationReason_Walker, characterType).m_pPointer);
		if (character == nullptr) {
			continue;
		}
		MAreal outParameterOnRoad;
		MAreal outDistanceSquared;
		MAv4 outPositionOnRoadMAv4;
		// dpl.h types the result as AI::Road::Class (name collision); it is a PavementLane
		AI__Road__PavementLane__Class *pAIRoadPavementLane = reinterpret_cast<AI__Road__PavementLane__Class *>(AI__Game__driver4Ptr()->m_AIAtlas.closestRoadPavementLanePtr(v4Position, outParameterOnRoad, outDistanceSquared, outPositionOnRoadMAv4));
		if (!pAIRoadPavementLane->roadPtr()->matchesTerrain()) {
			AP_F4(outPositionOnRoadMAv4.m_Vector)[1] = p[1];
		}
		PavementPiece *pPavementSegment = nullptr;
		if (1.0f < outDistanceSquared) {
			StraightSection *straight = (StraightSection *)hamster__CreateObject(EFactoryType_StraightSegment);
			hamster__GetFactoryName(EFactoryType_StraightSegment); // inlined hamster::CreateObject<> template
			if (straight != nullptr) {
				straight->initialise(v4Position, outPositionOnRoadMAv4);
				pPavementSegment = straight;
				outParameterOnRoad = 0.0f;
			}
		}
		CAutoPtr_const_PavementPiece_int_ pavementPtr;
		pavementPtr.m_pPointer = pPavementSegment;
		PedestrianClass *pedestrian = createPedestrian(CAutoPtr_CCharacter_int_{character}, pavementPtr, pAIRoadPavementLane, outParameterOnRoad, true, 0.0f, 0).m_pPointer;
		if (pedestrian != nullptr) {
			pedestrian->m_eWalkRate = none;
			residentAreaGetSingleton()->residentAreaAddResidentAreaDependant(static_cast<ResidentAreaDependantAutoPtrClass>(pedestrian), static_cast<ResidentAreaDependantEventAutoPtrClass>(this), enterResidentAreaRadius + 20.0f, enterResidentAreaRadius, true);
			character->Step();
		} else {
			if (pPavementSegment != nullptr) {
				void_hamster__SHamsterDelete d;
				d(pPavementSegment);
			}
			CAutoPtr_const_ICharacter_int_ pICharacter;
			pICharacter.m_pPointer = character;
			((CCharacterManager *)_7hamster_g_aSingletons[0x71])->DeleteObject(pICharacter);
		}
	}
}

// 0x151010 AIPedestrianManager::AdjustPingTime
void AIPedestrianManager::AdjustPingTime(int16 ui16Count, int16 ui16MaxValue) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_CCharacter_int_ playerCCharacterPtr;
	// MAreal result;
  float fVar1;
  void *this_00;
  unsigned int numberOfPlayers;
  IPlayer *pIVar3;
  CAutoPtr_CCharacter_int_ character;
  MAv4 velocity;
  int iVar6;
  int iVar7;
  
  this_00 = _7hamster_g_aSingletons[ESingletonType_LifeSystem];
  iVar6 = (int)(short)ui16Count;
  iVar7 = (int)(short)ui16MaxValue;
  if (iVar6 < 1) {
    numberOfPlayers = ((CLifeSystem *)(_7hamster_g_aSingletons[ESingletonType_LifeSystem]))->GetNumberOfPlayers();
    if ((numberOfPlayers != 0) && (pIVar3 = ((CLifeSystem *)(this_00))->GetPlayer(EPlayer1), pIVar3 != nullptr)) {
      character = (pIVar3)->GetCharacter();
      velocity = ((character.m_pPointer))->GetVelocity();
      fVar1 = AP_F4(velocity.m_Vector)[0] * AP_F4(velocity.m_Vector)[0] + AP_F4(velocity.m_Vector)[1] * AP_F4(velocity.m_Vector)[1] +
              AP_F4(velocity.m_Vector)[2] * AP_F4(velocity.m_Vector)[2] + AP_F4(velocity.m_Vector)[3] * AP_F4(velocity.m_Vector)[3];
      if (fVar1 <= 300.0f) {
        if (150.0f < fVar1) {
          iVar6 = (int)(iVar6 + (uint)(ui16Count >> 0xf)) >> 1;
        }
        if (iVar7 < 0) {
          if (iVar7 < this->m_pingInCounter) {
            this->m_pingInCounter = iVar7;
          }
          iVar7 = this->m_pingInCounter;
        }
        else {
          iVar7 = this->m_pingInCounter;
        }
        if (-0x5dc < iVar7) {
          this->m_pingInCounter = iVar7 + iVar6;
        }
      }
    }
  }
  else {
    iVar6 = this->m_pingInCounter + iVar6;
    if (iVar6 < 1) {
      this->m_pingInCounter = iVar6;
    }
  }
  return;
}

// 0x151160 AIPedestrianManager::CheckStateChange
bool AIPedestrianManager::CheckStateChange(struct CAutoPtr_CCharacter_int_ pCCharacter, uint index) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_PedestrianClass_int_ pPedestrian;
  bool bVar1;
  EEnterExitVehicleReason enterExitReason;
  CAutoPtr_IVehicle_int_ vehicle;
  CAutoPtr_PedestrianClass_int_ CVar4;
  
  if (pCCharacter.m_pPointer != nullptr) {
    enterExitReason = ((pCCharacter.m_pPointer))->GetEnterExitReason();
    switch(enterExitReason) {
    case eChangeVehicle_ForcedExit:
      bVar1 = this->hasSparePedestrianSlot();
      if (!bVar1) {
        this->deleteLeastSignificantPedestrian();
      }
      CVar4 = this->PromoteCharacterToPedestrian(pCCharacter);
      if (CVar4.m_pPointer != nullptr) {
        (CVar4.m_pPointer)->m_ui16StateOfMind = 0x200;
        ((PedestrianClass *)(CVar4.m_pPointer))->ActionReaction(eREACT_NONE, 0);
        (CVar4.m_pPointer)->m_ui16StateOfMind = 0x800;
        return true;
      }
      break;
    case eChangeVehicle_Teleport:
      vehicle = ((pCCharacter.m_pPointer))->GetVehicle();
      if (vehicle.m_pPointer != nullptr) {
        return false;
      }
    case eChangeVehicle_Undef:
    case eChangeVehicle_OnOwnAccord:
    case eChangeVehicle_Crashed:
    case eChangeVehicle_Bail:
    case eChangeVehicle_DieOffBike:
      bVar1 = this->hasSparePedestrianSlot();
      if (!bVar1) {
        this->deleteLeastSignificantPedestrian();
      }
      CVar4 = this->PromoteCharacterToPedestrian(pCCharacter);
      return CVar4.m_pPointer != nullptr;
    }
  }
  return false;
}

// 0x151270 AIPedestrianManager::updateTargeted
void AIPedestrianManager::updateTargeted(struct CAutoPtr_IPlayer_int_ piPlayer) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_CCharacter_int_ playerCCharacterPtr;
	// struct CAutoPtr_CTarget_int_ playerCTarget;
	// struct CAutoPtr_PedestrianClass_int_ pPedestrian;
  PedestrianClass *pPVar1;
  CAutoPtr_CCharacter_int_ pCCharacter;
  CAutoPtr_CTarget_int_ playerCTarget;
  CAutoPtr_PedestrianClass_int_ pPedestrian;
  
  pCCharacter = ((piPlayer.m_pPointer))->GetCharacter();
  playerCTarget = ((pCCharacter.m_pPointer))->GetActualTarget();
  if ((playerCTarget.m_pPointer)->m_eType == ETarget_Pedestrian) {
    pPedestrian = ((CTarget *)(playerCTarget.m_pPointer))->CTarget::GetPedestrianPtr();
    pPVar1 = (this->pPreviousTargetedPedestrian).m_pPointer;
    if (pPVar1 != pPedestrian.m_pPointer) {
      if (pPVar1 == (PedestrianClass *)0x0) {
        (this->pPreviousTargetedPedestrian).m_pPointer = pPedestrian.m_pPointer;
      }
      else {
        ((PedestrianClass *)(pPVar1))->PedestrianClass::NotifyTargeted(CAutoPtr_const_CCharacter_int_{(decltype(CAutoPtr_const_CCharacter_int_::m_pPointer))(0x0)});
        (this->pPreviousTargetedPedestrian).m_pPointer = pPedestrian.m_pPointer;
      }
    }
    if (pPedestrian.m_pPointer != (PedestrianClass *)0x0) {
      ((PedestrianClass *)(pPedestrian.m_pPointer))->PedestrianClass::NotifyTargeted(CAutoPtr_const_CCharacter_int_{(decltype(CAutoPtr_const_CCharacter_int_::m_pPointer))(pCCharacter.m_pPointer)});
      this->AdjustPingTime(0xff38, 0);
    }
  }
  else {
    pPVar1 = (this->pPreviousTargetedPedestrian).m_pPointer;
    if (pPVar1 != (PedestrianClass *)0x0) {
      ((PedestrianClass *)(pPVar1))->PedestrianClass::NotifyTargeted(CAutoPtr_const_CCharacter_int_{(decltype(CAutoPtr_const_CCharacter_int_::m_pPointer))(0x0)});
      (this->pPreviousTargetedPedestrian).m_pPointer = (PedestrianClass *)0x0;
    }
  }
  return;
}

// 0x151348 AIPedestrianManager::updateVehicleScare
void AIPedestrianManager::updateVehicleScare(struct CAutoPtr_IPlayer_int_ piPlayer) {
	CAutoPtr_CCharacter_int_ character = piPlayer.m_pPointer->GetCharacter();
	CAutoPtr_IVehicle_int_ vehicle = character.m_pPointer->GetVehicle();
	if (vehicle.m_pPointer == nullptr) {
		return;
	}
	for (size_t index = 0; index < m_tPedestrian.m_size; index++) {
		PedestrianClass *pedestrian = m_tPedestrian.m_array[index].m_pPointer;
		if (pedestrian != nullptr) {
			CAutoPtr_const_IVehicle_int_ scaryVehicle;
			scaryVehicle.m_pPointer = vehicle.m_pPointer;
			pedestrian->DealWithScaryVehicle(scaryVehicle);
		}
	}
}

// 0x1513f0 AIPedestrianManager::updatePedestrianLOD
void AIPedestrianManager::updatePedestrianLOD(struct CAutoPtr_IPlayer_int_ piPlayer) {
	// locals in the PS2 build (incl. inlined callees):
	// uint8 ui8NumberReturned;
	// bool bDualLODCentre;
	// struct MAv4 LODcentreCamera;
	// struct GameCamera *pCameraInstance;
	// struct MAv4 LODcentrePlayer;
	// struct CAutoPtr_CCharacter_int_ playerCCharacterPtr;
	// uint128_t t1;
	// uint128_t t2;
	// struct MAm4 m4CameraMatrix;
	// MAreal result;
	// struct CAutoPtr_PedestrianClass_int_ *itPedCurrent;
	// struct MAv4 LODcentre;
	// size_t index;
	// MAreal dummy;
	// uint indexOld;
	GameCamera *pCameraInstance = GameCamera::GetInstance();
	bool bDualLODCentre = false;
	MAv4 LODcentreCamera;
	AP_SET4(LODcentreCamera.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	if (pCameraInstance != nullptr) {
		MAm4 m4CameraMatrix = pCameraInstance->GetCameraMatrix();
		memcpy(&LODcentreCamera, &m4CameraMatrix.m_Matrix.col[3], sizeof(MAv4));
	}
	MAv4 LODcentrePlayer;
	AP_SET4(LODcentrePlayer.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	CCharacter *playerCharacter = piPlayer.m_pPointer->GetCharacter().m_pPointer;
	if (playerCharacter != nullptr) {
		LODcentrePlayer = playerCharacter->GetPosition();
	}
	float *cam = AP_F4(LODcentreCamera.m_Vector);
	float *ply = AP_F4(LODcentrePlayer.m_Vector);
	if (pCameraInstance != nullptr) {
		if (playerCharacter != nullptr) {
			float dx = ply[0] - cam[0];
			float dy = ply[1] - cam[1];
			float dz = ply[2] - cam[2];
			float dw = ply[3] - cam[3];
			if (300.0f < dx * dx + dy * dy + dz * dz + dw * dw) {
				bDualLODCentre = true;
			}
		}
	} else if (playerCharacter == nullptr) {
		return;
	}
	for (size_t index = 0; index < m_tPedestrian.m_size; index++) {
		PedestrianClass *pedestrian = m_tPedestrian.m_array[index].m_pPointer;
		if (pedestrian == nullptr) {
			continue;
		}
		CAutoPtr_const_GenericPavementWrapper_int_ path = pedestrian->m_CPedestrianRoute.getCurrentGenericPath();
		PedestrianWalkLOD lod = WalkLOD_High;
		if (path.m_pPointer->eRoadSegmentType != WrappedType_Segment
		    && (pedestrian->m_ui16StateOfMind & 0x800) == 0
		    && (pedestrian->m_ui16StateOfMind & 0x400) == 0
		    && pedestrian->m_eWalkRate != dash
		    && pedestrian->m_eWalkRate != run) {
			lod = WalkLOD_Low;
		}
		pedestrian->m_eWalkLOD = lod;
	}
	MAv4 LODcentre;
	if (bDualLODCentre) {
		float *c = AP_F4(LODcentre.m_Vector);
		for (int i = 0; i < 4; i++) {
			c[i] = (cam[i] + ply[i]) * 0.5f;
		}
	} else if (playerCharacter != nullptr) {
		LODcentre = LODcentrePlayer;
	} else {
		LODcentre = LODcentreCamera;
	}
	uint ui8NumberReturned = GetXNearestPedestrians(LODcentre, m_pPedestrianPtrArraySizeMAX_PEDESTRIANS, 0x10, 900.0f);
	for (uint index = 0; index < ui8NumberReturned; index++) {
		m_pPedestrianPtrArraySizeMAX_PEDESTRIANS[index].m_pPointer->m_eWalkLOD = WalkLOD_High;
	}
	if (!bDualLODCentre) {
		ui8NumberReturned = GetXNearestPedestrians(playerCharacter != nullptr ? LODcentrePlayer : LODcentreCamera, m_pPedestrianPtrArraySizeMAX_PEDESTRIANS, 8, 300.0f);
		for (uint index = 0; index < ui8NumberReturned; index++) {
			m_pPedestrianPtrArraySizeMAX_PEDESTRIANS[index].m_pPointer->m_eWalkLOD = WalkLOD_Full;
		}
	} else {
		ui8NumberReturned = GetXNearestPedestrians(LODcentreCamera, m_pPedestrianPtrArraySizeMAX_PEDESTRIANS, 4, 300.0f);
		for (uint index = 0; index < ui8NumberReturned; index++) {
			m_pPedestrianPtrArraySizeMAX_PEDESTRIANS[index].m_pPointer->m_eWalkLOD = WalkLOD_Full;
		}
		ui8NumberReturned = GetXNearestPedestrians(LODcentrePlayer, m_pPedestrianPtrArraySizeMAX_PEDESTRIANS, 4, 300.0f);
		for (uint index = 0; index < ui8NumberReturned; index++) {
			m_pPedestrianPtrArraySizeMAX_PEDESTRIANS[index].m_pPointer->m_eWalkLOD = WalkLOD_Full;
		}
	}
}

// 0x151730 AIPedestrianManager::ShareStateOfMind
void AIPedestrianManager::ShareStateOfMind() {
	for (size_t index = 0; index < m_tPedestrian.m_size; index++) {
		PedestrianClass *pedestrian = m_tPedestrian.m_array[index].m_pPointer;
		if (pedestrian == nullptr) {
			continue;
		}
		// only pedestrians that have something to gossip about share it
		if ((pedestrian->m_ui16StateOfMind & 0x800) == 0 && (pedestrian->m_ui16StateOfMind & 0x400) == 0) {
			continue;
		}
		CAutoPtr_CTarget_int_ gossipTarget = pedestrian->m_pCCharacter.m_pPointer->GetActualTarget();
		float elapsed = (float)((CGameTime *)_7hamster_g_aSingletons[0x25])->m_nGameFrame * 0.008333334f - pedestrian->m_rGossipTime;
		if (20.0f < elapsed) {
			gossipTarget.m_pPointer->Invalidate();
			continue;
		}
		MAv4 position = pedestrian->m_pCCharacter.m_pPointer->GetPosition();
		uint8 neighbourCount = GetXNearestPedestrians(position, m_pPedestrianPtrArraySizeMAX_PEDESTRIANS, ' ', 4.0f);
		for (uint neighbour = 0; neighbour < (uint)(int)(char)neighbourCount; neighbour++) {
			PedestrianClass *listener = m_pPedestrianPtrArraySizeMAX_PEDESTRIANS[neighbour].m_pPointer;
			if ((listener->m_ui16StateOfMind & 0x800) != 0) {
				continue;
			}
			CAutoPtr_CTarget_int_ listenerTarget = listener->m_pCCharacter.m_pPointer->GetActualTarget();
			if (!gossipTarget.m_pPointer->IsValid()) {
				continue;
			}
			if (elapsed < 5.0f) {
				listenerTarget.m_pPointer->AssignTarget(gossipTarget);
			} else if (elapsed < 10.0f) {
				listenerTarget.m_pPointer->SetAsPosition(gossipTarget.m_pPointer->GetPosition());
			} else {
				listenerTarget.m_pPointer->Invalidate();
			}
			listener->m_ui16StateOfMind = listener->m_ui16StateOfMind | 0x800;
			listener->ActionReaction(eREACT_NONE, 0);
			AdjustPingTime((int16)0xff38, 0);
		}
	}
}

// 0x1519b0 AIPedestrianManager::step
void AIPedestrianManager::step() {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_IPlayer_int_ m_piPlayer;
	// struct CAutoPtr_PedestrianClass_int_ *itPedCurrent;
	// struct CAutoPtr_PedestrianClass_int_ *itNewLast;
	// uint index;
	// bool bInvalidateStep;
	// ECharacterType eClosestTypeRef;
	// uint32 uiClosestSubstanceRef;
	// uint32 ui32Distance;
	// struct CAutoPtr_IVehicle_int_ pVehicle;
	// MAreal rScore;
	// size_t index;
	// bool bCheapStep;
	// struct CAutoPtr_CTarget_int_ pTarget;
	// ECollisionType AICharacterStepCollisionType;
	// EPhysicsObjectTypes AICharacterStepCollisionPhysicsObjectTypes;
	// bool collidedWithObject;
	// struct PHCharacterWorldCollisionResult characterWorldCollisionResult;
	// struct AI__Road__Class *collidedColliderPtr;
	// struct MAv2 colliderCollisionNormalDirectionUnit2d;
	// struct MAv4 v4CollisionAdjustedPositionChangeDirectionUnit;
	// struct MAm4 m4CameraMatrix;
	// uint32 ui32Return;
	// MAreal result;
	// float result;
	// int128_t vec1;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal dummy;
	// struct MAv4 v4CurrentPosition;
	// MAreal rGroundOffsetFromPosition;
	// struct MAv2 result;
	// MAreal s;
	// struct MAm4 m4Matrix;
	// struct MAv3 v3Normal;
	// struct MAv3 dummy;
	// size_t size;
	// struct CAutoPtr_PedestrianClass_int_ *begin;
	// ptrdiff_t num_remove;
	if (!m_bPopulateStreets) {
		PingInPedestrians(0.0f);
	}
	CLifeSystem *lifeSystem = (CLifeSystem *)_7hamster_g_aSingletons[0xa8];
	if (lifeSystem->m_characterManagerStepCounter != 0) {
		return;
	}
	uint32 timer = (uint32)m_ui8InternalStepdownTimer + 1;
	bool bPopulateStreets = m_bPopulateStreets;
	m_bStepCountFrequencyBy8 = (timer & 7) == 7;
	m_bStepCountFrequencyBy4 = (timer & 3) == 3;
	m_ui8InternalStepdownTimer = (uint8)timer;
	m_bStepCountFrequencyBy2 = (timer & 1) != 0;
	if (bPopulateStreets && (timer & 1) != 0) {
		bool bMaximised = ((AIManagerClass *)_7hamster_g_aSingletons[0x29])->MaximisePedestrianPopulation();
		m_bPopulateStreets = !bMaximised;
	}
	CCharacterCategoryManager *categoryManager;
	// the out-parameters live in one stack slot each for the whole loop: a value left by an
	// earlier iteration is what an iteration whose callee leaves them untouched sees
	ECharacterType eClosestTypeRef = (ECharacterType)0;
	uint32 uiClosestSubstanceRef = 0;
	// characters held at a low LOD: swap their skin in or out, step them
	for (uint index = 0; index < 0x20; index++) {
		CCharacter *character = m_pCCharacterLODPedestrians[index].m_pPointer;
		if (character == nullptr) {
			continue;
		}
		if (character->IsFullyDecomposed()) {
			continue;
		}
		if (character->GetSkinState() != ESkinState_Loaded) {
			categoryManager = (CCharacterCategoryManager *)_7hamster_g_aSingletons[0x72];
			ECharacterType eCharacterType = character->GetCharacterType();
			uint32 ui32Distance = categoryManager->GetClosestLoadedCharacter(eCharacterType, (uint32)character->m_data.m_materialSubstance, eClosestTypeRef, uiClosestSubstanceRef);
			if (ui32Distance == 0xffff) {
				eClosestTypeRef = ((CCharacterCategoryManager *)_7hamster_g_aSingletons[0x72])->DefaultPed();
				uiClosestSubstanceRef = GetRandomUInt32() % 0x3cu;
			}
			bool bSwapNow = false;
			CAutoPtr_IVehicle_int_ pVehicle = character->GetVehicle();
			if (pVehicle.m_pPointer == nullptr) {
				bSwapNow = true;
			} else {
				// the returned IVehicleSpecification is the CVehicleSpecification object (same pointer on the PS2)
				CAutoPtr_const_IVehicleSpecification_int_ spec = pVehicle.m_pPointer->GetSpecification();
				if (reinterpret_cast<CVehicleSpecification *>(spec.m_pPointer)->GetHandlingType() != EFactoryType_Bike_Handling) {
					bSwapNow = true;
				} else if (character->GetSkinState() == ESkinState_Unloaded) {
					bSwapNow = true;
				}
			}
			if (bSwapNow) {
				character->SwapSkin(eClosestTypeRef, (int)uiClosestSubstanceRef);
			} else {
				CAutoPtr_CCharacter_int_ pCharacter;
				pCharacter.m_pPointer = character;
				MAreal rScore = PedestrianSignificanceScore(pCharacter, false);
				if ((float)ui32Distance * rScore < 970.0f) {
					character->SwapSkin(eClosestTypeRef, (int)uiClosestSubstanceRef);
				} else if (ui32Distance != 0xffff && rScore < 10.0f) {
					character->SwapSkin(eClosestTypeRef, (int)uiClosestSubstanceRef);
				}
			}
		}
		bool bInvalidateStep = false;
		if (m_bStepCountFrequencyBy8) {
			CAutoPtr_CCharacter_int_ pCharacter;
			pCharacter.m_pPointer = character;
			if (CheckStateChange(pCharacter, index)) {
				bInvalidateStep = true;
			}
		}
		if (!bInvalidateStep) {
			character->Step();
		}
	}
	CAutoPtr_IPlayer_int_ m_piPlayer;
	m_piPlayer.m_pPointer = nullptr;
	lifeSystem = (CLifeSystem *)_7hamster_g_aSingletons[0xa8];  // PS2 re-reads the singleton here (asm 0x151cc4)
	if (lifeSystem->GetNumberOfPlayers() != 0) {
		m_piPlayer.m_pPointer = lifeSystem->GetPlayer((EPlayer)0);
		if (m_piPlayer.m_pPointer != nullptr) {
			if (m_bStepCountFrequencyBy8) {
				updatePavementBlockages(m_piPlayer);
			}
			if (m_bStepCountFrequencyBy4) {
				updateTargeted(m_piPlayer);
			}
			if (m_bStepCountFrequencyBy2) {
				updateVehicleScare(m_piPlayer);
			}
			if (m_bStepCountFrequencyBy8) {
				updatePedestrianLOD(m_piPlayer);
				if (m_bStepCountFrequencyBy8) {
					ShareStateOfMind();
				}
			}
		} else if (m_bStepCountFrequencyBy8) {
			ShareStateOfMind();
		}
	} else if (m_bStepCountFrequencyBy8) {
		ShareStateOfMind();
	}
	// PS2 iterator maths is 32-bit: end = begin + size * 4 bytes
	CAutoPtr_PedestrianClass_int_ *begin = &m_tPedestrian.m_array[0];
	ECharacterType eClosestSkinTypeRef = (ECharacterType)0;
	uint32 uiClosestSkinSubstanceRef = 0;
	size_t count = (size_t)((uint32)m_tPedestrian.m_size & 0x3fffffffu);
	for (CAutoPtr_PedestrianClass_int_ *itPedCurrent = begin; itPedCurrent != begin + count; itPedCurrent++) {
		auto P = [itPedCurrent]() { return itPedCurrent->m_pPointer; };
		PedestrianClass *pedestrian = P();
		if (pedestrian == nullptr) {
			continue;
		}
		CCharacter *character = pedestrian->m_pCCharacter.m_pPointer;
		CAutoPtr_CCharacter_int_ pCharacter;
		pCharacter.m_pPointer = character;
		if (pedestrian->m_eWalkRate != 0) {
			pedestrian->m_rHeading = character->GetHeading();
		}
		MAreal rHealth = character->GetHealth();
		P()->m_bIsDead = rHealth == 0.0f;
		if (P()->m_pCCharacter.m_pPointer->GetSkinState() != ESkinState_Loaded) {
			// out of the camera's view (behind it): try to delete it
			GameCamera *pCameraInstance = GameCamera::GetInstance();
			MAm4 m4CameraMatrix = pCameraInstance->GetCameraMatrix();
			float *camPos = AP_F4(m4CameraMatrix.m_Matrix.col[3]);
			float *camAt = AP_F4(m4CameraMatrix.m_Matrix.col[2]);
			float facing[4];
			facing[0] = 0.0f - camAt[0];
			facing[1] = 0.0f - camAt[1];
			facing[2] = 0.0f - camAt[2];
			facing[3] = (1.0f - camAt[3]) - 1.0f;
			float camPosCopy[4];
			memcpy(camPosCopy, camPos, sizeof(camPosCopy));
			MAv4 v4Position = P()->m_pCCharacter.m_pPointer->GetPosition();
			float *pos = AP_F4(v4Position.m_Vector);
			float d1 = pos[0] * facing[0] + pos[1] * facing[1] + pos[2] * facing[2] + pos[3] * facing[3];
			float d2 = camPosCopy[0] * facing[0] + camPosCopy[1] * facing[1] + camPosCopy[2] * facing[2] + camPosCopy[3] * facing[3];
			if (d1 - d2 < 0.0f) {
				if (requestDeletion(*itPedCurrent)) {
					continue;
				}
			}
			CCharacter *skinCharacter = P()->m_pCCharacter.m_pPointer;
			categoryManager = (CCharacterCategoryManager *)_7hamster_g_aSingletons[0x72];
			ECharacterType eCharacterType = skinCharacter->GetCharacterType();
			uint32 ui32Distance = categoryManager->GetClosestLoadedCharacter(eCharacterType, (uint32)skinCharacter->m_data.m_materialSubstance, eClosestSkinTypeRef, uiClosestSkinSubstanceRef);
			if (ui32Distance == 0xffff) {
				eClosestSkinTypeRef = ((CCharacterCategoryManager *)_7hamster_g_aSingletons[0x72])->DefaultPed();
				uiClosestSkinSubstanceRef = GetRandomUInt32() % 0x3cu;
			}
			MAreal rScore = PedestrianSignificanceScore(pCharacter, false);
			bool bSwap = false;
			if (P()->m_pCCharacter.m_pPointer->GetSkinState() == ESkinState_Unloaded) {
				bSwap = true;
			} else if ((float)ui32Distance * rScore < 970.0f) {
				bSwap = true;
			} else if (ui32Distance != 0xffff && rScore < 10.0f) {
				bSwap = true;
			}
			if (bSwap) {
				character->SwapSkin(eClosestSkinTypeRef, (int)uiClosestSkinSubstanceRef);
			} else {
				character->SetHealth(0.5f);
			}
		}
		if (P()->m_bIsDead) {
			P()->m_eWalkRate = (Enum__8_28228)0;
			CAutoPtr_const_IMovingObject_int_ movingObject;
			movingObject.m_pPointer = static_cast<IMovingObject *>(P()->m_pCCharacter.m_pPointer);
			((CCharacterSoundManager *)_7hamster_g_aSingletons[0x60])->StopCharacterSound(movingObject);
			P()->m_pCCharacter.m_pPointer->Step();
			if (P()->m_pCCharacter.m_pPointer->IsFullyDecomposed()) {
				requestDeletion(*itPedCurrent);
			}
			continue;
		}
		if (m_bStepCountFrequencyBy4) {
			P()->ReviewStatus();
		}
		if (m_piPlayer.m_pPointer != nullptr && m_bStepCountFrequencyBy4) {
			CheckCharacterSeeWeapon(m_piPlayer, *itPedCurrent);
		}
		if (m_bStepCountFrequencyBy2) {
			CheckCharacterHeardWeapon(*itPedCurrent);
		}
		P()->step();
		if (!P()->m_pCCharacter.m_pPointer->CheckLookAtStillValid()) {
			P()->m_pCCharacter.m_pPointer->InvalidateLookAt(false);
		}
		ePedestrianAction eAction = P()->m_eCurrentAction;
		if (eAction != (ePedestrianAction)1 && eAction != (ePedestrianAction)5) {
			if (!(0x1d8697fu < GetRandomUInt32())) {
				PedestrianClass *offsetPedestrian = P();
				offsetPedestrian->m_rTrackOffset = GetRandomMAreal() * 1.5f - 0.75f;
			}
		}
		if (P()->m_eWalkLOD == WalkLOD_Full) {
			DoStaticCollision(*itPedCurrent);
		}
		bool bCheapStep = false;
		PedestrianWalkLOD eWalkLOD = P()->m_eWalkLOD;
		if ((eWalkLOD == WalkLOD_Low && m_bStepCountFrequencyBy8)
		    || (eWalkLOD == WalkLOD_High && m_bStepCountFrequencyBy4)
		    || (eWalkLOD == WalkLOD_Full && m_bStepCountFrequencyBy2)) {
			WalkSection(*itPedCurrent);
			AP_F4(m_InitialPosition.m_Vector)[1] = AP_F4(m_InitialPosition.m_Vector)[1] + P()->m_rHeightChange;
		} else {
			// cheap step: walk straight on along the current heading
			MAreal rWalkSpeed = P()->GetWalkSpeed();
			m_HeadingChangePerGameStep = P()->m_rHeadingChange;
			float rHeightChange = P()->m_rHeightChange;
			float rHeading = P()->m_pCCharacter.m_pPointer->GetHeading();
			float h = rHeading + m_HeadingChangePerGameStep;
			m_InitialHeading = h;
			float s = vu0_sin(h);
			float c = vu0_cos(h);
			bCheapStep = true;
			float *dir = AP_F4(m_PositionChangeDirectionUnit.m_Vector);
			AP_SET4(m_PositionChangeDirectionUnit.m_Vector, s, 0.0f, c, 0.0f);
			MAv4 v4CurrentPosition = P()->m_pCCharacter.m_pPointer->GetPosition();
			float *cur = AP_F4(v4CurrentPosition.m_Vector);
			float dirCopy[4];
			memcpy(dirCopy, dir, sizeof(dirCopy));
			dir[1] = rHeightChange;
			float *init = AP_F4(m_InitialPosition.m_Vector);
			for (int i = 0; i < 4; i++) {
				init[i] = cur[i] + (dirCopy[i] * rWalkSpeed) * BITCAST(float, 0x3d088888u);
			}
			float rClimb = rHeightChange * BITCAST(float, 0x3d088888u);
			float lenSq = (dir[0] * dir[0] + dir[1] * dir[1]) + dir[2] * dir[2];
			float q = 1.0f / sqrtf(lenSq);
			for (int i = 0; i < 4; i++) {
				dir[i] = dir[i] * q;
			}
			float rGround = init[1] + rClimb;
			m_rGroundHeight = rGround;
			init[1] = rGround;
			m_bPathMatchesTerrain = P()->m_bPreviousMatchesTerrain;
		}
		AP_SET4(m_v4Target.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
		CAutoPtr_CTarget_int_ pTarget = P()->m_pCCharacter.m_pPointer->GetActualTarget();
		if (pTarget.m_pPointer != nullptr && pTarget.m_pPointer->IsValid()) {
			m_v4Target = pTarget.m_pPointer->GetPosition();
			if (pTarget.m_pPointer->m_eType != ETarget_Character) {
				pTarget.m_pPointer = nullptr;
			}
		}
		if (!m_bPathMatchesTerrain && P()->m_bPreviousMatchesTerrain) {
			MAv4 v4CurrentPosition = P()->m_pCCharacter.m_pPointer->GetPosition();
			MAreal rGround = GroundHeightCheck(v4CurrentPosition);
			float rGroundOffsetFromPosition = rGround - AP_F4(v4CurrentPosition.m_Vector)[1];
			if (0.3f < rGroundOffsetFromPosition) {
				m_bPathMatchesTerrain = true;
			} else {
				AP_F4(m_InitialPosition.m_Vector)[1] = AP_F4(m_InitialPosition.m_Vector)[1] + rGroundOffsetFromPosition * BITCAST(float, 0x3d088889u);
			}
		}
		P()->m_bPreviousMatchesTerrain = m_bPathMatchesTerrain;
		ECollisionType AICharacterStepCollisionType;
		EPhysicsObjectTypes AICharacterStepCollisionPhysicsObjectTypes;
		eWalkLOD = P()->m_eWalkLOD;
		if (eWalkLOD == WalkLOD_Full || P()->m_bIsDead) {
			AICharacterStepCollisionType = m_bPathMatchesTerrain ? ccmOBJECT_COLLISION_ONLY : ccmOBJECT_AND_LINE_COLLISION;
			AICharacterStepCollisionPhysicsObjectTypes = ePHOTStaticsAndDynamics;
		} else if (eWalkLOD == WalkLOD_High) {
			AICharacterStepCollisionType = m_bPathMatchesTerrain ? ccmOBJECT_COLLISION_ONLY : ccmOBJECT_AND_LINE_COLLISION;
			AICharacterStepCollisionPhysicsObjectTypes = ePHOTStatics;
		} else {
			AICharacterStepCollisionType = m_bPathMatchesTerrain ? ccmNO_COLLISION : ccmLINE_CHECK_ONLY;
			AICharacterStepCollisionPhysicsObjectTypes = ePHOTNone;
		}
		PedestrianClass *stepPedestrian = P();
		bool bNotAggressive = stepPedestrian->m_ePersonality != (ePedestrianPersonality)2;
		bool bScared = bNotAggressive && stepPedestrian->m_eWalkRate == (Enum__8_28228)4;
		bool collidedWithObject = false;
		PHCharacterWorldCollisionResult characterWorldCollisionResult;
		memset(&characterWorldCollisionResult, 0, sizeof(characterWorldCollisionResult));
		AI__Collider__Class *collidedColliderPtr = nullptr;
		MAv2 colliderCollisionNormalDirectionUnit2d;
		colliderCollisionNormalDirectionUnit2d.m_Vector.v[0] = 0.0f;
		colliderCollisionNormalDirectionUnit2d.m_Vector.v[1] = 1.0f;
		MAv4 v4CollisionAdjustedPositionChangeDirectionUnit = m_PositionChangeDirectionUnit;
		if (stepPedestrian->m_ui8CollisionCounter != 0) {
			stepPedestrian->m_ui8CollisionCounter = (uint8)(stepPedestrian->m_ui8CollisionCounter - 1);
			if (!(P()->m_ui8CollisionCounter < 0x19)) {
				if (AICharacterStepCollisionPhysicsObjectTypes == ePHOTStaticsAndDynamics) {
					AICharacterStepCollisionPhysicsObjectTypes = ePHOTStatics;
				}
				P()->ActionReaction(eREACT_NONE, 2);
			}
			// slide along the last collision: average the normal with its perpendicular facing the walk direction
			float normal[4];
			memcpy(normal, &P()->m_v4PreviousCollisionNormal, sizeof(normal));
			float *dir = AP_F4(m_PositionChangeDirectionUnit.m_Vector);
			float perp[4] = { -normal[2], normal[1], normal[0], 0.0f };
			float d = perp[0] * dir[0] + perp[1] * dir[1] + perp[2] * dir[2] + perp[3] * dir[3];
			float side[4];
			if (0.0f < d) {
				memcpy(side, perp, sizeof(side));
			} else {
				side[0] = normal[2];
				side[1] = normal[1];
				side[2] = -normal[0];
				side[3] = 0.0f;
			}
			float *adj = AP_F4(v4CollisionAdjustedPositionChangeDirectionUnit.m_Vector);
			for (int i = 0; i < 4; i++) {
				adj[i] = (side[i] + normal[i]) * 0.5f;
			}
			P()->m_bPreviousCollision = false;
		}
		bool bSetMatrixDirectly = false;
		if (P()->m_eWalkLOD != WalkLOD_Full) {
			if (!P()->m_pCCharacter.m_pPointer->NeedToStepCharacter()) {
				bSetMatrixDirectly = P()->m_pCCharacter.m_pPointer->m_data.m_lod == LT_1;
			}
		}
		if (bSetMatrixDirectly) {
			MAm4 m4Matrix;
			m4Matrix.setYRotation(m_InitialHeading);
			memcpy(&m4Matrix.m_Matrix.col[3], &m_InitialPosition, sizeof(MAv4));
			if (!bCheapStep && !m_bPathMatchesTerrain) {
				MAreal rGround = GroundHeightCheck(m_InitialPosition);
				float rDiff = rGround - AP_F4(m_InitialPosition.m_Vector)[1];
				if (rDiff <= 0.3f) {
					AP_F4(m4Matrix.m_Matrix.col[3])[1] = AP_F4(m4Matrix.m_Matrix.col[3])[1] + rDiff;
				}
			}
			character->SetMatrixAndPrevious(m4Matrix);
		} else {
			PedestrianClass *walker = P();
			CAutoPtr_IVehicle_int_ noVehicle;
			noVehicle.m_pPointer = nullptr;
			AI__Character__stepWithSpeed(*character, m_InitialPosition, v4CollisionAdjustedPositionChangeDirectionUnit,
				walker->m_eWalkRate, m_InitialHeading, m_HeadingChangePerGameStep, walker->m_bActionCrouch,
				bNotAggressive, bScared, false, walker->shootIfWeaponDrawn, nullptr, false, walker->weaponDrawn,
				false, 0.0f, noVehicle, false, (EVehicleDoor)0, pTarget, m_v4Target, false, walker->m_Weapon,
				false, AICharacterStepCollisionType, AICharacterStepCollisionPhysicsObjectTypes, m_rGroundHeight,
				collidedWithObject, nullptr, characterWorldCollisionResult, 0, nullptr, collidedColliderPtr,
				colliderCollisionNormalDirectionUnit2d);
		}
		PedestrianClass *collided = P();
		if (collided->m_eWalkLOD == WalkLOD_Full) {
			bool bHit = false;
			if (collidedWithObject && characterWorldCollisionResult.m_iValidResults != 0) {
				// &m_wcResult->normal != null (the PS2 tests the member address)
				bHit = (uintptr_t)characterWorldCollisionResult.m_wcResult + offsetof(PHWorlCollisionResult, normal) != 0;
			}
			if (bHit) {
				if (collided->m_ui8CollisionCounter < 0xfc) {
					collided->m_ui8CollisionCounter = (uint8)(collided->m_ui8CollisionCounter + 3);
				} else {
					collided->m_ui8CollisionCounter = 0xff;
				}
				float v3Normal[4];
				memcpy(v3Normal, &characterWorldCollisionResult.m_wcResult->normal, sizeof(v3Normal));
				v3Normal[1] = 0.0f;
				float len = sqrtf((v3Normal[0] * v3Normal[0] + v3Normal[1] * v3Normal[1]) + v3Normal[2] * v3Normal[2]);
				if (0.0f < len) {
					PedestrianClass *normalPedestrian = P();
					float stored[4] = { v3Normal[0], v3Normal[1], v3Normal[2], 0.0f };
					memcpy(&normalPedestrian->m_v4PreviousCollisionNormal, stored, sizeof(stored));
					P()->m_bPreviousCollision = true;
				}
			}
		}
	}
	if (m_bStepCountFrequencyBy8) {
		m_tShotRegister.m_size = 0;
	}
	// remove(begin(), end(), null) (the out-of-line fuz template 0x397248, not in dpl.h), then erase(newEnd, end())
	CAutoPtr_PedestrianClass_int_ nullPedestrian;
	nullPedestrian.m_pPointer = nullptr;
	uint32 size = (uint32)m_tPedestrian.m_size;
	CAutoPtr_PedestrianClass_int_ *end = begin + (size & 0x3fffffffu);
	CAutoPtr_PedestrianClass_int_ *newEnd = end;
	{
		// find: the element count comes from a signed byte difference
		int32 byteCount = (int32)(size << 2);
		size_t findCount = byteCount > 0 ? (size_t)(byteCount >> 2) : 0;
		size_t found = 0;
		while (found < findCount && begin[found].m_pPointer != nullPedestrian.m_pPointer) {
			found++;
		}
		CAutoPtr_PedestrianClass_int_ *first = found == findCount ? end : begin + found;
		if (first != end) {
			CAutoPtr_PedestrianClass_int_ *dst = first;
			for (CAutoPtr_PedestrianClass_int_ *src = first + 1; src != end; src++) {
				if (src->m_pPointer != nullPedestrian.m_pPointer) {
					dst->m_pPointer = src->m_pPointer;
					dst++;
				}
			}
			newEnd = dst;
		}
	}
	int32 index = (int32)(newEnd - begin);
	int32 num_remove = (int32)(end - newEnd);
	CAutoPtr_PedestrianClass_int_ *src = end;
	CAutoPtr_PedestrianClass_int_ *dst = newEnd;
	for (int32 n = (int32)(size - (uint32)index - (uint32)num_remove) - 1; n != -1; n--) {
		dst->m_pPointer = src->m_pPointer;
		dst++;
		src++;
	}
	m_tPedestrian.m_size = (size_t)(uint32)(size - (uint32)num_remove);
}

// 0x152a28 AIPedestrianManager::GetSuccessorPavement
RouteGrowType AIPedestrianManager::GetSuccessorPavement(struct CAutoPtr_PedestrianClass_int_ inPedestrian, struct AI__Road__PavementLane__Class *&OUTpNextPavementLane, bool &OUTbDirectionWith, struct AI__Road__PavementLane__Class *pCheckPavementLane, AIDirectionEnum eDirectionWith) {
	if (pCheckPavementLane == nullptr && eDirectionWith == AIDirectionNumberOf) {
		CAutoPtr_const_GenericPavementWrapper_int_ currentPath = inPedestrian.m_pPointer->m_CPedestrianRoute.getCurrentGenericPath();
		MAreal checkParameterDistance = -1.0f;
		if (currentPath.m_pPointer->m_bDirectionWith) {
			checkParameterDistance = 1.0f;
		}
		if (inPedestrian.m_pPointer->m_CPedestrianRoute.currentRouteSectionBlockage(inPedestrian.m_pPointer->m_rLaneParameter, checkParameterDistance)) {
			// blocked: only arcs may carry on
			if (currentPath.m_pPointer->eRoadSegmentType != WrappedType_Segment) {
				return RouteGrowType_None;
			}
			if (currentPath.m_pPointer->pPavementSegment.m_pPointer->ePavementPieceType != PavementPieceTypeArc) {
				return RouteGrowType_None;
			}
		}
		if (inPedestrian.m_pPointer->m_CPedestrianRoute.hasFurtherSections()) {
			return RouteGrowType_ExistingSection;
		}
	}
	AIExtremityEnum extremity;
	if (pCheckPavementLane == nullptr && eDirectionWith == AIDirectionNumberOf) {
		CAutoPtr_const_GenericPavementWrapper_int_ currentPath = inPedestrian.m_pPointer->m_CPedestrianRoute.getCurrentGenericPath();
		if (currentPath.m_pPointer->eRoadSegmentType == WrappedType_Segment) {
			return RouteGrowType_Lost;
		}
		pCheckPavementLane = currentPath.m_pPointer->pPavementLane.m_pPointer;
		extremity = currentPath.m_pPointer->TravelAlignedSegmentExtremity();
	} else {
		extremity = (AIExtremityEnum)(eDirectionWith == AIDirectionWith);
	}
	auto *continuousExit = pCheckPavementLane->continiousJunctionExitPtr(extremity);
	auto *crossingExit = pCheckPavementLane->crossingJunctionExitPtr(extremity);
	// a crossing can only be used when the pedestrian light says go
	bool crossingAllowed = false;
	if (crossingExit != nullptr) {
		auto *road = pCheckPavementLane->roadPtr();
		if (road != nullptr) {
			auto *light = road->pedestrianTrafficLightPtr(extremity);
			if (light != nullptr) {
				crossingAllowed = light->m_state == Go;
			}
		}
	}
	RouteGrowType result;
	if (continuousExit != nullptr || crossingAllowed) {
		result = RouteGrowType_NewSection_Crossing;
		if (continuousExit != nullptr && (!crossingAllowed || GetRandomBool())) {
			result = RouteGrowType_NewSection;
			crossingExit = continuousExit;
		}
		OUTpNextPavementLane = (AI__Road__PavementLane__Class *)crossingExit->toPavementLanePtr();
		OUTbDirectionWith = crossingExit->toExtremity() == AIExtremityStart;
		return result;
	}
	uint8 connectorCount = pCheckPavementLane->connectorArraySize(extremity);
	result = RouteGrowType_None;
	if (connectorCount != 0) {
		uint32 random = GetRandomUInt32();
		auto &connector = pCheckPavementLane->connector(extremity, (unsigned char)(random % (uint32)connectorCount));
		auto *nextLane = connector.ptr();
		if (nextLane != nullptr) {
			OUTpNextPavementLane = (AI__Road__PavementLane__Class *)nextLane;
			OUTbDirectionWith = connector.extremity() == AIExtremityStart;
			result = RouteGrowType_NewSection;
		}
	}
	return result;
}

// 0x152c68 AIPedestrianManager::Avoidance
bool AIPedestrianManager::Avoidance(struct CAutoPtr_PedestrianClass_int_ inPedestrian, struct MAv4 v4CheckPosition, struct MAv4 v4CheckVelocity, MAreal &rInOutTotalObstruction, MAreal &rInOutStearValue, bool bJustPlayerCharacter) {
	// locals in the PS2 build (incl. inlined callees):
	// bool bTakeAvoidingAction;
	// MAreal rRightObstructionTotal;
	// MAreal rLeftObstructionTotal;
	// struct CAutoPtr_PedestrianClass_int_ *itCurrent;
	// size_t index;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Cop__Character__Class_48_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ AICopCharacterListIterator;
	PedestrianClass *pedestrian = inPedestrian.m_pPointer;
	if (pedestrian == nullptr) {
		return false;
	}
	CCharacter *ownCharacter = pedestrian->m_pCCharacter.m_pPointer;
	MAreal rTrackOffset = pedestrian->m_rTrackOffset;
	if (ownCharacter == nullptr) {
		return false;
	}
	bool bTakeAvoidingAction = false;
	MAreal rLeftObstructionTotal = 0.0f;
	MAreal rRightObstructionTotal = 0.0f;
	float *checkPosition = AP_F4(v4CheckPosition.m_Vector);
	auto react = [&](MAv4 otherPosition, MAv4 otherVelocity, MAreal rCollisionRadius) {
		MAv4 v4VectorToAPed;
		float *o = AP_F4(otherPosition.m_Vector);
		float *d = AP_F4(v4VectorToAPed.m_Vector);
		for (int i = 0; i < 4; i++) {
			d[i] = o[i] - checkPosition[i];
		}
		AvoidanceReaction(v4CheckVelocity, v4VectorToAPed, otherVelocity, rTrackOffset, rRightObstructionTotal, rLeftObstructionTotal, bTakeAvoidingAction, rCollisionRadius);
	};
	if (!bJustPlayerCharacter) {
		for (size_t index = 0; index < m_tPedestrian.m_size; index++) {
			PedestrianClass *other = m_tPedestrian.m_array[index].m_pPointer;
			if (other == nullptr) {
				continue;
			}
			CCharacter *otherCharacter = other->m_pCCharacter.m_pPointer;
			if (otherCharacter == nullptr || otherCharacter == ownCharacter) {
				continue;
			}
			MAv4 otherPosition = otherCharacter->GetPosition();
			MAv4 otherVelocity = otherCharacter->GetVelocity();
			react(otherPosition, otherVelocity, 0.25f);
		}
		fixed_list_node_pointers *end = &_Q22AI3Cop_manager.m_characterList.m_end;
		for (fixed_list_node_pointers *node = end->next; node != end; node = node->next) {
			CCharacter *copCharacter = static_cast<fixed_node_AI__Cop__Character__Class_fuz__fixed_list_node_pointers_ *>(node)->value.m_cCharacterPtr;
			MAv4 copPosition = copCharacter->GetPosition();
			MAv4 copVelocity = copCharacter->GetVelocity();
			react(copPosition, copVelocity, 0.25f);
		}
	}
	CLifeSystem *lifeSystem = (CLifeSystem *)_7hamster_g_aSingletons[0xa8];
	if (lifeSystem->GetNumberOfPlayers() != 0) {
		IPlayer *player = lifeSystem->GetPlayer(EPlayer1);
		if (player != nullptr) {
			MAv4 playerPosition = player->GetPosition();
			MAv4 playerVelocity = player->GetVelocity();
			react(playerPosition, playerVelocity, 0.41f);
		}
	}
	float total = rInOutTotalObstruction + (rRightObstructionTotal - rLeftObstructionTotal);
	float denominator = total + 1.0f;
	rInOutTotalObstruction = total;
	rInOutStearValue = rInOutStearValue + (rLeftObstructionTotal / denominator + rRightObstructionTotal / denominator);
	return bTakeAvoidingAction;
}

// 0x152f30 AIPedestrianManager::AvoidanceReaction
void AIPedestrianManager::AvoidanceReaction(struct MAv4 v4CheckVelocity, struct MAv4 v4VectorToAPed, struct MAv4 v4APedVelocity, MAreal rTrackOffset, MAreal &rRightObstructionTotal, MAreal &rLeftObstructionTotal, bool &bTakeAvoidingAction, MAreal rCollisionRadius) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal scalePos;
	// MAreal scaleNeg;
	// MAreal bias;
	// MAreal result;
	// struct MAv4 v4InPedTangent;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal dummy;
	// MAreal z;
	// MAreal rTimeToIntercept;
	// MAreal rXAxisIntercept;
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float v4VectorToAPed_y;
  float v4VectorToAPed_z;
  float v4VectorToAPed_w;
  MAv4 v4InPedTangent;
  
  fVar5 = 1.0f;
  fVar4 = 1.0f;
  fVar2 = rTrackOffset;
  if (rTrackOffset < -0.75f) {
    fVar2 = -0.75f;
  }
  if (0.75f < fVar2) {
    fVar2 = 0.75f;
  }
  if (rTrackOffset < 0.0f) {
    fVar5 = fVar2 + 0.75f;
  }
  else {
    fVar4 = 0.75f - fVar2;
  }
  fVar2 = AP_F4(v4VectorToAPed.m_Vector)[0];
  v4VectorToAPed_y = AP_F4(v4VectorToAPed.m_Vector)[1];
  v4VectorToAPed_z = AP_F4(v4VectorToAPed.m_Vector)[2];
  v4VectorToAPed_w = AP_F4(v4VectorToAPed.m_Vector)[3];
  if (25.0f <= fVar2 * fVar2 + v4VectorToAPed_y * v4VectorToAPed_y + v4VectorToAPed_z * v4VectorToAPed_z + v4VectorToAPed_w * v4VectorToAPed_w) {
    return;
  }
  fVar6 = AP_F4(v4CheckVelocity.m_Vector)[0];
  fVar7 = AP_F4(v4CheckVelocity.m_Vector)[1];
  fVar8 = AP_F4(v4CheckVelocity.m_Vector)[2];
  fVar9 = AP_F4(v4CheckVelocity.m_Vector)[3];
  fVar3 = SQRT(fVar6 * fVar6 + fVar7 * fVar7 + fVar8 * fVar8 + fVar9 * fVar9);
  AP_SET4(v4InPedTangent.m_Vector, 1.0f, 0.0f, 0.0f, 0.0f);
  if (1e-05f < fVar3) {
    fVar3 = 1.0f / fVar3;
    AP_SET4(v4InPedTangent.m_Vector, fVar6 * fVar3, fVar7 * fVar3, fVar8 * fVar3, fVar9 * fVar3);
  }
  fVar6 = AP_F4(v4APedVelocity.m_Vector)[0] - fVar6;
  fVar7 = AP_F4(v4APedVelocity.m_Vector)[1] - fVar7;
  fVar8 = AP_F4(v4APedVelocity.m_Vector)[2] - fVar8;
  fVar9 = AP_F4(v4APedVelocity.m_Vector)[3] - fVar9;
  fVar3 = fVar2 * AP_F4(v4InPedTangent.m_Vector)[0] + v4VectorToAPed_y * AP_F4(v4InPedTangent.m_Vector)[1] +
          v4VectorToAPed_z * AP_F4(v4InPedTangent.m_Vector)[2] + v4VectorToAPed_w * AP_F4(v4InPedTangent.m_Vector)[3];
  fVar1 = fVar6 * AP_F4(v4InPedTangent.m_Vector)[0] + fVar7 * AP_F4(v4InPedTangent.m_Vector)[1] +
          fVar8 * AP_F4(v4InPedTangent.m_Vector)[2] + fVar9 * AP_F4(v4InPedTangent.m_Vector)[3];
  if ((fVar3 < 0.0f) && (fVar1 < 0.0f)) {
    return;
  }
  if ((0.0f < fVar3) && (0.0f < fVar1)) {
    return;
  }
  bTakeAvoidingAction = true;
  if (fVar3 < 0.0f) {
    return;
  }
  fVar3 = fVar3 / -fVar1;
  fVar2 = -(fVar2 * -AP_F4(v4InPedTangent.m_Vector)[2] + v4VectorToAPed_y * 0.0f + v4VectorToAPed_z * AP_F4(v4InPedTangent.m_Vector)[0] + v4VectorToAPed_w * 0.0f + (fVar6 * -AP_F4(v4InPedTangent.m_Vector)[2] + fVar7 * 0.0f + fVar8 * AP_F4(v4InPedTangent.m_Vector)[0] + fVar9 * 0.0f) * fVar3);
  if (rTrackOffset < 0.0f) {
    if ((fVar2 <= 0.0f) || (-(rCollisionRadius + 0.25f) <= (-0.75f - rTrackOffset) - fVar2))
    goto LAB_00153230;
    fVar4 = rLeftObstructionTotal;
  }
  else {
    if ((fVar2 < 0.0f) && (rCollisionRadius + 0.25f < (0.75f - rTrackOffset) - fVar2)) {
LAB_00153230:
      rRightObstructionTotal =
           rRightObstructionTotal + fVar4 * (1.0f / (fVar2 * fVar2 * fVar3 + 1.0f));
      return;
    }
    fVar4 = rLeftObstructionTotal;
  }
  rLeftObstructionTotal = fVar4 - fVar5 * (1.0f / (fVar2 * fVar2 * fVar3 + 1.0f));
  return;
}

// 0x153278 AIPedestrianManager::Collision
bool AIPedestrianManager::Collision(struct CAutoPtr_PedestrianClass_int_ inPedestrian, struct MAv4 v4CheckVelocity, struct MAv4 v4CheckPosition, struct MAv4 &v4OutAnyCollision, bool bJustPlayerCharacter, bool bStaticCollision) {
	if (inPedestrian.m_pPointer == nullptr) {
		return false;
	}
	CCharacter *ownCharacter = inPedestrian.m_pPointer->m_pCCharacter.m_pPointer;
	if (ownCharacter == nullptr) {
		return false;
	}
	bool bTakeAvoidingAction = false;
	if (!bJustPlayerCharacter) {
		// check against every other pedestrian
		for (size_t index = 0; index < m_tPedestrian.m_size; index++) {
			PedestrianClass *other = m_tPedestrian.m_array[index].m_pPointer;
			if (other == nullptr) {
				continue;
			}
			CCharacter *otherCharacter = other->m_pCCharacter.m_pPointer;
			if (otherCharacter == nullptr || otherCharacter == ownCharacter) {
				continue;
			}
			MAv4 otherPosition = otherCharacter->GetPosition();
			MAv4 vectorToOther;
			AP_SET4(vectorToOther.m_Vector, AP_F4(otherPosition.m_Vector)[0] - AP_F4(v4CheckPosition.m_Vector)[0],
				AP_F4(otherPosition.m_Vector)[1] - AP_F4(v4CheckPosition.m_Vector)[1],
				AP_F4(otherPosition.m_Vector)[2] - AP_F4(v4CheckPosition.m_Vector)[2],
				AP_F4(otherPosition.m_Vector)[3] - AP_F4(v4CheckPosition.m_Vector)[3]);
			CollisionReaction(v4CheckVelocity, vectorToOther, v4OutAnyCollision, bTakeAvoidingAction, bStaticCollision, 0.25f);
		}
	}
	// and against the player
	CLifeSystem *lifeSystem = (CLifeSystem *)_7hamster_g_aSingletons[0xa8];
	if (lifeSystem->GetNumberOfPlayers() != 0) {
		IPlayer *player = lifeSystem->GetPlayer(EPlayer1);
		if (player == nullptr) {
			return bTakeAvoidingAction;
		}
		MAv4 playerPosition = player->GetPosition();
		MAv4 vectorToPlayer;
		AP_SET4(vectorToPlayer.m_Vector, AP_F4(playerPosition.m_Vector)[0] - AP_F4(v4CheckPosition.m_Vector)[0],
			AP_F4(playerPosition.m_Vector)[1] - AP_F4(v4CheckPosition.m_Vector)[1],
			AP_F4(playerPosition.m_Vector)[2] - AP_F4(v4CheckPosition.m_Vector)[2],
			AP_F4(playerPosition.m_Vector)[3] - AP_F4(v4CheckPosition.m_Vector)[3]);
		CollisionReaction(v4CheckVelocity, vectorToPlayer, v4OutAnyCollision, bTakeAvoidingAction, bStaticCollision, 0.41f);
	}
	return bTakeAvoidingAction;
}

// 0x153418 AIPedestrianManager::CollisionReaction
void AIPedestrianManager::CollisionReaction(struct MAv4 v4CheckVelocity, struct MAv4 v4VectorToAPed, struct MAv4 &v4OutAnyCollision, bool &bTakeAvoidingAction, bool bStaticCollision, MAreal rPedestrianCollisionRadius) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal result;
	// MAreal rReactionMagnitude;
	// struct MAv4 v4ReactionVector;
	// struct MAv4 v4NextVectorToAPedUnit;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal s;
	// MAreal dummy;
	// struct MAv4 v4CheckVelocityUnit;
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  
  fVar4 = AP_F4(v4VectorToAPed.m_Vector)[0] - AP_F4(v4CheckVelocity.m_Vector)[0];
  fVar6 = AP_F4(v4CheckVelocity.m_Vector)[1];
  fVar5 = AP_F4(v4VectorToAPed.m_Vector)[1] - fVar6;
  fVar3 = AP_F4(v4CheckVelocity.m_Vector)[2];
  fVar7 = AP_F4(v4VectorToAPed.m_Vector)[2] - fVar3;
  fVar1 = AP_F4(v4VectorToAPed.m_Vector)[3] - AP_F4(v4CheckVelocity.m_Vector)[3];
  fVar1 = fVar4 * fVar4 + fVar5 * fVar5 + fVar7 * fVar7 + fVar1 * fVar1;
  if ((1e-05f <= fVar1) && (fVar2 = rPedestrianCollisionRadius + rPedestrianCollisionRadius, fVar1 < fVar2 * fVar2)) {
    fVar2 = SQRT(fVar1) - fVar2;
    if (bStaticCollision) {
      fVar6 = vu0_rsqrt(1.0f, fVar4 * fVar4 + fVar5 * fVar5 + fVar7 * fVar7);
      fVar1 = 0.0f - fVar4 * fVar6 * fVar2;
      fVar4 = 0.0f - fVar5 * fVar6 * fVar2;
      fVar5 = 0.0f - fVar7 * fVar6 * fVar2;
      fVar7 = (1.0f - fVar6 * 0.0f * fVar2) - 1.0f;
    }
    else {
      fVar1 = BITCAST(float,SUB164((unsigned __int128)v4CheckVelocity.m_Vector >>(ulong)bStaticCollision * 8,0) | SUB164((unsigned __int128)0x0 << (ulong)bStaticCollision * -8 + 0x80,0));
      fVar7 = vu0_rsqrt(1.0f, fVar1 * fVar1 + fVar6 * fVar6 + fVar3 * fVar3);
      fVar1 = fVar1 * fVar7 * fVar2 * 0.033333335f;
      fVar4 = fVar6 * fVar7 * fVar2 * 0.033333335f;
      fVar5 = fVar3 * fVar7 * fVar2 * 0.033333335f;
      fVar7 = fVar7 * 0.0f * fVar2 * 0.033333335f;
    }
    fVar6 = AP_F4(v4OutAnyCollision.m_Vector)[1];
    fVar3 = AP_F4(v4OutAnyCollision.m_Vector)[2];
    fVar2 = AP_F4(v4OutAnyCollision.m_Vector)[3];
    AP_SET4(v4OutAnyCollision.m_Vector, AP_F4(v4OutAnyCollision.m_Vector)[0] + fVar1, fVar6 + fVar4, fVar3 + fVar5, fVar2 + fVar7);
    bTakeAvoidingAction = true;
  }
  return;
}

// 0x153590 AIPedestrianManager::Corridor
bool AIPedestrianManager::Corridor(struct CAutoPtr_PedestrianClass_int_ inPedestrian, struct MAv4 &v4InOutFinalPosition) {
	CCharacter *character = inPedestrian.m_pPointer->m_pCCharacter.m_pPointer;
	MAv4 currentPosition = character->GetPosition();
	float px = AP_F4(currentPosition.m_Vector)[0];
	float py = AP_F4(currentPosition.m_Vector)[1];
	float pz = AP_F4(currentPosition.m_Vector)[2];
	float pw = AP_F4(currentPosition.m_Vector)[3];
	// vector from the pedestrian to where it wants to go
	float toX = AP_F4(v4InOutFinalPosition.m_Vector)[0] - px;
	float toY = AP_F4(v4InOutFinalPosition.m_Vector)[1] - py;
	float toZ = AP_F4(v4InOutFinalPosition.m_Vector)[2] - pz;
	float toW = AP_F4(v4InOutFinalPosition.m_Vector)[3] - pw;

	CAutoPtr_const_GenericPavementWrapper_int_ path = inPedestrian.m_pPointer->m_CPedestrianRoute.getCurrentGenericPath();
	MAreal parameter = inPedestrian.m_pPointer->GetCurrentJourneySegmentParameter();
	MAv4 tangent = path.m_pPointer->TravelAlignedTangent(parameter);
	MAv4 normal = path.m_pPointer->TravelAlignedNormal(parameter);
	float nx = AP_F4(normal.m_Vector)[0];
	float ny = AP_F4(normal.m_Vector)[1];
	float nz = AP_F4(normal.m_Vector)[2];
	float nw = AP_F4(normal.m_Vector)[3];
	// make the tangent point the way the pedestrian is heading
	if (toX * AP_F4(tangent.m_Vector)[0] + toY * AP_F4(tangent.m_Vector)[1] + toZ * AP_F4(tangent.m_Vector)[2] + toW * AP_F4(tangent.m_Vector)[3] < 0.0f) {
		AP_F4(tangent.m_Vector)[0] = AP_F4(tangent.m_Vector)[0] * -1.0f;
		AP_F4(tangent.m_Vector)[1] = AP_F4(tangent.m_Vector)[1] * -1.0f;
		AP_F4(tangent.m_Vector)[2] = AP_F4(tangent.m_Vector)[2] * -1.0f;
		AP_F4(tangent.m_Vector)[3] = AP_F4(tangent.m_Vector)[3] * -1.0f;
	}
	float targetOffset = toX * nx + toY * ny + toZ * nz + toW * nw;
	MAreal distanceSquaredUnused;
	MAv4 closestPosition;
	path.m_pPointer->closestParameter(currentPosition, distanceSquaredUnused, closestPosition);
	float offset = (px - AP_F4(closestPosition.m_Vector)[0]) * nx + (py - AP_F4(closestPosition.m_Vector)[1]) * ny +
		(pz - AP_F4(closestPosition.m_Vector)[2]) * nz + (pw - AP_F4(closestPosition.m_Vector)[3]) * nw + targetOffset;
	bool beyondLeft = offset < -0.75f;
	float sideStep = 0.0f;
	if (beyondLeft) {
		sideStep = targetOffset - (offset + 0.75f);
	}
	bool beyondRight = 0.75f < offset;
	if (beyondRight) {
		sideStep = targetOffset - (offset - 0.75f);
	}
	if (!(beyondRight || beyondLeft)) {
		return false;
	}
	// pull the final position back inside the corridor (PS2: pos + (normal*side + tangent*along))
	float distanceSquared = toX * toX + toY * toY + toZ * toZ + toW * toW;
	float alongStep;
	if (distanceSquared < sideStep * sideStep) {
		sideStep = sideStep < 0.0f ? -sqrtf(distanceSquared) : sqrtf(distanceSquared);
		alongStep = 0.0f;
	} else {
		alongStep = sqrtf(distanceSquared - sideStep * sideStep);
	}
	AP_F4(v4InOutFinalPosition.m_Vector)[0] = px + (nx * sideStep + AP_F4(tangent.m_Vector)[0] * alongStep);
	AP_F4(v4InOutFinalPosition.m_Vector)[1] = py + (ny * sideStep + AP_F4(tangent.m_Vector)[1] * alongStep);
	AP_F4(v4InOutFinalPosition.m_Vector)[2] = pz + (nz * sideStep + AP_F4(tangent.m_Vector)[2] * alongStep);
	AP_F4(v4InOutFinalPosition.m_Vector)[3] = pw + (nw * sideStep + AP_F4(tangent.m_Vector)[3] * alongStep);
	return true;
}

// 0x153810 AIPedestrianManager::StaticCollision
bool AIPedestrianManager::StaticCollision(struct CAutoPtr_PedestrianClass_int_ inPedestrian, struct MAv4 &v4StaticCollision, uint16 &ui16MindStateChanges, bool bPlayerOnly) {
	CCharacter *character = inPedestrian.m_pPointer->m_pCCharacter.m_pPointer;
	MAv4 characterPosition = character->GetPosition();
	MAv4 noVelocity;
	AP_SET4(noVelocity.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	if (!Collision(inPedestrian, noVelocity, characterPosition, v4StaticCollision, bPlayerOnly, true)) {
		return false;
	}
	if ((ui16MindStateChanges & 0x13) == 0) {
		float bumpSpeedSquared = AP_F4(v4StaticCollision.m_Vector)[0] * AP_F4(v4StaticCollision.m_Vector)[0] +
			AP_F4(v4StaticCollision.m_Vector)[1] * AP_F4(v4StaticCollision.m_Vector)[1] +
			AP_F4(v4StaticCollision.m_Vector)[2] * AP_F4(v4StaticCollision.m_Vector)[2] +
			AP_F4(v4StaticCollision.m_Vector)[3] * AP_F4(v4StaticCollision.m_Vector)[3];
		if (PEDESTRIAN_BUMPED_VELOCITY < bumpSpeedSquared) {
			ui16MindStateChanges = ui16MindStateChanges | 8;
			PlayCharacterSound(inPedestrian, 2);
		} else {
			inPedestrian.m_pPointer->m_ui16StateOfMind = inPedestrian.m_pPointer->m_ui16StateOfMind & 0xfff7;
		}
	}
	return true;
}

// 0x153930 AIPedestrianManager::DoStaticCollision
void AIPedestrianManager::DoStaticCollision(struct CAutoPtr_PedestrianClass_int_ inPedestrian) {
	// locals in the PS2 build (incl. inlined callees):
	// uint16 ui16MindStateChanges;
	// struct CAutoPtr_IVehicle_int_ piEnteringVehicle;
	// struct MAv4 v4StaticCollision;
	// uint128_t t1;
	// uint128_t t2;
	// EVehicleDoor door;
	// ePartSubType doorPart;
	// float doorPosition;
	// struct MAv4 worldPosition;
	// struct MAv4 v4PedestrianHeading;
	// MAreal dummy;
	// struct MAm4 CCharacterMatrix;
	PedestrianClass *pedestrian = inPedestrian.m_pPointer;
	if (pedestrian == nullptr) {
		return;
	}
	uint16 originalStateOfMind = pedestrian->m_ui16StateOfMind;
	uint16 ui16MindStateChanges = originalStateOfMind;
	if (pedestrian->m_eWalkLOD != WalkLOD_Full) {
		return;
	}
	if (pedestrian->m_pCCharacter.m_pPointer->IsLyingDown()) {
		return;
	}
	if (pedestrian->m_eWalkRate != none && pedestrian->m_pCCharacter.m_pPointer->GetCrouchState() == eCrouchState_notCrouched) {
		MAv4 v4StaticCollision;
		AP_SET4(v4StaticCollision.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
		if (!StaticCollision(inPedestrian, v4StaticCollision, ui16MindStateChanges, false)) {
			return;
		}
		AP_F4(v4StaticCollision.m_Vector)[1] = 0.0f;
		MAv4 position = pedestrian->m_pCCharacter.m_pPointer->GetPosition();
		MAv4 newPosition;
		float *n = AP_F4(newPosition.m_Vector);
		float *p = AP_F4(position.m_Vector);
		float *s = AP_F4(v4StaticCollision.m_Vector);
		for (int i = 0; i < 4; i++) {
			n[i] = p[i] - s[i];
		}
		MAm4 CCharacterMatrix = pedestrian->m_pCCharacter.m_pPointer->GetMatrix();
		memcpy(&CCharacterMatrix.m_Matrix.col[3], &newPosition, sizeof(MAv4));
		pedestrian->m_pCCharacter.m_pPointer->SetMatrix(CCharacterMatrix);
		if (ui16MindStateChanges != originalStateOfMind) {
			pedestrian->ActionReaction(eREACT_NONE, ui16MindStateChanges);
		}
		return;
	}
	// standing still or crouched: only collide with the vehicle the player is getting into
	CLifeSystem *lifeSystem = (CLifeSystem *)_7hamster_g_aSingletons[0xa8];
	if (lifeSystem->GetNumberOfPlayers() == 0) {
		return;
	}
	IPlayer *player = lifeSystem->GetPlayer(EPlayer1);
	if (player == nullptr) {
		return;
	}
	CCharacter *playerCharacter = player->GetCharacter().m_pPointer;
	if (playerCharacter == nullptr) {
		return;
	}
	IVehicle *piEnteringVehicle = playerCharacter->GetEnteringVehicle().m_pPointer;
	if (piEnteringVehicle == nullptr) {
		return;
	}
	if (playerCharacter->GetEmbarkationState() != EDriverEmbarkationState_AttemptingToGetIn) {
		return;
	}
	MAv4 v4Collision;
	AP_SET4(v4Collision.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	if (!StaticCollision(inPedestrian, v4Collision, ui16MindStateChanges, true)) {
		return;
	}
	EVehicleDoor door = playerCharacter->GetVehicleDoor();
	float doorPosition;
	ePartSubType doorPart = PST_NONE;
	CAutoPtr_const_IVehicle_int_ constVehicle;
	constVehicle.m_pPointer = piEnteringVehicle;
	bool ignoreDoor = IgnoreDoorOpen(constVehicle, door, doorPosition, doorPart, 0.5f);
	MAv4 worldPosition;
	GetDoorAnimStartPosition(constVehicle, door, !ignoreDoor, worldPosition);
	IMovingObject *movingObject = static_cast<IMovingObject *>(piEnteringVehicle);
	MAv4 vehicleHeading = movingObject->GetHeadingVector();
	float *h = AP_F4(vehicleHeading.m_Vector);
	float negHeading[4] = {0.0f - h[0], 0.0f - h[1], 0.0f - h[2], (1.0f - h[3]) - 1.0f};
	MAv4 vehiclePosition = movingObject->GetPosition();
	float *vp = AP_F4(vehiclePosition.m_Vector);
	float *wp = AP_F4(worldPosition.m_Vector);
	float toDoor[4];
	for (int i = 0; i < 4; i++) {
		toDoor[i] = wp[i] - vp[i];
	}
	float q = 1.0f / sqrtf(toDoor[0] * toDoor[0] + toDoor[1] * toDoor[1] + toDoor[2] * toDoor[2]);
	float push[4];
	for (int i = 0; i < 4; i++) {
		push[i] = negHeading[i] + toDoor[i] * q;
	}
	push[1] = 0.0f;
	q = 1.0f / sqrtf(push[0] * push[0] + push[1] * push[1] + push[2] * push[2]);
	for (int i = 0; i < 4; i++) {
		push[i] = push[i] * q;
	}
	MAv4 pedestrianPosition = pedestrian->m_pCCharacter.m_pPointer->GetPosition();
	float *pp = AP_F4(pedestrianPosition.m_Vector);
	MAv4 newPosition;
	float *n = AP_F4(newPosition.m_Vector);
	for (int i = 0; i < 4; i++) {
		n[i] = pp[i] + push[i] * 0.033333335f;
	}
	MAm4 CCharacterMatrix = pedestrian->m_pCCharacter.m_pPointer->GetMatrix();
	memcpy(&CCharacterMatrix.m_Matrix.col[3], &newPosition, sizeof(MAv4));
	pedestrian->m_pCCharacter.m_pPointer->SetMatrix(CCharacterMatrix);
}

// 0x153cd0 AIPedestrianManager::ActiveCollision
bool AIPedestrianManager::ActiveCollision(struct CAutoPtr_PedestrianClass_int_ inPedestrian, struct MAv4 &v4CurrentPosition, struct MAv4 &v4IdealNextUpdateVelocity, struct MAv4 &v4IdealNextUpdatePosition, MAreal &rAntiCollideHeading, MAreal rUpdateStepWalkDistance) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal rTotalObstructionValue;
	// MAreal rObstacleStearValue;
	// MAreal x;
	// float result;
	// int128_t vec1;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal s;
	// MAreal dummy;
	// struct MAv4 &rhs;
	MAreal rTotalObstructionValue = 0.0f;
	MAreal rObstacleStearValue = 0.0f;
	if (!Avoidance(inPedestrian, v4CurrentPosition, v4IdealNextUpdateVelocity, rTotalObstructionValue, rObstacleStearValue, false)) {
		return false;
	}
	float slow = 1.0f - 1.0f / (rTotalObstructionValue * rOBSTACLE_SLOW_MULTIPLIER + 1.0f);
	float heading = rAntiCollideHeading + rObstacleStearValue * rOBSTACLE_STEER_MULTIPLIER * slow;
	rAntiCollideHeading = heading;
	if (3.1415927f < heading) {
		rAntiCollideHeading = heading - 6.2831855f;
	} else if (!(-3.1415927f <= heading)) {
		rAntiCollideHeading = heading + 6.2831855f;
	}
	float x = rAntiCollideHeading;
	float sinHeading = vu0_sin(x);
	float cosHeading = vu0_cos(x);
	float *v = AP_F4(v4IdealNextUpdateVelocity.m_Vector);
	v[0] = sinHeading * rUpdateStepWalkDistance;
	v[1] = 0.0f * rUpdateStepWalkDistance;
	v[2] = cosHeading * rUpdateStepWalkDistance;
	v[3] = 0.0f * rUpdateStepWalkDistance;
	float *c = AP_F4(v4CurrentPosition.m_Vector);
	float *n = AP_F4(v4IdealNextUpdatePosition.m_Vector);
	for (int i = 0; i < 4; i++) {
		n[i] = c[i] + v[i];
	}
	return true;
}

// 0x153e50 AIPedestrianManager::WalkSection
void AIPedestrianManager::WalkSection(struct CAutoPtr_PedestrianClass_int_ inPedestrian) {
	// locals in the PS2 build (incl. inlined callees):
	// uint16 ui16MindStateChanges;
	// struct MAv4 v4CurrentPosition;
	// struct CAutoPtr_const_GenericPavementWrapper_int_ pCurrentSection;
	// struct CAutoPtr_const_AI__Road__PavementLane__Class_int_ pRoadPavement;
	// bool bIsArc;
	// TurnDirectionEnum eTurn;
	// MAreal rDontCareDistanceSquared;
	// struct MAv4 v4ClosestLanePosition;
	// MAreal rCurrentParameter;
	// MAreal rWalkSpeed;
	// MAreal rAntiCollideHeading;
	// struct MAv4 v4IdealNextUpdatePosition;
	// struct MAv4 v4IdealNextUpdateVelocity;
	// struct MAv4 v4CurrentNormalDirectionUnit;
	// MAreal rUpdateStepWalkDistance;
	// struct MAv4 v4PositionToPathPositionVector;
	// MAreal rCurrentOffset;
	// MAreal rParameterTravel;
	// MAreal rClosestNextParameter;
	// MAreal paramStep;
	// MAreal rCheckDistance;
	// MAreal rCheckDistance_Against;
	// MAreal rStuckCheckDistance;
	// bool bPavementEndsWith;
	// bool bPavementEndsAgainst;
	// MAreal rCurrentHeading;
	// MAreal rNextUpdateHeading;
	// MAreal rIdealStepHeadingChange;
	// MAreal rHeightAboveGround;
	// struct MAv4 v4tangentDirectionUnit;
	// MAreal rParameterError;
	// MAreal result;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal rUpdateTime;
	// MAreal rNextParameter;
	// struct MAv4 v4NextParameterPosition;
	// MAreal rOffset;
	// MAreal s;
	// MAreal dummy;
	// struct MAv4 &rhs;
	// struct MAv4 v4OutAnyCollision;
	// bool bDontCare;
	// struct AI__Road__PavementLane__Class *pDontCare;
	// float result;
	// int128_t vec1;
	PedestrianClass *pedestrian = inPedestrian.m_pPointer;
	if (pedestrian == nullptr) {
		return;
	}
	uint32 ui16MindStateChanges = pedestrian->m_ui16StateOfMind;
	uint32 originalStateOfMind = ui16MindStateChanges;
	TurnDirectionEnum eTurn = (TurnDirectionEnum)2;
	bool bIsArc = false;
	AI__Road__PavementLane__Class *pRoadPavement = nullptr;
	MAv4 v4CurrentPosition = pedestrian->m_pCCharacter.m_pPointer->GetPosition();
	GenericPavementWrapper *pCurrentSection = pedestrian->m_CPedestrianRoute.getCurrentGenericPath().m_pPointer;
	m_bPathMatchesTerrain = false;
	if (pCurrentSection->eRoadSegmentType == WrappedType_Road) {
		pRoadPavement = pCurrentSection->pPavementLane.m_pPointer;
		m_bPathMatchesTerrain = pRoadPavement->roadPtr()->matchesTerrain();
	} else {
		const PavementPiece *piece = pCurrentSection->pPavementSegment.m_pPointer;
		if (piece->ePavementPieceType == PavementPieceTypeArc) {
			eTurn = static_cast<const ChamferArc *>(piece)->m_eTurnDirection;
			bIsArc = true;
		}
	}
	float *cur = AP_F4(v4CurrentPosition.m_Vector);
	// a path that does not follow the terrain: move the parameter on by the height difference
	auto adjustForTerrain = [&](MAreal &rParameter, MAv4 &v4ClosestLanePosition) {
		MAv4 tangent = pCurrentSection->TravelAlignedTangent(rParameter);
		float *t = AP_F4(tangent.m_Vector);
		float *c = AP_F4(v4ClosestLanePosition.m_Vector);
		float dx = c[0] - cur[0];
		float dz = c[2] - cur[2];
		float horizontalSquared = dx * dx + 0.0f * 0.0f + dz * dz + 0.0f * 0.0f;
		float tangentSquared = t[0] * t[0] + 0.0f * 0.0f + t[2] * t[2] + 0.0f * 0.0f;
		float horizontal = sqrtf(horizontalSquared);
		float vertical = horizontal * (t[1] / sqrtf(tangentSquared));
		float distance = sqrtf(horizontal * horizontal + vertical * vertical);
		distance = distance * pCurrentSection->reciprocalLength();
		if (pCurrentSection->m_bDirectionWith) {
			rParameter = rParameter + distance;
		} else {
			rParameter = rParameter - distance;
		}
		v4ClosestLanePosition = pCurrentSection->position(rParameter);
	};
	auto lengthSquared = [](const MAv4 &v) -> float {
		const float *f = (const float *)&v;
		return f[0] * f[0] + f[1] * f[1] + f[2] * f[2] + f[3] * f[3];
	};
	MAreal rDontCareDistanceSquared;
	MAv4 v4ClosestLanePosition;
	MAreal rCurrentParameter = pCurrentSection->closestParameter(v4CurrentPosition, rDontCareDistanceSquared, v4ClosestLanePosition);
	if (!m_bPathMatchesTerrain) {
		adjustForTerrain(rCurrentParameter, v4ClosestLanePosition);
	}
	pedestrian->SetCurrentJourneySegmentParameter(rCurrentParameter);
	MAreal rWalkSpeed = pedestrian->GetWalkSpeed();
	MAv4 v4IdealNextUpdatePosition = v4CurrentPosition;
	MAreal rAntiCollideHeading = pedestrian->m_rHeading;
	MAv4 v4IdealNextUpdateVelocity;
	AP_SET4(v4IdealNextUpdateVelocity.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
	float *nextPos = AP_F4(v4IdealNextUpdatePosition.m_Vector);
	float *vel = AP_F4(v4IdealNextUpdateVelocity.m_Vector);
	MAv4 normal = pCurrentSection->TravelAlignedNormal(rCurrentParameter);
	float rUpdateStepWalkDistance = rWalkSpeed * 0.033333335f;
	float toPath[4];
	float *closest = AP_F4(v4ClosestLanePosition.m_Vector);
	for (int i = 0; i < 4; i++) {
		toPath[i] = cur[i] - closest[i];
	}
	if (!m_bPathMatchesTerrain) {
		toPath[1] = 0.0f;
	}
	float *n = AP_F4(normal.m_Vector);
	float rOffset = toPath[0] * n[0] + toPath[1] * n[1] + toPath[2] * n[2] + toPath[3] * n[3];
	if (0.75f < rOffset) {
		pedestrian->m_rTrackOffset = 0.75f;
	}
	if (rOffset < -0.75f) {
		pedestrian->m_rTrackOffset = -0.75f;
	}
	float rParameterChange = 0.0f;
	if (BITCAST(float, 0x3727c5acu) < rWalkSpeed) {
		float lodScale = 0.0f;
		PedestrianWalkLOD lod = pedestrian->m_eWalkLOD;
		if (lod == WalkLOD_High) {
			lodScale = BITCAST(float, 0x3e086595u);
		} else if ((int)lod < 4) {
			if (lod == WalkLOD_Full) {
				lodScale = BITCAST(float, 0x3d886595u);
			}
		} else if (lod == WalkLOD_Low) {
			lodScale = BITCAST(float, 0x3e886595u);
		}
		rParameterChange = (pCurrentSection->reciprocalLength() * rWalkSpeed) * lodScale;
		MAreal rNextParameter;
		if (pCurrentSection->m_bDirectionWith) {
			rNextParameter = rCurrentParameter + rParameterChange;
		} else {
			rNextParameter = rCurrentParameter - rParameterChange;
		}
		if (rNextParameter < 0.0f) {
			rNextParameter = 0.0f;
		}
		if (1.0f < rNextParameter) {
			rNextParameter = 1.0f;
		}
		MAv4 v4NextParameterPosition = pCurrentSection->position(rNextParameter);
		float *np = AP_F4(v4NextParameterPosition.m_Vector);
		if (!m_bPathMatchesTerrain) {
			np[1] = cur[1];
		}
		MAv4 nextNormal = pCurrentSection->TravelAlignedNormal(rNextParameter);
		float *nn = AP_F4(nextNormal.m_Vector);
		float trackOffset = rOffset;
		if (bIsArc) {
			trackOffset = -0.5f;
			if (eTurn == TurnDirectionClockwise) {
				trackOffset = 0.5f;
			}
		}
		for (int i = 0; i < 4; i++) {
			nextPos[i] = np[i] + nn[i] * trackOffset;
		}
		for (int i = 0; i < 4; i++) {
			vel[i] = nextPos[i] - cur[i];
		}
		if (!m_bPathMatchesTerrain) {
			vel[1] = 0.0f;
		}
		if (pedestrian->m_eWalkLOD == WalkLOD_Full) {
			float velocitySquared = lengthSquared(v4IdealNextUpdateVelocity);
			if (BITCAST(float, 0x2edbe6feu) < velocitySquared) {
				float inverse = 1.0f / sqrtf(velocitySquared);
				rAntiCollideHeading = maATan2(vel[0] * inverse, vel[2] * inverse);
				ActiveCollision(inPedestrian, v4CurrentPosition, v4IdealNextUpdateVelocity, v4IdealNextUpdatePosition, rAntiCollideHeading, rUpdateStepWalkDistance);
			}
		}
	}
	if (rOffset < -0.75f || 0.75f < rOffset) {
		if (Corridor(inPedestrian, v4IdealNextUpdatePosition)) {
			for (int i = 0; i < 4; i++) {
				vel[i] = nextPos[i] - cur[i];
			}
			MAv4 v4OutAnyCollision;
			AP_SET4(v4OutAnyCollision.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
			if (BITCAST(float, 0x3727c5acu) < lengthSquared(v4IdealNextUpdateVelocity)) {
				if (Collision(inPedestrian, v4IdealNextUpdateVelocity, v4CurrentPosition, v4OutAnyCollision, false, false)) {
					float *out = AP_F4(v4OutAnyCollision.m_Vector);
					if (lengthSquared(v4IdealNextUpdateVelocity) < lengthSquared(v4OutAnyCollision)) {
						AP_SET4(v4IdealNextUpdateVelocity.m_Vector, 0.0f, 0.0f, 0.0f, 0.0f);
					} else {
						for (int i = 0; i < 4; i++) {
							vel[i] = vel[i] + out[i];
						}
					}
					for (int i = 0; i < 4; i++) {
						nextPos[i] = nextPos[i] + out[i];
					}
				}
			}
		}
	}
	if (pedestrian->m_eWalkLOD == WalkLOD_Full) {
		float pedestrianLimit = pedestrian->GetWalkSpeed() * SLOW_DOWN_TOLLERANCE * 0.033333335f;
		float characterLimit = pedestrian->m_pCCharacter.m_pPointer->GetWalkSpeed() * SLOW_DOWN_TOLLERANCE * 0.033333335f;
		float velocitySquared = lengthSquared(v4IdealNextUpdateVelocity);
		if (velocitySquared < pedestrianLimit * pedestrianLimit && velocitySquared < characterLimit * characterLimit) {
			// walking much slower than wanted: something is in the way
			ui16MindStateChanges = ui16MindStateChanges | 2;
			PlayCharacterSound(inPedestrian, 2);
		} else {
			pedestrian->m_ui16StateOfMind = pedestrian->m_ui16StateOfMind & 0xfffd;
		}
	}
	if (ui16MindStateChanges != originalStateOfMind) {
		pedestrian->ActionReaction(eREACT_NONE, (uint16)ui16MindStateChanges);
	}
	MAreal rNextParameter = pCurrentSection->closestParameter(v4IdealNextUpdatePosition, rDontCareDistanceSquared, v4ClosestLanePosition);
	if (!m_bPathMatchesTerrain) {
		adjustForTerrain(rCurrentParameter, v4ClosestLanePosition);
	}
	m_rGroundHeight = -999999.0f;
	if (!m_bPathMatchesTerrain) {
		closest[1] = nextPos[1];
	}
	m_rGroundHeight = closest[1];
	MAreal rReciprocalLength = pCurrentSection->reciprocalLength();
	float lookAhead;
	if (pCurrentSection->m_bDirectionWith) {
		lookAhead = rNextParameter + rReciprocalLength * 3.0f;
	} else {
		lookAhead = rNextParameter - rReciprocalLength * 3.0f;
	}
	if (pedestrian->m_CPedestrianRoute.currentRouteSectionBlockage(rCurrentParameter, lookAhead - rCurrentParameter)) {
		pedestrian->m_eEndOfPavement = EndOfPavementFound;
		PlayCharacterSound(inPedestrian, 2);
	}
	float rCheckDistance = rReciprocalLength * 40.0f;
	float rCheckDistanceBack = -rCheckDistance;
	bool bNoSuccessorForward = false;
	bool bNoSuccessorBackward = false;
	if (pRoadPavement != nullptr) {
		if (1.0f < rNextParameter + rCheckDistance) {
			bool bDirectionWith = false;
			AI__Road__PavementLane__Class *pNextPavementLane = nullptr;
			bNoSuccessorForward = GetSuccessorPavement(inPedestrian, pNextPavementLane, bDirectionWith, pRoadPavement, (AIDirectionEnum)0) == 0;
		}
		if (rNextParameter - rCheckDistance < 0.0f) {
			bool bDirectionWith = false;
			AI__Road__PavementLane__Class *pNextPavementLane = nullptr;
			bNoSuccessorBackward = GetSuccessorPavement(inPedestrian, pNextPavementLane, bDirectionWith, pRoadPavement, (AIDirectionEnum)1) == 0;
		}
	}
	bool bBlockedBothWays = false;
	if (pedestrian->m_CPedestrianRoute.currentRouteSectionBlockage(rCurrentParameter, rCheckDistance) || bNoSuccessorForward) {
		if (pedestrian->m_CPedestrianRoute.currentRouteSectionBlockage(rCurrentParameter, rCheckDistanceBack) || bNoSuccessorBackward) {
			bBlockedBothWays = true;
		}
	}
	if (bBlockedBothWays) {
		pedestrian->m_eEndOfPavement = EndOfPavementFound_BothDirections;
	} else if (pedestrian->m_eEndOfPavement == EndOfPavementFound_BothDirections) {
		pedestrian->m_eEndOfPavement = EndOfPavementNone;
		pedestrian->ActionReaction(eREACT_NONE, 0);
	}
	if (pedestrian->m_eEndOfPavement != EndOfPavementWaitExtremity) {
		if (pCurrentSection->m_bDirectionWith) {
			if (1.0f < rNextParameter + rReciprocalLength * 3.0f) {
				pedestrian->m_eEndOfPavement = EndOfPavementFound;
			}
		} else if (rNextParameter - rReciprocalLength * 3.0f < 0.0f) {
			pedestrian->m_eEndOfPavement = EndOfPavementFound;
		}
	}
	if (pedestrian->m_eEndOfPavement == EndOfPavementWaitExtremity) {
		if (pCurrentSection->m_bDirectionWith) {
			if (1.0f - rParameterChange < rCurrentParameter) {
				pedestrian->m_eEndOfPavement = EndOfPavementExtremityFound;
			}
		} else if (rCurrentParameter < rParameterChange) {
			pedestrian->m_eEndOfPavement = EndOfPavementExtremityFound;
		}
	}
	MAreal rHeading = pedestrian->m_pCCharacter.m_pPointer->GetHeading();
	MAreal rTargetHeading = rHeading;
	if (BITCAST(float, 0x3727c5acu) < lengthSquared(v4IdealNextUpdateVelocity)) {
		rTargetHeading = maATan2(vel[0], vel[2]);
	}
	float rHeadingChange = AI__smallestAngleFromAToB(rHeading, rTargetHeading) * 0.125f;
	if (pedestrian->m_eWalkRate == none) {
		rHeadingChange = rHeadingChange * 0.25f;
	}
	float rNewHeading = rHeading + rHeadingChange;
	m_HeadingChangePerGameStep = rHeadingChange;
	m_InitialHeading = rNewHeading;
	float sinHeading = vu0_sin(rNewHeading);
	float cosHeading = vu0_cos(rNewHeading);
	float direction[4] = {sinHeading, 0.0f, cosHeading, 0.0f};
	float *initialPosition = AP_F4(m_InitialPosition.m_Vector);
	for (int i = 0; i < 4; i++) {
		initialPosition[i] = cur[i] + (direction[i] * BITCAST(float, 0x3d086595u)) * rWalkSpeed;
	}
	float *changeDirection = AP_F4(m_PositionChangeDirectionUnit.m_Vector);
	for (int i = 0; i < 4; i++) {
		changeDirection[i] = direction[i];
	}
	float rHeightDifference = 0.0f;
	if (m_bPathMatchesTerrain) {
		rHeightDifference = cur[1] - m_rGroundHeight;
		changeDirection[1] = -rHeightDifference;
		float q = 1.0f / sqrtf(changeDirection[0] * changeDirection[0] + changeDirection[1] * changeDirection[1] + changeDirection[2] * changeDirection[2]);
		for (int i = 0; i < 4; i++) {
			changeDirection[i] = changeDirection[i] * q;
		}
	}
	pedestrian->m_rHeightChange = -rHeightDifference;
	pedestrian->m_rHeadingChange = m_HeadingChangePerGameStep;
	m_Crouch = false;
}

// 0x154ad8 AIPedestrianManager::SetupTurnFulcrum
void AIPedestrianManager::SetupTurnFulcrum(struct CAutoPtr_PedestrianClass_int_ inPedestrian, struct AI__Road__PavementLane__Class *&pPavementLane, bool &bDirectionWith) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_const_GenericPavementWrapper_int_ pCurrentPavement;
	// MAreal rDontCareDistanceSquared;
	// struct MAv4 v4ClosestNextLanePosition;
	// MAreal rCurrentParameter;
	// struct MAv4 v4normalDirectionUnit;
	// struct MAv4 v4TurnFulcrum;
	// TurnDirectionEnum eTurnDirection;
	// struct MAv4 v4NextPavementExtremityPosition;
	// MAreal result;
	// MAreal dummy;
	// creator_function_return_type p;
	// struct CAutoPtr_GenericPavementWrapper_int_ aGenericWrapper;
	// struct void_hamster__SHamsterDelete d;
	// struct CAutoPtr_GenericPavementWrapper_int_ pNextGenericPavement;
	// AIExtremityEnum eExtremity;
	// struct MAv4 v4TangentDirectionUnit;
	// struct MAv4 v4NormalDirectionUnit;
	// struct MAv4 v4PavementExtremityPosition;
	// struct MAv4 v4NextTangentDirectionUnit;
	// struct MAv4 v4NextNormalDirectionUnit;
	// struct MAv4 v4OffsetExtremity;
	// struct MAv4 v4NextOffsetExtremity;
	// bool bIncludeStraightOne;
	// bool bIncludeStraightTwo;
	// MAreal rRadius;
	// struct MAv4 v4StraightOneJoinArcPosition;
	// struct MAv4 v4ArcJoinStraightTwoPosition;
	// bool bLongArc;
	// uint128_t t1;
	// uint128_t t2;
	// MAreal rTravelAlignedOffset;
	// AIExtremityEnum extremity;
	// float returnIntersectionParameter;
	// float returnOtherIntersectionParameter;
	// struct MAv2 result;
	// struct CAutoPtr_GenericPavementWrapper_int_ aGenericWrapperOne;
	// struct CAutoPtr_GenericPavementWrapper_int_ aGenericWrapperArc;
	// struct CAutoPtr_GenericPavementWrapper_int_ aGenericWrapperTwo;
	// the PS2 reads the flag with lbu and tests the whole byte: normalise it (a raw byte > 1 is not a valid C++ bool)
	unsigned char bDirectionWithByte;
	memcpy(&bDirectionWithByte, &bDirectionWith, 1);
	bool bDirectionWithFlag = bDirectionWithByte != 0;
	PedestrianClass *pedestrian = inPedestrian.m_pPointer;
	PedestrianRouteClass &route = pedestrian->m_CPedestrianRoute;
	// inlined hamster::CreateObject<> template: object then the debug name lookup
	auto createObject = [](EFactoryType type) -> void * {
		void *object = (void *)hamster__CreateObject(type);
		hamster__GetFactoryName(type);
		return object;
	};
	auto noLane = []() {
		CAutoPtr_const_AI__Road__PavementLane__Class_int_ lane;
		lane.m_pPointer = nullptr;
		return lane;
	};
	auto pieceOf = [](PavementPiece *piece) {
		CAutoPtr_const_PavementPiece_int_ p;
		p.m_pPointer = piece;
		return p;
	};
	// wraps a straight section from start to end and appends it to the route
	auto addStraight = [&](MAv4 v4Start, MAv4 v4End) {
		StraightSection *straight = (StraightSection *)createObject(EFactoryType_StraightSegment);
		if (straight == nullptr) {
			return;
		}
		if (!straight->initialise(v4Start, v4End)) {
			void_hamster__SHamsterDelete d;
			d(straight);
			return;
		}
		CAutoPtr_GenericPavementWrapper_int_ aGenericWrapper;
		aGenericWrapper.m_pPointer = (GenericPavementWrapper *)createObject(EFactoryType_GenericPavement);
		if (aGenericWrapper.m_pPointer == nullptr) {
			void_hamster__SHamsterDelete d;
			d(straight);
			return;
		}
		aGenericWrapper.m_pPointer->initialise(WrappedType_Segment, pieceOf(straight), noLane(), true, 0.0f);
		route.addPathToJourneyEnd(aGenericWrapper);
	};
	EndOfPavementEnum eEndOfPavement = pedestrian->m_eEndOfPavement;
	if (eEndOfPavement == EndOfPavementTurnToSame) {
		// turn round on the spot: a half circle of radius 0.5
		TurnDirectionEnum eTurnDirection = TurnDirectionClockwise;
		GenericPavementWrapper *pCurrentPavement = route.getCurrentGenericPath().m_pPointer;
		MAv4 v4Position = pedestrian->m_pCCharacter.m_pPointer->GetPosition();
		MAreal rDontCareDistanceSquared;
		MAv4 v4ClosestNextLanePosition;
		MAreal rCurrentParameter = pCurrentPavement->closestParameter(v4Position, rDontCareDistanceSquared, v4ClosestNextLanePosition);
		MAv4 v4normalDirectionUnit = pCurrentPavement->TravelAlignedNormal(rCurrentParameter);
		float *p = AP_F4(v4Position.m_Vector);
		float *c = AP_F4(v4ClosestNextLanePosition.m_Vector);
		float *nrm = AP_F4(v4normalDirectionUnit.m_Vector);
		float side = (p[0] - c[0]) * nrm[0] + (p[1] - c[1]) * nrm[1] + (p[2] - c[2]) * nrm[2] + (p[3] - c[3]) * nrm[3];
		MAv4 v4TurnFulcrum;
		MAv4 v4End;
		float *f = AP_F4(v4TurnFulcrum.m_Vector);
		float *e = AP_F4(v4End.m_Vector);
		for (int i = 0; i < 4; i++) {
			float half = nrm[i] * 0.5f;
			float full = half * 2.0f;
			if (0.0f < side) {
				f[i] = p[i] - half;
				e[i] = p[i] - full;
			} else {
				f[i] = p[i] + half;
				e[i] = p[i] + full;
			}
		}
		if (!(0.0f < side)) {
			eTurnDirection = TurnDirectionAntiClockwise;
		}
		ChamferArc *arc = (ChamferArc *)createObject(EFactoryType_CurveSegment);
		if (arc == nullptr) {
			pedestrian->ActionReaction(eREACT_WAIT_FOREVER, 0);
			pedestrian->m_eEndOfPavement = EndOfPavementNone;
			return;
		}
		if (!arc->initialise(eTurnDirection, 0.5f, v4Position, v4End, v4TurnFulcrum)) {
			void_hamster__SHamsterDelete d;
			d(arc);
			pedestrian->m_eEndOfPavement = EndOfPavementNone;
			return;
		}
		CAutoPtr_GenericPavementWrapper_int_ aGenericWrapper;
		aGenericWrapper.m_pPointer = (GenericPavementWrapper *)createObject(EFactoryType_GenericPavement);
		if (aGenericWrapper.m_pPointer == nullptr) {
			void_hamster__SHamsterDelete d;
			d(arc);
			pedestrian->m_eEndOfPavement = EndOfPavementNone;
			return;
		}
		aGenericWrapper.m_pPointer->initialise(WrappedType_Segment, pieceOf(arc), noLane(), true, 0.0f);
		route.reverseAndAddToBeginingOfRoute(aGenericWrapper, rCurrentParameter);
		pedestrian->m_eEndOfPavement = EndOfPavementNone;
		return;
	}
	if (eEndOfPavement == EndOfPavementTurnToNext) {
		MAreal rStartParameter = 1.0f;
		if (bDirectionWithFlag) {
			rStartParameter = 0.0f;
		}
		CAutoPtr_GenericPavementWrapper_int_ pNextGenericPavement;
		pNextGenericPavement.m_pPointer = (GenericPavementWrapper *)createObject(EFactoryType_GenericPavement);
		if (pNextGenericPavement.m_pPointer == nullptr) {
			pedestrian->ActionReaction(eREACT_WAIT_FOREVER, 0);
			pedestrian->m_eEndOfPavement = EndOfPavementNone;
			return;
		}
		CAutoPtr_const_AI__Road__PavementLane__Class_int_ nextLane;
		nextLane.m_pPointer = pPavementLane;
		pNextGenericPavement.m_pPointer->initialise(WrappedType_Road, pieceOf(nullptr), nextLane, bDirectionWithFlag, rStartParameter);
		GenericPavementWrapper *pCurrentPavement = route.getCurrentGenericPath().m_pPointer;
		AIExtremityEnum extremity = pCurrentPavement->TravelAlignedSegmentExtremity();
		MAv4 v4TangentDirectionUnit = pCurrentPavement->TravelAlignedTangent(extremity);
		MAv4 v4NormalDirectionUnit = pCurrentPavement->TravelAlignedNormal(extremity);
		MAv4 v4PavementExtremityPosition = pCurrentPavement->position(extremity);
		AIExtremityEnum eExtremity = (AIExtremityEnum)(pNextGenericPavement.m_pPointer->TravelAlignedSegmentExtremity() == AIExtremityStart);
		MAv4 v4NextTangentDirectionUnit = pNextGenericPavement.m_pPointer->TravelAlignedTangent(eExtremity);
		MAv4 v4NextNormalDirectionUnit = pNextGenericPavement.m_pPointer->TravelAlignedNormal(eExtremity);
		MAv4 v4NextPavementExtremityPosition = pNextGenericPavement.m_pPointer->position(eExtremity);
		float *t1 = AP_F4(v4TangentDirectionUnit.m_Vector);
		float *n1 = AP_F4(v4NormalDirectionUnit.m_Vector);
		float *p1 = AP_F4(v4PavementExtremityPosition.m_Vector);
		float *t2 = AP_F4(v4NextTangentDirectionUnit.m_Vector);
		float *n2 = AP_F4(v4NextNormalDirectionUnit.m_Vector);
		float *p2 = AP_F4(v4NextPavementExtremityPosition.m_Vector);
		float tangentDot = t1[0] * t2[0] + t1[1] * t2[1] + t1[2] * t2[2] + t1[3] * t2[3];
		float gap[4];
		for (int i = 0; i < 4; i++) {
			gap[i] = p2[i] - p1[i];
		}
		bool straightJoin = 0.9f < fabsf(tangentDot);
		if (!straightJoin) {
			straightJoin = gap[0] * gap[0] + gap[1] * gap[1] + gap[2] * gap[2] + gap[3] * gap[3] < BITCAST(float, 0x3727c5acu);
		}
		if (straightJoin) {
			addStraight(v4PavementExtremityPosition, v4NextPavementExtremityPosition);
		} else {
			float normalDot = n1[0] * t2[0] + n1[1] * t2[1] + n1[2] * t2[2] + n1[3] * t2[3];
			TurnDirectionEnum eTurnDirection;
			MAv4 v4OffsetExtremity;
			MAv4 v4NextOffsetExtremity;
			float *o1 = AP_F4(v4OffsetExtremity.m_Vector);
			float *o2 = AP_F4(v4NextOffsetExtremity.m_Vector);
			if (0.0f < normalDot) {
				eTurnDirection = TurnDirectionAntiClockwise;
				for (int i = 0; i < 4; i++) {
					o1[i] = p1[i] + n1[i];
					o2[i] = p2[i] + n2[i];
				}
			} else {
				eTurnDirection = TurnDirectionClockwise;
				for (int i = 0; i < 4; i++) {
					o1[i] = p1[i] - n1[i];
					o2[i] = p2[i] - n2[i];
				}
			}
			MAreal rRadius = 0.0f;
			bool bIncludeStraightTwo = false;
			bool bIncludeStraightOne = false;
			bool bLongArc = false;
			MAv4 v4TurnFulcrum;
			MAv4 v4StraightOneJoinArcPosition;
			MAv4 v4ArcJoinStraightTwoPosition;
			AP_SET4(v4TurnFulcrum.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
			AP_SET4(v4StraightOneJoinArcPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
			AP_SET4(v4ArcJoinStraightTwoPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
			float *fulcrum = AP_F4(v4TurnFulcrum.m_Vector);
			float *join1 = AP_F4(v4StraightOneJoinArcPosition.m_Vector);
			float *join2 = AP_F4(v4ArcJoinStraightTwoPosition.m_Vector);
			if (pCurrentPavement->eRoadSegmentType == WrappedType_Road) {
				AI__Road__PavementLane__Class *lane = pCurrentPavement->pPavementLane.m_pPointer;
				MAv2 offset = lane->offsetPosition();
				float rTravelAlignedOffset = offset.m_Vector.v[0];
				if (pCurrentPavement->m_bDirectionWith) {
					rTravelAlignedOffset = -rTravelAlignedOffset;
				}
				bool insideOfTurn = (eTurnDirection == TurnDirectionClockwise && rTravelAlignedOffset < 0.0f)
				                 || (eTurnDirection == TurnDirectionAntiClockwise && 0.0f < rTravelAlignedOffset);
				if (insideOfTurn && lane->roadPtr()->m_junctionExitArraySizeArray[extremity] < 3) {
					// arc between the two pavement ends, centred where the normals meet
					bLongArc = true;
					MAv2 difference;
					difference.m_Vector.v[0] = p1[0] - p2[0];
					difference.m_Vector.v[1] = p1[2] - p2[2];
					MAv2 lineDirection;
					lineDirection.m_Vector.v[0] = n1[0];
					lineDirection.m_Vector.v[1] = n1[2];
					MAv2 otherLineDirection;
					otherLineDirection.m_Vector.v[0] = n2[0];
					otherLineDirection.m_Vector.v[1] = n2[2];
					v4StraightOneJoinArcPosition = v4PavementExtremityPosition;
					v4ArcJoinStraightTwoPosition = v4NextPavementExtremityPosition;
					float returnIntersectionParameter;
					float returnOtherIntersectionParameter;
					AI__intersectNonParallelLines(difference, lineDirection, otherLineDirection, returnIntersectionParameter, returnOtherIntersectionParameter);
					float d[4];
					for (int i = 0; i < 4; i++) {
						fulcrum[i] = p1[i] + n1[i] * returnIntersectionParameter;
						d[i] = fulcrum[i] - p1[i];
					}
					rRadius = sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2] + d[3] * d[3]);
				}
			}
			if (!bLongArc) {
				// unit radius arc between the offset pavement lines, straights either side
				MAv2 difference;
				difference.m_Vector.v[0] = o1[0] - o2[0];
				difference.m_Vector.v[1] = o1[2] - o2[2];
				MAv2 lineDirection;
				lineDirection.m_Vector.v[0] = t1[0];
				lineDirection.m_Vector.v[1] = t1[2];
				MAv2 otherLineDirection;
				otherLineDirection.m_Vector.v[0] = t2[0];
				otherLineDirection.m_Vector.v[1] = t2[2];
				bIncludeStraightTwo = true;
				bIncludeStraightOne = true;
				float returnIntersectionParameter;
				float returnOtherIntersectionParameter;
				AI__intersectNonParallelLines(difference, lineDirection, otherLineDirection, returnIntersectionParameter, returnOtherIntersectionParameter);
				if (returnIntersectionParameter < BITCAST(float, 0x3727c5acu)) {
					bIncludeStraightOne = false;
				}
				if (BITCAST(float, 0xb727c5acu) < returnOtherIntersectionParameter) {
					bIncludeStraightTwo = false;
				}
				rRadius = 1.0f;
				for (int i = 0; i < 4; i++) {
					float along = t1[i] * returnIntersectionParameter;
					join1[i] = p1[i] + along;
					fulcrum[i] = o1[i] + along;
					join2[i] = p2[i] + t2[i] * returnOtherIntersectionParameter;
				}
			}
			if (bIncludeStraightOne) {
				addStraight(v4PavementExtremityPosition, v4StraightOneJoinArcPosition);
			}
			ChamferArc *arc = (ChamferArc *)createObject(EFactoryType_CurveSegment);
			if (arc != nullptr) {
				if (arc->initialise(eTurnDirection, rRadius, v4StraightOneJoinArcPosition, v4ArcJoinStraightTwoPosition, v4TurnFulcrum)) {
					CAutoPtr_GenericPavementWrapper_int_ aGenericWrapperArc;
					aGenericWrapperArc.m_pPointer = (GenericPavementWrapper *)createObject(EFactoryType_GenericPavement);
					if (aGenericWrapperArc.m_pPointer == nullptr) {
						void_hamster__SHamsterDelete d;
						d(arc);
					} else {
						aGenericWrapperArc.m_pPointer->initialise(WrappedType_Segment, pieceOf(arc), noLane(), true, 0.0f);
						route.addPathToJourneyEnd(aGenericWrapperArc);
					}
				} else {
					void_hamster__SHamsterDelete d;
					d(arc);
				}
			}
			if (bIncludeStraightTwo) {
				addStraight(v4ArcJoinStraightTwoPosition, v4NextPavementExtremityPosition);
			}
		}
		route.addPathToJourneyEnd(pNextGenericPavement);
		pedestrian->m_eEndOfPavement = EndOfPavementNone;
		return;
	}
	if (eEndOfPavement != EndOfPavementTurnToNext_Crossing) {
		pedestrian->m_eEndOfPavement = EndOfPavementNone;
		return;
	}
	MAreal rStartParameter = 1.0f;
	if (bDirectionWithFlag) {
		rStartParameter = 0.0f;
	}
	CAutoPtr_GenericPavementWrapper_int_ pNextGenericPavement;
	pNextGenericPavement.m_pPointer = (GenericPavementWrapper *)createObject(EFactoryType_GenericPavement);
	if (pNextGenericPavement.m_pPointer != nullptr) {
		CAutoPtr_const_AI__Road__PavementLane__Class_int_ nextLane;
		nextLane.m_pPointer = pPavementLane;
		pNextGenericPavement.m_pPointer->initialise(WrappedType_Road, pieceOf(nullptr), nextLane, bDirectionWithFlag, rStartParameter);
		GenericPavementWrapper *pCurrentPavement = route.getCurrentGenericPath().m_pPointer;
		MAv4 v4PavementExtremityPosition = pCurrentPavement->position(pCurrentPavement->TravelAlignedSegmentExtremity());
		AIExtremityEnum eExtremity = (AIExtremityEnum)(pNextGenericPavement.m_pPointer->TravelAlignedSegmentExtremity() == AIExtremityStart);
		MAv4 v4NextPavementExtremityPosition = pNextGenericPavement.m_pPointer->position(eExtremity);
		// a straight across the road
		StraightSection *straight = (StraightSection *)createObject(EFactoryType_StraightSegment);
		if (straight != nullptr) {
			if (!straight->initialise(v4PavementExtremityPosition, v4NextPavementExtremityPosition)) {
				void_hamster__SHamsterDelete d;
				d(straight);
			} else {
				CAutoPtr_GenericPavementWrapper_int_ aGenericWrapper;
				aGenericWrapper.m_pPointer = (GenericPavementWrapper *)createObject(EFactoryType_GenericPavement);
				if (aGenericWrapper.m_pPointer == nullptr) {
					void_hamster__SHamsterDelete d;
					d(straight);
				} else {
					aGenericWrapper.m_pPointer->initialise(WrappedType_Segment, pieceOf(straight), noLane(), true, 0.0f);
					if (aGenericWrapper.m_pPointer == nullptr) {
						void_hamster__SHamsterDelete d;
						d((GenericPavementWrapper *)nullptr);
						void_hamster__SHamsterDelete d2;
						d2(straight);
					} else {
						route.addPathToJourneyEnd(aGenericWrapper);
					}
				}
			}
		}
		route.addPathToJourneyEnd(pNextGenericPavement);
	}
	pedestrian->m_eEndOfPavement = EndOfPavementNone;
}

// 0x1556a8 AIPedestrianManager::PlayCharacterSound
void AIPedestrianManager::PlayCharacterSound(struct CAutoPtr_PedestrianClass_int_ pPedestrian, uint category) {
	if (!m_bAllowPlayingAudio) {
		return;
	}
	float now = (float)((CGameTime *)_7hamster_g_aSingletons[ESingletonType_Time])->m_nGameFrame * 0.008333334f;
	if (!(m_rParrallelAudioTime < now)) {
		return;
	}
	CCharacterSoundManager *soundManager = (CCharacterSoundManager *)_7hamster_g_aSingletons[ESingletonType_CharacterSoundManager];
	CAutoPtr_const_IMovingObject_int_ pedestrianCharacter;
	pedestrianCharacter.m_pPointer = pPedestrian.m_pPointer->m_pCCharacter.m_pPointer;
	if (soundManager->IsCharacterPlayingSound(pedestrianCharacter)) {
		return;
	}
	// find a free slot among the pedestrians currently allowed to play sounds
	bool foundSlot = false;
	uint index = 0;
	do {
		PedestrianClass *playing = m_pPedestriansPlayingAudioArray[index].m_pPointer;
		if (playing == nullptr) {
			foundSlot = true;
			break;
		}
		CAutoPtr_const_IMovingObject_int_ playingCharacter;
		playingCharacter.m_pPointer = playing->m_pCCharacter.m_pPointer;
		bool slotFree = false;
		if (!soundManager->IsCharacterPlayingSound(playingCharacter)) {
			slotFree = m_rSequentialAudioTime[index] < now;
		}
		if (slotFree) {
			foundSlot = true;
			break;
		}
		index++;
	} while (index < 3);
	if (foundSlot) {
		m_pPedestriansPlayingAudioArray[index].m_pPointer = pPedestrian.m_pPointer;
		CAutoPtr_const_CCharacter_int_ pedestrianCCharacter;
		pedestrianCCharacter.m_pPointer = pPedestrian.m_pPointer->m_pCCharacter.m_pPointer;
		soundManager->PlayCharacterSound(pedestrianCCharacter, category);
		m_rSequentialAudioTime[index] = now + 2.0f;
		m_rParrallelAudioTime = now + 0.5f;
	}
}

// 0x155820 AIPedestrianManager::registerCharacter
bool AIPedestrianManager::registerCharacter(struct CAutoPtr_CCharacter_int_ pCCharacter) {
	if (pCCharacter.m_pPointer == nullptr) {
		return false;
	}
	ECharacterRoles role = pCCharacter.m_pPointer->GetRole();
	if (role != eCharacterRole_Civilian && role != eCharacterRole_Cop) {
		return false;
	}
	// already registered?
	for (uint slot = 0; slot < 0x20; slot++) {
		if (m_pCCharacterLODPedestrians[slot].m_pPointer == pCCharacter.m_pPointer) {
			return true;
		}
	}
	// take the first free slot
	for (uint slot = 0; slot < 0x20; slot++) {
		if (m_pCCharacterLODPedestrians[slot].m_pPointer == nullptr) {
			m_pCCharacterLODPedestrians[slot].m_pPointer = pCCharacter.m_pPointer;
			return true;
		}
	}
	return false;
}

// 0x155908 AIPedestrianManager::PromoteCharacterToPedestrian
struct CAutoPtr_PedestrianClass_int_ AIPedestrianManager::PromoteCharacterToPedestrian(struct CAutoPtr_CCharacter_int_ pInCharacter) {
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
}

// 0x155b48 AIPedestrianManager::createPedestrian
struct CAutoPtr_PedestrianClass_int_ AIPedestrianManager::createPedestrian(struct CAutoPtr_CCharacter_int_ pInCharacter, struct CAutoPtr_const_PavementPiece_int_ pPavementSegment, struct AI__Road__PavementLane__Class *pInAIRoadPavemetLane, MAreal rInLaneParameter, bool bInDirectionWith, MAreal rInTrackOffset, uint8 childOf) {
	CAutoPtr_PedestrianClass_int_ none;
	none.m_pPointer = nullptr;
	if (m_tPedestrian.m_size == 0x20) {
		// full: make room by deleting the least significant pedestrian
		MAreal score;
		CAutoPtr_PedestrianClass_int_ toDelete = GetLeastSignificantPedestrian(true, score);
		if (toDelete.m_pPointer == nullptr) {
			return none;
		}
		if (!requestDeletion(toDelete)) {
			return none;
		}
	}
	ECharacterRoles role = pInCharacter.m_pPointer->GetRole();
	if (role != eCharacterRole_Civilian && role != eCharacterRole_Cop) {
		return none;
	}
	PedestrianClass *pedestrian = (PedestrianClass *)hamster__CreateObject(EFactoryType_AIPedestrian);
	hamster__GetFactoryName(EFactoryType_AIPedestrian); // inlined hamster::CreateObject<> template (debug name lookup)
	if (pedestrian == nullptr) {
		return none;
	}
	ePedestrianPersonality personality;
	if (role == eCharacterRole_Cop) {
		personality = ePEDESTRIAN_PERSONALITY_COPPA;
	} else {
		ECharacterType characterType = pInCharacter.m_pPointer->GetCharacterType();
		uint32 categoryFlags = ((CCharacterCategoryManager *)_7hamster_g_aSingletons[0x72])->GetCharacterCategoryFlags(characterType);
		personality = (categoryFlags & 8) != 0 ? ePEDESTRIAN_PERSONALITY_AGRESSIVE : ePEDESTRIAN_PERSONALITY_NONE;
	}
	if (pPavementSegment.m_pPointer == nullptr) {
		CAutoPtr_const_PavementPiece_int_ noPavement;
		noPavement.m_pPointer = nullptr;
		pedestrian->initialise(pInCharacter, noPavement, pInAIRoadPavemetLane, rInLaneParameter, bInDirectionWith, rInTrackOffset, childOf, personality, ePEDESTRIAN_ACTION_NONE);
	} else {
		pedestrian->initialise(pInCharacter, pPavementSegment, nullptr, rInLaneParameter, bInDirectionWith, rInTrackOffset, childOf, personality, ePEDESTRIAN_ACTION_NONE);
	}
	if (m_tPedestrian.m_size < 0x20) {
		m_tPedestrian.m_array[m_tPedestrian.m_size].m_pPointer = pedestrian;
		m_tPedestrian.m_size = m_tPedestrian.m_size + 1;
	} else {
		// look for a free slot: find(begin(), end(), nullptr). The PS2 iterator maths is 32-bit and
		// the element count comes from a signed byte difference.
		int32 byteCount = (int32)((uint32)m_tPedestrian.m_size << 2);
		size_t count = byteCount > 0 ? (size_t)(byteCount >> 2) : 0;
		size_t slot = 0;
		while (slot < count && m_tPedestrian.m_array[slot].m_pPointer != nullptr) {
			slot++;
		}
		if (slot == count) {
			void_hamster__SHamsterDelete deleter;
			deleter(pedestrian);
			return none;
		}
		m_tPedestrian.m_array[slot].m_pPointer = pedestrian;
	}
	CAutoPtr_PedestrianClass_int_ created;
	created.m_pPointer = pedestrian;
	return created;
}

// 0x155d78 AIPedestrianManager::GetLeastSignificantPedestrian
struct CAutoPtr_PedestrianClass_int_ AIPedestrianManager::GetLeastSignificantPedestrian(bool bConsiderAll, MAreal &rReturnScore) {
	CAutoPtr_PedestrianClass_int_ leastSignificant;
	leastSignificant.m_pPointer = nullptr;
	float lowestScore = 9999999.0f;
	MAm4 cameraMatrix = GameCamera::GetInstance()->GetCameraMatrix();
	for (size_t index = 0; index < m_tPedestrian.m_size; index++) {
		PedestrianClass *pedestrian = m_tPedestrian.m_array[index].m_pPointer;
		if (pedestrian == nullptr) {
			continue;
		}
		CCharacter *character = pedestrian->m_pCCharacter.m_pPointer;
		if (!bConsiderAll) {
			// cops and child pedestrians are not candidates
			if (character->GetRole() == eCharacterRole_Cop || pedestrian->m_childOf != 0) {
				continue;
			}
		}
		MAv4 characterPosition = character->GetPosition();
		MAv4 cameraToCharacter;
		float dx = AP_F4(characterPosition.m_Vector)[0] - AP_F4(cameraMatrix.m_Matrix.col[3])[0];
		float dy = AP_F4(characterPosition.m_Vector)[1] - AP_F4(cameraMatrix.m_Matrix.col[3])[1];
		float dz = AP_F4(characterPosition.m_Vector)[2] - AP_F4(cameraMatrix.m_Matrix.col[3])[2];
		float dw = AP_F4(characterPosition.m_Vector)[3] - AP_F4(cameraMatrix.m_Matrix.col[3])[3];
		AP_SET4(cameraToCharacter.m_Vector, dx, dy, dz, dw);
		MAv4 cameraFacing;
		AP_SET4(cameraFacing.m_Vector, 0.0f - AP_F4(cameraMatrix.m_Matrix.col[2])[0], 0.0f - AP_F4(cameraMatrix.m_Matrix.col[2])[1],
			0.0f - AP_F4(cameraMatrix.m_Matrix.col[2])[2], (1.0f - AP_F4(cameraMatrix.m_Matrix.col[2])[3]) - 1.0f);
		MAv4 cameraPosition;
		AP_COPY4(cameraPosition.m_Vector, cameraMatrix.m_Matrix.col[3]);
		MAreal score = PedestrianSignificanceScore(cameraPosition, cameraFacing, characterPosition, cameraToCharacter, dx * dx + dy * dy + dz * dz + dw * dw, false);
		if (score < lowestScore) {
			leastSignificant.m_pPointer = pedestrian;
			rReturnScore = score;
			lowestScore = score;
		}
	}
	return leastSignificant;
}

// 0x155f28 AIPedestrianManager::PedestrianManagerCharacterTypeSignificance
void AIPedestrianManager::PedestrianManagerCharacterTypeSignificance(struct fuz__fixed_map_d4__assets__character__type__float__16__less_d4__assets__character__type___ri__fuz_container_failure_policy_ &cTypeScoreMap) {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv4 mav4CameraPosition;
	// struct MAv4 mav4CameraFacingVector;
	// struct GameCamera *pCameraInstance;
	// struct CAutoPtr_PedestrianClass_int_ *itCurrent;
	// size_t s;
	// struct fixed_list_node_pointers *new_back;
	// struct fixed_list_node_pointers *p;
	// uint128_t t1;
	// uint128_t t2;
	// struct MAm4 m4CameraMatrix;
	// MAreal dummy;
	// uint index;
	// ECharacterType eType;
	// size_t index;
	// struct MAv4 v4CharacterPosition;
	// struct fixed_list_const_iterator_fuz__fixed_node_allocator_AI__Cop__Character__Class_48_fuz__fixed_list_node_pointers_ri__fuz_container_failure_policy___ AICopCharacterListIterator;
	// inlined cTypeScoreMap.clear(): pop_back once per element present at the start
	auto &list = cTypeScoreMap.m_list;
	for (size_t s = list.m_allocator.m_size - 1; s != (size_t)-1; s--) {
		fixed_list_node_pointers *p = list.m_end.prev;
		fixed_list_node_pointers *new_back = p->prev;
		p->prev = list.m_allocator.m_next_free;
		list.m_allocator.m_next_free = p;
		list.m_allocator.m_num_freed = list.m_allocator.m_num_freed + 1;
		list.m_allocator.m_size = list.m_allocator.m_size - 1;
		new_back->next = &list.m_end;
		list.m_end.prev = new_back;
	}
	MAv4 mav4CameraFacingVector;
	AP_SET4(mav4CameraFacingVector.m_Vector, 0.0f, 0.0f, 1.0f, 0.0f);
	MAv4 mav4CameraPosition;
	AP_SET4(mav4CameraPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	GameCamera *pCameraInstance = GameCamera::GetInstance();
	if (pCameraInstance != nullptr) {
		MAm4 m4CameraMatrix = pCameraInstance->GetCameraMatrix();
		float *f = AP_F4(mav4CameraFacingVector.m_Vector);
		for (int i = 0; i < 4; i++) {
			f[i] = AP_F4(m4CameraMatrix.m_Matrix.col[2])[i] * -1.0f;
		}
		memcpy(&mav4CameraPosition, &m4CameraMatrix.m_Matrix.col[3], sizeof(MAv4));
	}
	auto score = [&](CCharacter *character, bool bInCar) -> MAreal {
		MAv4 v4CharacterPosition = character->GetPosition();
		MAv4 v4CameraToCharacterVector;
		float *c = AP_F4(v4CharacterPosition.m_Vector);
		float *p = AP_F4(mav4CameraPosition.m_Vector);
		float *d = AP_F4(v4CameraToCharacterVector.m_Vector);
		for (int i = 0; i < 4; i++) {
			d[i] = c[i] - p[i];
		}
		MAreal distanceSquared = d[0] * d[0] + d[1] * d[1] + d[2] * d[2] + d[3] * d[3];
		return PedestrianSignificanceScore(mav4CameraPosition, mav4CameraFacingVector, v4CharacterPosition, v4CameraToCharacterVector, distanceSquared, bInCar);
	};
	for (uint index = 0; index < 32; index++) {
		CCharacter *character = m_pCCharacterLODPedestrians[index].m_pPointer;
		if (character != nullptr) {
			ECharacterType eType = character->GetCharacterType();
			cTypeScoreMap[eType] = 0.0f;
		}
	}
	for (size_t index = 0; index < m_tPedestrian.m_size; index++) {
		PedestrianClass *pedestrian = m_tPedestrian.m_array[index].m_pPointer;
		if (pedestrian != nullptr && pedestrian->m_pCCharacter.m_pPointer != nullptr) {
			ECharacterType eType = pedestrian->m_pCCharacter.m_pPointer->GetCharacterType();
			cTypeScoreMap[eType] = 0.0f;
		}
	}
	for (uint index = 0; index < 32; index++) {
		CCharacter *character = m_pCCharacterLODPedestrians[index].m_pPointer;
		if (character != nullptr) {
			MAreal result = score(character, true);
			ECharacterType eType = character->GetCharacterType();
			MAreal &entry = cTypeScoreMap[eType];
			entry = entry + result;
		}
	}
	for (size_t index = 0; index < m_tPedestrian.m_size; index++) {
		PedestrianClass *pedestrian = m_tPedestrian.m_array[index].m_pPointer;
		if (pedestrian == nullptr) {
			continue;
		}
		CCharacter *character = pedestrian->m_pCCharacter.m_pPointer;
		if (character != nullptr) {
			MAreal result = score(character, false);
			ECharacterType eType = character->GetCharacterType();
			MAreal &entry = cTypeScoreMap[eType];
			entry = entry + result;
		}
	}
	// cops count twice
	fixed_list_node_pointers *end = &_Q22AI3Cop_manager.m_characterList.m_end;
	for (fixed_list_node_pointers *node = end->next; node != end; node = node->next) {
		CCharacter *character = static_cast<fixed_node_AI__Cop__Character__Class_fuz__fixed_list_node_pointers_ *>(node)->value.m_cCharacterPtr;
		MAreal result = score(character, false);
		ECharacterType eType = character->GetCharacterType();
		MAreal &entry = cTypeScoreMap[eType];
		entry = entry + (result + result);
	}
}

// 0x156328 AIPedestrianManager::PedestrianSignificanceScore
MAreal AIPedestrianManager::PedestrianSignificanceScore(struct CAutoPtr_CCharacter_int_ pCCharacter, bool bInCar) {
	MAv4 cameraFacing;
	MAv4 cameraPosition;
	AP_SET4(cameraFacing.m_Vector, 0.0f, 0.0f, 1.0f, 0.0f);
	AP_SET4(cameraPosition.m_Vector, 0.0f, 0.0f, 0.0f, 1.0f);
	GameCamera *camera = GameCamera::GetInstance();
	if (camera != nullptr) {
		MAm4 cameraMatrix = camera->GetCameraMatrix();
		AP_F4(cameraFacing.m_Vector)[0] = AP_F4(cameraMatrix.m_Matrix.col[2])[0] * -1.0f;
		AP_F4(cameraFacing.m_Vector)[1] = AP_F4(cameraMatrix.m_Matrix.col[2])[1] * -1.0f;
		AP_F4(cameraFacing.m_Vector)[2] = AP_F4(cameraMatrix.m_Matrix.col[2])[2] * -1.0f;
		AP_F4(cameraFacing.m_Vector)[3] = AP_F4(cameraMatrix.m_Matrix.col[2])[3] * -1.0f;
		AP_COPY4(cameraPosition.m_Vector, cameraMatrix.m_Matrix.col[3]);
	}
	if (pCCharacter.m_pPointer == nullptr) {
		return 9.0f;
	}
	MAv4 characterPosition = pCCharacter.m_pPointer->GetPosition();
	MAv4 cameraToCharacter;
	AP_F4(cameraToCharacter.m_Vector)[0] = AP_F4(characterPosition.m_Vector)[0] - AP_F4(cameraPosition.m_Vector)[0];
	AP_F4(cameraToCharacter.m_Vector)[1] = AP_F4(characterPosition.m_Vector)[1] - AP_F4(cameraPosition.m_Vector)[1];
	AP_F4(cameraToCharacter.m_Vector)[2] = AP_F4(characterPosition.m_Vector)[2] - AP_F4(cameraPosition.m_Vector)[2];
	AP_F4(cameraToCharacter.m_Vector)[3] = AP_F4(characterPosition.m_Vector)[3] - AP_F4(cameraPosition.m_Vector)[3];
	float distanceSquared = AP_F4(cameraToCharacter.m_Vector)[0] * AP_F4(cameraToCharacter.m_Vector)[0] +
		AP_F4(cameraToCharacter.m_Vector)[1] * AP_F4(cameraToCharacter.m_Vector)[1] +
		AP_F4(cameraToCharacter.m_Vector)[2] * AP_F4(cameraToCharacter.m_Vector)[2] +
		AP_F4(cameraToCharacter.m_Vector)[3] * AP_F4(cameraToCharacter.m_Vector)[3];
	MAreal score = PedestrianSignificanceScore(cameraPosition, cameraFacing, characterPosition, cameraToCharacter, distanceSquared, bInCar);
	return score - (1.0f - 1.0f / distanceSquared);
}

// 0x156458 AIPedestrianManager::requestDeletion
bool AIPedestrianManager::requestDeletion(struct CAutoPtr_PedestrianClass_int_ &pPedestrian) {
	PedestrianClass *pedestrian = pPedestrian.m_pPointer;
	if (pedestrian == nullptr) {
		return false;
	}
	CAutoPtr_CCharacter_int_ character;
	character.m_pPointer = pedestrian->m_pCCharacter.m_pPointer;
	if (character.m_pPointer == nullptr) {
		return false;
	}
	uint8 childOf = pedestrian->m_childOf;
	if (!unregisterCharacter(character)) {
		return false;
	}
	if (childOf != 0) {
		ICharacter *characterToRemove = character.m_pPointer;
		AIManagerCharacterDelete(characterToRemove);
	}
	CAutoPtr_const_ICharacter_int_ toDelete;
	toDelete.m_pPointer = character.m_pPointer;
	((CCharacterManager *)_7hamster_g_aSingletons[0x71])->DeleteObject(toDelete);
	return true;
}

// 0x1564f0 AIPedestrianManager::unregisterCharacter
bool AIPedestrianManager::unregisterCharacter(struct CAutoPtr_CCharacter_int_ &pInCharacter) {
	bool foundAndRemoved = false;
	for (uint slot = 0; slot < 0x20; slot++) {
		if (m_pCCharacterLODPedestrians[slot].m_pPointer != nullptr && pInCharacter.m_pPointer == m_pCCharacterLODPedestrians[slot].m_pPointer) {
			m_pCCharacterLODPedestrians[slot].m_pPointer = nullptr;
			foundAndRemoved = true;
		}
	}
	for (size_t index = 0; index < m_tPedestrian.m_size; index++) {
		PedestrianClass *pedestrian = m_tPedestrian.m_array[index].m_pPointer;
		if (pedestrian == nullptr || pedestrian->m_pCCharacter.m_pPointer != pInCharacter.m_pPointer) {
			continue;
		}
		if (pedestrian->m_childOf == 0) {
			((CCharacterTargetManager *)_7hamster_g_aSingletons[0x73])->Notify_Deletion(pedestrian, ETarget_Pedestrian);
		}
		if (pPreviousTargetedPedestrian.m_pPointer == pedestrian) {
			pPreviousTargetedPedestrian.m_pPointer = nullptr;
		}
		residentAreaGetSingleton()->residentAreaRemoveResidentAreaDependant(pedestrian, this);
		for (uint slot = 0; slot < 3; slot++) {
			PedestrianClass *playing = m_pPedestriansPlayingAudioArray[slot].m_pPointer;
			if (playing != nullptr && playing->m_pCCharacter.m_pPointer == pInCharacter.m_pPointer) {
				m_pPedestriansPlayingAudioArray[slot].m_pPointer = nullptr;
			}
		}
		pedestrian->release();
		void_hamster__SHamsterDelete deleter;
		deleter(pedestrian);
		m_tPedestrian.m_array[index].m_pPointer = nullptr;
		return true;
	}
	return foundAndRemoved;
}

// 0x156648 AIPedestrianManager::RegisterBeingShot
void AIPedestrianManager::RegisterBeingShot(struct ICharacter *hitPedestrian, struct CAutoPtr_ICharacter_int_ perpetrator) {
	if (hitPedestrian == nullptr) {
		return;
	}
	for (size_t index = 0; index < m_tPedestrian.m_size; index++) {
		PedestrianClass *pedestrian = m_tPedestrian.m_array[index].m_pPointer;
		if (pedestrian == nullptr || pedestrian->m_pCCharacter.m_pPointer != hitPedestrian) {
			continue;
		}
		if (perpetrator.m_pPointer != nullptr) {
			hitPedestrian->GetActualTarget().m_pPointer->SetAsCharacter(perpetrator);
		}
		uint16 stateOfMind = pedestrian->m_ui16StateOfMind;
		pedestrian->m_ui16StateOfMind = stateOfMind | 0x40;
		if (stateOfMind != pedestrian->m_ui16StateOfMind) {
			pedestrian->ActionReaction(eREACT_NONE, 0);
		}
		return;
	}
}

// 0x156718 AIPedestrianManager::RegisterBeingMeleed
void AIPedestrianManager::RegisterBeingMeleed(struct ICharacter *hitPedestrian, struct CAutoPtr_ICharacter_int_ perpetrator) {
	if (hitPedestrian == nullptr) {
		return;
	}
	for (size_t index = 0; index < m_tPedestrian.m_size; index++) {
		PedestrianClass *pedestrian = m_tPedestrian.m_array[index].m_pPointer;
		if (pedestrian == nullptr || pedestrian->m_pCCharacter.m_pPointer != hitPedestrian) {
			continue;
		}
		if (perpetrator.m_pPointer != nullptr) {
			hitPedestrian->GetActualTarget().m_pPointer->SetAsCharacter(perpetrator);
		}
		uint16 stateOfMind = pedestrian->m_ui16StateOfMind;
		pedestrian->m_ui16StateOfMind = stateOfMind | 0x10;
		if (stateOfMind != pedestrian->m_ui16StateOfMind) {
			pedestrian->ActionReaction(eREACT_NONE, 0);
		}
		return;
	}
}

// 0x1567e8 AIPedestrianManager::RegisterHitByCar
void AIPedestrianManager::RegisterHitByCar(struct ICharacter *hitPedestrian, struct MAv4 *relative_position, struct CAutoPtr_IVehicle_int_ piVehicle) {
	if (hitPedestrian == nullptr) {
		return;
	}
	for (size_t index = 0; index < m_tPedestrian.m_size; index++) {
		PedestrianClass *pedestrian = m_tPedestrian.m_array[index].m_pPointer;
		if (pedestrian == nullptr || pedestrian->m_pCCharacter.m_pPointer != hitPedestrian) {
			continue;
		}
		CAutoPtr_CTarget_int_ target = hitPedestrian->GetActualTarget();
		if (piVehicle.m_pPointer == nullptr) {
			target.m_pPointer->SetAsPosition(*relative_position);
		} else {
			CAutoPtr_ICharacter_int_ driver = piVehicle.m_pPointer->GetDriver();
			if (driver.m_pPointer == nullptr) {
				target.m_pPointer->SetAsPosition(*relative_position);
			} else {
				target.m_pPointer->SetAsCharacter(driver);
			}
		}
		uint16 stateOfMind = pedestrian->m_ui16StateOfMind;
		pedestrian->m_ui16StateOfMind = stateOfMind | 0x100;
		if (stateOfMind != pedestrian->m_ui16StateOfMind) {
			pedestrian->ActionReaction(eREACT_NONE, 0);
		}
		return;
	}
}

// 0x156930 AIPedestrianManager::RegisterShotFired
void AIPedestrianManager::RegisterShotFired(struct MAv4 fromPosition) {
	if (m_tShotRegister.m_size == 0x10) {
		// the register is full: drop the oldest shot
		for (size_t index = 0; index < m_tShotRegister.m_size - 1; index++) {
			memcpy(&m_tShotRegister.m_array[index], &m_tShotRegister.m_array[index + 1], sizeof(MAv4));
		}
		m_tShotRegister.m_size = m_tShotRegister.m_size - 1;
	}
	// PS2 address maths is 32-bit: array + size * 16 wraps
	memcpy(&m_tShotRegister.m_array[(uint32)(m_tShotRegister.m_size << 4) >> 4], &fromPosition, sizeof(MAv4));
	m_tShotRegister.m_size = m_tShotRegister.m_size + 1;
	AdjustPingTime((int16)0xff88, (int16)0xfd44);
}

// 0x1569d8 AIPedestrianManager::RegisterExplosion
void AIPedestrianManager::RegisterExplosion(struct MAv4 position) {
	// register a shot at each side of the explosion
	float x = AP_F4(position.m_Vector)[0];
	float y = AP_F4(position.m_Vector)[1];
	float z = AP_F4(position.m_Vector)[2];
	MAv4 fromPosition;
	AP_SET4(fromPosition.m_Vector, x + 25.0f, y, z, 1.0f);
	RegisterShotFired(fromPosition);
	AP_SET4(fromPosition.m_Vector, x - 25.0f, y, z, 1.0f);
	RegisterShotFired(fromPosition);
	AP_SET4(fromPosition.m_Vector, x, y, z + 25.0f, 1.0f);
	RegisterShotFired(fromPosition);
	AP_SET4(fromPosition.m_Vector, x, y, z - 25.0f, 1.0f);
	RegisterShotFired(fromPosition);
	AP_SET4(fromPosition.m_Vector, x, y, z, 1.0f);
	RegisterShotFired(fromPosition);
}

// 0x156af0 AIPedestrianManager::GetXNearestPedestrians
uint8 AIPedestrianManager::GetXNearestPedestrians(struct MAv4 v4Position, struct CAutoPtr_PedestrianClass_int_ *RETURNListPointer, uint8 MaximumReturnNumber, MAreal rRadiusSquared) {
	if (MaximumReturnNumber == 0) {
		return 0;
	}
	uint count = 0;
	for (size_t index = 0; index < m_tPedestrian.m_size; index++) {
		PedestrianClass *pedestrian = m_tPedestrian.m_array[index].m_pPointer;
		if (pedestrian == nullptr) {
			continue;
		}
		MAv4 pedestrianPosition = pedestrian->m_pCCharacter.m_pPointer->GetPosition();
		float dx = AP_F4(pedestrianPosition.m_Vector)[0] - AP_F4(v4Position.m_Vector)[0];
		float dy = AP_F4(pedestrianPosition.m_Vector)[1] - AP_F4(v4Position.m_Vector)[1];
		float dz = AP_F4(pedestrianPosition.m_Vector)[2] - AP_F4(v4Position.m_Vector)[2];
		float dw = AP_F4(pedestrianPosition.m_Vector)[3] - AP_F4(v4Position.m_Vector)[3];
		float distanceSquared = dx * dx + dy * dy + dz * dz + dw * dw;
		if (!(rRadiusSquared == 0.0f || distanceSquared < rRadiusSquared)) {
			continue;
		}
		if (count < MaximumReturnNumber) {
			RETURNListPointer[count].m_pPointer = pedestrian;
			m_rRealArraySizeMAX_PEDESTRIANS[count] = distanceSquared;
			count = (count + 1) & 0xff;
		} else {
			// the list is full: replace an entry that is further away than this pedestrian
			float replacedDistance = 0.0f;
			uint replaceIndex = 0;
			bool replace = false;
			for (uint entry = 0; entry < MaximumReturnNumber; entry++) {
				if (distanceSquared < m_rRealArraySizeMAX_PEDESTRIANS[entry] && replacedDistance < distanceSquared) {
					replaceIndex = entry;
					replace = true;
					replacedDistance = m_rRealArraySizeMAX_PEDESTRIANS[entry];
				}
			}
			if (replace) {
				RETURNListPointer[replaceIndex].m_pPointer = pedestrian;
				m_rRealArraySizeMAX_PEDESTRIANS[replaceIndex] = distanceSquared;
			}
		}
	}
	return (uint8)count;
}

// 0x156cb8 AIPedestrianManager::CheckForAnyPedestrians
bool AIPedestrianManager::CheckForAnyPedestrians(struct MAv4 v4Position, MAreal rRadiusSquared, struct CAutoPtr_PedestrianClass_int_ excludePedestrian, struct MAv4 &v4VectorToNearest, bool justCheck, bool includePlayer) {
	if (!(0.0f <= rRadiusSquared) || m_tPedestrian.m_size == 0) {
		return false;
	}
	bool found = false;
	for (size_t index = 0; index < m_tPedestrian.m_size; index++) {
		PedestrianClass *pedestrian = m_tPedestrian.m_array[index].m_pPointer;
		if (pedestrian == nullptr || pedestrian == excludePedestrian.m_pPointer) {
			continue;
		}
		MAv4 pedestrianPosition = pedestrian->m_pCCharacter.m_pPointer->GetPosition();
		float dx = AP_F4(pedestrianPosition.m_Vector)[0] - AP_F4(v4Position.m_Vector)[0];
		float dy = AP_F4(pedestrianPosition.m_Vector)[1] - AP_F4(v4Position.m_Vector)[1];
		float dz = AP_F4(pedestrianPosition.m_Vector)[2] - AP_F4(v4Position.m_Vector)[2];
		float dw = AP_F4(pedestrianPosition.m_Vector)[3] - AP_F4(v4Position.m_Vector)[3];
		float distanceSquared = dx * dx + dy * dy + dz * dz + dw * dw;
		if (distanceSquared < rRadiusSquared) {
			if (justCheck) {
				return true;
			}
			AP_SET4(v4VectorToNearest.m_Vector, dx, dy, dz, dw);
			found = true;
			rRadiusSquared = distanceSquared;
		}
	}
	if (includePlayer) {
		CLifeSystem *lifeSystem = (CLifeSystem *)_7hamster_g_aSingletons[0xa8];
		IPlayer *player = nullptr;
		if (lifeSystem->GetNumberOfPlayers() != 0) {
			player = lifeSystem->GetPlayer(EPlayer1);
		}
		if (player == nullptr) {
			return found;
		}
		MAv4 playerPosition = player->GetPosition();
		float dx = AP_F4(playerPosition.m_Vector)[0] - AP_F4(v4Position.m_Vector)[0];
		float dy = AP_F4(playerPosition.m_Vector)[1] - AP_F4(v4Position.m_Vector)[1];
		float dz = AP_F4(playerPosition.m_Vector)[2] - AP_F4(v4Position.m_Vector)[2];
		float dw = AP_F4(playerPosition.m_Vector)[3] - AP_F4(v4Position.m_Vector)[3];
		if (rRadiusSquared <= dx * dx + dy * dy + dz * dz + dw * dw) {
			return found;
		}
		AP_SET4(v4VectorToNearest.m_Vector, dx, dy, dz, dw);
		found = true;
	}
	return found;
}

// 0x156e78 AIPedestrianManager::GroundHeightCheck
MAreal AIPedestrianManager::GroundHeightCheck(struct MAv4 v4CheckPosition) {
	// locals in the PS2 build (incl. inlined callees):
	// struct SCharacterCollisionParams collisionParams;
	// struct PHCharacterWorldCollisionResult returnPHCharacterWorldCollisionResult;
	// MAreal result;
  SCharacterCollisionParams collisionParams;
  PHCharacterWorldCollisionResult returnPHCharacterWorldCollisionResult;
  
  AP_F4(collisionParams.m_collision_params.m_in.point.m_Vector)[0] = AP_F4(v4CheckPosition.m_Vector)[0] + 0.0f;
  AP_F4(collisionParams.m_collision_params.m_in.point.m_Vector)[2] = AP_F4(v4CheckPosition.m_Vector)[2] + 0.0f;
  AP_F4(collisionParams.m_collision_params.m_in.direction.m_Vector)[0] = 0.0f;
  AP_F4(collisionParams.m_collision_params.m_in.point.m_Vector)[3] = 0.0f;
  collisionParams.m_collision_params.m_object_types = ePHOTAll;
  AP_F4(collisionParams.m_collision_params.m_in.point.m_Vector)[1] =
       AP_F4(v4CheckPosition.m_Vector)[1] + 0.0f + 2.5f;
  collisionParams.m_collision_type = ccmLINE_CHECK_ONLY;
  AP_F4(collisionParams.m_collision_params.m_in.direction.m_Vector)[1] = -1.0f;
  collisionParams.m_collision_params.m_in.length = 55.0f;
  collisionParams.m_collision_params.m_in.lineCheck = 0x20;
  collisionParams.m_collision_params.m_collision_quality = eCheapCollision;
  collisionParams.m_collision_params.m_exclude = nullptr;
  collisionParams.m_collision_params.m_iMaxResults = 0;
  collisionParams.m_ballistic_collision = false;
  collisionParams.m_collision_params.m_in.exclude = nullptr;
  AP_F4(collisionParams.m_collision_params.m_in.direction.m_Vector)[2] = 0.0f;
  phLineCollision(g_physics_engine,&collisionParams.m_collision_params.m_in, &returnPHCharacterWorldCollisionResult.m_out,1,0.0f,(BPStaticOverlaps *)0x0, (BPStaticOverlaps *)0x0,4);
  return (AP_F4(v4CheckPosition.m_Vector)[1] + 2.5f) - returnPHCharacterWorldCollisionResult.m_out.intercept
  ;
}

// 0x1570f8 AIPedestrianManager::residentAreaDependantEventLeftResidentArea
void AIPedestrianManager::residentAreaDependantEventLeftResidentArea(ResidentAreaDependantAutoPtrClass residentAreaDependantAutoPtr) {
	// locals in the PS2 build (incl. inlined callees):
	// struct CAutoPtr_PedestrianClass_int_ pPedestrian;
	// bool bUsingLongRangePing;
	// MAreal rActualPingRadiusSquared;
	// struct ResidentAreaDependantInterface *pToCopy;
	// struct ResidentAreaDependantInterface *from;
	// struct ResidentAreaDependantInterface *p;
	// MAreal x;
	// ResidentAreaAutoPtrClass pResidentAreaClass;
  ResidentAreaAutoPtrClass pResidentAreaClass;
  bool bUsingLongRangePing;
  MAreal bUsingLongRangePing__s8;
  CAutoPtr_PedestrianClass_int_ pPedestrian;
  
                    /* end of inlined section */
  bUsingLongRangePing = false;
  pPedestrian.m_pPointer = (PedestrianClass *)residentAreaDependantAutoPtr;
  this->GetIdealPingDistance(bUsingLongRangePing, bUsingLongRangePing__s8);
  if (bUsingLongRangePing == false) {
    this->requestDeletion(pPedestrian);
  }
  else {
    pResidentAreaClass = residentAreaGetSingleton();
    ((ResidentAreaClass *)(pResidentAreaClass))->ResidentAreaClass::residentAreaRemoveResidentAreaDependant((ResidentAreaDependantAutoPtrClass)pPedestrian.m_pPointer, (ResidentAreaDependantEventAutoPtrClass)this);
    ((ResidentAreaClass *)(pResidentAreaClass))->ResidentAreaClass::residentAreaAddResidentAreaDependant((ResidentAreaDependantAutoPtrClass)pPedestrian.m_pPointer, (ResidentAreaDependantEventAutoPtrClass)this, 20.0f, 0.0f, true);
  }
  return;
}

// 0x1571b0 AIPedestrianManager::residentAreaDependantEventEnteredResidentArea
void AIPedestrianManager::residentAreaDependantEventEnteredResidentArea(struct ResidentAreaDependantInterface *unused0) {
  return;
}

// 0x1571b8 AIPedestrianManager::residentAreaChangedEvent
void AIPedestrianManager::residentAreaChangedEvent() {
	// locals in the PS2 build (incl. inlined callees):
	// struct MAv2 centre_v2;
	// uint128_t t2;
	// uint128_t t1;
	SpoolCentre *spoolCentre = ((SpoolManager *)(_7hamster_g_aSingletons[ESingletonType_SpoolManager]))->spoolManagerPrimarySpoolCentre().m_pPointer;
	MAv2 centre_v2 = spoolCentre->GetSpoolCentre();
	MAv4 v4Location;
	AP_SET4(v4Location.m_Vector, centre_v2.m_Vector.v[0], 0.0f, centre_v2.m_Vector.v[1], 1.0f);
	pingInPedestrianAttractor(v4Location);
	if (m_pingInCounter < 0) {
		AdjustPingTime(300, 0);
	}
}

// 0x157248 AIPedestrianManager::MaximisePedestrianPopulation
bool AIPedestrianManager::MaximisePedestrianPopulation(MAreal rRadiusToUse) {
	// locals in the PS2 build (incl. inlined callees):
	// bool bSuccess;
  bool pingInPedestrians;
  bool bVar2;
  
  bVar2 = false;
  this->m_ui8PingInAtStart = ' ';
  this->m_bDoneDisc = false;
  do {
    this->m_pingInCounter = 0;
    pingInPedestrians = this->PingInPedestrians(rRadiusToUse);
    if (pingInPedestrians) {
      bVar2 = true;
    }
  } while (this->m_ui8PingInAtStart != '\0');
  this->m_bDoneDisc = true;
  return bVar2;
}

// 0x1572c8 AIPedestrianManager::GetPath
bool AIPedestrianManager::GetPath(struct AI__Road__PavementLane__Class *&returnAIRoadPavemetLanePtr, MAreal &laneParameter) {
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
}

// 0x157390 AIPedestrianManager::hasSparePedestrianSlot
bool AIPedestrianManager::hasSparePedestrianSlot() {
  return (this->m_tPedestrian).m_size != 0x20;
}

// 0x1573a0 AIPedestrianManager::deleteLeastSignificantPedestrian
bool AIPedestrianManager::deleteLeastSignificantPedestrian() {
	// locals in the PS2 build (incl. inlined callees):
	// bool bSuccessfull;
	// MAreal rDontCareReturnScore;
	// struct CAutoPtr_PedestrianClass_int_ pPedestrianToRemove;
  bool bSuccessfull;
  MAreal rDontCareReturnScore;
  CAutoPtr_PedestrianClass_int_ pPedestrianToRemove;
  
  pPedestrianToRemove = this->GetLeastSignificantPedestrian(true, rDontCareReturnScore);
  bSuccessfull = false;
  if (pPedestrianToRemove.m_pPointer != (PedestrianClass *)0x0) {
    bSuccessfull = this->requestDeletion(pPedestrianToRemove);
  }
  return bSuccessfull;
}

// 0x1573f8 AIPedestrianManager::PedestrianSignificanceScore
MAreal AIPedestrianManager::PedestrianSignificanceScore(struct MAv4 mav4CameraPosition, struct MAv4 mav4CameraFacingVector, struct MAv4 v4CharacterPosition, struct MAv4 v4CameraToCharacterVector, MAreal rCameraToCharacterDistanceSquared, bool bInCar) {
	// locals in the PS2 build (incl. inlined callees):
	// MAreal rScore;
	// MAreal result;
  float rScore;
  
                    /* end of inlined section */
  if (0.0f < AP_F4(v4CameraToCharacterVector.m_Vector)[0] * AP_F4(mav4CameraFacingVector.m_Vector)[0] + AP_F4(v4CameraToCharacterVector.m_Vector)[1] * AP_F4(mav4CameraFacingVector.m_Vector)[1] + AP_F4(v4CameraToCharacterVector.m_Vector)[2] * AP_F4(mav4CameraFacingVector.m_Vector)[2] + AP_F4(v4CameraToCharacterVector.m_Vector)[3] * AP_F4(mav4CameraFacingVector.m_Vector)[3]) {
    rScore = 400.0f - rCameraToCharacterDistanceSquared;
  }
  else {
    rScore = 100.0f - rCameraToCharacterDistanceSquared;
  }
  if (rScore < 10.0f) {
    rScore = 10.0f;
  }
  if (bInCar) {
    rScore = rScore * 0.5f;
  }
  return rScore;
}

// 0x157480 AIPedestrianManager::GetPedestrianFromCCharacter
struct CAutoPtr_PedestrianClass_int_ AIPedestrianManager::GetPedestrianFromCCharacter(struct CAutoPtr_const_CCharacter_int_ pCCharacter) {
	CAutoPtr_PedestrianClass_int_ found;
	found.m_pPointer = nullptr;
	for (size_t index = 0; index < m_tPedestrian.m_size; index++) {
		PedestrianClass *pedestrian = m_tPedestrian.m_array[index].m_pPointer;
		if (pedestrian != nullptr && pCCharacter.m_pPointer == pedestrian->m_pCCharacter.m_pPointer) {
			found.m_pPointer = pedestrian;
		}
	}
	return found;
}

// 0x1574d0 AIPedestrianManager::GetRandomBool
bool AIPedestrianManager::GetRandomBool() {
  int iVar1;
  int iVar2;
  int *piVar3;
  
  iVar1 = (this->m_randomNumberGenerator).m_index;
  iVar2 = 0x10;
  if (iVar1 != 0) {
    iVar2 = iVar1 + -1;
  }
  (this->m_randomNumberGenerator).m_index = iVar2;
  piVar3 = (this->m_randomNumberGenerator).m_state + iVar2;
  *piVar3 = *piVar3 + (this->m_randomNumberGenerator).m_state[(iVar2 + 5) % 0x11];
  return (this->m_randomNumberGenerator).m_state[(this->m_randomNumberGenerator).m_index] < 0;
}

// 0x157530 AIPedestrianManager::GetRandomUInt32
uint32 AIPedestrianManager::GetRandomUInt32() {
  int iVar1;
  int iVar2;
  int *piVar3;
  
  iVar1 = (this->m_randomNumberGenerator).m_index;
  iVar2 = 0x10;
  if (iVar1 != 0) {
    iVar2 = iVar1 + -1;
  }
  (this->m_randomNumberGenerator).m_index = iVar2;
  piVar3 = (this->m_randomNumberGenerator).m_state + iVar2;
  *piVar3 = *piVar3 + (this->m_randomNumberGenerator).m_state[(iVar2 + 5) % 0x11];
  return (this->m_randomNumberGenerator).m_state[(this->m_randomNumberGenerator).m_index];
}

// 0x157590 AIPedestrianManager::GetRandomMAreal
MAreal AIPedestrianManager::GetRandomMAreal() {
  int iVar1;
  int iVar2;
  int *piVar3;
  
  iVar1 = (this->m_randomNumberGenerator).m_index;
  iVar2 = 0x10;
  if (iVar1 != 0) {
    iVar2 = iVar1 + -1;
  }
  (this->m_randomNumberGenerator).m_index = iVar2;
  piVar3 = (this->m_randomNumberGenerator).m_state + iVar2;
  *piVar3 = *piVar3 + (this->m_randomNumberGenerator).m_state[(iVar2 + 5) % 0x11];
  return (float)(uint)(this->m_randomNumberGenerator).m_state
                      [(this->m_randomNumberGenerator).m_index] * 2.3283064e-10f;
}

// 0x157630 AIPedestrianManager::SetPedestrianDensity
void AIPedestrianManager::SetPedestrianDensity(MAreal rDensity) {
  if (rDensity < 0.0f) {
    rDensity = 0.0f;
  }
  if (1.0f < rDensity) {
    rDensity = 1.0f;
  }
  this->m_rNoPingRadius = (1.0f - rDensity) * 7.0f + 3.0f;
  this->m_ui8DesiredPedestrianNumber = (uint8)(int)(rDensity * 32.0f);
  return;
}

// 0x1576a0 AIPedestrianManager::RemoveAllPedestrians
void AIPedestrianManager::RemoveAllPedestrians() {
	size_t count = m_tPedestrian.m_size;
	for (size_t index = 0; index < count; index++) {
		if (m_tPedestrian.m_array[index].m_pPointer != nullptr) {
			requestDeletion(m_tPedestrian.m_array[index]);
		}
	}
}

// 0x157728 AIPedestrianManager::draw
void AIPedestrianManager::draw(struct CAutoPtr_IViewport_Draw_int_ viewport_DrawPtr, struct IDebugFontManager &debugFontManager) {
  return;
}

// 0x157730 AIPedestrianManager::GetAgressivePedestriansAllowed
bool AIPedestrianManager::GetAgressivePedestriansAllowed() {
  bool bVar1;
  
  if ((this->m_bAgressivePedestriansAllowed == false) && (bVar1 = this->GangWarefareEnabled(), !bVar1) ) {
    return false;
  }
  return true;
}

// 0x157770 AIPedestrianManager::GangWarefareEnabled
bool AIPedestrianManager::GangWarefareEnabled() {
  return this->m_bGangWarefareEnabled;
}

