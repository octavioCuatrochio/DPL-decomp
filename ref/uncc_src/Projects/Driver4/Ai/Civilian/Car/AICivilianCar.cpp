// STATUS: NOT STARTED

#include "AICivilianCar.h"

struct SHamsterObject_OnHeap<AICivilianCarClass,hamster::EFactoryType,EFactoryType_AICivilianCar,AICivilianCarClass> {
	SHamsterObject_OnHeap<AICivilianCarClass,hamster::EFactoryType,EFactoryType_AICivilianCar,AICivilianCarClass>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<AICivilianCarClass,hamster::EFactoryType,EFactoryType_AICivilianCar,AICivilianCarClass>,hamster::SHamsterObject_InCage<AICivilianCarClass,hamster::EFactoryType,EFactoryType_AICivilianCar,AICivilianCarClass,ECageType_End> > : SHamsterObject_OnHeap<AICivilianCarClass,hamster::EFactoryType,EFactoryType_AICivilianCar,AICivilianCarClass> {
};

struct CHamsterObject<AICivilianCarClass,hamster::EFactoryType,EFactoryType_AICivilianCar,AICivilianCarClass,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<AICivilianCarClass,hamster::EFactoryType,EFactoryType_AICivilianCar,AICivilianCarClass>,hamster::SHamsterObject_InCage<AICivilianCarClass,hamster::EFactoryType,EFactoryType_AICivilianCar,AICivilianCarClass,ECageType_End> > {
};

struct CFactory<AICivilianCarClass,EFactoryType_AICivilianCar,ECageType_End> : CHamsterObject<AICivilianCarClass,hamster::EFactoryType,EFactoryType_AICivilianCar,AICivilianCarClass,ECageType_End> {
};

CFactory<AICivilianCarClass,EFactoryType_AICivilianCar,ECageType_End> AICivilianCarFactory;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void AICivilianCarClass::initialise(AIVehicleAutoPtrClass AIVehicleAutoPtr, Class *lanePtr, AIExtremityEnum AILaneExitAIExtremity, bool approximateWheelGroundHeight, bool useHorn) {
	AICivilianCarClass *this;
	AIVehicleClass *this;
	AICivilianCarClass *this;
	AIVehicleClass *this;
}

void AICivilianCarClass::initialise(AIVehicleAutoPtrClass AIVehicleAutoPtr, Class &journey, bool approximateWheelGroundHeight, bool useHorn) {
	Class *this;
	AICivilianCarClass *this;
	AIVehicleClass *this;
	AICivilianCarClass *this;
	AIVehicleClass *this;
}

void AICivilianCarClass::initialise(AIVehicleAutoPtrClass AIVehicleAutoPtr, bool useHorn) {
	uint128_t t1;
	uint128_t t2;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	AICivilianCarClass *this;
	AICivilianCarClass *this;
	AIVehicleClass *this;
}

void AICivilianCarClass::updateClosestJourneyParameterInSyncWithHandling(bool approximateWheelGroundHeight) {
	bool donate;
	bool changeLaneAwayFromJourneyTestHiatusOver;
	float result;
	int128_t vec1;
	float result;
	int128_t vec1;
	uint128_t t1;
	uint128_t t2;
	MAreal x;
	MAreal z;
	MAreal z;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	MAreal dummy;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal dummy;
	MAreal dummy;
	MAreal result;
	MAreal result;
	MAreal dummy;
	AICivilianCarClass *this;
	MAv4 positionMAv4;
	MAv2 positionMAv2;
	MAreal result;
	MAreal result;
	MAv2 result;
	float ApproximateWheelGroundHeightPlaneCoefA;
	float ApproximateWheelGroundHeightPlaneCoefB;
	float ApproximateWheelGroundHeightReciprocalPlaneCoefB;
	float ApproximateWheelGroundHeightPlaneCoefC;
	float ApproximateWheelGroundHeightPlaneCoefD;
	MAm4 matrix;
	float alms[8];
	MAv4 norms[8];
	int surfs[8];
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > segmentPtrListIterator;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > segmentTypeListIterator;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > roadNormalLaneJunctionExitJourneySegmentListIterator;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	unsigned int wheelIndex;
	MAreal result;
	MAreal result;
	MAreal result;
}

void AICivilianCarClass::manageJourney(AICivilianRoadMapAutoPtrClass AICivilianRoadMapAutoPtr) {
	bool culDeSac;
	Class *this;
	unsigned char laneJourneySegmentAILaneNumberOfAIJunctionLanes;
	unsigned char laneJourneySegmentAILaneAINumberOfConnections;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > roadNormalLaneSegmentListIterator;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_node_pointers *ptrs;
	Class *newLanePtr;
	AIExtremityEnum newAIExtremity;
	bool AIJunctionLanesBlockedArray[16];
	unsigned int numberOfBlockedAIJunctionLanes;
	unsigned int AIJunctionLaneIndex;
	unsigned char laneJourneySegmentAILaneAIJunctionLaneIndex;
	AICivilianCarClass *this;
	AIVehicleClass *this;
	unsigned int count;
	AICivilianCarClass *this;
	AIVehicleClass *this;
	AICivilianCarClass *this;
	AICivilianCarClass *this;
	AICivilianCarClass *this;
	AICivilianCarClass *this;
	AICivilianCarClass *this;
	AICivilianCarClass *this;
	bool AILanesBlockedArray[16];
	unsigned int numberOfBlockedAILanes;
	unsigned int laneJourneySegmentAILaneAIConnectionIndex;
	unsigned int AILaneIndex;
	AICivilianCarClass *this;
	AIVehicleClass *this;
	unsigned int count;
	AICivilianCarClass *this;
	AIVehicleClass *this;
	AIVirtualVehicleClass *pVirtualVehicle;
	AIExtremityEnum extremity;
	AICivilianCarClass *this;
	AIVirtualVehicleClass *this;
	AIVirtualVehicleClass *this;
	AIVirtualVehicleClass *this;
	AIVirtualVehicleClass *this;
	AIVirtualVehicleClass *this;
	AIVirtualVehicleClass *this;
	float parameter;
}

void AICivilianCarClass::journeyPopOriginSegment() {
	AIVirtualVehicleClass *pVirtualVehicle;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > segmentPtrListIterator;
	AICivilianCarClass *this;
	AIVirtualVehicleClass *this;
	AIVirtualVehicleClass *this;
	AIVirtualVehicleClass *this;
	AIVirtualVehicleClass *this;
	AIVirtualVehicleClass *this;
	AIVirtualVehicleClass *this;
}

void AICivilianCarClass::stepHorn(float timeSinceLastStepHorn, bool hornObstacle, bool hornBrake) {
	AICivilianCarClass *this;
	AIVehicleClass *this;
	AICivilianCarClass *this;
	AIVehicleClass *this;
	AICivilianCarClass *this;
	AIVehicleClass *this;
}

void AICivilianCarClass::indicateStep(float timeSinceLastIndicateStep) {
	AICivilianCarIndicateEnum AICivilianCarIndicate;
	AICivilianCarClass *this;
	float journeySegmentStartPosition;
	bool visitedFirstJourneyJunctionLaneSegment;
	float journeyJunctionLaneSegmentEndPosition;
	unsigned int journeySegmentIndex;
	float journeySegmentEndPosition;
	unsigned int index;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > segmentPtrListIterator;
	unsigned int __n;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_node_pointers *ptrs;
	unsigned int index;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > segmentTypeListIterator;
	unsigned int __n;
	unsigned int __n;
	fixed_list_node_pointers *ptrs;
	AICivilianCarClass *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > roadNormalLaneJunctionExitJourneySegmentListIterator;
}

Class* AICivilianCarClass::closestLanePtr() {}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

bool AICivilianCarNewPossible() {}

CAutoPtr<ICharacter,int> AICivilianCarClass::AIVehicleClimbingCharacter() {}

void AICivilianCarClass::AIVehicleSetClimbingCharacter(CAutoPtr<ICharacter,int> characterAutoPtr) {}

float AICivilianCarClass::AIVehicleMaximumPostCollisionCallBackImpulseMagnitudeSquared() {}

void AICivilianCarClass::journeySegmentStep(float timeSinceLastJourneySegmentStep) {}

void AICivilianCarClass::journeyAddRoadNormalLane(Class &lanePtr, bool oppositeDirection) {}

void AICivilianCarClass::journeyAddRoadNormalLaneJunctionExit(Class &roadNormalLaneJunctionExit) {}

void AICivilianCarClass::journeyRecalculateParameters() {
	AICivilianCarClass *this;
	MAreal inOldJourneyParameter;
	AICivilianCarClass *this;
	MAreal inNewJourneyParameter;
	AICivilianCarClass *this;
	MAreal inLastCalculatedJourneyParameter;
}

void AICivilianCarClass::journeyChangeLane(Class *lanePtr, bool oppositeDirection) {
	AICivilianCarClass *this;
	AICivilianCarClass *this;
	MAreal inOldJourneyParameter;
	AICivilianCarClass *this;
	MAreal inNewJourneyParameter;
	AICivilianCarClass *this;
	MAreal inLastCalculatedJourneyParameter;
}

float AICivilianCarClass::hornVolume() {}

Class* AICivilianCarClass::blockageLanePtr() {}

void AICivilianCarClass::setBlockageLanePtr(Class *lanePtr) {}

float AICivilianCarClass::changeLaneTime() {}

void AICivilianCarClass::setChangeLaneTime(float changeLaneTime) {}

float AICivilianCarClass::changingLaneTime() {}

void AICivilianCarClass::setChangingLaneTime(float changingLaneTime) {}

void AICivilianCarClass::setChangeLaneIndicate(AICivilianCarIndicateEnum indicate) {}

AICivilianCarIndicateEnum AICivilianCarClass::GetChangeLaneIndicate() {}

void AICivilianCarClass::AIVehicleActivateLamp(ePartSubType type, bool b, bool override) {}

MAv4 AICivilianCarClass::position() {}

float AICivilianCarClass::speed() {}

float AICivilianCarClass::heading() {}

float AICivilianCarClass::width() {}

float AICivilianCarClass::length() {}

float AICivilianCarClass::height() {}

float AICivilianCarClass::radius() {}

PHobject* AICivilianCarClass::AIVehiclePhysicsObjectPtr() {}

bool AICivilianCarClass::AIVehicleVehicleIsMovingObject(CAutoPtr<const IMovingObject,int> movingObjectPtr) {}

void AICivilianCarClass::AIVehicleSendManipulationPacket(SVehicleManipulationPacket &vehicleManipulationPacket) {}

bool AICivilianCarClass::AIVehicleIsVehicle(CAutoPtr<const IVehicle,int> vehicleAutoPtr) {}

bool AICivilianCarClass::AIVehicleBike() {}

MAv4 AICivilianCarClass::AIVehicleFrontWheelPosition() {}

bool AICivilianCarClass::isAIVehicle(AIVehicleAutoPtrClass AIVehicleAutoPtr) {}

bool AICivilianCarClass::AIVehicleWeaponDischargedTowards() {}

bool AICivilianCarClass::AIVehicleFailedHijack() {}

bool AICivilianCarClass::AIVehicleAwayFromJourney() {}

float AICivilianCarClass::personalityDesiredSpeedMultiplier() {}

creator_function_return_type hamster::CHamsterObjectCreator<AICivilianCarClass, AICivilianCarClass>::Create() {}

AICivilianCarClass* AICivilianCarClass::AICivilianCarClass() {
	uint128_t t1;
	uint128_t t2;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
}

Class* AI::Civilian::Journey::Class::Class() {
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::SegmentTypeEnum,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::SegmentTypeEnum,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::SegmentTypeEnum,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::SegmentTypeEnum,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::SegmentTypeEnum,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::SegmentTypeEnum,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::SegmentClass *,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::SegmentClass *,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::SegmentClass *,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::SegmentClass *,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::SegmentClass *,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::SegmentClass *,32,ri::fuz_container_failure_policy> *this;
}

void _GLOBAL_$I$z__Projects_Driver4_Ai_Civilian_Car_AICivilianCar.cppPQaaaa() {}
