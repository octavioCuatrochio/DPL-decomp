// STATUS: NOT STARTED

#include "AISearchPathFinderCellMap.h"

typedef AIVector2IntegerClassTemplate<int> AIVector2S32Class;

struct AIVector2IntegerClassTemplate<int> {
private:
	int m_s;
	int m_t;
	
public:
	AIVector2IntegerClassTemplate();
	AIVector2IntegerClassTemplate();
	AIVector2IntegerClassTemplate();
	AIVector2IntegerClassTemplate<int>& operator=();
	int s();
	int t();
	void setS();
	void setT();
	AIVector2IntegerClassTemplate<int> operator+();
	AIVector2IntegerClassTemplate<int>& operator+=();
	AIVector2IntegerClassTemplate<int> operator-();
	AIVector2IntegerClassTemplate<int>& operator-=();
	AIVector2IntegerClassTemplate<int> operator-();
	AIVector2IntegerClassTemplate<int> operator*();
	AIVector2IntegerClassTemplate<int>& operator*=();
	bool operator==();
	bool operator!=();
	unsigned int norm();
	void convertPointersFromOffsets();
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

static signed char circularSteppingArrayForEvenColumns[10][2] = {
	/* [0] = */ {
		/* [0] = */ -1,
		/* [1] = */ 0
	},
	/* [1] = */ {
		/* [0] = */ -1,
		/* [1] = */ -1
	},
	/* [2] = */ {
		/* [0] = */ 0,
		/* [1] = */ -1
	},
	/* [3] = */ {
		/* [0] = */ 1,
		/* [1] = */ -1
	},
	/* [4] = */ {
		/* [0] = */ 1,
		/* [1] = */ 0
	},
	/* [5] = */ {
		/* [0] = */ 0,
		/* [1] = */ 1
	},
	/* [6] = */ {
		/* [0] = */ -1,
		/* [1] = */ 0
	},
	/* [7] = */ {
		/* [0] = */ -1,
		/* [1] = */ -1
	},
	/* [8] = */ {
		/* [0] = */ 0,
		/* [1] = */ -1
	},
	/* [9] = */ {
		/* [0] = */ 1,
		/* [1] = */ -1
	}
};

static signed char circularSteppingArrayForOddColumns[10][2] = {
	/* [0] = */ {
		/* [0] = */ -1,
		/* [1] = */ 1
	},
	/* [1] = */ {
		/* [0] = */ -1,
		/* [1] = */ 0
	},
	/* [2] = */ {
		/* [0] = */ 0,
		/* [1] = */ -1
	},
	/* [3] = */ {
		/* [0] = */ 1,
		/* [1] = */ 0
	},
	/* [4] = */ {
		/* [0] = */ 1,
		/* [1] = */ 1
	},
	/* [5] = */ {
		/* [0] = */ 0,
		/* [1] = */ 1
	},
	/* [6] = */ {
		/* [0] = */ -1,
		/* [1] = */ 1
	},
	/* [7] = */ {
		/* [0] = */ -1,
		/* [1] = */ 0
	},
	/* [8] = */ {
		/* [0] = */ 0,
		/* [1] = */ -1
	},
	/* [9] = */ {
		/* [0] = */ 1,
		/* [1] = */ 0
	}
};

bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

AISearchPathFinderCellMapClass* AISearchPathFinderCellMapClass::AISearchPathFinderCellMapClass(bool inUseWideTurningCircle) {
	CAutoPtr<ICopRoutefindMap,int> *this;
	uint32 numRegions;
}

AISearchPathFinderCellMapClass* AISearchPathFinderCellMapClass::AISearchPathFinderCellMapClass(bool inUseWideTurningCircle, eHeuristicType inHeuristicSetting) {
	CAutoPtr<ICopRoutefindMap,int> *this;
	uint32 numRegions;
}

AISearchPathFinderStateClass AISearchPathFinderCellMapClass::GenerateState(AIVector3FloatClass &posVectIn, uint8 heightLevelIn, MAreal headingAngleIn, uint8 &arrayIndexHint, int8 parentTurningIn) {
	AIVector2U32Class cellMapCoords;
	AIVector2FloatClass alignedPosVect;
	int32 regionIndex;
	uint8 headingIndex;
	AISearchPathFinderStateClass newState;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	int32 inRegionIndex;
	uint8 inHeightLevel;
	uint8 inHeadingDirection;
	int8 inParentTurning;
	uint8 i;
	int32 inRegionIndex;
	uint8 inHeightLevel;
	uint8 inHeadingDirection;
	int8 inParentTurning;
	uint8 heightMatchResult;
	MAreal nearestRoadToTargetDistSquared;
	MAreal parameterOnNearestRoadToTarget;
	MAv4 mav4PosVect;
	MAv4 mav4HeightOffsetVector;
	MAv4 mav4PositionOnNearestRoadToTarget;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	AIVector3FloatClass *this;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	uint8 inHeightLevel;
	int32 inRegionIndex;
	uint8 inHeightLevel;
	uint8 inHeadingDirection;
	int8 inParentTurning;
	AISearchPathFinderStateClass *this;
	AIVector2FloatClass *this;
}

bool AISearchPathFinderCellMapClass::GetSuccessors(AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass> &theAISearchAStar, AISearchPathFinderStateClass &currentState, MAreal costSoFar) {
	AISearchPathFinderStateClass newSuccessorAISearchPathFinderStates[5];
	float costArray[5];
	AIVector2S32Class newSignedCellMapCoords;
	AIVector2U32Class newCellMapCoords;
	AIVector2FloatClass newPositionVector;
	int32 newRegionIndex;
	uint8 offspringIndex;
	MAreal localCostAdjustment;
	uint8 startIndex;
	uint8 endIndex;
	uint8 backupIndex;
	bool successorAdded;
	AISearchPathFinderStateClass *this;
	uint8 offSpringCount;
	int8 circularSteppingXOffset;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AIVector2FloatClass *this;
	AISearchPathFinderStateClass *this;
	AIVector2FloatClass *this;
	AISearchPathFinderStateClass *this;
	AIVector2FloatClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	int s;
	AISearchPathFinderStateClass *this;
	int t;
	int32 inRegionIndex;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	uint8 validOffspringCount;
	AISearchPathFinderStateClass *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AISearchPathFinderCellMapPortalClass,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	AISearchPathFinderCellMapPortalListClass *this;
	AISearchPathFinderStateClass *this;
}

MAreal AISearchPathFinderCellMapClass::GetStateTransitionCost(AISearchPathFinderStateClass &currentState, AISearchPathFinderStateClass &targetState) {
	uint32 SeperationTag;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AIVector2FloatClass *this;
	AISearchPathFinderStateClass *this;
	AIVector2FloatClass *this;
	AISearchPathFinderStateClass *this;
	AIVector2FloatClass *this;
	AISearchPathFinderStateClass *this;
	AIVector2FloatClass *this;
}

MAreal AISearchPathFinderCellMapClass::GetCellTransitionCost(AISearchPathFinderStateClass &currentState, AISearchPathFinderStateClass &targetState) {
	uint32 SeperationTag;
	AISearchPathFinderStateClass *this;
	AIVector2FloatClass *this;
	AISearchPathFinderStateClass *this;
	AIVector2FloatClass *this;
	AISearchPathFinderStateClass *this;
	AIVector2FloatClass *this;
	AISearchPathFinderStateClass *this;
	AIVector2FloatClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
}

MAreal AISearchPathFinderCellMapClass::GetCellEntryCost(AISearchPathFinderStateClass &targetState, uint8 currentHeightLevel, MAreal costSoFar) {
	static short unsigned int heightMaskFromHeightLevel[8] = {
		/* [0] = */ 0,
		/* [1] = */ 3,
		/* [2] = */ 7,
		/* [3] = */ 0,
		/* [4] = */ 6,
		/* [5] = */ 0,
		/* [6] = */ 0,
		/* [7] = */ 7
	};
	static unsigned char heightLevelFromHeightMask[6] = {
		/* [0] = */ 0,
		/* [1] = */ 1,
		/* [2] = */ 2,
		/* [3] = */ 0,
		/* [4] = */ 4,
		/* [5] = */ 7
	};
	uint16 shortMask;
	sTemporaryBlockage *iter;
	size_t index;
	MAreal chaseCarWidth;
	MAreal chaseCarLength;
	fixed_vector<AISearchPathFinderCellMapClass::sTemporaryBlockage,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<AISearchPathFinderCellMapClass::sTemporaryBlockage,32,ri::fuz_container_failure_policy> *this;
	AIVector2FloatClass v2ProjectedTemporaryBlockagePosition;
	AIVector2FloatClass vectorToPoint;
	MAreal scalarComponentInDirectionOfCivTravelSquared;
	MAreal scalarComponentPerpendicularToDirectionOfCivTravelSquared;
	MAreal widthTolerance;
	MAreal lengthTolerance;
	float &rhs;
	AIVector2FloatClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
}

MAreal AISearchPathFinderCellMapClass::StateDistanceEstimate(AISearchPathFinderStateClass &currentState, AISearchPathFinderStateClass &targetState) {
	AIVector2FloatClass distanceVector;
	AIVector2FloatClass normalisedDistanceVector;
	MAreal lengthSquared;
	MAreal startManouvreCost;
	MAreal targetManouvreCost;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass &rhs;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	float thisLength;
	AISearchPathFinderStateClass *this;
	MAreal currentStateHeadingDeviation;
	AISearchPathFinderStateClass *this;
	AIVector2FloatClass targetHeadingVector;
	MAreal targetStateHeadingDeviation;
	AIVector2FloatClass pointLeftOfTarget;
	AIVector2FloatClass pointRightOfTarget;
	AIVector2FloatClass pointAheadOfTarget;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
}

bool AISearchPathFinderCellMapClass::InitCellMapDataArray() {
	CompressedMap *currentCompressedMapPtr;
	bool dataPresent;
	CAutoPtr<ICopRoutefindMap,int> *this;
	float s;
	float t;
}

uint32 AISearchPathFinderCellMapClass::GetNewRegionIndexFromRegionAndCellMapCoords(uint32 oldRegionIndex, AIVector2S32Class &oldRegionCellMapCoords) {
	int32 offspringRegionXStep;
	int32 offspringRegionZStep;
	AIVector2IntegerClassTemplate<int> *this;
	AIVector2IntegerClassTemplate<int> *this;
	AIVector2IntegerClassTemplate<int> *this;
	int s;
	AIVector2IntegerClassTemplate<int> *this;
	AIVector2IntegerClassTemplate<int> *this;
	AIVector2IntegerClassTemplate<int> *this;
	int s;
	AIVector2IntegerClassTemplate<int> *this;
	AIVector2IntegerClassTemplate<int> *this;
	AIVector2IntegerClassTemplate<int> *this;
	int t;
	AIVector2IntegerClassTemplate<int> *this;
	AIVector2IntegerClassTemplate<int> *this;
	AIVector2IntegerClassTemplate<int> *this;
	int t;
}

AISearchPathFinderStateClass AISearchPathFinderCellMapClass::GetNearestClearCell(AISearchPathFinderStateClass &currentPathFinderState, uint8 currentHeightLevel) {
	bool clearCellFound;
	AISearchPathFinderStateClass currentState;
	AIVector2FloatClass newPositionVector;
	AIVector2S32Class newSignedCellMapCoords;
	AIVector2U32Class newCellMapCoords;
	AISearchPathFinderStateClass &rhs;
	uint32 ring;
	uint8 step;
	uint32 rep;
	uint8 stepToUse;
	int8 circularSteppingXOffset;
	int s;
	int t;
	AISearchPathFinderStateClass *this;
	AIVector2FloatClass *this;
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

AIVector2FloatClass& AISearchPathFinderStateClass::GetPositionVector() {}

int32 AISearchPathFinderStateClass::GetRegionIndex() {}

AIVector2U32Class AISearchPathFinderStateClass::GetCellMapCoords() {
	AIVector2IntegerClassTemplate<unsigned int> *this;
}

uint8 AISearchPathFinderStateClass::GetHeightLevel() {}

uint8 AISearchPathFinderStateClass::GetHeadingDirection() {}

int8 AISearchPathFinderStateClass::GetParentTurning() {}

uint8 AISearchPathFinderStateClass::GetPortalIndex() {}

AISearchPathFinderCellMapRegionClass* AISearchPathFinderCellMapClass::GetCellMapRegionArray() {}

bool AISearchAStarClass<AISearchPathFinderCellMapClass, AISearchPathFinderStateClass>::AddSuccessor(AISearchPathFinderStateClass &State, MAreal gCost) {
	Node *newNode;
	AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass> *this;
	Node *address;
	FixedSizeAllocator<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node> *this;
	void *place;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,10,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<AISearchAStarClass<AISearchPathFinderCellMapClass,AISearchPathFinderStateClass>::Node *,10,ri::fuz_container_failure_policy> *this;
}

MAreal AISearchPathFinderCellMapClass::GetSuccessorCost(AISearchPathFinderStateClass &currentState, AISearchPathFinderStateClass &targetState, MAreal costSoFar) {
	MAreal pixieChaseDistance;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
}

MAreal AISearchPathFinderCellMapClass::GetStateEntryCost(AISearchPathFinderStateClass &targetState) {
	static short unsigned int heightMaskFromHeightLevel[5];
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
}

uint8 AISearchPathFinderCellMapClass::GetValidHeightsInCell(AISearchPathFinderStateClass &targetState) {
	static unsigned char heightLevelFromHeightMask[6] = {
		/* [0] = */ 0,
		/* [1] = */ 1,
		/* [2] = */ 2,
		/* [3] = */ 0,
		/* [4] = */ 4,
		/* [5] = */ 5
	};
	int32 arrayIndex;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
}

uint8 AISearchPathFinderCellMapClass::GetLowestHeightInCell(AISearchPathFinderStateClass &targetState) {
	static unsigned char heightLevelFromHeightMask[6];
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
	AISearchPathFinderStateClass *this;
}

int32 AISearchPathFinderCellMapClass::GetArrayIndexFromRegionIndex(int32 testRegionIndex) {
	int i;
}

uint8 AISearchPathFinderCellMapClass::GetHeadingIndexFromHeadingAngle(MAreal headingAngle) {}

void AISearchPathFinderCellMapClass::SetTemporaryBlockagesListPointer(fixed_vector<AISearchPathFinderCellMapClass::sTemporaryBlockage,32,ri::fuz_container_failure_policy> *temporaryBlockagesListPointer) {
	MAreal projectedChaseCarSpeed;
}

void _GLOBAL_$I$z__Projects_Driver4_Ai_NewCopCarAI_AISearchPathFinderCellMap_AISearchPathFinderCellMap.cpprDaaaa() {}
