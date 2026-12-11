// STATUS: NOT STARTED

#include "AICivilianCarManager.h"

struct AICivilianCarIsAIVehicleFindIfClass {
private:
	AIVehicleAutoPtrClass m_AIVehicleAutoPtr;
	
public:
	AICivilianCarIsAIVehicleFindIfClass& operator=();
	AICivilianCarIsAIVehicleFindIfClass();
	AICivilianCarIsAIVehicleFindIfClass();
	bool operator()();
};

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb17649;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct SHamsterObject_OnHeap<AICivilianCarManagerClass,hamster::ESingletonType,ESingletonType_AICivilianCarManager,AICivilianCarManagerClass> {
	SHamsterObject_OnHeap<AICivilianCarManagerClass,hamster::ESingletonType,ESingletonType_AICivilianCarManager,AICivilianCarManagerClass>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<AICivilianCarManagerClass,hamster::ESingletonType,ESingletonType_AICivilianCarManager,AICivilianCarManagerClass>,hamster::SHamsterObject_InCage<AICivilianCarManagerClass,hamster::ESingletonType,ESingletonType_AICivilianCarManager,AICivilianCarManagerClass,ECageType_End> > : SHamsterObject_OnHeap<AICivilianCarManagerClass,hamster::ESingletonType,ESingletonType_AICivilianCarManager,AICivilianCarManagerClass> {
};

struct CHamsterObject<AICivilianCarManagerClass,hamster::ESingletonType,ESingletonType_AICivilianCarManager,AICivilianCarManagerClass,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<AICivilianCarManagerClass,hamster::ESingletonType,ESingletonType_AICivilianCarManager,AICivilianCarManagerClass>,hamster::SHamsterObject_InCage<AICivilianCarManagerClass,hamster::ESingletonType,ESingletonType_AICivilianCarManager,AICivilianCarManagerClass,ECageType_End> > {
};

struct CSingleton<AICivilianCarManagerClass,ESingletonType_AICivilianCarManager,ECageType_End> : CHamsterObject<AICivilianCarManagerClass,hamster::ESingletonType,ESingletonType_AICivilianCarManager,AICivilianCarManagerClass,ECageType_End> {
};

struct fixed_list_const_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > {
	debug_union debug;
	
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator=();
	fixed_list_const_iterator();
	fixed_list_const_iterator();
	AICivilianCarClass& operator*();
	AICivilianCarClass* operator->();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >& operator++();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator--();
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > operator++();
};

enum ObstacleLocationEnum {
	obstacleLocationLeft = 0,
	obstacleLocationCenter = 1,
	obstacleLocationRight = 2
};

MAreal GainGrad = 0.75f;
MAreal TopSpeedReverse = 10.f;
MAreal TopSpeedForward = 37.5f;
void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;
static MAv4 ShootPositionOffset_Standing;
static MAv4 ShootPositionOffset_Crouched;
static MAv4 ShootPositionOffset_Seated;
static MAv4 TargetPositionOffset_Standing;
static MAv4 TargetPositionOffset_Crouched;
static MAv4 TargetPositionOffset_Seated;
static MAv4 TargetPositionOffset_DeadOnFloor;
static PI_HANDLE GadgetLookup::PI_HANDLE_INVALID;
CSingleton<AICivilianCarManagerClass,ESingletonType_AICivilianCarManager,ECageType_End> AICivilianCarManagerSingleton;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

AICivilianCarManagerClass* AICivilianCarManagerClass::AICivilianCarManagerClass() {
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *AICivilianCarListIteratorArrayIterator;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
}

AICivilianCarAutoPtrClass AICivilianCarManagerClass::AICivilianCarManagerAddAIVehicle(AIVehicleAutoPtrClass AIVehicleAutoPtr, Class *lanePtr, AIExtremityEnum AILaneExitAIExtremity, bool approximateWheelGroundHeight, bool useHorn) {
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	array<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,1920> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
}

AICivilianCarAutoPtrClass AICivilianCarManagerClass::AICivilianCarManagerAddAIVehicle(AIVehicleAutoPtrClass AIVehicleAutoPtr, Class &journey, bool approximateWheelGroundHeight, bool useHorn, bool journeyUpdatesAreRequired) {
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	array<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,1920> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
}

void AICivilianCarManagerClass::AICivilianCarManagerRemoveAIVehicle(AIVehicleAutoPtrClass AIVehicleAutoPtr, AICivilianRoadMapAutoPtrClass AICivilianRoadMapAutoPtr) {
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	AIVehicleAutoPtrClass AIVehicleAutoPtr;
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __last;
	AICivilianCarIsAIVehicleFindIfClass __pred;
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > __first;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<IVehicle,int> piVehicle;
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *AICivilianCarListIteratorArrayIterator;
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &lhs;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void AICivilianCarManagerClass::AICivilianCarManagerManipulateCars(float timeSinceLastAICivilianCarManagerManipulateCars, AICivilianRoadMapAutoPtrClass AICivilianRoadMapAutoPtr, bool malarkey, MAv4ref malarkeyPosition, MAreal clusterFactor) {
	MAreal nightTimeLighting;
	int32 currentIndexOffset;
	array<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,1920> *this;
	size_t i;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	int32 desiredStepsUntilNextUpdate;
	int32 desiredStepsUntilNextUpdateFromProximityToLODSpike;
	int32 desiredNextUpdateIndex;
	int32 diff;
	int32 actualStepsUntilNextUpdate;
	MAreal previousNumberOfStepsBetweenAICivilianCarStepReciprocal;
	float timeSinceLastAICivilianCarStep;
	Class *AICivilianCarClosestLanePtr;
	SVehicleManipulationPacket vehicleManipulationPacket;
	bool hornObstacle;
	bool hornBrake;
	bool closeToPlayer;
	bool brakeLight;
	MAreal obstacleDistance;
	MAreal currentSpeed;
	MAreal equilibriumThrust;
	MAreal actualThrust;
	MAreal gainGradient;
	MAreal expectedSpeed;
	MAreal expectedDistance;
	AIVehicleAutoPtrClass AIVehiclePtr;
	MAreal nightlightOffsetMultiplier;
	size_t i;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	array<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,1920> *this;
	size_t i;
	size_t i;
	float desiredSpeed;
	bool onAILane;
	MAv4 AICivilianCarAIVehiclePosition;
	float AICivilianCarSpeed;
	float AICivilianCarHeading;
	float AICivilianCarChangeLaneTime;
	float AICivilianCarRadius;
	float AICivilianCarHeight;
	float AICivilianCarFrontAIJourneyParameter;
	float AICivilianCarRearAIJourneyParameter;
	float obstacleSpeed;
	bool keepDistanceFromObstacle;
	ObstacleLocationEnum obstacleLocation;
	bool giveWay;
	float giveWayDistance;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	unsigned int AILaneSegmentIndex;
	unsigned int segmentIndex;
	fixed_list_node_pointers *ptrs;
	unsigned int index;
	unsigned int index;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > segmentTypeListIterator;
	unsigned int __n;
	unsigned int __n;
	fixed_list_node_pointers *ptrs;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > segmentTypeListIterator;
	unsigned int __n;
	fixed_list_node_pointers *ptrs;
	Class *roadPtr;
	unsigned int index;
	unsigned int index;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > roadNormalLaneSegmentListIterator;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_node_pointers *ptrs;
	unsigned int index;
	unsigned int index;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > roadNormalLaneSegmentListIterator;
	unsigned int __n;
	unsigned int __n;
	fixed_list_node_pointers *ptrs;
	float distanceToEndOfAIRoad;
	Class *this;
	Class *this;
	bool foundNonParallelLane;
	unsigned char roadNormalLaneIndex;
	unsigned char changeAILaneIndex;
	AICivilianCarIndicateEnum changeLaneDirection;
	Class *changeLanePtr;
	AIVehicleClass *this;
	bool blockedByInnerAICivilianCar;
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > innerAICivilianCarListIterator;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > segmentTypeListIterator;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > roadNormalLaneSegmentListIterator;
	AIVehicleClass *this;
	Class *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > segmentTypeListIterator;
	unsigned int __n;
	float previousBoundarySpeed;
	float nextBoundarySpeed;
	float boundaryLength;
	float boundaryPosition;
	unsigned int AILaneSegmentIndex;
	unsigned int AIJunctionLaneSegmentIndex;
	unsigned int segmentIndex;
	fixed_list_node_pointers *ptrs;
	unsigned int index;
	unsigned int index;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > segmentTypeListIterator;
	unsigned int __n;
	unsigned int __n;
	fixed_list_node_pointers *ptrs;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > segmentTypeListIterator;
	unsigned int __n;
	fixed_list_node_pointers *ptrs;
	Class *roadPtr;
	Class *AIRoadAIRoadSplinePtr;
	float AIRoadAIRoadSplineParameter;
	float AISplineLineParameter;
	MAv4 AISplineLineStartPosition;
	unsigned char AISplineLineIndex;
	unsigned int index;
	unsigned int index;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > roadNormalLaneSegmentListIterator;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_node_pointers *ptrs;
	unsigned int index;
	unsigned int index;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > roadNormalLaneSegmentListIterator;
	unsigned int __n;
	unsigned int __n;
	fixed_list_node_pointers *ptrs;
	uint128_t t1;
	uint128_t t2;
	Class *this;
	float boundarySpeed;
	unsigned char nextAISplineLineIndex;
	Class *this;
	unsigned int nextAIRoadAIRoadSplineIndex;
	unsigned int nextAICivilianCarJourneyAIJourneySegmentIndex;
	unsigned int index;
	unsigned int index;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > segmentTypeListIterator;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_node_pointers *ptrs;
	unsigned int nextAILaneSegmentIndex;
	Class *nextRoadPtr;
	unsigned int index;
	unsigned int index;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > roadNormalLaneSegmentListIterator;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_node_pointers *ptrs;
	unsigned int index;
	unsigned int index;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > roadNormalLaneSegmentListIterator;
	unsigned int __n;
	unsigned int __n;
	fixed_list_node_pointers *ptrs;
	float boundarySpeed;
	Class *this;
	LineClass *this;
	float boundarySpeed;
	Enum AISplineCurvature;
	unsigned int index;
	unsigned int index;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > roadNormalLaneJunctionExitJourneySegmentListIterator;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_node_pointers *ptrs;
	float boundarySpeed;
	LineClass *this;
	float boundarySpeed;
	unsigned int nextAICivilianCarJourneyAIJourneySegmentIndex;
	unsigned int index;
	unsigned int index;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > segmentTypeListIterator;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_node_pointers *ptrs;
	unsigned int nextAILaneSegmentIndex;
	Class *nextRoadPtr;
	unsigned int index;
	unsigned int index;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > roadNormalLaneSegmentListIterator;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_node_pointers *ptrs;
	unsigned int index;
	unsigned int index;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > roadNormalLaneSegmentListIterator;
	unsigned int __n;
	unsigned int __n;
	fixed_list_node_pointers *ptrs;
	float boundarySpeed;
	Class *this;
	LineClass *this;
	float boundarySpeed;
	Enum AISplineCurvature;
	unsigned int index;
	unsigned int index;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > roadNormalLaneJunctionExitJourneySegmentListIterator;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_node_pointers *ptrs;
	Class *this;
	LineClass *this;
	float boundarySpeed;
	LineClass *this;
	float boundarySpeed;
	Enum AISplineCurvature;
	unsigned int index;
	unsigned int index;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > roadNormalLaneJunctionExitJourneySegmentListIterator;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_node_pointers *ptrs;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > segmentTypeListIterator;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_node_pointers *ptrs;
	Class *nextRoadPtr;
	unsigned int index;
	unsigned int index;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > roadNormalLaneSegmentListIterator;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_node_pointers *ptrs;
	unsigned int index;
	unsigned int index;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > roadNormalLaneSegmentListIterator;
	unsigned int __n;
	unsigned int __n;
	fixed_list_node_pointers *ptrs;
	float boundarySpeed;
	Class *this;
	LineClass *this;
	float boundarySpeed;
	Enum AISplineCurvature;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > roadNormalLaneJunctionExitJourneySegmentListIterator;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_node_pointers *ptrs;
	float nextBoundarySpeed;
	float previousBoundarySpeed;
	float boundaryLength;
	float boundaryPosition;
	float boundarySpeed;
	Enum AIRoadSpeedLimit;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > segmentTypeListIterator;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > roadNormalLaneSegmentListIterator;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > roadNormalLaneJunctionExitJourneySegmentListIterator;
	MAv3 *vehicleAngularVelocityPtr;
	float headingPositionDistance;
	MAv3 *this;
	MAv3 *this;
	MAv3 *this;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	float angle;
	float returnValue;
	float steerCorrection;
	float headingPositionDistance;
	MAv4 tangentDirectionUnit;
	MAv4 normalDirectionUnit;
	MAv4 binormalDirectionUnit;
	bool needSteerCorrection;
	MAv4 tangentDirectionUnit;
	MAv4 normalDirectionUnit;
	MAv4 binormalDirectionUnit;
	MAv4 AICivilianCarClosestAIJourneyAICurvePositionToAICivilianCarPosition;
	MAreal dummy;
	MAv4 *this;
	MAreal result;
	MAreal result;
	MAreal dummy;
	float angle;
	float returnValue;
	unsigned int AICivilianCarJourneySegmentIndex;
	unsigned int AICivilianCarLaneJourneySegmentIndex;
	unsigned int AICivilianCarJunctionLaneJourneySegmentIndex;
	Class *roadTrafficLightPtr;
	float AICivilianCarJourneySegmentStartPosition;
	float AICivilianCarJourneySegmentEndPosition;
	unsigned int index;
	unsigned int index;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > segmentPtrListIterator;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentClass *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_node_pointers *ptrs;
	unsigned int index;
	unsigned int index;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > segmentTypeListIterator;
	unsigned int __n;
	unsigned int __n;
	fixed_list_node_pointers *ptrs;
	unsigned int index;
	unsigned int index;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > roadNormalLaneSegmentListIterator;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_node_pointers *ptrs;
	unsigned int index;
	unsigned int index;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > roadNormalLaneSegmentListIterator;
	unsigned int __n;
	unsigned int __n;
	fixed_list_node_pointers *ptrs;
	float AICivilianCarJunctionLaneJourneySegmentStartParameter;
	unsigned int index;
	unsigned int index;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > roadNormalLaneJunctionExitJourneySegmentListIterator;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_node_pointers *ptrs;
	unsigned int index;
	unsigned int index;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > roadNormalLaneJunctionExitSegmentListIterator;
	unsigned int __n;
	unsigned int __n;
	fixed_list_node_pointers *ptrs;
	Class *this;
	float distanceToAITrafficLight;
	float amberIgnoreDistance;
	Enum AIJunctionLaneRightOfWay;
	bool innerAICivilianCarPriority;
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > innerAICivilianCarListIterator;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	unsigned int innerAICivilianCarJourneySegmentIndex;
	unsigned int innerAICivilianCarLaneJourneySegmentIndex;
	unsigned int innerAICivilianCarJunctionLaneJourneySegmentIndex;
	Class *innerRoadTrafficLightPtr;
	unsigned int index;
	unsigned int index;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > segmentTypeListIterator;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_node_pointers *ptrs;
	unsigned int index;
	unsigned int index;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > roadNormalLaneSegmentListIterator;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_node_pointers *ptrs;
	unsigned int index;
	unsigned int index;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > roadNormalLaneSegmentListIterator;
	unsigned int __n;
	unsigned int __n;
	fixed_list_node_pointers *ptrs;
	unsigned char innerAICivilianCarJunctionLaneJourneySegmentAIJunctionLaneIntersectionIndex;
	Class *intersectedInnerAICivilianCarJunctionLaneJourneySegmentJunctionLanePtr;
	unsigned int index;
	unsigned int index;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > roadNormalLaneJunctionExitJourneySegmentListIterator;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_node_pointers *ptrs;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > segmentTypeListIterator;
	bool obstructedByAITrafficLight;
	Class *this;
	Enum innerAIJunctionLaneRightOfWay;
	unsigned int index;
	unsigned int index;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > roadNormalLaneJunctionExitSegmentListIterator;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_node_pointers *ptrs;
	fixed_list_const_iterator<fuz::fixed_node_allocator<MovingObjectManagerElementClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > movingObjectManagerElementListIterator;
	bool deadCharacter;
	bool isOwnDriver;
	CAutoPtr<IVehicle,int> civVehicle;
	MAv4 movingObjectPosition;
	float movingObjectRadius;
	MAreal result;
	MAreal result;
	float movingObjectAICivilianCarAIJourneyAICurveClosestPositionDistanceSquared;
	MAv4 movingObjectAICivilianCarAIJourneyAICurveClosestPosition;
	MAreal result;
	MAreal result;
	MAreal result;
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > innerAICivilianCarListIterator;
	bool foundInnerAICivilianCar;
	MAv4 movingObjectVelocity;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	float result;
	int128_t vec1;
	float result;
	int128_t vec1;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	bool blockage;
	MAreal result;
	fixed_list_node_pointers *ptrs;
	fixed_list_node_pointers *ptrs;
	float result;
	int128_t vec1;
	float result;
	int128_t vec1;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	float accelerate;
	float actualDesiredSpeed;
	MAreal desiredSpeedDueToObstacle;
	float maximumDesiredSpeed;
	float AICivilianCarSpeedToMinimumDesiredSpeed;
	float AICivilianCarSpeedToMaximumDesiredSpeed;
	MAreal x;
	MAreal x;
	MAreal maximumSpeed;
	AIVirtualVehicleClass *AIVirtualVehicle;
	MAreal currentSpeed;
	MAreal equilibriumThrust;
	MAreal actualThrust;
	MAreal gainGradient;
	MAreal newSpeed;
	MAreal stepFraction;
	MAm4 currentTransformationMatrix;
	MAreal DistanceTravelled;
	MAreal journeyParameterToAdd;
	MAreal distanceActuallyMovedSquared;
	MAreal newJourneyParameter;
	MAv4 position;
	MAv4 tangent;
	MAv4 normal;
	MAv4 binormal;
	MAm4 newNewTransformationMatrix;
	MAreal result;
	AIVirtualVehicleClass *this;
	AIVirtualVehicleClass *this;
	AIVirtualVehicleClass *this;
	MAm4 oldTransformationMatrix;
	MAm4 newTransformationMatrix;
	MAq oldTransformationQuat;
	MAq newTransformationQuat;
	MAq lerpedTransformationQuat;
	MAm4 lerpedTransformationMatrix;
	AIVirtualVehicleClass *this;
	AIVirtualVehicleClass *this;
	MAq *this;
	MAq result;
	MAq *this;
	MAq result;
	MAreal dummy;
	MAreal s;
	MAreal s;
	MAreal dummy;
	MAm4 result;
	AIVirtualVehicleClass *this;
	Class *this;
	MAv4 closestPosition;
	MAreal distSquared;
	MAreal journeyParameter;
	uint128_t t1;
	uint128_t t2;
	AIVirtualVehicleClass *this;
	AIVirtualVehicleClass *this;
	AIVirtualVehicleClass *this;
	MAreal inLastCalculatedJourneyParameter;
	MAreal dummy;
	AIVirtualVehicleClass *this;
	MAreal dummy;
	float parameter;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > segmentTypeListIterator;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_node_pointers *ptrs;
	MAreal oldHeading;
	MAreal diffHeading;
	MAv4 normalProjection;
	MAreal threshold;
	MAreal result;
	MAreal dummy;
	MAv4 result;
	MAreal result;
	MAreal dummy;
	MAreal result;
	MAreal dummy;
	MAreal x;
	MAreal result;
	MAreal result;
	MAreal dummy;
	MAreal s;
	MAreal dummy;
	MAreal result;
	MAreal dummy;
	MAreal x;
	MAreal dummy;
	float parameter;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > segmentTypeListIterator;
	unsigned int __n;
	fixed_list_node_pointers *ptrs;
	unsigned int laneSegmentIndex;
	Class *road;
	MAreal roadParameter;
	Class *spline;
	MAreal splineParameter;
	unsigned char lineArraySize;
	MAreal lineParameter;
	MAv4 lineStartPosition;
	LineClass &thisLine;
	LineClass &possibleNextLine;
	MAq newOrientationSlerp;
	MAreal x;
	MAreal pPrime;
	MAreal blendQuantity;
	bool foundNonParallelLane;
	unsigned int tempSegmentIndex;
	fixed_list_node_pointers *ptrs;
	unsigned int index;
	unsigned int index;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > segmentTypeListIterator;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::SegmentTypeEnum,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_node_pointers *ptrs;
	unsigned int index;
	unsigned int index;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > roadNormalLaneSegmentListIterator;
	unsigned int __n;
	unsigned int __n;
	fixed_list_node_pointers *ptrs;
	float parameter;
	unsigned int index;
	unsigned int index;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > roadNormalLaneSegmentListIterator;
	unsigned int __n;
	unsigned int __n;
	fixed_list_node_pointers *ptrs;
	Class *this;
	LineClass *this;
	LineClass *this;
	MAreal w;
	MAreal z;
	MAreal y;
	MAreal x;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal w;
	long int dummy;
	LineClass *this;
	MAreal w;
	MAreal z;
	MAreal y;
	MAreal x;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal w;
	long int dummy;
	MAreal w;
	MAreal z;
	MAreal y;
	MAreal x;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal w;
	long int dummy;
	Class *this;
	unsigned char roadNormalLaneIndex;
	MAm4 testMatrix;
	MAv3 yAxis;
	MAv3 binormal;
	uint128_t t1;
	uint128_t t2;
	int128_t vec1;
	float result;
	int128_t vec1;
	float result;
	MAm4 result;
	AIVirtualVehicleClass *this;
	MAreal dummy;
	MAreal dummy;
	AIVirtualVehicleClass *this;
}

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs) {
	char *__result;
	size_t __total_bytes;
	size_t __bytes_left;
	size_t __bytes_to_get;
	_Obj **__my_free_list;
	size_t __bytes;
	size_t __i;
	_Obj **__my_free_list;
	_Obj *__p;
	size_t __bytes;
	size_t __n;
	void *__result;
	size_t __n;
	void (*__my_malloc_handler)(/* parameters unknown */);
	void *__result;
}

void* __default_alloc_template<false, 0>::allocate(size_t __n) {
	_Obj **__my_free_list;
	_Obj *__result;
	size_t __n;
	void *__result;
	size_t __n;
	void (*__my_malloc_handler)(/* parameters unknown */);
	void *__result;
	size_t __bytes;
	size_t __bytes;
	int __i;
	_Obj *__next_obj;
	_Obj *__current_obj;
	_Obj **__my_free_list;
	char *__chunk;
	int __nobjs;
}

void AICivilianCarManagerClass::~AICivilianCarManagerClass(int __in_chrg) {
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > to;
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
}

fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >* fuz::fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass, 32, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> > * find<fuz::fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass, 32, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> > *, fuz::fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass, 32, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy> > >(fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *__first, fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *__last, fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__val) {
	ptrdiff_t __trip_count;
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &lhs;
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &rhs;
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &lhs;
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &rhs;
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &lhs;
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &rhs;
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &lhs;
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &rhs;
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &lhs;
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &rhs;
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &lhs;
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &rhs;
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &lhs;
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &rhs;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
}

MAreal maSin(MAreal x) {
	int128_t vec1;
}

MAreal maCos(MAreal x) {
	int128_t vec1;
}

MAv3 MAv3::rotate(MAq &q) {}

MAq MAq::slerp(MAq &end, MAreal t) {
	MAq to1;
	MAq result;
	MAreal omega;
	MAreal cosom;
	MAreal sinom;
	MAreal scale0;
	MAreal scale1;
	MAreal dummy;
	MAreal &out1;
	MAreal &out2;
	MAreal &out3;
	MAreal &out4;
	MAreal in1;
	long128 vec1;
	MAreal in1;
	MAreal dummy;
	long128 dummyVec;
	long128 result;
	MAreal &out4;
	MAreal &out3;
	MAreal &out2;
	MAreal &out1;
	long128 vec1;
	MAreal dummy;
	MAreal dummy;
	MAreal dummy;
	MAq *this;
	MAreal t;
	MAreal dummy;
	MAreal result;
	MAreal dummy;
}

MAm3 MAm3::construct(MAm4 &m) {
	MAm3 result;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

void MAm4::initFromQandV3(MAq &q, MAv3 v) {
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

MAq MAq::construct(MAm4 &m) {
	MAq result;
	MAreal trace;
	MAreal s;
	MAq dummy;
	MAreal m_00;
	MAreal m_11;
	MAreal m_22;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

MAq& MAq::operator=(MAm3 m) {
	MAreal trace;
	MAreal s;
	MAq result;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAq *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	int i;
	int j;
	int k;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAm3 *this;
	MAint colIndex;
	MAint i;
	MAm3 *this;
	MAint colIndex;
	MAint i;
	MAm3 *this;
	MAint colIndex;
	MAint i;
	MAm3 *this;
	MAint colIndex;
	MAint i;
	MAq *this;
	MAint i;
	MAint i;
	MAm3 *this;
	MAint colIndex;
	MAint i;
	MAm3 *this;
	MAint colIndex;
	MAint i;
	MAint i;
	MAm3 *this;
	MAint colIndex;
	MAint i;
	MAm3 *this;
	MAint colIndex;
	MAint i;
	MAm3 *this;
	MAint colIndex;
	MAint i;
	MAm3 *this;
	MAint colIndex;
	MAint i;
}

void AI::Civilian::Journey::Class::~Class(int __in_chrg) {
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneJunctionExitSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<AI::Civilian::Journey::RoadNormalLaneSegmentClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
}

AICivilianCarClass* AICivilianCarClass::AICivilianCarClass(AIVehicleAutoPtrClass AIVehicleAutoPtr, Class *lanePtr, AIExtremityEnum AILaneExitAIExtremity, bool approximateWheelGroundHeight, bool useHorn, bool journeyUpdatesAreRequired) {
	uint128_t t1;
	uint128_t t2;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	AIVehicleClass *this;
}

AICivilianCarClass* AICivilianCarClass::AICivilianCarClass(AIVehicleAutoPtrClass AIVehicleAutoPtr, Class &journey, bool approximateWheelGroundHeight, bool useHorn, bool journeyUpdatesAreRequired) {
	uint128_t t1;
	uint128_t t2;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	AIVehicleClass *this;
}

AICivilianCarManagerAutoPtrClass AICivilianCarManagerGetSingleton() {}

bool AICivilianCarManagerNewPossible() {}

AICivilianCarManagerAutoPtrClass AICivilianCarManagerNew() {
	creator_function_return_type p;
}

void AICivilianCarManagerDelete(AICivilianCarManagerAutoPtrClass &autoPtr) {}

float AICivilianCarManagerInterpolateBoundarySpeed(float nextBoundarySpeed, float previousBoundarySpeed, float boundaryLength, float boundaryPosition) {
	float boundarySpeed;
}

float AICivilianCarManagerBoundarySpeed(float AISplineLineLength) {}

void AICivilianCarManagerClass::AICivilianCarManagerReinitialise() {}

void fuz::fixed_list<AICivilianCarClass, 32, ri::fuz_container_failure_policy>::push_front(AICivilianCarClass &val) {
	fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	AICivilianCarClass &val;
	fixed_node<AICivilianCarClass,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	AICivilianCarClass &from;
	fixed_node<AICivilianCarClass,fuz::fixed_list_node_pointers> *to;
	void *place;
	AICivilianCarClass &val;
	AICivilianCarClass &from;
	fixed_node<AICivilianCarClass,fuz::fixed_list_node_pointers> *to;
	void *place;
	AICivilianCarClass &val;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
}

unsigned int AICivilianCarManagerClass::AICivilianCarManagerNumberOfAICivilianCars() {}

AICivilianCarAutoPtrClass AICivilianCarManagerClass::AICivilianCarManagerAICivilianCar(unsigned int index) {
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > AICivilianCarListIterator;
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	unsigned int __n;
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > &__i;
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > *this;
	fixed_list_node_pointers *ptrs;
}

void AICivilianCarManagerClass::AICivilianCarManagerAICivilianCarUpdateClosestAIJourneyParameterInSyncWithHandling(bool approximateWheelGroundHeight) {
	fixed_list_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > AICivilianCarListIterator;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
}

bool AICivilianCarManagerClass::IsSuitablePingLocation(Class *roadNormalLanePtr, MAreal parameter, MAreal minimumDistanceBetweenVehicles) {
	MAreal minimumDistanceBetweenVehiclesSquared;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AICivilianCarClass,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > civCarListIterator;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	fixed_list<AICivilianCarClass,32,ri::fuz_container_failure_policy> *this;
	MAreal result;
}

creator_function_return_type hamster::CHamsterObjectCreator<AICivilianCarManagerClass, AICivilianCarManagerClass>::Create() {}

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

AICivilianCarClass* AICivilianCarClass::AICivilianCarClass(AICivilianCarClass &_ctor_arg) {}

void void hamster::DeleteSingletonObjectVar<AICivilianCarManagerClass>(ESingletonType eSingletonType) {
	void *&r;
	AICivilianCarManagerClass *p;
	AICivilianCarManagerClass *pPointer;
	ECageType eCage;
	AICivilianCarManagerClass *ptr;
	ECageType eCage;
}

Class* AI::Civilian::Journey::Class::Class(Class &rhs) {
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

void _GLOBAL_$I$z__Projects_Driver4_Ai_Civilian_Car_Manager_AICivilianCarManager.cpppOaaaa() {}
