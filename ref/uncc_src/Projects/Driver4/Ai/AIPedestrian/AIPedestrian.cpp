// STATUS: NOT STARTED

#include "AIPedestrian.h"

enum EActionLifetime {
	EAction_Initialise = 0,
	EAction_Step = 1,
	EAction_UnInitialise = 2
};

struct SHamsterObject_InCage<PedestrianClass,hamster::EFactoryType,EFactoryType_AIPedestrian,PedestrianClass,ECageType_AIPedestrianCage> {
	SHamsterObject_InCage<PedestrianClass,hamster::EFactoryType,EFactoryType_AIPedestrian,PedestrianClass,ECageType_AIPedestrianCage>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<PedestrianClass,hamster::EFactoryType,EFactoryType_AIPedestrian,PedestrianClass>,hamster::SHamsterObject_InCage<PedestrianClass,hamster::EFactoryType,EFactoryType_AIPedestrian,PedestrianClass,ECageType_AIPedestrianCage> > : SHamsterObject_InCage<PedestrianClass,hamster::EFactoryType,EFactoryType_AIPedestrian,PedestrianClass,ECageType_AIPedestrianCage> {
};

struct CHamsterObject<PedestrianClass,hamster::EFactoryType,EFactoryType_AIPedestrian,PedestrianClass,ECageType_AIPedestrianCage> : iif_c<false,hamster::SHamsterObject_OnHeap<PedestrianClass,hamster::EFactoryType,EFactoryType_AIPedestrian,PedestrianClass>,hamster::SHamsterObject_InCage<PedestrianClass,hamster::EFactoryType,EFactoryType_AIPedestrian,PedestrianClass,ECageType_AIPedestrianCage> > {
};

struct CFactory<PedestrianClass,EFactoryType_AIPedestrian,ECageType_AIPedestrianCage> : CHamsterObject<PedestrianClass,hamster::EFactoryType,EFactoryType_AIPedestrian,PedestrianClass,ECageType_AIPedestrianCage> {
};

void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

__vtbl_ptr_type PedestrianClass virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &PedestrianClass::~PedestrianClass,
		/* .__delta2 = */ 27448
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &PedestrianClass::residentAreaDependantPosition,
		/* .__delta2 = */ -2784
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &PedestrianClass::residentAreaDependantRadius,
		/* .__delta2 = */ -2672
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type IInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

static MAv4 ShootPositionOffset_Standing;
static MAv4 ShootPositionOffset_Crouched;
static MAv4 ShootPositionOffset_Seated;
static MAv4 TargetPositionOffset_Standing;
static MAv4 TargetPositionOffset_Crouched;
static MAv4 TargetPositionOffset_Seated;
static MAv4 TargetPositionOffset_DeadOnFloor;
CFactory<PedestrianClass,EFactoryType_AIPedestrian,ECageType_AIPedestrianCage> PedestrianFactory;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

void PedestrianClass::Gate(Enum run, EActionLifetime eLifetime) {
	PedestrianClass *this;
	PedestrianClass *this;
	PedestrianClass *this;
	PedestrianClass *this;
}

void PedestrianClass::TurnToFromMalarky(EActionLifetime eLifetime, bool bTurnTo) {
	CAutoPtr<CTarget,int> pTarget;
	PedestrianClass *this;
	PedestrianClass *this;
	uint128_t t1;
	uint128_t t2;
}

void PedestrianClass::TurnToFromPosition(MAv4 v4CurrentPosition, MAv4 v4MalarkyPosition, EActionLifetime eLifetime, bool bTurnTo) {
	MAv4 v4CurrentPavementVector;
	MAreal result;
	MAreal result;
	Class *pPavementLane;
	bool bDirectionWith;
	PedestrianClass *pToCopy;
	PedestrianClass *from;
	PedestrianClass *p;
	PedestrianClass *from;
	PedestrianClass *pToCopy;
	PedestrianClass *from;
	PedestrianClass *p;
	PedestrianClass *from;
}

void PedestrianClass::GotoNearestPointOfNearestRoad(EActionLifetime eLifetime) {
	MAv4 v4CurrentPosition;
	MAreal outParameterOnRoad;
	MAreal outDistanceSquared;
	MAv4 outPositionOnRoadMAv4;
	Class *pAIRoadPavementLaneArray;
	bool bRandom;
	MAv4 v4VectorToPavement;
	CAutoPtr<GenericPavementWrapper,int> pNextGenericPavement;
	PedestrianClass *this;
	MAreal result;
	MAreal result;
	creator_function_return_type p;
	CAutoPtr<GenericPavementWrapper,int> *this;
	MAreal result;
	MAreal result;
	CAutoPtr<GenericPavementWrapper,int> aGenericWrapper;
	creator_function_return_type p;
	creator_function_return_type p;
	CAutoPtr<GenericPavementWrapper,int> *this;
}

void PedestrianClass::SwapSideOfRoad(EActionLifetime eLifetime, bool bRunFromTarget) {
	MAv4 v4CurrentPosition;
	CAutoPtr<const GenericPavementWrapper,int> pCurrentSection;
	MAreal outParameterOnRoad;
	MAreal outDistanceSquared;
	MAv4 outPositionOnRoadMAv4;
	Class *pAIRoadPavementLaneArray;
	uint8 ui8Side;
	CAutoPtr<CTarget,int> pTarget;
	CAutoPtr<GenericPavementWrapper,int> pNextGenericPavement;
	CAutoPtr<GenericPavementWrapper,int> aGenericWrapper;
	PedestrianClass *this;
	Class *p;
	Class *p;
	MAreal result;
	PedestrianClass *this;
	MAreal result;
	creator_function_return_type p;
	CAutoPtr<GenericPavementWrapper,int> *this;
	creator_function_return_type p;
	creator_function_return_type p;
	CAutoPtr<GenericPavementWrapper,int> *this;
}

void PedestrianClass::ShootAtMalarkyCharacter(EActionLifetime eLifetime) {
	CAutoPtr<CTarget,int> pTarget;
	PedestrianClass *this;
	PedestrianClass *this;
	PedestrianClass *pToCopy;
	PedestrianClass *from;
	PedestrianClass *p;
	PedestrianClass *from;
}

void PedestrianClass::TurnToFaceNearest(EActionLifetime eLifetime) {
	MAv4 v4VectorToNearest;
	PedestrianClass *this;
	uint128_t t1;
	uint128_t t2;
	PedestrianClass *this;
	PedestrianClass *pToCopy;
	PedestrianClass *from;
	PedestrianClass *p;
	PedestrianClass *from;
	MAreal result;
	MAreal dummy;
	PedestrianClass *this;
}

void PedestrianClass::TurnToFaceMalarkey(EActionLifetime eLifetime) {
	CAutoPtr<CTarget,int> pTarget;
	PedestrianClass *this;
	MAv4 v4TargetPosition;
	MAv4 v4VectorToMalarkeyUnit;
	PedestrianClass *this;
	PedestrianClass *this;
	PedestrianClass *this;
}

void PedestrianClass::MeleeAttack(EActionLifetime eLifetime) {
	CAutoPtr<CTarget,int> pTarget;
	PedestrianClass *this;
	MAv4 v4TargetsPosition;
	CAutoPtr<GenericPavementWrapper,int> aGenericWrapper;
	PedestrianClass *this;
	creator_function_return_type p;
	creator_function_return_type p;
	CAutoPtr<CTarget,int> pTarget;
	PedestrianClass *this;
}

void PedestrianClass::Turn180(EActionLifetime eLifetime) {
	Class *pPavementLane;
	bool bDirectionWith;
	PedestrianClass *pToCopy;
	PedestrianClass *from;
	PedestrianClass *p;
	PedestrianClass *from;
	PedestrianClass *pToCopy;
	PedestrianClass *from;
	PedestrianClass *p;
	PedestrianClass *from;
}

void PedestrianClass::RecoverPavementBiDiBlock(EActionLifetime eLifetime) {
	MAv4 v4CurrentPosition;
	CAutoPtr<const GenericPavementWrapper,int> pCurrentSection;
	MAreal outParameterOnRoad;
	MAreal outDistanceSquared;
	MAv4 outPositionOnRoadMAv4;
	Class *pAIRoadPavementLaneArray;
	uint8 ui8Side;
	bool bDirectionWith;
	MAreal rBlockageParam;
	MAv4 v4BlockageParameterPositionOtherSide;
	CAutoPtr<GenericPavementWrapper,int> pNextGenericPavement;
	CAutoPtr<GenericPavementWrapper,int> aGenericWrapper;
	PedestrianClass *this;
	Class *p;
	Class *p;
	MAreal result;
	MAreal result;
	creator_function_return_type p;
	CAutoPtr<GenericPavementWrapper,int> *this;
	creator_function_return_type p;
	creator_function_return_type p;
	CAutoPtr<GenericPavementWrapper,int> *this;
}

CAutoPtr<const AI::TrafficLight::Class,int> PedestrianClass::GetCurrentRoadCrossingTrafficlightPointer() {
	CAutoPtr<const GenericPavementWrapper,int> pCurrentGenericPavement;
}

void PedestrianClass::LookAt(EActionLifetime eLifetime) {
	CAutoPtr<CTarget,int> pTarget;
	PedestrianClass *this;
	PedestrianClass *this;
	PedestrianClass *this;
	PedestrianClass *this;
	PedestrianClass *this;
	PedestrianClass *this;
}

ePedestrianAction PedestrianClass::ActionReaction(ePedestrianReaction eReaction, uint16 ui16AlternativeStateOfMind) {
	bool permanentFound;
	fixed_list_iterator<fuz::fixed_node_allocator<PedestrianAction,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > itAction;
	PedestrianAction nextAction;
	fixed_list_node_pointers *new_front;
	fixed_list_node_pointers *p;
	fixed_list_node_pointers *new_front;
	fixed_list_node_pointers *p;
	CAutoPtr<CTarget,int> pTarget;
	PedestrianClass *pToCopy;
	PedestrianClass *from;
	PedestrianClass *p;
	PedestrianClass *from;
	PedestrianClass *pToCopy;
	PedestrianClass *from;
	PedestrianClass *p;
	PedestrianClass *from;
	PedestrianClass *pToCopy;
	PedestrianClass *from;
	PedestrianClass *p;
	PedestrianClass *from;
	PedestrianClass *pToCopy;
	PedestrianClass *from;
	PedestrianClass *p;
	PedestrianClass *from;
	PedestrianClass *pToCopy;
	PedestrianClass *from;
	PedestrianClass *p;
	PedestrianClass *from;
	PedestrianClass *pToCopy;
	PedestrianClass *from;
	PedestrianClass *p;
	PedestrianClass *from;
	PedestrianClass *pToCopy;
	PedestrianClass *from;
	PedestrianClass *p;
	PedestrianClass *from;
	PedestrianClass *pToCopy;
	PedestrianClass *from;
	PedestrianClass *p;
	PedestrianClass *from;
	PedestrianClass *pToCopy;
	PedestrianClass *from;
	PedestrianClass *p;
	PedestrianClass *from;
	PedestrianClass *pToCopy;
	PedestrianClass *from;
	PedestrianClass *p;
	PedestrianClass *from;
	PedestrianClass *pToCopy;
	PedestrianClass *from;
	PedestrianClass *p;
	PedestrianClass *from;
	PedestrianClass *pToCopy;
	PedestrianClass *from;
	PedestrianClass *p;
	PedestrianClass *from;
	PedestrianClass *pToCopy;
	PedestrianClass *from;
	PedestrianClass *p;
	PedestrianClass *from;
	PedestrianClass *pToCopy;
	PedestrianClass *from;
	PedestrianClass *p;
	PedestrianClass *from;
	PedestrianClass *pToCopy;
	PedestrianClass *from;
	PedestrianClass *p;
	PedestrianClass *from;
	PedestrianClass *pToCopy;
	PedestrianClass *from;
	PedestrianClass *p;
	PedestrianClass *from;
	PedestrianClass *pToCopy;
	PedestrianClass *from;
	PedestrianClass *p;
	PedestrianClass *from;
	PedestrianClass *pToCopy;
	PedestrianClass *from;
	PedestrianClass *p;
	PedestrianClass *from;
	PedestrianClass *pToCopy;
	PedestrianClass *from;
	PedestrianClass *p;
	PedestrianClass *from;
	PedestrianClass *pToCopy;
	PedestrianClass *from;
	PedestrianClass *p;
	PedestrianClass *from;
	PedestrianClass *pToCopy;
	PedestrianClass *from;
	PedestrianClass *p;
	PedestrianClass *from;
	PedestrianClass *pToCopy;
	PedestrianClass *from;
	PedestrianClass *p;
	PedestrianClass *from;
	fixed_list_node_pointers *new_back;
	fixed_list_node_pointers *p;
}

void PedestrianClass::ReviewStatus() {
	fixed_list_iterator<fuz::fixed_node_allocator<PedestrianAction,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	EActionLifetime eLifetime;
	ePedestrianAction eAction;
	MAreal rActionRunTime;
	uint8 uiCount;
	MAreal rActionTime;
	BehaviourPersistence ePersistence;
	fixed_list_iterator<fuz::fixed_node_allocator<PedestrianAction,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > itAction;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_list_node_pointers *new_front;
	fixed_list_node_pointers *p;
	fixed_list<PedestrianAction,8,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_front;
	fixed_list<PedestrianAction,8,ri::fuz_container_failure_policy> *this;
	fixed_list<PedestrianAction,8,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<PedestrianAction,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<PedestrianAction,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<PedestrianAction,8,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<PedestrianAction,8,ri::fuz_container_failure_policy> *this;
	fixed_list_iterator<fuz::fixed_node_allocator<PedestrianAction,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > itAction;
	PedestrianAction CPedestrianAction;
	fixed_list_node_pointers *at_prev;
	fixed_node<PedestrianAction,fuz::fixed_list_node_pointers> *new_node;
	fixed_list_node_pointers *next_next_free;
	fixed_list_node_pointers *ptr;
	fixed_node<PedestrianAction,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<PedestrianAction,fuz::fixed_list_node_pointers> *to;
	void *place;
}

void PedestrianClass::GoLifeActionEvent(EActionLifetime eLifetime) {
	PedestrianClass *this;
	EActionLifetime eLifetime;
	PedestrianClass *this;
	EActionLifetime eLifetime;
	PedestrianClass *this;
	EActionLifetime eLifetime;
	PedestrianClass *this;
	EActionLifetime eLifetime;
	PedestrianClass *pToCopy;
	PedestrianClass *from;
	PedestrianClass *p;
	PedestrianClass *from;
	PedestrianClass *this;
	EActionLifetime eLifetime;
	PedestrianClass *this;
	EActionLifetime eLifetime;
	PedestrianClass *this;
	EActionLifetime eLifetime;
	PedestrianClass *this;
	EActionLifetime eLifetime;
	bool JumpLeft;
	PedestrianClass *this;
}

void PedestrianClass::initialise(CAutoPtr<CCharacter,int> pInCharacter, CAutoPtr<const PavementPiece,int> pPavementSegment, Class *pInAIRoadPavemetLane, MAreal rInLaneParameter, bool bInDirectionWith, MAreal rInTrackOffset, uint8 childOf, ePedestrianPersonality ePersonality, ePedestrianAction eAction) {
	fixed_list<PedestrianAction,8,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<PedestrianAction,8,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<PedestrianAction,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<PedestrianAction,8,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<PedestrianAction,8,ri::fuz_container_failure_policy> *this;
	fixed_list<PedestrianAction,8,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<PedestrianAction,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<PedestrianAction,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<PedestrianAction,8,ri::fuz_container_failure_policy> *this;
	fixed_list<PedestrianAction,8,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	creator_function_return_type p;
	Class *pToCopy;
	Class *from;
	Class *p;
	Class *from;
	uint128_t t1;
	uint128_t t2;
}

void PedestrianClass::step() {
	Class *pPavementLane;
	bool bDirectionWith;
	PedestrianClass *this;
	PedestrianClass *pToCopy;
	PedestrianClass *from;
	PedestrianClass *p;
	PedestrianClass *from;
	PedestrianClass *this;
	PedestrianClass *pToCopy;
	PedestrianClass *from;
	PedestrianClass *p;
	PedestrianClass *from;
	PedestrianClass *this;
	PedestrianClass *this;
	RouteGrowType eRouteGrowth;
	PedestrianClass *pToCopy;
	PedestrianClass *from;
	PedestrianClass *p;
	PedestrianClass *from;
	PedestrianClass *this;
	PedestrianClass *this;
	PedestrianClass *this;
	PedestrianClass *this;
	PedestrianClass *pToCopy;
	PedestrianClass *from;
	PedestrianClass *p;
	PedestrianClass *from;
	PedestrianClass *this;
	PedestrianClass *this;
	PedestrianClass *pToCopy;
	PedestrianClass *from;
	PedestrianClass *p;
	PedestrianClass *from;
	PedestrianClass *this;
	PedestrianClass *this;
	PedestrianClass *this;
	PedestrianClass *this;
}

MAreal PedestrianClass::GetWalkSpeed() {
	PedestrianClass *this;
	PedestrianClass *this;
	PedestrianClass *this;
	PedestrianClass *this;
}

void PedestrianClass::DealWithLocalMovingObject(CAutoPtr<const IMovingObject,int> pMovingObject) {
	MAv4 v4MovingObjectPosition;
	PedestrianClass *this;
	MAreal result;
	MAv4 v4MovingObjectVelocity;
	PedestrianClass *this;
	float result;
	int128_t vec1;
	float result;
	int128_t vec1;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	MAreal result;
}

void PedestrianClass::DealWithScaryVehicle(CAutoPtr<const IVehicle,int> piVehicle) {
	MAv4 v4VehilcePosition;
	PedestrianClass *this;
	PedestrianClass *this;
	MAreal result;
	PedestrianClass *this;
	PedestrianClass *this;
	PedestrianClass *this;
	PedestrianClass *pToCopy;
	PedestrianClass *from;
	PedestrianClass *p;
	PedestrianClass *from;
}

MAv4 PedestrianClass::GetTargetablePosition() {}

bool PedestrianClass::IsAggressiveToPlayer() {}

void PedestrianClass::NotifyTargeted(CAutoPtr<const CCharacter,int> pCCharacter) {
	PedestrianClass *this;
	MAreal rMinimumAwareTargetedDistance;
	CAutoPtr<CTarget,int> pTarget;
	PedestrianClass *this;
	float result;
	int128_t vec1;
	float result;
	int128_t vec1;
	uint128_t t1;
	uint128_t t2;
	PedestrianClass *this;
	MAreal result;
	MAreal dummy;
	MAreal result;
	PedestrianClass *this;
	PedestrianClass *this;
	PedestrianClass *this;
	PedestrianClass *this;
	PedestrianClass *this;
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

void PedestrianClass::~PedestrianClass(int __in_chrg) {
	fixed_list_iterator<fuz::fixed_node_allocator<PedestrianAction,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	fixed_list_iterator<fuz::fixed_node_allocator<hamster::CAutoPtr<GenericPavementWrapper,int>,5,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	ResidentAreaDependantInterface *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

PedestrianClass* PedestrianClass::PedestrianClass() {
	ResidentAreaDependantInterface *this;
	IInterface *this;
	fixed_list<PedestrianAction,8,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<PedestrianAction,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<PedestrianAction,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<PedestrianAction,8,ri::fuz_container_failure_policy> *this;
	fixed_list<PedestrianAction,8,ri::fuz_container_failure_policy> *this;
	fixed_list<PedestrianAction,8,ri::fuz_container_failure_policy> *this;
	fixed_list<PedestrianAction,8,ri::fuz_container_failure_policy> *this;
	fixed_list<PedestrianAction,8,ri::fuz_container_failure_policy> *this;
	uint128_t t1;
	uint128_t t2;
}

MAreal PedestrianClass::GetHealth() {}

float PedestrianClass::GetScale() {}

CAutoPtr<CCharacter,int> PedestrianClass::GetCCharacter() {}

MAv4 PedestrianClass::GetPosition() {}

void PedestrianClass::SetPosition(MAv4 v4Position) {
	MAm4 CCharacterMatrix;
}

MAreal PedestrianClass::GetHeading() {}

void PedestrianClass::SetHeading(MAreal rHeading) {}

MAreal PedestrianClass::GetLaneParameter() {}

MAreal PedestrianClass::GetTrackOffset() {}

void PedestrianClass::SetTrackOffset(MAreal rOffset) {}

EndOfPavementEnum PedestrianClass::GetEndOfPavement() {}

void PedestrianClass::SetEndOfPavement(EndOfPavementEnum eEnd) {}

MAreal PedestrianClass::GetDefaultWalkSpeed() {}

void PedestrianClass::SetWalkRate(Enum eWalkRate) {}

Enum PedestrianClass::GetWalkRate() {}

bool PedestrianClass::GetIsDead() {}

void PedestrianClass::SetIsDead(bool bDead) {}

uint16 PedestrianClass::GetStateOfMind() {}

void PedestrianClass::SetStateOfMind(uint16 ui16State) {}

bool PedestrianClass::GetActionCrouch() {}

PedestrianRouteClass& PedestrianClass::GetPedestrianRoute() {}

fixed_list<PedestrianAction,8,ri::fuz_container_failure_policy>& PedestrianClass::GetPedestrianAction() {}

ePedestrianAction PedestrianClass::GetCurrentAction() {}

void PedestrianClass::SetCurrentAction(ePedestrianAction eAction) {}

ePedestrianPersonality PedestrianClass::GetPersonality() {}

bool PedestrianClass::IsAgressive() {}

void PedestrianClass::Crouch(bool crouch, EActionLifetime eLifetime) {}

void PedestrianClass::GetWeaponOut(EActionLifetime eLifetime) {
	PedestrianClass *pToCopy;
	PedestrianClass *from;
	PedestrianClass *p;
	PedestrianClass *from;
}

void PedestrianClass::StopForAChat(EActionLifetime eLifetime) {}

void PedestrianClass::SwapPavementSide(EActionLifetime eLifetime) {}

void PedestrianClass::SwapDirectionWith(EActionLifetime eLifetime) {}

void PedestrianClass::GetOutOfWay(EActionLifetime eLifetime) {
	bool JumpLeft;
}

void fuz::fixed_list<PedestrianAction, 8, ri::fuz_container_failure_policy>::push_front(PedestrianAction &val) {
	fixed_node_allocator<PedestrianAction,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	PedestrianAction &val;
	fixed_node<PedestrianAction,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<PedestrianAction,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<PedestrianAction,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	PedestrianAction &from;
	fixed_node<PedestrianAction,fuz::fixed_list_node_pointers> *to;
	void *place;
	PedestrianAction &val;
	PedestrianAction &from;
	fixed_node<PedestrianAction,fuz::fixed_list_node_pointers> *to;
	void *place;
	PedestrianAction &val;
	fixed_list<PedestrianAction,8,ri::fuz_container_failure_policy> *this;
	fixed_list<PedestrianAction,8,ri::fuz_container_failure_policy> *this;
	fixed_list<PedestrianAction,8,ri::fuz_container_failure_policy> *this;
	fixed_list<PedestrianAction,8,ri::fuz_container_failure_policy> *this;
}

void fuz::fixed_list<PedestrianAction, 8, ri::fuz_container_failure_policy>::push_back(PedestrianAction &val) {
	fixed_node_allocator<PedestrianAction,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	PedestrianAction &val;
	fixed_node<PedestrianAction,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<PedestrianAction,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<PedestrianAction,8,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	PedestrianAction &from;
	fixed_node<PedestrianAction,fuz::fixed_list_node_pointers> *to;
	void *place;
	PedestrianAction &val;
	PedestrianAction &from;
	fixed_node<PedestrianAction,fuz::fixed_list_node_pointers> *to;
	void *place;
	PedestrianAction &val;
	fixed_list<PedestrianAction,8,ri::fuz_container_failure_policy> *this;
	fixed_list<PedestrianAction,8,ri::fuz_container_failure_policy> *this;
	fixed_list<PedestrianAction,8,ri::fuz_container_failure_policy> *this;
	fixed_list<PedestrianAction,8,ri::fuz_container_failure_policy> *this;
}

void PedestrianClass::release() {}

MAv2 PedestrianClass::residentAreaDependantPosition() {
	MAv4 v4Position;
	MAreal result;
	MAreal result;
	MAv2 *this;
	MAv2 result;
}

float PedestrianClass::residentAreaDependantRadius() {}

void PedestrianClass::progressToNextRouteSegment() {}

void PedestrianClass::SetCurrentJourneySegmentParameter(MAreal rParamater) {}

MAreal PedestrianClass::GetCurrentJourneySegmentParameter() {}

creator_function_return_type hamster::CCagedObjectCreator<PedestrianClass, PedestrianClass, 10>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Ai_AIPedestrian_AIPedestrian.cpppPaaaa() {}
