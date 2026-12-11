// STATUS: NOT STARTED

#include "AICopCarAI.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb13000;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct SHamsterObject_InCage<AICopCarAIClass,hamster::EFactoryType,EFactoryType_Behaviour_CopCarAI,AICopCarAIClass,ECageType_CopCarAI> {
	SHamsterObject_InCage<AICopCarAIClass,hamster::EFactoryType,EFactoryType_Behaviour_CopCarAI,AICopCarAIClass,ECageType_CopCarAI>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<AICopCarAIClass,hamster::EFactoryType,EFactoryType_Behaviour_CopCarAI,AICopCarAIClass>,hamster::SHamsterObject_InCage<AICopCarAIClass,hamster::EFactoryType,EFactoryType_Behaviour_CopCarAI,AICopCarAIClass,ECageType_CopCarAI> > : SHamsterObject_InCage<AICopCarAIClass,hamster::EFactoryType,EFactoryType_Behaviour_CopCarAI,AICopCarAIClass,ECageType_CopCarAI> {
};

struct CHamsterObject<AICopCarAIClass,hamster::EFactoryType,EFactoryType_Behaviour_CopCarAI,AICopCarAIClass,ECageType_CopCarAI> : iif_c<false,hamster::SHamsterObject_OnHeap<AICopCarAIClass,hamster::EFactoryType,EFactoryType_Behaviour_CopCarAI,AICopCarAIClass>,hamster::SHamsterObject_InCage<AICopCarAIClass,hamster::EFactoryType,EFactoryType_Behaviour_CopCarAI,AICopCarAIClass,ECageType_CopCarAI> > {
};

struct CFactory<AICopCarAIClass,EFactoryType_Behaviour_CopCarAI,ECageType_CopCarAI> : CHamsterObject<AICopCarAIClass,hamster::EFactoryType,EFactoryType_Behaviour_CopCarAI,AICopCarAIClass,ECageType_CopCarAI> {
};

uint32 HARDSTEERCOUNTERLIMIT = 1;
MAreal CAR_SLIDEVALUEMULTIPLIER = 0.7f;
MAreal CAR_PIXIECHASEDISTANCEMULTIPLIER = 0.25f;
MAreal CAR_ROOTPIXIECHASEDISTANCEMULTIPLIER = 0.5f;
MAreal CAR_PIXIESTOPANDWAITDISTANCEMULTIPLIERFORWARD = 0.390625f;
MAreal CAR_PIXIESTOPANDWAITDISTANCEMULTIPLIERBACKWARD = 0.25f;
MAreal PIXIEDASHAHEADROUNDCORNERFRACTIONOFPI = 0.2f;
MAreal ENDOFPATHHEADINGDEVIATIONBRAKETOSKIDFRACTIONOFPI = 0.232f;
MAreal HEADINGTOPIXIEHEADINGDEVIATIONBRAKETOSKIDFRACTIONOFPI = 0.116666667f;
MAreal PIXIESLIDEMAGNITUDETODISABLEBRAKINGMULTIPLIER = 0.002f;
MAreal HEADINGTOPIXIETODISABLEBRAKINGFRACTIONFPI = 0.127323955f;
MAreal COPDESIREDSPEEDMULTIPLIER = 10.f;
MAreal HEADINGSTEPSIZE;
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
CFactory<AICopCarAIClass,EFactoryType_Behaviour_CopCarAI,ECageType_CopCarAI> factoryCopCarAI;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

AICopCarAIClass* AICopCarAIClass::AICopCarAIClass() {
	CAutoPtr<AIChasePursuerClass,int> *this;
	fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AIVector2FloatClass *this;
	AIVector2FloatClass *this;
	AIVector2FloatClass *this;
}

void AICopCarAIClass::~AICopCarAIClass(int __in_chrg) {
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
}

void AICopCarAIClass::Initialise(CAutoPtr<AIChasePursuerClass,int> piPursuer, AISearchRouteFinderRoadMapClass &theAISearchRouteFinderRoadMapIn, AISearchPathFinderCellMapClass &theAISearchMacroPathFinderCellMapIn, AISearchPathFinderCellMapClass &theAISearchMicroPathFinderCellMapIn, AISearchPathFinderCellMapPortalListClass &inPortalListPointer, FixedSizeAllocator<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node> &RouteFinderMem, FixedSizeAllocator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node> &PathFinderMem) {
	MAv4 v4PursuerPosition;
	AIVector3FloatClass v3PursuerPosition;
	AIVector2FloatClass v2PursuerPosition;
	MAreal rPursuerHeading;
	MAv4 v4PixieVelocity;
	MAv4 v4PixieHeadingVector;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	MAreal result;
	MAreal result;
	MAreal result;
	float s;
	float t;
	AIVector2FloatClass *this;
	AIVector2FloatClass *this;
	float s;
	float t;
	AIVector2FloatClass *this;
	float s;
	float t;
}

void AICopCarAIClass::StopCop() {
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
}

bool AICopCarAIClass::AddAntiTarget(CAutoPtr<AIChaseAntiTargetClass,int> inAntiTargetPtr) {
	fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptr;
	fixed_node<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,ri::fuz_container_failure_policy> *this;
}

void AICopCarAIClass::CopControl(bool bSafeToDevirt, bool bUpdateMacro, bool bUpdateMicro, bool bUpdateDrive) {
	MAv4 v4PursuerPosition;
	AIVector3FloatClass v3PursuerPosition;
	AIVector2FloatClass v2PursuerPosition;
	MAv4 v4PursuerVelocity;
	AIVector3FloatClass v3PursuerVelocity;
	AIVector2FloatClass v2PursuerVelocity;
	MAreal rPursuerSpeed;
	MAreal rPursuerHeading;
	MAv4 v4PursuerHeadingVector;
	AIVector3FloatClass v3PursuerHeadingVector;
	AIVector2FloatClass v2PursuerHeadingVector;
	MAreal rAbsPursuerSpeed;
	MAreal rPursuerVelocityHeading;
	AIVector2FloatClass v2TargetPosition;
	MAv4 mav4TargetHeadingVector;
	AIVector2FloatClass v2TargetVelocity;
	AIVector2FloatClass v2PursuerToTargetVector;
	MAreal rPursuerToTargetHeading;
	MAreal rPursuerHeadingRelativeHeadingToTarget;
	AIVector2FloatClass v2PursuerToTargetInOneSecondVector;
	AIVector2FloatClass v2PursuerToPixieVector;
	AIVector3FloatClass v3PixiePosition;
	CAutoPtr<AIChasePursuerClass,int> *this;
	MAv4 *this;
	float x;
	float y;
	float z;
	CAutoPtr<AIChasePursuerClass,int> *this;
	MAv4 *this;
	float x;
	float y;
	float z;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	MAv4 *this;
	float x;
	float y;
	float z;
	MAreal x;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	MAreal rTargetSpeed;
	MAreal result;
	MAreal dummy;
	AIVector2FloatClass *this;
	AIVector3FloatClass *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	bool isTank;
	tVSCTEntry *pVSCT;
	MAreal deviationRatio;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	AISearchRouteFinderRoadMapClass *this;
	bool inIsTank;
	AISearchRouteFinderRoadMapClass *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	AISearchRouteFinderRoadMapClass *this;
	AISearchRouteFinderRoadMapClass *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	AICivilianCarAutoPtrClass civilianCarPointer;
	CAutoPtr<AIChasePursuerClass,int> *this;
	AICivilianCarClass *this;
	AICivilianCarClass *this;
	AIVector2FloatClass *this;
	bool isRaceAI;
	CAutoPtr<AIChasePursuerClass,int> *this;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	CAutoPtr<const IVehicle,int> targetVehicle;
	bool isTank;
	tVSCTEntry *pVSCT;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	AISearchPathFinderCellMapClass *this;
	MAreal inReciprocalDesiredSpeed;
	size_t s;
	fixed_list_node_pointers *new_back;
	fixed_list_node_pointers *p;
	CAutoPtr<AIChasePursuerClass,int> *this;
	MAreal targetToNearestRoadDistSquared;
	MAv4 targetPositionSnappedToNearestRoadMAv4;
	MAreal targetClosestParameterOnNearestRoad;
	MAreal threshold;
	AIVector3FloatClass targetPositionSnappedToNearestRoad;
	MAreal pursuersNearestParameterAlongNearestRoad;
	MAreal pursuersDistanceSquaredToNearestRoad;
	MAv4 pursuersPositionSnappedToNearestRoadMAv4;
	AIVector3FloatClass pursuersPositionSnappedToNearestRoad;
	Class *currentRoad;
	Class *currentLane;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	AISearchRouteFinderRoadMapClass *this;
	fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,ri::fuz_container_failure_policy> *pAntiTargetListPtr;
	CAutoPtr<AIChasePursuerClass,int> *this;
	AISearchRouteFinderRoadMapClass *this;
	AISearchRouteFinderRoadMapClass *this;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	AIDirectionEnum directionOfTravel;
	unsigned char numberOfNormalLanesInDirectionOfTravel;
	Class *this;
	AIDirectionEnum direction;
	AIDirectionEnum direction;
	Class *this;
	AIDirectionEnum direction;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	MAreal result;
	CAutoPtr<AIChasePursuerClass,int> *this;
	Class *roadToUse;
	Class *laneToUse;
	AIVector3FloatClass v3NewPosition;
	AIVector3FloatClass v3NewVelocity;
	AIVector3FloatClass v3NewHeadingVector;
	MAreal rNewHeading;
	MAreal desiredSpeed;
	bool juctionCrossing;
	MAv4 newPosition;
	MAv4 newVelocity;
	AIVector3FloatClass v3NewPixiePosition;
	Class *nextRoad;
	Class *nextLane;
	AIDirectionEnum directionOfTravel;
	unsigned char numberOfNormalLanesInDirectionOfTravel;
	Class *this;
	AIDirectionEnum direction;
	AIDirectionEnum direction;
	Class *this;
	AIDirectionEnum direction;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	MAreal result;
	CAutoPtr<AIChasePursuerClass,int> *this;
	uint128_t t1;
	uint128_t t2;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	MAreal desiredNewHeading;
	MAreal desiredHeadingRelativePursuerHeading;
	MAreal newDesiredHeadingRelativePursuerHeading;
	float thisLength;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	MAreal distanceTravelled;
	MAreal paramStep;
	int32 paramStepCount;
	MAreal distanceActuallyMovedSquared;
	bool haveMovedBackwards;
	MAreal desiredNewHeading;
	MAreal desiredHeadingRelativePursuerHeading;
	MAreal newDesiredHeadingRelativePursuerHeading;
	MAreal newParam;
	CAutoPtr<AIChasePursuerClass,int> *this;
	Class *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	Class *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	AIDirectionEnum directionOfTravel;
	unsigned char numberOfNormalLanesInDirectionOfTravel;
	Class *this;
	AIDirectionEnum direction;
	AIDirectionEnum direction;
	Class *this;
	AIDirectionEnum direction;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	AIVector3FloatClass moveVector;
	CAutoPtr<AIChasePursuerClass,int> *this;
	MAreal x;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	MAv4 pursuersNewPositionSnappedToNearestRoadMAv4;
	MAreal dontCareAboutDistSquared;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	bool bTargetIsWithinSpoolRadius;
	uint32 spoolManagerNumberOfSpoolCentres;
	uint32 spoolManagerSpoolCentreIndex;
	MAv2 spoolCentrePosition;
	MAv2 spoolCentrePositionToPosition;
	MAv2 result;
	MAreal result;
	MAreal result;
	MAreal result;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	CAutoPtr<AIChasePursuerClass,int> *this;
	AIVector2FloatClass *this;
	AIVector2FloatClass *this;
	MAreal x;
	float result;
	int128_t vec1;
	AIVector2FloatClass *this;
	MAreal x;
	float result;
	int128_t vec1;
	CAutoPtr<AIChasePursuerClass,int> *this;
	uint128_t t1;
	uint128_t t2;
	CAutoPtr<AIChasePursuerClass,int> *this;
	uint128_t t1;
	uint128_t t2;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	MAreal dontCareAboutDistSquared;
	MAv4 targetPositionSnappedToNearestRoadMAv4;
	AIVector3FloatClass targetPositionSnappedToNearestRoad;
	MAv4 pursuersPositionSnappedToNearestRoadMAv4;
	MAreal pursuersDistanceSquaredToNearestRoad;
	MAreal pursuersNearestParameterAlongNearestRoad;
	AIVector3FloatClass pursuersPositionSnappedToNearestRoad;
	Class *currentRoadToUse;
	AIVector3FloatClass v3NewPosition;
	AIVector3FloatClass v3NewVelocity;
	MAreal rNewHeading;
	MAreal desiredSpeed;
	AIVector3FloatClass positionDiff;
	MAreal rCurrentSpeed;
	MAreal JUNCTION_CROSSING_SPEED;
	MAreal JUNCTION_SLOWDOWN_DISTANCE;
	MAreal rRoadEndFraction;
	MAreal speedStep;
	MAreal thresholdSquared;
	MAreal desiredNewHeading;
	MAreal desiredHeadingRelativePursuerHeading;
	MAreal newDesiredHeadingRelativePursuerHeading;
	CAutoPtr<AIChasePursuerClass,int> *this;
	AISearchRouteFinderRoadMapClass *this;
	fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,ri::fuz_container_failure_policy> *pAntiTargetListPtr;
	CAutoPtr<AIChasePursuerClass,int> *this;
	AISearchRouteFinderRoadMapClass *this;
	AISearchRouteFinderRoadMapClass *this;
	uint128_t t1;
	uint128_t t2;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	MAreal result;
	CAutoPtr<AIChasePursuerClass,int> *this;
	MAreal positionDiffSquared;
	MAreal rDesiredChaseDistance;
	MAreal pursuerSpeedFraction;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	MAv4 v4PursuerTangent;
	MAreal rTargetRoadParameter;
	MAreal rDontCareDistance;
	MAv4 v4DontCarePosition;
	AIVector3FloatClass v3TargetPosition;
	MAv4 v4TargetPosition;
	MAv4 v4TargetTangent;
	MAreal rPursuerDOTTargetTangents;
	MAreal dummy;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	MAreal dummy;
	CAutoPtr<AIChasePursuerClass,int> *this;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAv4 v4PositionSnappedToFakeRoad;
	MAv4 v4FakeRoadVectorUnit;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	MAreal dummy;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal dummy;
	CAutoPtr<AIChasePursuerClass,int> *this;
	float x;
	float y;
	float z;
	MAv4 *this;
	float x;
	float y;
	float z;
	Class *roadToUse;
	MAreal paramStep;
	MAreal newParam;
	AIVector3FloatClass v3NewHeadingVector;
	CAutoPtr<AIChasePursuerClass,int> *this;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAv4 v4CurrentVelocity;
	CAutoPtr<AIChasePursuerClass,int> *this;
	MAreal result;
	MAreal result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	MAreal result;
	MAv4 pursuersNewPositionSnappedToCurrentRoadMAv4;
	AIVector3FloatClass pursuersNewPositionSnappedToCurrentRoad;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	CAutoPtr<AIChasePursuerClass,int> *this;
	MAreal result;
	MAreal result;
	MAreal result;
	uint128_t t2;
	uint128_t t1;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	MAreal rNewHeading;
	CAutoPtr<AIChasePursuerClass,int> *this;
}

void AICopCarAIClass::SetCopTargetPacket(AICopControlPacketClass &inCopControlPacket) {
	AIVector3FloatClass v3PursuerPosition;
	CAutoPtr<AIChasePursuerClass,int> *this;
	MAreal result;
	MAreal result;
	MAreal result;
	AICopControlPacketClass &_ctor_arg;
	AIVector3FloatClass &rhs;
}

void AICopCarAIClass::ResetPathFinding() {
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
}

void AICopCarAIClass::CreateJourneyFromCurrentRoute(Class &destinationJourney) {
	int32 lanesAdded;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
}

Class* AICopCarAIClass::GetRouteCurrentRoad() {
	AISearchRouteFinderStateClass *currentRouteStatePtr;
}

void AICopCarAIClass::ResetPixieToPursuer() {
	MAv4 pursuerPos;
	MAv4 pursuerVel;
	AIVector2FloatClass v2PurserPos;
	AIVector2FloatClass v2PurserVel;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	float s;
	float t;
	float s;
	float t;
	AIVector2FloatClass *this;
	AIVector2FloatClass *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	MAreal result;
	AIVector2FloatClass *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	MAreal result;
	AISearchRoutePathTemplateClass<AISearchPathFinderStateClass> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<AISearchPathFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	AICopCarAIClass *this;
	AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
}

void AICopCarAIClass::UpdatePixie(AIVector2FloatClass &v2CopPosition, MAreal rCopSpeed, MAreal rCopHeading, AIVector3FloatClass &v3TargetPosition, MAreal rTargetHeading, MAreal rTargetSpeed, MAreal rCopToTargetDistanceSquared, MAreal rPursuerToTargetInOneSecondDistanceSquared) {
	AIVector2FloatClass v2TargetPosition;
	MAreal headingDifference;
	MAreal absHeadingDifference;
	AIVector2FloatClass copToPixieHeadingDirectionVector;
	MAreal copToPixieHeadingDirection;
	MAreal copHeadingRelativeCopToPixieHeadingDirection;
	MAreal copHeadingRelativePixieHeading;
	MAreal pixieHeadingRelativeCopToPixieHeadingDirection;
	MAreal distFromCopToPixieSquaredUpperLimit;
	bool carryOn;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	AISearchPathFinderCellMapPortalListClass *this;
	int8 offsetIndex;
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	MAreal x;
	CAutoPtr<AIChasePursuerClass,int> *this;
	AIVector2FloatClass *this;
	MAreal x;
	uint8 TargetStateArrayIndexHint;
	size_t s;
	fixed_list_node_pointers *new_back;
	fixed_list_node_pointers *p;
	AICopCarCoordinatorClass *this;
	fixed_list_node_pointers *new_node;
	fixed_list_node_pointers *p;
	AISearchPathFinderCellMapPortalClass *pPortal;
	AISearchPathFinderCellMapPortalListClass *this;
	int8 offsetIndex;
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	AISearchPathFinderCellMapPortalClass *this;
	fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	AISearchPathFinderCellMapPortalListClass *this;
	int8 offsetIndex;
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	AIVector2FloatClass *this;
	AIVector2FloatClass &rhs;
	AIVector2FloatClass &rhs;
	float thisLength;
	AIVector2FloatClass *this;
	MAreal x;
	MAreal x;
	MAreal x;
	MAreal x;
	MAreal x;
	MAreal requiredTargetProximity;
	MAreal requiredTargetProximitySquared;
	AIVector2FloatClass pixieTarget;
	float inhibitors[5];
	bool useInhibitor[5];
	CAutoPtr<AIChasePursuerClass,int> *this;
	AISearchPathFinderCellMapPortalClass *currentPortalPtr;
	AISearchPathFinderCellMapPortalListClass *this;
	int8 offsetIndex;
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	AISearchPathFinderCellMapPortalClass *this;
	fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list_node_pointers *new_back;
	fixed_list_node_pointers *p;
	AISearchPathFinderCellMapPortalClass *this;
	fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_node;
	fixed_list_node_pointers *p;
	AISearchPathFinderCellMapPortalClass *this;
	uint32 inPortalStateIndex;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy> *this;
	AIVector2FloatClass *this;
	AISearchPathFinderCellMapPortalClass *this;
	fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchPathFinderStateClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	AISearchPathFinderCellMapPortalClass *this;
	fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy> *this;
	AIVector2FloatClass *this;
	MAreal x;
	AIVector2FloatClass *this;
	MAreal x;
	AIVector2FloatClass *this;
	AIVector2FloatClass *this;
	AISearchPathFinderCellMapPortalClass *pPortal;
	AISearchPathFinderCellMapPortalListClass *this;
	int8 offsetIndex;
	fixed_list_iterator<fuz::fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderCellMapPortalClass,16,ri::fuz_container_failure_policy> *this;
	AISearchPathFinderCellMapPortalClass *this;
	uint32 inPortalStateIndex;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchPathFinderStateClass,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchPathFinderStateClass,8,ri::fuz_container_failure_policy> *this;
	MAreal desiredPursuitDistance;
	MAreal desiredPursuitDistanceReciprocal;
	MAreal desiredPursuitDistanceSquaredReciprocal;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	AIVector2FloatClass targetPosition;
	AIVector2FloatClass targetPositionToOldPixiePosition;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	AIVector2FloatClass *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	uint8 inhibitorIndex;
	AIVector2FloatClass &rhs;
	float thisLength;
	float &rhs;
	AIVector2FloatClass *this;
	AIVector2FloatClass *this;
	AIVector2FloatClass *this;
	AIVector2FloatClass *this;
}

MAreal AICopCarAIClass::UpdateVehicleManipulationPacket(AIVector3FloatClass &v3PursuerPosition, MAreal rPursuerHeading, MAreal rPursuerSpeed, MAreal rPursuerVelocityHeading, MAreal rPursuerToTargetDistanceSquared, MAreal rPursuerHeadingRelativeHeadingToTarget, MAreal rPursuerToTargetInOneSecondDistanceSquared) {
	AIVector2FloatClass v2PursuerPosition;
	MAreal rAbsPursuerSpeed;
	MAreal thrust;
	MAreal steer;
	bool handbrake;
	MAreal burnout;
	AIVector2FloatClass v2PursuerToPixieVector;
	MAreal rPursuerToPixieHeading;
	MAreal rPursuerHeadingRelativePursuerToPixieHeading;
	MAreal rPursuerVelocityHeadingRelativePursuerToPixieHeading;
	AIVector2FloatClass v2SpoofPixiePosition;
	MAreal rNewDeviation;
	MAreal rNewPixieWallBlockageDistance;
	MAreal deviationRatio;
	AIVector2FloatClass v2EndOfPathPosition;
	MAreal rPursuerToPixieDistanceSquared;
	AIVector2FloatClass v2PixieToEndOfPathVector;
	AIVector2FloatClass v2PursuerToEndOfPathVector;
	MAreal rPixieToEndOfPathHeading;
	MAreal rPursuerToEndOfPathHeading;
	MAreal rAbsPursuerHeadingRelativePursuerToPixieHeading;
	MAreal rPursuerHeadingRelativePursuerToEndOfPathHeading;
	MAreal rAbsPursuerHeadingRelativePursuerToEndOfPathHeading;
	MAreal rPursuerHeadingRelativePixieHeading;
	MAreal rAbsPursuerHeadingRelativePixieHeading;
	MAreal rPursuerToPixieHeadingRelativePixieToEndOfPathHeading;
	MAreal rAbsPursuerToPixieHeadingRelativePixieToEndOfPathHeading;
	MAreal pixieChaseDistanceSquared;
	AIVector2FloatClass v2DesiredPursuerPosition;
	MAreal rAbsPursuerToDesiredPursuerPositionDistanceSquared;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	MAreal x;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	AIVector2FloatClass *this;
	AIVector2FloatClass *this;
	AIVector2FloatClass *this;
	MAreal x;
	AIVector2FloatClass &rhs;
	CAutoPtr<AIChasePursuerClass,int> *this;
	AISearchPathFinderCellMapClass *this;
	MAreal inReciprocalDesiredSpeed;
	MAreal muliplier;
	AIVector2FloatClass v2PursuerToPixieVectorRotated90Degrees;
	AIVector2FloatClass v2PursuerToPixieVectorNormalised;
	unsigned char newHeightLevelsArray[2];
	AIVector2FloatClass blockagePositionArray[2];
	uint8 blockageToPass;
	bool passOnTheOutside;
	float thisLength;
	MAreal distanceToCheckAhead;
	uint8 pixieWallBlockedStatus;
	AIVector2FloatClass thePixieWallPosition;
	uint8 currentWallIndex;
	AIVector3FloatClass v3PixieWallPosition;
	AISearchPathFinderStateClass state;
	AIVector3FloatClass *this;
	AIVector2FloatClass *this;
	AIVector2FloatClass v2PursuerToBlockageVector;
	AIVector2FloatClass alpha;
	AIVector2FloatClass beta;
	MAreal multy;
	AIVector2FloatClass *this;
	AIVector2FloatClass *this;
	MAreal muliplier;
	AIVector2FloatClass v2PursuerToPixieVectorRotated90Degrees;
	AIVector2FloatClass v2PursuerToPixieVectorNormalised;
	unsigned char newHeightLevelsArray[2];
	float thisLength;
	MAreal distanceToCheckAhead;
	uint8 pixieWallBlockedStatus;
	MAreal curvatureOffset;
	AIVector2FloatClass thePixieWallPosition;
	float result;
	int128_t vec1;
	uint8 currentWallIndex;
	AIVector3FloatClass v3PixieWallPosition;
	AISearchPathFinderStateClass state;
	AIVector3FloatClass *this;
	AIVector2FloatClass *this;
	AIVector2FloatClass &rhs;
	MAreal x;
	MAreal x;
	MAreal x;
	MAreal x;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	AIVector2FloatClass *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	MAreal x;
	AIVector2FloatClass *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	MAreal absSlideValue;
	MAreal multiplierA;
	MAreal multiplierB;
	MAreal multiplierC;
	MAreal totalSteerMultiplier;
	CAutoPtr<IVehicle,int> piPursuerVehicle;
	MAreal totalDesiredSpeedMultiplier;
	MAreal desiredSpeed;
	MAreal x;
	CAutoPtr<AIChasePursuerClass,int> *this;
	MAv3 *vehicleAngularVelocityPtr;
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
	CAutoPtr<AIChasePursuerClass,int> *this;
	MAreal speedCap;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	MAreal result;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	MAreal fThrustIn;
	MAreal fSteerValueIn;
	bool bHandbrakeIn;
	MAreal fBurnoutIn;
	CAutoPtr<AIChasePursuerClass,int> *this;
	MAreal x;
	CAutoPtr<AIChasePursuerClass,int> *this;
	MAreal fThrustIn;
	MAreal fSteerValueIn;
	bool bHandbrakeIn;
	MAreal fBurnoutIn;
	CAutoPtr<AIChasePursuerClass,int> *this;
	MAreal x;
	MAreal x;
	MAreal thrustMultiplier;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<IVehicle,int> piPursuerVehicle;
	CAutoPtr<AIChasePursuerClass,int> *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	MAreal fThrustIn;
	MAreal fSteerValueIn;
	bool bHandbrakeIn;
	MAreal fBurnoutIn;
	CAutoPtr<AIChasePursuerClass,int> *this;
	MAreal x;
	AIVector2FloatClass *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	MAreal result;
	AIVector2FloatClass *this;
	CAutoPtr<AIChasePursuerClass,int> *this;
	MAreal result;
}

bool AICopCarAIClass::UpdatePursuerCellMapState(AIVector3FloatClass &v3CopsNewPosition, MAreal rCopsNewHeading) {
	AIVector2FloatClass v2CopsNewPosition;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass newCopState;
}

void AICopCarAIClass::ApplyHandOfGod(MAreal deviationRatio) {
	CAutoPtr<IVehicle,int> pPursuerVehicle;
	MAv4 position;
	MAv4 velocity;
	MAreal componentOfVelocityInDirectionOfFrontLength;
	MAreal componentOfVelocityInDirectionOfSideLength;
	CAutoPtr<AIChasePursuerClass,int> *this;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal dummy;
	MAreal result;
	MAreal dummy;
	MAv4 result;
	AIVector2FloatClass *this;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal x;
	MAreal x;
	MAreal x;
	AIVector2FloatClass v2BlockagePosition;
	bool blockageFound;
	MAreal latitudinalOffset;
	MAreal latitudinalOffsetMultiplier;
	MAreal longitudinalOffsetMidValue;
	MAreal x;
	MAreal longitudinalOffsetAdjustment;
	AIVector3FloatClass v3TestPoint;
	AISearchPathFinderStateClass state;
	MAreal dummy;
	MAreal s;
	MAv4 result;
	MAreal dummy;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal slideMagnitude;
	MAreal y;
	MAreal y;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	MAreal dummy;
	MAreal result;
	MAreal result;
	MAreal s;
	MAreal dummy;
	CAutoPtr<AIChasePursuerClass,int> *this;
	MAreal dummy;
	MAreal result;
	MAreal torqueMagnitude;
	CAutoPtr<AIChasePursuerClass,int> *this;
	MAreal s;
	MAreal dummy;
	CAutoPtr<AIChasePursuerClass,int> *this;
	MAreal dummy;
	MAreal result;
	MAreal torqueMagnitude;
	CAutoPtr<AIChasePursuerClass,int> *this;
	MAreal s;
	MAreal dummy;
	MAv4 vehicleToPixieVectorNormalised;
	MAreal rMassFactor;
	MAreal mult;
	MAreal result;
	MAreal dummy;
	MAv4 *this;
	MAreal x;
	MAreal y;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	CAutoPtr<AIChasePursuerClass,int> *this;
	MAreal s;
	MAreal dummy;
	MAreal s;
	MAreal dummy;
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

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
}

float AIVector2FloatClass::length() {
	AIVector2FloatClass *this;
	AIVector2FloatClass &rhs;
	AIVector2FloatClass *this;
}

float AIVector3FloatClass::length() {
	AIVector3FloatClass *this;
	AIVector3FloatClass &rhs;
	AIVector3FloatClass *this;
}

void AISearchMicroPathFinderClass::~AISearchMicroPathFinderClass(int __in_chrg) {
	size_t size;
}

MAv4 AIChasePursuerClass::GetPursuerPosition() {
	CAutoPtr<CCharacter,int> *this;
	CAutoPtr<CCharacter,int> *this;
	CAutoPtr<CCharacter,int> *this;
	uint128_t t1;
	uint128_t t2;
}

MAreal AIChasePursuerClass::GetPursuerHeading() {
	CAutoPtr<CCharacter,int> *this;
	CAutoPtr<CCharacter,int> *this;
	CAutoPtr<CCharacter,int> *this;
}

MAv4 AIChasePursuerClass::GetPursuerHeadingVector() {
	CAutoPtr<CCharacter,int> *this;
	CAutoPtr<CCharacter,int> *this;
	CAutoPtr<CCharacter,int> *this;
	uint128_t t1;
	uint128_t t2;
}

MAv4 AIChasePursuerClass::GetPursuerVelocity() {
	CAutoPtr<CCharacter,int> *this;
	CAutoPtr<CCharacter,int> *this;
	CAutoPtr<CCharacter,int> *this;
	uint128_t t1;
	uint128_t t2;
}

MAreal AIChasePursuerClass::GetPursuerSpeed() {
	CAutoPtr<CCharacter,int> *this;
	CAutoPtr<CCharacter,int> *this;
	CAutoPtr<CCharacter,int> *this;
	MAreal result;
}

void AICopCarAIClass::Step() {}

void AICopCarAIClass::StartCop() {}

CAutoPtr<AIChasePursuerClass,int> AICopCarAIClass::GetChasePursuerPtr() {}

void AICopCarAIClass::SetChaseTargetPtr(CAutoPtr<AIChaseTargetClass,int> inChaseTargetPtr) {}

CAutoPtr<AIChaseTargetClass,int> AICopCarAIClass::GetChaseTargetPtr() {}

void AICopCarAIClass::RemoveAntiTarget(CAutoPtr<AIChaseAntiTargetClass,int> inAntiTargetPtr) {}

uint8 AICopCarAIClass::GetNumAntiTargets() {}

CAutoPtr<AIChaseAntiTargetClass,int> AICopCarAIClass::GetAntiTargetPtr(uint8 inAntiTargetIndex) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
}

ECopStatus AICopCarAIClass::GetStatus() {}

void AICopCarAIClass::Reset() {}

void AICopCarAIClass::ResetRouteFinding() {
	AISearchRoutePathTemplateClass<AISearchRouteFinderStateClass> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<AISearchRouteFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<AISearchRouteFinderStateClass,200,ri::fuz_container_failure_policy> *this;
}

fixed_list_node_pointers* fuz::fixed_node_allocator<AISearchPathFinderStateClass, 200, fuz::fixed_list_node_pointers, ri::fuz_container_failure_policy>::allocate(AISearchPathFinderStateClass &val) {
	fixed_node<AISearchPathFinderStateClass,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<AISearchPathFinderStateClass,200,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<AISearchPathFinderStateClass,fuz::fixed_list_node_pointers> *to;
	AISearchPathFinderStateClass &from;
	void *place;
	AISearchPathFinderStateClass &val;
	AISearchPathFinderStateClass &rhs;
	fixed_node<AISearchPathFinderStateClass,fuz::fixed_list_node_pointers> *to;
	AISearchPathFinderStateClass &from;
	void *place;
	AISearchPathFinderStateClass &val;
	AISearchPathFinderStateClass &rhs;
}

creator_function_return_type hamster::CCagedObjectCreator<AICopCarAIClass, AICopCarAIClass, 13>::Create() {}

AIVector2FloatClass& AISearchPathFinderStateClass::GetPositionVector() {}

int32 AISearchPathFinderStateClass::GetRegionIndex() {}

AIVector2U32Class AISearchPathFinderStateClass::GetCellMapCoords() {
	AIVector2IntegerClassTemplate<unsigned int> *this;
}

uint8 AISearchPathFinderStateClass::GetHeightLevel() {}

uint8 AISearchPathFinderStateClass::GetHeadingDirection() {}

int8 AISearchPathFinderStateClass::GetParentTurning() {}

uint8 AISearchPathFinderStateClass::GetPortalIndex() {}

void fuz::fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass, int>, 5, ri::fuz_container_failure_policy>::remove(CAutoPtr<AIChaseAntiTargetClass,int> &val) {
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptrs;
	CAutoPtr<AIChaseAntiTargetClass,int> &rhs;
	fixed_list<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

void _GLOBAL_$I$z__Projects_Driver4_Ai_NewCopCarAI_AICopCarAI_AICopCarAI.cpp8yaaaa() {}
