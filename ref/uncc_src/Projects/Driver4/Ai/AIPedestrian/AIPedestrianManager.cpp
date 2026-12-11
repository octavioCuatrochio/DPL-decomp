// STATUS: NOT STARTED

#include "AIPedestrianManager.h"

struct SHamsterObject_OnHeap<AIPedestrianManager,hamster::ESingletonType,ESingletonType_AIPedestrianManager,AIPedestrianManager> {
	SHamsterObject_OnHeap<AIPedestrianManager,hamster::ESingletonType,ESingletonType_AIPedestrianManager,AIPedestrianManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<AIPedestrianManager,hamster::ESingletonType,ESingletonType_AIPedestrianManager,AIPedestrianManager>,hamster::SHamsterObject_InCage<AIPedestrianManager,hamster::ESingletonType,ESingletonType_AIPedestrianManager,AIPedestrianManager,ECageType_End> > : SHamsterObject_OnHeap<AIPedestrianManager,hamster::ESingletonType,ESingletonType_AIPedestrianManager,AIPedestrianManager> {
};

struct CHamsterObject<AIPedestrianManager,hamster::ESingletonType,ESingletonType_AIPedestrianManager,AIPedestrianManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<AIPedestrianManager,hamster::ESingletonType,ESingletonType_AIPedestrianManager,AIPedestrianManager>,hamster::SHamsterObject_InCage<AIPedestrianManager,hamster::ESingletonType,ESingletonType_AIPedestrianManager,AIPedestrianManager,ECageType_End> > {
};

struct CSingleton<AIPedestrianManager,ESingletonType_AIPedestrianManager,ECageType_End> : CHamsterObject<AIPedestrianManager,hamster::ESingletonType,ESingletonType_AIPedestrianManager,AIPedestrianManager,ECageType_End> {
};

struct SHamsterObject_InCage<ChamferArc,hamster::EFactoryType,EFactoryType_CurveSegment,ChamferArc,ECageType_CurveSegment> {
	SHamsterObject_InCage<ChamferArc,hamster::EFactoryType,EFactoryType_CurveSegment,ChamferArc,ECageType_CurveSegment>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<ChamferArc,hamster::EFactoryType,EFactoryType_CurveSegment,ChamferArc>,hamster::SHamsterObject_InCage<ChamferArc,hamster::EFactoryType,EFactoryType_CurveSegment,ChamferArc,ECageType_CurveSegment> > : SHamsterObject_InCage<ChamferArc,hamster::EFactoryType,EFactoryType_CurveSegment,ChamferArc,ECageType_CurveSegment> {
};

struct CHamsterObject<ChamferArc,hamster::EFactoryType,EFactoryType_CurveSegment,ChamferArc,ECageType_CurveSegment> : iif_c<false,hamster::SHamsterObject_OnHeap<ChamferArc,hamster::EFactoryType,EFactoryType_CurveSegment,ChamferArc>,hamster::SHamsterObject_InCage<ChamferArc,hamster::EFactoryType,EFactoryType_CurveSegment,ChamferArc,ECageType_CurveSegment> > {
};

struct CFactory<ChamferArc,EFactoryType_CurveSegment,ECageType_CurveSegment> : CHamsterObject<ChamferArc,hamster::EFactoryType,EFactoryType_CurveSegment,ChamferArc,ECageType_CurveSegment> {
};

struct SHamsterObject_InCage<StraightSection,hamster::EFactoryType,EFactoryType_StraightSegment,StraightSection,ECageType_StraightSegment> {
	SHamsterObject_InCage<StraightSection,hamster::EFactoryType,EFactoryType_StraightSegment,StraightSection,ECageType_StraightSegment>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<StraightSection,hamster::EFactoryType,EFactoryType_StraightSegment,StraightSection>,hamster::SHamsterObject_InCage<StraightSection,hamster::EFactoryType,EFactoryType_StraightSegment,StraightSection,ECageType_StraightSegment> > : SHamsterObject_InCage<StraightSection,hamster::EFactoryType,EFactoryType_StraightSegment,StraightSection,ECageType_StraightSegment> {
};

struct CHamsterObject<StraightSection,hamster::EFactoryType,EFactoryType_StraightSegment,StraightSection,ECageType_StraightSegment> : iif_c<false,hamster::SHamsterObject_OnHeap<StraightSection,hamster::EFactoryType,EFactoryType_StraightSegment,StraightSection>,hamster::SHamsterObject_InCage<StraightSection,hamster::EFactoryType,EFactoryType_StraightSegment,StraightSection,ECageType_StraightSegment> > {
};

struct CFactory<StraightSection,EFactoryType_StraightSegment,ECageType_StraightSegment> : CHamsterObject<StraightSection,hamster::EFactoryType,EFactoryType_StraightSegment,StraightSection,ECageType_StraightSegment> {
};

struct SHamsterObject_InCage<GenericPavementWrapper,hamster::EFactoryType,EFactoryType_GenericPavement,GenericPavementWrapper,ECageType_GenericPavement> {
	SHamsterObject_InCage<GenericPavementWrapper,hamster::EFactoryType,EFactoryType_GenericPavement,GenericPavementWrapper,ECageType_GenericPavement>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<GenericPavementWrapper,hamster::EFactoryType,EFactoryType_GenericPavement,GenericPavementWrapper>,hamster::SHamsterObject_InCage<GenericPavementWrapper,hamster::EFactoryType,EFactoryType_GenericPavement,GenericPavementWrapper,ECageType_GenericPavement> > : SHamsterObject_InCage<GenericPavementWrapper,hamster::EFactoryType,EFactoryType_GenericPavement,GenericPavementWrapper,ECageType_GenericPavement> {
};

struct CHamsterObject<GenericPavementWrapper,hamster::EFactoryType,EFactoryType_GenericPavement,GenericPavementWrapper,ECageType_GenericPavement> : iif_c<false,hamster::SHamsterObject_OnHeap<GenericPavementWrapper,hamster::EFactoryType,EFactoryType_GenericPavement,GenericPavementWrapper>,hamster::SHamsterObject_InCage<GenericPavementWrapper,hamster::EFactoryType,EFactoryType_GenericPavement,GenericPavementWrapper,ECageType_GenericPavement> > {
};

struct CFactory<GenericPavementWrapper,EFactoryType_GenericPavement,ECageType_GenericPavement> : CHamsterObject<GenericPavementWrapper,hamster::EFactoryType,EFactoryType_GenericPavement,GenericPavementWrapper,ECageType_GenericPavement> {
};

struct ArrayInserter<SAttractorParkedPed> : ICollector {
	SAttractorParkedPed **m_array;
	uint m_num_elements;
	uint m_max_elements;
	
	ArrayInserter<SAttractorParkedPed>& operator=();
	ArrayInserter();
	/* vtable[1] */ virtual ArrayInserter(ArrayInserter<SAttractorParkedPed>*, int, void);
	ArrayInserter();
	/* vtable[2] */ virtual void AddResult(Base &attractor);
};

MAreal PEDESTRIAN_MAXIMUM_HEADING_CHANGE_PER_UPDATE;
MAreal SLOW_DOWN_TOLLERANCE = 0.975f;
MAreal PEDESTRIAN_BUMPED_VELOCITY = 0.003f;
MAreal rOBSTACLE_STEER_MULTIPLIER = 3.f;
MAreal rOBSTACLE_SLOW_MULTIPLIER = 10.f;
void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

__vtbl_ptr_type attractor::ArrayInserter<SAttractorParkedPed> virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::ArrayInserter<SAttractorParkedPed>::~ArrayInserter,
		/* .__delta2 = */ 28728
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::ArrayInserter<SAttractorParkedPed>::AddResult,
		/* .__delta2 = */ 29632
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type AIPedestrianManager::ResidentAreaChangedEventInterface virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &AIPedestrianManager::~AIPedestrianManager,
		/* .__delta2 = */ -2016
	},
	/* [2] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &AIPedestrianManager::residentAreaChangedEvent,
		/* .__delta2 = */ 29112
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type AIPedestrianManager virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIPedestrianManager::~AIPedestrianManager,
		/* .__delta2 = */ -2016
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIPedestrianManager::residentAreaDependantEventLeftResidentArea,
		/* .__delta2 = */ 28920
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &AIPedestrianManager::residentAreaDependantEventEnteredResidentArea,
		/* .__delta2 = */ 29104
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type attractor::AccessorObject<attractor::pred::AlwaysTrue> virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::AccessorObject<attractor::pred::AlwaysTrue>::AddResult,
		/* .__delta2 = */ -3864
	},
	/* [2] = */ {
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
static PI_HANDLE GadgetLookup::PI_HANDLE_INVALID;
CSingleton<AIPedestrianManager,ESingletonType_AIPedestrianManager,ECageType_End> singleton_AIPedestrianManager;
CFactory<ChamferArc,EFactoryType_CurveSegment,ECageType_CurveSegment> PedestrianPavementCurveSegmentFactory;
CFactory<StraightSection,EFactoryType_StraightSegment,ECageType_StraightSegment> PedestrianPavementStraightSegmentFactory;
CFactory<GenericPavementWrapper,EFactoryType_GenericPavement,ECageType_GenericPavement> PedestrianPavementGenericPavementWrapperFactory;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

AIPedestrianManager* AIPedestrianManager::AIPedestrianManager() {
	ResidentAreaDependantEventInterface *this;
	IInterface *this;
	uint128_t t1;
	uint128_t t2;
	uint128_t t2;
	creator_function_return_type p;
	uint index;
}

void AIPedestrianManager::~AIPedestrianManager(int __in_chrg) {
	ResidentAreaAutoPtrClass pResidentAreaClass;
	CAutoPtr<PedestrianClass,int> *itCurrent;
	fixed_vector<hamster::CAutoPtr<PedestrianClass,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<PedestrianClass,int>,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> &rpiObject;
	SHamsterDelete d;
	CAutoPtr<PedestrianClass,int> &r;
	uint index;
	uint index;
	size_t size;
	size_t size;
	ResidentAreaDependantEventInterface *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

void AIPedestrianManager::initialise() {
	uint32 t;
	HamsterRandomClass *this;
	int seed;
	int i;
}

void AIPedestrianManager::updatePavementBlockages(CAutoPtr<IPlayer,int> piPlayer) {
	CAutoPtr<PedestrianClass,int> *itPedCurrent;
	bool typesToConciderArray[4];
	CAutoPtr<const IMovingObject,int> m_pLocalMovingObjects[32];
	uint uiNumMovingObjectNearPlayer;
	fixed_vector<hamster::CAutoPtr<PedestrianClass,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<PedestrianClass,int>,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<MovingObjectManagerElementClass,256,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > movingObjectManagerElementListIterator;
	CAutoPtr<PedestrianClass,int> *itPedBlockageCurrent;
	fixed_vector<hamster::CAutoPtr<PedestrianClass,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<PedestrianClass,int>,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<PedestrianClass,int> *this;
	MAv4 v4MovingObjectPosition;
	CAutoPtr<PedestrianClass,int> *this;
	MAreal result;
	CAutoPtr<PedestrianClass,int> *this;
	uint ii;
	CAutoPtr<PedestrianClass,int> *itPedBlockageCurrent;
	fixed_vector<hamster::CAutoPtr<PedestrianClass,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<PedestrianClass,int>,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<PedestrianClass,int> *this;
	MAv4 v4MovingObjectPosition;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<const IMovingObject,int> *this;
	CAutoPtr<const IMovingObject,int> *this;
	MAreal result;
	CAutoPtr<PedestrianClass,int> *this;
}

void AIPedestrianManager::CheckCharacterSeeWeapon(CAutoPtr<IPlayer,int> piPlayer, CAutoPtr<PedestrianClass,int> pPedestrian) {
	CAutoPtr<CCharacter,int> pPlayerCharacter;
	MAv4 v4PlayerPosition;
	MAreal result;
	MAreal dummy;
	float result;
	int128_t vec1;
	float result;
	int128_t vec1;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
}

void AIPedestrianManager::CheckCharacterHeardWeapon(CAutoPtr<PedestrianClass,int> pPedestrian) {
	MAv4 v4PedestrianPosition;
	MAv4 *itShotRegister;
	fixed_vector<MAv4,16,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<MAv4,16,ri::fuz_container_failure_policy> *this;
	MAv4 v4ShotToPedestrianVector;
	MAreal result;
}

bool AIPedestrianManager::AnyNeighbours(MAv4 &checkPosition, MAreal radius) {
	ECharacterRoles characterRole;
	CAutoPtr<ICharacter,int> *itCurrent;
	size_t index;
	CAutoPtr<ICharacter,int> *this;
	MAv4 &rhs;
	MAreal result;
}

void AIPedestrianManager::GetIdealPingDistance(bool &RETURNbUsingCameraDistance, MAreal &RETURNrMAXCameraDistanceORPingRadiusSquared) {
	CAutoPtr<IPlayer,int> m_piPlayer;
	MAreal rCameraToPlayerDistanceSquared;
	GameCamera *pCameraInstance;
	MAm4 m4CameraMatrix;
	MAreal result;
}

bool AIPedestrianManager::PingInPedestrians(MAreal rRadiusToUse) {
	bool bSuccess;
	uint totalPingedCharacters;
	CAutoPtr<IPlayer,int> m_piPlayer;
	bool bUsingLongRangePing;
	MAreal rActualPingRadiusSquared;
	MAreal x;
	MAreal rInner;
	MAreal rOuter;
	bool bInCar;
	MAreal rDensityFraction;
	CAutoPtr<CCharacter,int> pCCharacter;
	MAreal result;
	ECharacterType characterType;
	Class *AIRoadPavemetLanePtr;
	MAreal laneParameter;
	MAv4 v4Pos;
	MAv4 pavemetTangentDirectionUnit;
	MAv4 directionUnit;
	bool typesToConciderArray[4];
	MAreal rNoPingRadius;
	MAv4 v4LaneNormal;
	MAv4 direction;
	MAreal heading;
	MAreal rTrackOffset;
	MAv4 v4CreationPosition;
	MAv4 *this;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	MAreal x;
	MAreal y;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAreal dummy;
	MAreal s;
	MAreal dummy;
	MAv4 *this;
	CAutoPtr<PedestrianClass,int> pPedestrian;
	CAutoPtr<const ICharacter,int> pICharacter;
}

void AIPedestrianManager::pingInPedestrianAttractor(MAv4 v4Location) {
	bool bUsingLongRangePing;
	MAreal rActualPingRadiusSquared;
	uint AIPedestrianManagerNumberOfAttractorPtrs;
	MAreal x;
	Search search;
	ArrayInserter<SAttractorParkedPed> attractorInserter;
	uint128_t t2;
	uint128_t t1;
	MAreal result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	SAttractorParkedPed **array;
	AccessorObject<attractor::pred::AlwaysTrue> accessor;
	uint index;
	SAttractorParkedPed *pPedAttractor;
	MAv4 v4Position;
	SAttractorParkedPed *this;
	SAttractorParkedPed *this;
	Base *this;
	SAttractorParkedPed *this;
	SAttractorParkedPed *this;
	MAreal result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	bool typesToConciderArray[4];
	uint32 categoryInclude;
	MAreal outParameterOnRoad;
	MAreal outDistanceSquared;
	MAv4 outPositionOnRoadMAv4;
	Class *pAIRoadPavementLane;
	CAutoPtr<const PavementPiece,int> pPavementSegment;
	CAutoPtr<PedestrianClass,int> pPedestrian;
	MAreal result;
	creator_function_return_type p;
	CAutoPtr<const ICharacter,int> pICharacter;
	SHamsterDelete d;
}

void AIPedestrianManager::AdjustPingTime(int16 ui16Count, int16 ui16MaxValue) {
	CAutoPtr<CCharacter,int> playerCCharacterPtr;
	MAreal result;
}

bool AIPedestrianManager::CheckStateChange(CAutoPtr<CCharacter,int> pCCharacter, uint index) {
	CAutoPtr<PedestrianClass,int> pPedestrian;
}

void AIPedestrianManager::updateTargeted(CAutoPtr<IPlayer,int> piPlayer) {
	CAutoPtr<CCharacter,int> playerCCharacterPtr;
	CAutoPtr<CTarget,int> playerCTarget;
	CAutoPtr<PedestrianClass,int> pPedestrian;
}

void AIPedestrianManager::updateVehicleScare(CAutoPtr<IPlayer,int> piPlayer) {
	CAutoPtr<CCharacter,int> playerCCharacterPtr;
	CAutoPtr<PedestrianClass,int> *itPedCurrent;
	fixed_vector<hamster::CAutoPtr<PedestrianClass,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<PedestrianClass,int>,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
}

void AIPedestrianManager::updatePedestrianLOD(CAutoPtr<IPlayer,int> piPlayer) {
	uint8 ui8NumberReturned;
	bool bDualLODCentre;
	MAv4 LODcentreCamera;
	GameCamera *pCameraInstance;
	MAv4 LODcentrePlayer;
	CAutoPtr<CCharacter,int> playerCCharacterPtr;
	uint128_t t1;
	uint128_t t2;
	MAm4 m4CameraMatrix;
	MAreal result;
	CAutoPtr<PedestrianClass,int> *itPedCurrent;
	MAv4 LODcentre;
	fixed_vector<hamster::CAutoPtr<PedestrianClass,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<PedestrianClass,int>,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	MAreal dummy;
	uint indexOld;
	MAv4 LODcentre;
	uint indexOld;
	uint indexOld;
	uint indexOld;
}

void AIPedestrianManager::ShareStateOfMind() {
	CAutoPtr<PedestrianClass,int> *itPedCurrent;
	fixed_vector<hamster::CAutoPtr<PedestrianClass,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<PedestrianClass,int>,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<CTarget,int> pOrigionatorTarget;
	MAreal rElapsedTime;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	uint8 index;
	CAutoPtr<CTarget,int> pTellTarget;
}

void AIPedestrianManager::step() {
	CAutoPtr<IPlayer,int> m_piPlayer;
	CAutoPtr<PedestrianClass,int> *itPedCurrent;
	CAutoPtr<PedestrianClass,int> *itNewLast;
	uint index;
	bool bInvalidateStep;
	ECharacterType eClosestTypeRef;
	uint32 uiClosestSubstanceRef;
	uint32 ui32Distance;
	CAutoPtr<IVehicle,int> pVehicle;
	MAreal rScore;
	size_t index;
	bool bCheapStep;
	CAutoPtr<CTarget,int> pTarget;
	ECollisionType AICharacterStepCollisionType;
	EPhysicsObjectTypes AICharacterStepCollisionPhysicsObjectTypes;
	bool collidedWithObject;
	PHCharacterWorldCollisionResult characterWorldCollisionResult;
	Class *collidedColliderPtr;
	MAv2 colliderCollisionNormalDirectionUnit2d;
	MAv4 v4CollisionAdjustedPositionChangeDirectionUnit;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	MAm4 m4CameraMatrix;
	ECharacterType eClosestTypeRef;
	uint32 uiClosestSubstanceRef;
	uint32 ui32Return;
	MAreal rScore;
	CAutoPtr<PedestrianClass,int> *this;
	MAreal result;
	MAreal result;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	float result;
	int128_t vec1;
	float result;
	int128_t vec1;
	uint128_t t1;
	uint128_t t2;
	CAutoPtr<PedestrianClass,int> *this;
	MAreal dummy;
	MAreal dummy;
	CAutoPtr<PedestrianClass,int> *this;
	uint128_t t1;
	uint128_t t2;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	MAv4 v4CurrentPosition;
	MAreal rGroundOffsetFromPosition;
	CAutoPtr<PedestrianClass,int> *this;
	MAv4 *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	MAv2 result;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	MAreal result;
	MAreal result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal s;
	MAreal dummy;
	uint128_t t1;
	uint128_t t2;
	MAreal dummy;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	MAm4 m4Matrix;
	MAreal rGroundOffsetFromPosition;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	MAv3 v3Normal;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	MAv3 *this;
	MAreal result;
	MAv3 dummy;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	fixed_vector<MAv4,16,ri::fuz_container_failure_policy> *this;
	fixed_vector<MAv4,16,ri::fuz_container_failure_policy> *this;
	size_t size;
	size_t index;
	size_t index;
	CAutoPtr<PedestrianClass,int> *begin;
	ptrdiff_t num_remove;
	size_t size;
	size_t size;
	size_t size;
}

RouteGrowType AIPedestrianManager::GetSuccessorPavement(CAutoPtr<PedestrianClass,int> inPedestrian, Class *&OUTpNextPavementLane, bool &OUTbDirectionWith, Class *pCheckPavementLane, AIDirectionEnum eDirectionWith) {
	CAutoPtr<const AI::Road::PavementLane::Class,int> pCurrentPavementLane;
	AIExtremityEnum extremity;
	Class *pContiniousExit;
	Class *pCrossingExit;
	bool bGreenMan;
	RouteGrowType returnRouteGrowType;
	Class *pExit;
	CAutoPtr<const GenericPavementWrapper,int> pWrapper;
	CAutoPtr<const GenericPavementWrapper,int> pGenericPavement;
	Class *rhs;
	Class *from;
	Class *p;
	Class *from;
}

bool AIPedestrianManager::Avoidance(CAutoPtr<PedestrianClass,int> inPedestrian, MAv4 v4CheckPosition, MAv4 v4CheckVelocity, MAreal &rInOutTotalObstruction, MAreal &rInOutStearValue, bool bJustPlayerCharacter) {
	bool bTakeAvoidingAction;
	MAreal rRightObstructionTotal;
	MAreal rLeftObstructionTotal;
	CAutoPtr<PedestrianClass,int> *itCurrent;
	fixed_vector<hamster::CAutoPtr<PedestrianClass,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<PedestrianClass,int>,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > AICopCharacterListIterator;
}

void AIPedestrianManager::AvoidanceReaction(MAv4 v4CheckVelocity, MAv4 v4VectorToAPed, MAv4 v4APedVelocity, MAreal rTrackOffset, MAreal &rRightObstructionTotal, MAreal &rLeftObstructionTotal, bool &bTakeAvoidingAction, MAreal rCollisionRadius) {
	MAreal scalePos;
	MAreal scaleNeg;
	MAreal bias;
	MAreal result;
	MAv4 v4InPedTangent;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal dummy;
	MAreal z;
	MAreal z;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal rTimeToIntercept;
	MAreal rXAxisIntercept;
	MAreal result;
	MAreal result;
	MAreal result;
}

bool AIPedestrianManager::Collision(CAutoPtr<PedestrianClass,int> inPedestrian, MAv4 v4CheckVelocity, MAv4 v4CheckPosition, MAv4 &v4OutAnyCollision, bool bJustPlayerCharacter, bool bStaticCollision) {
	bool bTakeAvoidingAction;
	CAutoPtr<PedestrianClass,int> *itCurrent;
	fixed_vector<hamster::CAutoPtr<PedestrianClass,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<PedestrianClass,int>,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
}

void AIPedestrianManager::CollisionReaction(MAv4 v4CheckVelocity, MAv4 v4VectorToAPed, MAv4 &v4OutAnyCollision, bool &bTakeAvoidingAction, bool bStaticCollision, MAreal rPedestrianCollisionRadius) {
	MAreal result;
	MAreal rReactionMagnitude;
	MAv4 v4ReactionVector;
	MAv4 v4NextVectorToAPedUnit;
	MAreal result;
	MAreal result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	MAreal s;
	MAreal s;
	MAreal dummy;
	MAv4 v4CheckVelocityUnit;
	MAreal result;
	MAreal result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	MAreal s;
	MAreal dummy;
	MAreal dummy;
	MAv4 *this;
	MAv4 *this;
}

bool AIPedestrianManager::Corridor(CAutoPtr<PedestrianClass,int> inPedestrian, MAv4 &v4InOutFinalPosition) {
	CAutoPtr<const GenericPavementWrapper,int> pGenericPavement;
	MAv4 v4CurrentTangentDirectionUnit;
	MAv4 v4CurrentNormalDirectionUnit;
	MAreal rDontCareDistanceSquared;
	MAv4 v4ClosestNextLanePosition;
	MAreal rInPedNextNormalOffset;
	bool Act;
	MAreal rCappedNormalVelocity;
	MAreal rTangentVelocity;
	MAv4 *this;
	MAreal result;
	MAreal dummy;
	MAreal result;
	MAreal result;
	MAreal rPedestrianCappedNormalVelocitySquared;
	MAreal result;
	MAreal s;
	MAreal s;
	MAreal dummy;
	MAreal s;
	MAreal s;
	MAreal dummy;
}

bool AIPedestrianManager::StaticCollision(CAutoPtr<PedestrianClass,int> inPedestrian, MAv4 &v4StaticCollision, uint16 &ui16MindStateChanges, bool bPlayerOnly) {
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	MAv4 &rhs;
	MAreal result;
}

void AIPedestrianManager::DoStaticCollision(CAutoPtr<PedestrianClass,int> inPedestrian) {
	uint16 ui16MindStateChanges;
	CAutoPtr<IVehicle,int> piEnteringVehicle;
	MAv4 v4StaticCollision;
	uint128_t t1;
	uint128_t t2;
	EVehicleDoor door;
	ePartSubType doorPart;
	float doorPosition;
	MAv4 worldPosition;
	MAv4 v4PedestrianHeading;
	MAreal dummy;
	MAm4 CCharacterMatrix;
	MAv4 v4StaticCollision;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	MAm4 CCharacterMatrix;
}

bool AIPedestrianManager::ActiveCollision(CAutoPtr<PedestrianClass,int> inPedestrian, MAv4 &v4CurrentPosition, MAv4 &v4IdealNextUpdateVelocity, MAv4 &v4IdealNextUpdatePosition, MAreal &rAntiCollideHeading, MAreal rUpdateStepWalkDistance) {
	MAreal rTotalObstructionValue;
	MAreal rObstacleStearValue;
	MAreal x;
	float result;
	int128_t vec1;
	float result;
	int128_t vec1;
	uint128_t t1;
	uint128_t t2;
	MAreal s;
	MAreal dummy;
	MAv4 *this;
	MAv4 &rhs;
}

void AIPedestrianManager::WalkSection(CAutoPtr<PedestrianClass,int> inPedestrian) {
	uint16 ui16MindStateChanges;
	MAv4 v4CurrentPosition;
	CAutoPtr<const GenericPavementWrapper,int> pCurrentSection;
	CAutoPtr<const AI::Road::PavementLane::Class,int> pRoadPavement;
	bool bIsArc;
	TurnDirectionEnum eTurn;
	MAreal rDontCareDistanceSquared;
	MAv4 v4ClosestLanePosition;
	MAreal rCurrentParameter;
	MAreal rWalkSpeed;
	MAreal rAntiCollideHeading;
	MAv4 v4IdealNextUpdatePosition;
	MAv4 v4IdealNextUpdateVelocity;
	MAv4 v4CurrentNormalDirectionUnit;
	MAreal rUpdateStepWalkDistance;
	MAv4 v4PositionToPathPositionVector;
	MAreal rCurrentOffset;
	MAreal rParameterTravel;
	MAreal rClosestNextParameter;
	MAreal paramStep;
	MAreal rCheckDistance;
	MAreal rCheckDistance_Against;
	MAreal rStuckCheckDistance;
	bool bPavementEndsWith;
	bool bPavementEndsAgainst;
	MAreal rCurrentHeading;
	MAreal rNextUpdateHeading;
	MAreal rIdealStepHeadingChange;
	MAreal rHeightAboveGround;
	MAv4 v4tangentDirectionUnit;
	MAreal rParameterError;
	MAreal result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	MAreal rUpdateTime;
	MAreal rNextParameter;
	MAv4 v4NextParameterPosition;
	MAreal rOffset;
	MAreal result;
	MAreal s;
	MAreal dummy;
	MAv4 *this;
	MAv4 &rhs;
	MAreal result;
	MAreal dummy;
	MAv4 v4OutAnyCollision;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAv4 v4tangentDirectionUnit;
	MAreal rParameterError;
	MAreal result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	bool bDontCare;
	Class *pDontCare;
	bool bDontCare;
	Class *pDontCare;
	MAreal result;
	float result;
	int128_t vec1;
	float result;
	int128_t vec1;
	uint128_t t1;
	uint128_t t2;
	MAreal dummy;
	MAreal s;
	MAreal dummy;
	MAreal result;
}

void AIPedestrianManager::SetupTurnFulcrum(CAutoPtr<PedestrianClass,int> inPedestrian, Class *&pPavementLane, bool &bDirectionWith) {
	CAutoPtr<const GenericPavementWrapper,int> pCurrentPavement;
	MAreal rDontCareDistanceSquared;
	MAv4 v4ClosestNextLanePosition;
	MAreal rCurrentParameter;
	MAv4 v4normalDirectionUnit;
	MAv4 v4TurnFulcrum;
	TurnDirectionEnum eTurnDirection;
	MAv4 v4NextPavementExtremityPosition;
	MAreal result;
	MAreal dummy;
	MAreal dummy;
	MAreal dummy;
	MAreal dummy;
	creator_function_return_type p;
	CAutoPtr<GenericPavementWrapper,int> aGenericWrapper;
	creator_function_return_type p;
	CAutoPtr<GenericPavementWrapper,int> *this;
	SHamsterDelete d;
	SHamsterDelete d;
	CAutoPtr<GenericPavementWrapper,int> pNextGenericPavement;
	creator_function_return_type p;
	CAutoPtr<const GenericPavementWrapper,int> pCurrentPavement;
	AIExtremityEnum eExtremity;
	MAv4 v4TangentDirectionUnit;
	MAv4 v4NormalDirectionUnit;
	MAv4 v4PavementExtremityPosition;
	MAv4 v4NextTangentDirectionUnit;
	MAv4 v4NextNormalDirectionUnit;
	MAv4 v4NextPavementExtremityPosition;
	MAreal result;
	MAreal result;
	creator_function_return_type p;
	CAutoPtr<GenericPavementWrapper,int> aGenericWrapper;
	creator_function_return_type p;
	CAutoPtr<GenericPavementWrapper,int> *this;
	SHamsterDelete d;
	SHamsterDelete d;
	TurnDirectionEnum eTurnDirection;
	MAv4 v4OffsetExtremity;
	MAv4 v4NextOffsetExtremity;
	bool bIncludeStraightOne;
	bool bIncludeStraightTwo;
	MAv4 v4TurnFulcrum;
	MAreal rRadius;
	MAv4 v4StraightOneJoinArcPosition;
	MAv4 v4ArcJoinStraightTwoPosition;
	bool bLongArc;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	MAreal rTravelAlignedOffset;
	AIExtremityEnum extremity;
	float returnIntersectionParameter;
	float returnOtherIntersectionParameter;
	MAreal result;
	MAreal result;
	MAreal result;
	MAreal result;
	MAv2 result;
	MAreal result;
	MAreal result;
	MAv2 result;
	MAreal result;
	MAreal result;
	MAv2 result;
	MAreal dummy;
	MAreal result;
	float returnIntersectionParameter;
	float returnOtherIntersectionParameter;
	MAv2 result;
	MAreal result;
	MAreal result;
	MAv2 result;
	MAreal result;
	MAreal result;
	MAv2 result;
	MAreal dummy;
	MAreal dummy;
	creator_function_return_type p;
	CAutoPtr<GenericPavementWrapper,int> aGenericWrapperOne;
	creator_function_return_type p;
	CAutoPtr<GenericPavementWrapper,int> *this;
	SHamsterDelete d;
	SHamsterDelete d;
	creator_function_return_type p;
	CAutoPtr<GenericPavementWrapper,int> aGenericWrapperArc;
	creator_function_return_type p;
	CAutoPtr<GenericPavementWrapper,int> *this;
	SHamsterDelete d;
	SHamsterDelete d;
	creator_function_return_type p;
	CAutoPtr<GenericPavementWrapper,int> aGenericWrapperTwo;
	creator_function_return_type p;
	CAutoPtr<GenericPavementWrapper,int> *this;
	SHamsterDelete d;
	SHamsterDelete d;
	CAutoPtr<GenericPavementWrapper,int> pNextGenericPavement;
	creator_function_return_type p;
	CAutoPtr<const GenericPavementWrapper,int> pCurrentPavement;
	MAv4 v4PavementExtremityPosition;
	MAv4 v4NextPavementExtremityPosition;
	creator_function_return_type p;
	CAutoPtr<GenericPavementWrapper,int> aGenericWrapper;
	creator_function_return_type p;
	CAutoPtr<GenericPavementWrapper,int> *this;
	SHamsterDelete d;
	SHamsterDelete d;
	SHamsterDelete d;
	SHamsterDelete d;
}

void AIPedestrianManager::PlayCharacterSound(CAutoPtr<PedestrianClass,int> pPedestrian, uint category) {
	bool foundSlot;
	uint index;
}

bool AIPedestrianManager::registerCharacter(CAutoPtr<CCharacter,int> pCCharacter) {
	ECharacterRoles eRole;
	uint inner;
	uint index;
}

CAutoPtr<PedestrianClass,int> AIPedestrianManager::PromoteCharacterToPedestrian(CAutoPtr<CCharacter,int> pInCharacter) {
	bool found;
	uint index;
	CAutoPtr<PedestrianClass,int> pExistingPedestrian;
	MAv4 v4CurrentPosition;
	MAreal outParameterOnRoad;
	MAreal outDistanceSquared;
	MAv4 outPositionOnRoadMAv4;
	Class *pAIRoadPavementLane;
	CAutoPtr<const PavementPiece,int> pPavementSegment;
	CAutoPtr<PedestrianClass,int> pNewPedestrian;
	bool bUsingLongRangePing;
	MAreal rActualPingRadiusSquared;
	uint16 ui16StateMask;
	CAutoPtr<CCharacter,int> &rhs;
	CAutoPtr<CCharacter,int> *this;
	creator_function_return_type p;
	SHamsterDelete d;
	MAreal x;
	uint16 ui16State;
	CAutoPtr<CCharacter,int> *this;
}

CAutoPtr<PedestrianClass,int> AIPedestrianManager::createPedestrian(CAutoPtr<CCharacter,int> pInCharacter, CAutoPtr<const PavementPiece,int> pPavementSegment, Class *pInAIRoadPavemetLane, MAreal rInLaneParameter, bool bInDirectionWith, MAreal rInTrackOffset, uint8 childOf) {
	ECharacterRoles eRole;
	ePedestrianPersonality ePersonality;
	MAreal rDontCareReturnScore;
	CAutoPtr<PedestrianClass,int> pPedestrianToDelete;
	CAutoPtr<PedestrianClass,int> *this;
	creator_function_return_type p;
	fixed_vector<hamster::CAutoPtr<PedestrianClass,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	CAutoPtr<PedestrianClass,int> *pedestrianIterator;
	size_t index;
	size_t index;
	SHamsterDelete d;
}

CAutoPtr<PedestrianClass,int> AIPedestrianManager::GetLeastSignificantPedestrian(bool bConsiderAll, MAreal &rReturnScore) {
	MAm4 m4CameraMatrix;
	MAreal LowestScore;
	CAutoPtr<PedestrianClass,int> pPedestrianToRemove;
	CAutoPtr<PedestrianClass,int> *itCurrent;
	fixed_vector<hamster::CAutoPtr<PedestrianClass,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<PedestrianClass,int>,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
}

void AIPedestrianManager::PedestrianManagerCharacterTypeSignificance(fixed_map<d4::assets::character::type,float,16,less<d4::assets::character::type>,ri::fuz_container_failure_policy> &cTypeScoreMap) {
	MAv4 mav4CameraPosition;
	MAv4 mav4CameraFacingVector;
	GameCamera *pCameraInstance;
	CAutoPtr<PedestrianClass,int> *itCurrent;
	fixed_map<d4::assets::character::type,float,16,less<d4::assets::character::type>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const d4::assets::character::type,float>,16,ri::fuz_container_failure_policy> *this;
	size_t s;
	fixed_list<pair<const d4::assets::character::type,float>,16,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const d4::assets::character::type,float>,16,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *new_back;
	fixed_list<pair<const d4::assets::character::type,float>,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const d4::assets::character::type,float>,16,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const d4::assets::character::type,float>,16,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *p;
	fixed_list<pair<const d4::assets::character::type,float>,16,ri::fuz_container_failure_policy> *this;
	uint128_t t1;
	uint128_t t2;
	uint128_t t2;
	MAm4 m4CameraMatrix;
	MAreal dummy;
	uint index;
	ECharacterType eType;
	CAutoPtr<PedestrianClass,int> *itCurrent;
	size_t index;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	ECharacterType eType;
	uint index;
	MAv4 v4CharacterPosition;
	ECharacterType eType;
	size_t index;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	MAv4 v4CharacterPosition;
	ECharacterType eType;
	fixed_list_const_iterator<fuz::fixed_node_allocator<AI::Cop::Character::Class,48,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > AICopCharacterListIterator;
	MAv4 v4CharacterPosition;
	ECharacterType eType;
}

MAreal AIPedestrianManager::PedestrianSignificanceScore(CAutoPtr<CCharacter,int> pCCharacter, bool bInCar) {
	MAv4 mav4CameraPosition;
	MAv4 mav4CameraFacingVector;
	GameCamera *pCameraInstance;
	uint128_t t1;
	uint128_t t2;
	uint128_t t2;
	MAm4 m4CameraMatrix;
	MAreal dummy;
	MAv4 v4CharacterPosition;
	MAreal result;
}

bool AIPedestrianManager::requestDeletion(CAutoPtr<PedestrianClass,int> &pPedestrian) {
	CAutoPtr<CCharacter,int> pCChar;
	CAutoPtr<const ICharacter,int> pICharacterConst;
	ICharacter *characterPtr;
	CCharacter *p;
	ICharacter *from;
}

bool AIPedestrianManager::unregisterCharacter(CAutoPtr<CCharacter,int> &pInCharacter) {
	bool foundAndRemoved;
	CAutoPtr<PedestrianClass,int> *itCurrent;
	uint index;
	CAutoPtr<CCharacter,int> &lhs;
	fixed_vector<hamster::CAutoPtr<PedestrianClass,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<PedestrianClass,int>,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<CCharacter,int> &rhs;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> &rhs;
	CAutoPtr<PedestrianClass,int> *this;
	uint index;
	CAutoPtr<CCharacter,int> &rhs;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> &rpiObject;
	SHamsterDelete d;
	CAutoPtr<PedestrianClass,int> &r;
	CAutoPtr<PedestrianClass,int> *this;
}

void AIPedestrianManager::RegisterBeingShot(ICharacter *hitPedestrian, CAutoPtr<ICharacter,int> perpetrator) {
	CAutoPtr<PedestrianClass,int> *itCurrent;
	fixed_vector<hamster::CAutoPtr<PedestrianClass,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<PedestrianClass,int>,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	ICharacter *p;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
}

void AIPedestrianManager::RegisterBeingMeleed(ICharacter *hitPedestrian, CAutoPtr<ICharacter,int> perpetrator) {
	CAutoPtr<PedestrianClass,int> *itCurrent;
	fixed_vector<hamster::CAutoPtr<PedestrianClass,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<PedestrianClass,int>,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	ICharacter *p;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
}

void AIPedestrianManager::RegisterHitByCar(ICharacter *hitPedestrian, MAv4 *relative_position, CAutoPtr<IVehicle,int> piVehicle) {
	CAutoPtr<PedestrianClass,int> *itCurrent;
	fixed_vector<hamster::CAutoPtr<PedestrianClass,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<PedestrianClass,int>,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	ICharacter *p;
	CAutoPtr<ICharacter,int> piDriverCharacter;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
}

void AIPedestrianManager::RegisterShotFired(MAv4 fromPosition) {
	fixed_vector<MAv4,16,ri::fuz_container_failure_policy> *this;
	size_t index;
	size_t size;
	fixed_vector<MAv4,16,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<MAv4,16,ri::fuz_container_failure_policy> *this;
}

void AIPedestrianManager::RegisterExplosion(MAv4 position) {
	MAreal result;
	MAreal result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t2;
	uint128_t t2;
}

uint8 AIPedestrianManager::GetXNearestPedestrians(MAv4 v4Position, CAutoPtr<PedestrianClass,int> *RETURNListPointer, uint8 MaximumReturnNumber, MAreal rRadiusSquared) {
	uint8 ui8ReturnCount;
	CAutoPtr<PedestrianClass,int> *itPedCurrent;
	fixed_vector<hamster::CAutoPtr<PedestrianClass,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<PedestrianClass,int>,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
	MAreal result;
	bool insert;
	MAreal rHighestDistanceInStore;
	uint uiHighestInStoreIndex;
	uint i;
}

bool AIPedestrianManager::CheckForAnyPedestrians(MAv4 v4Position, MAreal rRadiusSquared, CAutoPtr<PedestrianClass,int> excludePedestrian, MAv4 &v4VectorToNearest, bool justCheck, bool includePlayer) {
	CAutoPtr<PedestrianClass,int> *itCurrent;
	bool foundValidPedestrianWithinRadius;
	MAreal lowestSquaredDistance;
	size_t index;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> &lhs;
	CAutoPtr<PedestrianClass,int> *this;
	MAreal result;
	CAutoPtr<IPlayer,int> piPlayer;
	MAreal result;
}

MAreal AIPedestrianManager::GroundHeightCheck(MAv4 v4CheckPosition) {
	SCharacterCollisionParams collisionParams;
	PHCharacterWorldCollisionResult returnPHCharacterWorldCollisionResult;
	MAreal result;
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

void void hamster::SHamsterDelete::operator()<PersonalityClass>(PersonalityClass *pPointer) {
	ECageType eCage;
	PersonalityClass *ptr;
	ECageType eCage;
	PersonalityClass *this;
	PersonalityClass *this;
}

CAutoPtr<PedestrianClass,int>* hamster::CAutoPtr<PedestrianClass, int> * find<hamster::CAutoPtr<PedestrianClass, int> *, hamster::CAutoPtr<PedestrianClass, int> >(CAutoPtr<PedestrianClass,int> *__first, CAutoPtr<PedestrianClass,int> *__last, CAutoPtr<PedestrianClass,int> &__val) {
	ptrdiff_t __trip_count;
	CAutoPtr<PedestrianClass,int> &lhs;
	CAutoPtr<PedestrianClass,int> &rhs;
	CAutoPtr<PedestrianClass,int> &lhs;
	CAutoPtr<PedestrianClass,int> &rhs;
	CAutoPtr<PedestrianClass,int> &lhs;
	CAutoPtr<PedestrianClass,int> &rhs;
	CAutoPtr<PedestrianClass,int> &lhs;
	CAutoPtr<PedestrianClass,int> &rhs;
	CAutoPtr<PedestrianClass,int> &lhs;
	CAutoPtr<PedestrianClass,int> &rhs;
	CAutoPtr<PedestrianClass,int> &lhs;
	CAutoPtr<PedestrianClass,int> &rhs;
	CAutoPtr<PedestrianClass,int> &lhs;
	CAutoPtr<PedestrianClass,int> &rhs;
}

ChamferArc* ChamferArc * hamster::CreateCageSlotObject<ChamferArc>(ECageType eCage) {
	uint128_t t2;
	uint128_t t1;
}

creator_function_return_type hamster::CCagedObjectCreator<StraightSection, StraightSection, 8>::Create() {
	uint128_t t1;
	uint128_t t2;
	uint128_t t2;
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

void MAm4::setYRotation(MAreal theta) {
	MAm4 *this;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

void HamsterRandomClass::seed(int seed) {
	int i;
}

int32 HamsterRandomClass::asInt32() {}

unsigned int AIPedestrianManager::GetNumberOfManagedPedestrians() {}

fixed_vector<hamster::CAutoPtr<PedestrianClass,int>,32,ri::fuz_container_failure_policy>& AIPedestrianManager::GetManagedPedestriansPtr() {}

void AIPedestrianManager::residentAreaDependantEventLeftResidentArea(ResidentAreaDependantAutoPtrClass residentAreaDependantAutoPtr) {
	CAutoPtr<PedestrianClass,int> pPedestrian;
	bool bUsingLongRangePing;
	MAreal rActualPingRadiusSquared;
	CAutoPtr<PedestrianClass,int> *this;
	ResidentAreaDependantInterface *pToCopy;
	ResidentAreaDependantInterface *from;
	ResidentAreaDependantInterface *p;
	ResidentAreaDependantInterface *p;
	MAreal x;
	ResidentAreaAutoPtrClass pResidentAreaClass;
}

void AIPedestrianManager::residentAreaDependantEventEnteredResidentArea() {}

void AIPedestrianManager::residentAreaChangedEvent() {
	MAv2 centre_v2;
	uint128_t t2;
	uint128_t t1;
}

bool AIPedestrianManager::MaximisePedestrianPopulation(MAreal rRadiusToUse) {
	bool bSuccess;
}

void attractor::ArrayInserter<SAttractorParkedPed>::~ArrayInserter(int __in_chrg) {
	ICollector *this;
	IInterface *this;
}

bool AIPedestrianManager::GetPath(Class *&returnAIRoadPavemetLanePtr, MAreal &laneParameter) {
	bool bPinged;
	Class *AIRoadPtr;
	Class *AIRoadLanePtr;
	Class *AIRoadNormalLanePtr;
	Class *AIRoadParkingLanePtr;
	AIDirectionEnum laneAIDirection;
}

bool AIPedestrianManager::hasSparePedestrianSlot() {}

bool AIPedestrianManager::deleteLeastSignificantPedestrian() {
	bool bSuccessfull;
	MAreal rDontCareReturnScore;
	CAutoPtr<PedestrianClass,int> pPedestrianToRemove;
	CAutoPtr<PedestrianClass,int> *this;
}

MAreal& fuz::fixed_map<d4::assets::character::type, float, 16, less<d4::assets::character::type>, ri::fuz_container_failure_policy>::operator[](ECharacterType &key) {
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > er;
	ECharacterType &__a;
	fixed_list<pair<const d4::assets::character::type,float>,16,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *at_prev;
	fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<pair<const d4::assets::character::type,float>,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<pair<const d4::assets::character::type,float>,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<pair<const d4::assets::character::type,float>,fuz::fixed_list_node_pointers> *to;
	void *place;
}

MAreal AIPedestrianManager::PedestrianSignificanceScore(MAv4 mav4CameraPosition, MAv4 mav4CameraFacingVector, MAv4 v4CharacterPosition, MAv4 v4CameraToCharacterVector, MAreal rCameraToCharacterDistanceSquared, bool bInCar) {
	MAreal rScore;
	MAreal result;
}

CAutoPtr<PedestrianClass,int> AIPedestrianManager::GetPedestrianFromCCharacter(CAutoPtr<const CCharacter,int> pCCharacter) {
	CAutoPtr<PedestrianClass,int> pPedestrian;
	CAutoPtr<PedestrianClass,int> *itCurrent;
	fixed_vector<hamster::CAutoPtr<PedestrianClass,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<PedestrianClass,int>,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<PedestrianClass,int> *this;
	CAutoPtr<PedestrianClass,int> *this;
}

bool AIPedestrianManager::GetRandomBool() {}

uint32 AIPedestrianManager::GetRandomUInt32() {}

MAreal AIPedestrianManager::GetRandomMAreal() {}

void AIPedestrianManager::SetPedestrianDensity(MAreal rDensity) {}

void AIPedestrianManager::RemoveAllPedestrians() {
	CAutoPtr<PedestrianClass,int> *itPedCurrent;
	fixed_vector<hamster::CAutoPtr<PedestrianClass,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<PedestrianClass,int>,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<PedestrianClass,int> *this;
}

void AIPedestrianManager::SetPedestriansPlayAudio(bool bON) {}

float SCREEN_X_COORD_(float x) {}

float SCREEN_Y_COORD_(float y) {}

void AIPedestrianManager::draw(CAutoPtr<IViewport_Draw,int> viewport_DrawPtr, IDebugFontManager &debugFontManager) {}

void AIPedestrianManager::AllowAgressivePedestrians(bool bAllowed) {}

bool AIPedestrianManager::GetAgressivePedestriansAllowed() {}

void AIPedestrianManager::EnableGangWarefare(bool bEnable) {}

bool AIPedestrianManager::GangWarefareEnabled() {}

void void hamster::SHamsterDelete::operator()<PedestrianClass>(PedestrianClass *pPointer) {
	ECageType eCage;
	PedestrianClass *ptr;
	ECageType eCage;
}

void void hamster::DeleteSingletonObjectVar<PersonalityClass>(ESingletonType eSingletonType) {
	creator_function_return_type &r;
	PersonalityClass *p;
	SHamsterDelete d;
}

void void hamster::SHamsterDelete::operator()<PavementPiece>(PavementPiece *pPointer) {
	ECageType eCage;
	PavementPiece *ptr;
	ECageType eCage;
}

CAutoPtr<PedestrianClass,int>* hamster::CAutoPtr<PedestrianClass, int> * remove<hamster::CAutoPtr<PedestrianClass, int> *, hamster::CAutoPtr<PedestrianClass, int> >(CAutoPtr<PedestrianClass,int> *__first, CAutoPtr<PedestrianClass,int> *__last, CAutoPtr<PedestrianClass,int> &__value) {
	CAutoPtr<PedestrianClass,int> *__last;
	CAutoPtr<PedestrianClass,int> &__val;
	CAutoPtr<PedestrianClass,int> *__first;
	CAutoPtr<PedestrianClass,int> *__last;
	CAutoPtr<PedestrianClass,int> *__result;
	CAutoPtr<PedestrianClass,int> &__value;
	CAutoPtr<PedestrianClass,int> &rhs;
	CAutoPtr<PedestrianClass,int> &lhs;
}

void void hamster::SHamsterDelete::operator()<ChamferArc>(ChamferArc *pPointer) {
	ECageType eCage;
	ChamferArc *ptr;
	ECageType eCage;
}

void void hamster::SHamsterDelete::operator()<StraightSection>(StraightSection *pPointer) {
	ECageType eCage;
	StraightSection *ptr;
	ECageType eCage;
}

void void hamster::SHamsterDelete::operator()<GenericPavementWrapper>(GenericPavementWrapper *pPointer) {
	ECageType eCage;
	GenericPavementWrapper *ptr;
	ECageType eCage;
	GenericPavementWrapper *this;
	GenericPavementWrapper *this;
}

void attractor::ArrayInserter<SAttractorParkedPed>::AddResult(Base &attractor) {
	Base &rhs;
}

void attractor::AccessorObject<attractor::pred::AlwaysTrue>::AddResult(Base &attractor, float distSq) {}

creator_function_return_type hamster::CHamsterObjectCreator<AIPedestrianManager, AIPedestrianManager>::Create() {}

creator_function_return_type hamster::CCagedObjectCreator<ChamferArc, ChamferArc, 7>::Create() {}

creator_function_return_type hamster::CCagedObjectCreator<GenericPavementWrapper, GenericPavementWrapper, 9>::Create() {}

pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > fuz::fixed_map<d4::assets::character::type, float, 16, less<d4::assets::character::type>, ri::fuz_container_failure_policy>::equal_range(ECharacterType &key) {
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > lb;
	fixed_list_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > ub;
	fixed_map<d4::assets::character::type,float,16,less<d4::assets::character::type>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const d4::assets::character::type,float>,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const d4::assets::character::type,float>,16,ri::fuz_container_failure_policy> *this;
	fixed_map<d4::assets::character::type,float,16,less<d4::assets::character::type>,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const d4::assets::character::type,float>,16,ri::fuz_container_failure_policy> *this;
	fixed_list<pair<const d4::assets::character::type,float>,16,ri::fuz_container_failure_policy> *this;
	ECharacterType &__y;
	ECharacterType &__x;
	pair<fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> >,fuz::fixed_list_iterator<fuz::fixed_node_allocator<pair<const d4::assets::character::type,float>,16,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > > *this;
}

void _GLOBAL_$I$z__Projects_Driver4_Ai_AIPedestrian_AIPedestrianManager.cppzHaaaa() {}
