// STATUS: NOT STARTED

#include "AISearchRouteFinderRoadMap.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb10629;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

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
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

AISearchRouteFinderRoadMapClass* AISearchRouteFinderRoadMapClass::AISearchRouteFinderRoadMapClass(Class &atlas) {
	HamsterRandomClass *this;
	uint32 t;
	int seed;
	int i;
}

bool AISearchRouteFinderRoadMapClass::GetSuccessors(AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass> &theAISearchAStar, AISearchRouteFinderStateClass &currentState, MAreal costSoFar) {
	AISearchRouteFinderStateClass currentSuccessorState;
	Class *currentRoad;
	AISearchRouteFinderStateClass *this;
	AISearchRouteFinderStateClass *this;
	AISearchRouteFinderStateClass *this;
	Class *currentLane;
	Class *this;
	unsigned char junctionExitIndex;
	Class &AILaneJunctionExit;
	Class *offspringLanePtr;
	AIExtremityEnum offspringExtremity;
	Class *offspringRoadPtr;
	bool permittableSuccessor;
	unsigned char connectorExitIndex;
	ConnectorClass &AILaneConnectorExit;
	Class *offspringLanePtr;
	AIExtremityEnum offspringExtremity;
	Class *offspringRoadPtr;
	bool permittableSuccessor;
	Class *this;
	Class *this;
	unsigned char junctionExitIndex;
	Class *offspringRoadPtr;
	AIExtremityEnum offspringExtremity;
	bool permittableSuccessor;
	unsigned char connectorExitIndex;
	Class *offspringRoadPtr;
	AIExtremityEnum offspringExtremity;
	bool permittableSuccessor;
}

bool AISearchRouteFinderRoadMapClass::GetRandomSuccessor(AISearchRouteFinderStateClass &currentState, AISearchRouteFinderStateClass &outSuccessorState, bool avoidAntiTargets, bool favourTurns) {
	MAreal totalScore;
	MAreal minimumCost;
	unsigned int numberOf;
	AISearchRouteFinderStateClass successorStateArray[10];
	float successorCostScoreArray[10];
	MAreal selector;
	AISearchRouteFinderStateClass *this;
	AISearchRouteFinderStateClass *this;
	AISearchRouteFinderStateClass *this;
	Class *currentLane;
	bool tryAgain;
	Class *this;
	unsigned char junctionExitIndex;
	Class &AILaneJunctionExit;
	Class *offspringLanePtr;
	AIExtremityEnum offspringExtremity;
	Class *offspringRoadPtr;
	bool permittableSuccessor;
	unsigned char connectorExitIndex;
	ConnectorClass &AILaneConnectorExit;
	Class *offspringLanePtr;
	AIExtremityEnum offspringExtremity;
	Class *offspringRoadPtr;
	bool permittableSuccessor;
	Class *currentRoad;
	bool tryAgain;
	Class *this;
	Class *this;
	unsigned char junctionExitIndex;
	Class *offspringRoadPtr;
	AIExtremityEnum offspringExtremity;
	bool permittableSuccessor;
	unsigned char connectorExitIndex;
	Class *offspringRoadPtr;
	AIExtremityEnum offspringExtremity;
	bool permittableSuccessor;
	uint32 index;
	MAreal tempCost;
	uint32 index;
	unsigned int index;
	MAreal tempScore;
	unsigned int index;
}

MAreal AISearchRouteFinderRoadMapClass::GetStateTransitionCost(AISearchRouteFinderStateClass &currentState, AISearchRouteFinderStateClass &targetState) {
	Class *currentLane;
	Class *this;
	unsigned char junctionExitIndex;
	unsigned char connectorExitIndex;
	Class *currentRoad;
	Class *this;
	Class *this;
	unsigned char junctionExitIndex;
	unsigned char connectorExitIndex;
}

MAreal AISearchRouteFinderRoadMapClass::GetTotalAntiTargetCost(AISearchRouteFinderStateClass &pState) {
	MAreal totalcost;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<AIChaseAntiTargetClass,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > iter;
	MAv4 antiTargetPosition;
	MAreal nearestDistanceSquared;
	MAv4 nearestPosition;
	MAreal cost;
	uint128_t t1;
	uint128_t t2;
}

Class* AISearchRouteFinderRoadMapClass::GetNearestRoadToPosition(AIVector3FloatClass &positionToCheck, MAreal &outDistanceSquared, AIVector3FloatClass &outPositionOnRoad, MAreal &outParameterOnRoad, bool considerHelicopterRouteFindRoads, bool considerVehicleRouteFindRoads) {
	MAv4 positionToCheckMAv4;
	MAv4 outPositionOnRoadMAv4;
	Class *currentRoad;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	uint32 currentPermittedRoadsSubSetArrayIndex;
	MAreal thisRoadDistanceSquared;
	MAv4 thisRoadClosestPosition;
	MAreal thisRoadClosestParameter;
	MAreal result;
	MAreal result;
	MAreal result;
	AIVector3FloatClass *this;
}

bool AISearchRouteFinderRoadMapClass::GetRoadIsPermittable(Class *roadPtr, AIExtremityEnum roadJoiningExtremity) {
	uint8 pavementLaneCount;
	uint8 ui8OffspringRoadFlags;
	bool found;
	uint32 currentPermittedRoadsSubSetArrayIndex;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
	Class *this;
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

void HamsterRandomClass::seed(int seed) {
	int i;
}

int32 HamsterRandomClass::asInt32() {}

MAv4 AIChaseAntiTargetClass::GetAntiTargetPosition() {
	CAutoPtr<const CCharacter,int> *this;
	uint128_t t1;
	uint128_t t2;
}

bool AISearchAStarClass<AISearchRouteFinderRoadMapClass, AISearchRouteFinderStateClass>::AddSuccessor(AISearchRouteFinderStateClass &State, MAreal gCost) {
	Node *newNode;
	AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass> *this;
	Node *address;
	FixedSizeAllocator<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node> *this;
	void *place;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,10,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<AISearchAStarClass<AISearchRouteFinderRoadMapClass,AISearchRouteFinderStateClass>::Node *,10,ri::fuz_container_failure_policy> *this;
}

MAreal AISearchRouteFinderRoadMapClass::GetSuccessorCost(AISearchRouteFinderStateClass &parentState, AISearchRouteFinderStateClass &childState) {}

MAreal AISearchRouteFinderRoadMapClass::GetTraversalCost(AISearchRouteFinderStateClass &pState) {
	AISearchRouteFinderStateClass *this;
	AISearchRouteFinderStateClass *this;
}

MAreal AISearchRouteFinderRoadMapClass::GetJunctionTraversalCost(AISearchRouteFinderStateClass &parentState, AISearchRouteFinderStateClass &childState) {
	MAreal dotProduct;
}

MAreal AISearchRouteFinderRoadMapClass::StateDistanceEstimate(AISearchRouteFinderStateClass &currentState, AISearchRouteFinderStateClass &targetState) {}

MAreal AISearchRouteFinderRoadMapClass::PositionDistanceEstimate(AISearchRouteFinderStateClass &currentState, MAv4ref targetCoord) {}

void _GLOBAL_$I$z__Projects_Driver4_Ai_NewCopCarAI_AISearchRouteFinderRoadMap_AISearchRouteFinderRoadMap.cppXEaaaa() {}
