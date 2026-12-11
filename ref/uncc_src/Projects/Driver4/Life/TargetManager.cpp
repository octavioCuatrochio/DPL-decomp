// STATUS: NOT STARTED

#include "TargetManager.h"

struct ITarget : IGetPosition {
	ITarget& operator=();
	ITarget();
	ITarget();
	/* vtable[1] */ virtual ITarget(ITarget*, int, void);
	/* vtable[4] */ virtual void Draw();
	/* vtable[5] */ virtual CAutoPtr<ILifeActor,int> GetMissionActor();
};

struct SHamsterObject_OnHeap<CTargetManager,hamster::ESingletonType,ESingletonType_TargetManager,CTargetManager> {
	SHamsterObject_OnHeap<CTargetManager,hamster::ESingletonType,ESingletonType_TargetManager,CTargetManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CTargetManager,hamster::ESingletonType,ESingletonType_TargetManager,CTargetManager>,hamster::SHamsterObject_InCage<CTargetManager,hamster::ESingletonType,ESingletonType_TargetManager,CTargetManager,ECageType_End> > : SHamsterObject_OnHeap<CTargetManager,hamster::ESingletonType,ESingletonType_TargetManager,CTargetManager> {
};

struct CHamsterObject<CTargetManager,hamster::ESingletonType,ESingletonType_TargetManager,CTargetManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CTargetManager,hamster::ESingletonType,ESingletonType_TargetManager,CTargetManager>,hamster::SHamsterObject_InCage<CTargetManager,hamster::ESingletonType,ESingletonType_TargetManager,CTargetManager,ECageType_End> > {
};

struct CSingleton<CTargetManager,ESingletonType_TargetManager,ECageType_End> : CHamsterObject<CTargetManager,hamster::ESingletonType,ESingletonType_TargetManager,CTargetManager,ECageType_End> {
};

struct CAutoPtr<const CLifeInstance_Vehicle,int> {
	CLifeInstance_Vehicle *m_pPointer;
	
	CAutoPtr<const CLifeInstance_Vehicle,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const CLifeInstance_Vehicle,int>& operator=();
	CLifeInstance_Vehicle* operator->();
	CLifeInstance_Vehicle* operator CLifeInstance_Vehicle *();
	bool operator<();
};

void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

typed_node<SLifeEventDebugging> _Q32rit9singleton1Z19SLifeEventDebugging54create_node__Q22rit9singleton1Z19SLifeEventDebugging.0$t = {
	/* .node = */ {
		/* .del = */ NULL,
		/* .next = */ NULL
	},
	/* .type = */ {
		/* .x = */ {
			/* [0] = */ {
				/* .a = */ 0
			},
			/* [1] = */ {
				/* .a = */ 0
			},
			/* [2] = */ {
				/* .a = */ 0
			},
			/* [3] = */ {
				/* .a = */ 0
			},
			/* [4] = */ {
				/* .a = */ 0
			},
			/* [5] = */ {
				/* .a = */ 0
			},
			/* [6] = */ {
				/* .a = */ 0
			},
			/* [7] = */ {
				/* .a = */ 0
			},
			/* [8] = */ {
				/* .a = */ 0
			},
			/* [9] = */ {
				/* .a = */ 0
			},
			/* [10] = */ {
				/* .a = */ 0
			},
			/* [11] = */ {
				/* .a = */ 0
			},
			/* [12] = */ {
				/* .a = */ 0
			},
			/* [13] = */ {
				/* .a = */ 0
			},
			/* [14] = */ {
				/* .a = */ 0
			},
			/* [15] = */ {
				/* .a = */ 0
			},
			/* [16] = */ {
				/* .a = */ 0
			},
			/* [17] = */ {
				/* .a = */ 0
			},
			/* [18] = */ {
				/* .a = */ 0
			},
			/* [19] = */ {
				/* .a = */ 0
			},
			/* [20] = */ {
				/* .a = */ 0
			},
			/* [21] = */ {
				/* .a = */ 0
			},
			/* [22] = */ {
				/* .a = */ 0
			},
			/* [23] = */ {
				/* .a = */ 0
			},
			/* [24] = */ {
				/* .a = */ 0
			},
			/* [25] = */ {
				/* .a = */ 0
			},
			/* [26] = */ {
				/* .a = */ 0
			},
			/* [27] = */ {
				/* .a = */ 0
			},
			/* [28] = */ {
				/* .a = */ 0
			},
			/* [29] = */ {
				/* .a = */ 0
			},
			/* [30] = */ {
				/* .a = */ 0
			},
			/* [31] = */ {
				/* .a = */ 0
			},
			/* [32] = */ {
				/* .a = */ 0
			},
			/* [33] = */ {
				/* .a = */ 0
			},
			/* [34] = */ {
				/* .a = */ 0
			},
			/* [35] = */ {
				/* .a = */ 0
			},
			/* [36] = */ {
				/* .a = */ 0
			},
			/* [37] = */ {
				/* .a = */ 0
			},
			/* [38] = */ {
				/* .a = */ 0
			},
			/* [39] = */ {
				/* .a = */ 0
			},
			/* [40] = */ {
				/* .a = */ 0
			},
			/* [41] = */ {
				/* .a = */ 0
			},
			/* [42] = */ {
				/* .a = */ 0
			},
			/* [43] = */ {
				/* .a = */ 0
			},
			/* [44] = */ {
				/* .a = */ 0
			},
			/* [45] = */ {
				/* .a = */ 0
			},
			/* [46] = */ {
				/* .a = */ 0
			},
			/* [47] = */ {
				/* .a = */ 0
			},
			/* [48] = */ {
				/* .a = */ 0
			},
			/* [49] = */ {
				/* .a = */ 0
			},
			/* [50] = */ {
				/* .a = */ 0
			},
			/* [51] = */ {
				/* .a = */ 0
			},
			/* [52] = */ {
				/* .a = */ 0
			},
			/* [53] = */ {
				/* .a = */ 0
			},
			/* [54] = */ {
				/* .a = */ 0
			},
			/* [55] = */ {
				/* .a = */ 0
			},
			/* [56] = */ {
				/* .a = */ 0
			},
			/* [57] = */ {
				/* .a = */ 0
			},
			/* [58] = */ {
				/* .a = */ 0
			},
			/* [59] = */ {
				/* .a = */ 0
			},
			/* [60] = */ {
				/* .a = */ 0
			},
			/* [61] = */ {
				/* .a = */ 0
			},
			/* [62] = */ {
				/* .a = */ 0
			},
			/* [63] = */ {
				/* .a = */ 0
			},
			/* [64] = */ {
				/* .a = */ 0
			}
		}
	}
};

static PI_HANDLE GadgetLookup::PI_HANDLE_INVALID;
static MAv4 ShootPositionOffset_Standing;
static MAv4 ShootPositionOffset_Crouched;
static MAv4 ShootPositionOffset_Seated;
static MAv4 TargetPositionOffset_Standing;
static MAv4 TargetPositionOffset_Crouched;
static MAv4 TargetPositionOffset_Seated;
static MAv4 TargetPositionOffset_DeadOnFloor;
CSingleton<CTargetManager,ESingletonType_TargetManager,ECageType_End> singleton_tm;
deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
arg<1> {anonymous}::_1;
arg<2> {anonymous}::_2;
arg<3> {anonymous}::_3;
arg<4> {anonymous}::_4;
arg<5> {anonymous}::_5;
arg<6> {anonymous}::_6;
arg<7> {anonymous}::_7;
arg<8> {anonymous}::_8;
arg<9> {anonymous}::_9;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<8>::value;
SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

void CTargetManager::~CTargetManager(int __in_chrg) {
	size_t size;
	size_t size;
	size_t size;
	size_t size;
	size_t size;
	fixed_vector<hamster::CAutoPtr<CLifeInstance_Character,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<CLifeInstance_Character,int>,32,ri::fuz_container_failure_policy> *this;
	size_t size;
}

void CTargetManager::UnregisterTarget(CAutoPtr<ITarget,int> piTarget) {
	STarget *i;
	CAutoPtr<ITarget,int> &lhs;
	fixed_vector<CTargetManager::STarget,32,ri::fuz_container_failure_policy> *this;
	STarget *remove;
	fixed_vector<CTargetManager::STarget,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<CTargetManager::STarget,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CTargetManager::STarget,32,ri::fuz_container_failure_policy> *this;
	STarget *from;
	size_t size;
	fixed_vector<CTargetManager::STarget,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<CTargetManager::STarget,32,ri::fuz_container_failure_policy> *this;
}

void CTargetManager::AddObjectiveIcon(SObjectiveIcon &objectiveIcon, bool particleEffect) {
	SObjectiveIcon *itCurrent;
	size_t index;
	fixed_vector<CTargetManager::SObjectiveIcon,32,ri::fuz_container_failure_policy> *this;
	SObjectiveIcon *remove;
	fixed_vector<CTargetManager::SObjectiveIcon,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<CTargetManager::SObjectiveIcon,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CTargetManager::SObjectiveIcon,32,ri::fuz_container_failure_policy> *this;
	SObjectiveIcon *to;
	SObjectiveIcon *from;
	size_t size;
	fixed_vector<CTargetManager::SObjectiveIcon,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<CTargetManager::SObjectiveIcon,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<CTargetManager::SObjectiveIcon,32,ri::fuz_container_failure_policy> *this;
	SObjectiveIcon &val;
	size_t index;
	fixed_vector<CTargetManager::SObjectiveIcon,32,ri::fuz_container_failure_policy> *this;
	SObjectiveIcon &from;
}

void CTargetManager::RemoveObjectiveIcon(CAutoPtr<ILifeActor,int> pActor) {
	SObjectiveIcon *itCurrent;
	size_t index;
	fixed_vector<CTargetManager::SObjectiveIcon,32,ri::fuz_container_failure_policy> *this;
	SObjectiveIcon *remove;
	fixed_vector<CTargetManager::SObjectiveIcon,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<CTargetManager::SObjectiveIcon,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CTargetManager::SObjectiveIcon,32,ri::fuz_container_failure_policy> *this;
	SObjectiveIcon *to;
	SObjectiveIcon *from;
	size_t size;
	fixed_vector<CTargetManager::SObjectiveIcon,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<CTargetManager::SObjectiveIcon,32,ri::fuz_container_failure_policy> *this;
}

void CTargetManager::Draw(CAutoPtr<IViewport_Draw,int> piViewport) {
	SObjectiveIcon *itObjCurrent;
	STarget *i;
	size_t index;
	bool draw;
	MAm4 matrix;
	ILifeActor *p;
	ILifeActor *p;
	ILifeActor *p;
	ILifeActor *p;
	CAutoPtr<const QueryGameInterface<IGetPosition>,int> piGetPosition;
	QueryGameInterface<IGetPosition> *result;
	ILifeActor *p;
	ILifeActor *p;
	ILifeActor *p;
	ILifeActor *p;
	CAutoPtr<const QueryGameInterface<IGetPosition>,int> piGetPosition;
	QueryGameInterface<IGetPosition> *result;
	fixed_vector<CTargetManager::STarget,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CTargetManager::STarget,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<ITarget,int> *this;
}

void CTargetManager::AddTargetsToOverheadMap(CAutoPtr<IOverheadMap,int> piMap) {
	SMapItem target;
	SObjectiveIcon *itObjectiveCurrent;
	size_t index;
	STarget *i;
	fixed_vector<CTargetManager::STarget,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CTargetManager::STarget,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<const QueryGameInterface<IMovingObject>,int> piMoving;
	CAutoPtr<ITarget,int> *this;
	QueryGameInterface<IMovingObject> *result;
	CAutoPtr<ITarget,int> *this;
}

void CTargetManager::SetupCharacterIcon(SMapItem &item, SObjectiveIcon &objective) {
	ILifeActor *p;
	ILifeActor *p;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
}

void CTargetManager::SetupVehicleIcon(SMapItem &item, SObjectiveIcon &objective) {
	ILifeActor *p;
	ILifeActor *p;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
}

void CTargetManager::SetupHelicopterIcon(SMapItem &item, SObjectiveIcon &objective) {
	ILifeActor *p;
	ILifeActor *p;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
}

void CTargetManager::SetupMarkerIcon(SMapItem &item, SObjectiveIcon &objective) {
	ILifeActor *p;
	ILifeActor *p;
	RI_HTEXT textHandle;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
}

void CTargetManager::SetupTrainIcon(SMapItem &item, SObjectiveIcon &objective) {
	ILifeActor *p;
	ILifeActor *p;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
}

void CTargetManager::SetupTestVolumeIcon(SMapItem &item, SObjectiveIcon &objective) {
	CAutoPtr<const QueryGameInterface<IGetPosition>,int> piGetPosition;
	QueryGameInterface<IGetPosition> *result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
	MAv4 *this;
	MAreal result;
}

void CTargetManager::RenderObjectiveIcon(MAm4ref matrix, CAutoPtr<IViewport_Draw,int> piViewport, SObjectiveIcon &objective) {
	SStaticInstance instance;
	uint128_t t1;
	uint128_t t2;
	unsigned int nContainerID;
	unsigned int nId;
}

void CTargetManager::CreateParticleEffect(SObjectiveIcon &objectiveIcon) {
	MAm4 matrix;
	ILifeActor *p;
	ILifeActor *p;
	ILifeActor *p;
	ILifeActor *p;
	CAutoPtr<const QueryGameInterface<IGetPosition>,int> piGetPosition;
	QueryGameInterface<IGetPosition> *result;
	ILifeActor *p;
	ILifeActor *p;
	ILifeActor *p;
	ILifeActor *p;
	CAutoPtr<const QueryGameInterface<IGetPosition>,int> piGetPosition;
	QueryGameInterface<IGetPosition> *result;
}

void CTargetManager::UnregisterTargetCharacter(CAutoPtr<CLifeInstance_Character,int> pCharacterActor) {
	CAutoPtr<CLifeInstance_Character,int> *itCurrent;
	fixed_vector<hamster::CAutoPtr<CLifeInstance_Character,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<CLifeInstance_Character,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<CLifeInstance_Character,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<CLifeInstance_Character,int>,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<CLifeInstance_Character,int> &lhs;
	fixed_vector<hamster::CAutoPtr<CLifeInstance_Character,int>,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<CLifeInstance_Character,int> *remove;
	fixed_vector<hamster::CAutoPtr<CLifeInstance_Character,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<CLifeInstance_Character,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<CLifeInstance_Character,int>,32,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_vector<hamster::CAutoPtr<CLifeInstance_Character,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<CLifeInstance_Character,int>,32,ri::fuz_container_failure_policy> *this;
}

void CTargetManager::UnregisterTargetVehicle(CAutoPtr<const CLifeInstance_Vehicle,int> pVehicleInstance) {
	CAutoPtr<CLifeInstance_Vehicle,int> *itCurrent;
	fixed_vector<hamster::CAutoPtr<CLifeInstance_Vehicle,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<CLifeInstance_Vehicle,int>,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<CLifeInstance_Vehicle,int> &lhs;
	fixed_vector<hamster::CAutoPtr<CLifeInstance_Vehicle,int>,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<CLifeInstance_Vehicle,int> *remove;
	fixed_vector<hamster::CAutoPtr<CLifeInstance_Vehicle,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<CLifeInstance_Vehicle,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<CLifeInstance_Vehicle,int>,32,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_vector<hamster::CAutoPtr<CLifeInstance_Vehicle,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<CLifeInstance_Vehicle,int>,32,ri::fuz_container_failure_policy> *this;
}

void CTargetManager::UnregisterTargetProp(CAutoPtr<ILifeActor_Prop,int> pPropActor) {
	CAutoPtr<ILifeActor_Prop,int> *itCurrent;
	fixed_vector<hamster::CAutoPtr<ILifeActor_Prop,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<ILifeActor_Prop,int>,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<ILifeActor_Prop,int> &lhs;
	fixed_vector<hamster::CAutoPtr<ILifeActor_Prop,int>,32,ri::fuz_container_failure_policy> *this;
	CAutoPtr<ILifeActor_Prop,int> *remove;
	fixed_vector<hamster::CAutoPtr<ILifeActor_Prop,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ILifeActor_Prop,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<ILifeActor_Prop,int>,32,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_vector<hamster::CAutoPtr<ILifeActor_Prop,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<ILifeActor_Prop,int>,32,ri::fuz_container_failure_policy> *this;
}

void CTargetManager::UnregisterTargetHelicopter(CAutoPtr<CLifeActor_Helicopter,int> pHelicopterActor) {
	CAutoPtr<CLifeActor_Helicopter,int> *itCurrent;
	fixed_vector<hamster::CAutoPtr<CLifeActor_Helicopter,int>,1,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<CLifeActor_Helicopter,int>,1,ri::fuz_container_failure_policy> *this;
	CAutoPtr<CLifeActor_Helicopter,int> &lhs;
	fixed_vector<hamster::CAutoPtr<CLifeActor_Helicopter,int>,1,ri::fuz_container_failure_policy> *this;
	CAutoPtr<CLifeActor_Helicopter,int> *remove;
	fixed_vector<hamster::CAutoPtr<CLifeActor_Helicopter,int>,1,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<CLifeActor_Helicopter,int>,1,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<hamster::CAutoPtr<CLifeActor_Helicopter,int>,1,ri::fuz_container_failure_policy> *this;
	size_t size;
	fixed_vector<hamster::CAutoPtr<CLifeActor_Helicopter,int>,1,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<CLifeActor_Helicopter,int>,1,ri::fuz_container_failure_policy> *this;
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

FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData) {
	CFileChunker chunky;
	int nNumberOfTastyNutritiousChunks;
	int nCurrentTastyNutritiousChunk;
	int nChunkIndex;
	SLifeDataObjects *pCreatedData;
}

FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData) {
	CFileChunker chunky;
	int nNumberOfTastyNutritiousChunks;
	int nCurrentTastyNutritiousChunk;
	int nChunkIndex;
	SLifeDataObjects *pCreatedData;
}

SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node() {}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
}

deleter_node*& ri_detail::singleton::deleter_list_begin() {}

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

void SLifeEventDebugging::Reset() {}

void CTargetManager::Initialise() {
	fixed_vector<CTargetManager::SObjectiveIcon,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<CTargetManager::SObjectiveIcon,32,ri::fuz_container_failure_policy> *this;
	size_t size;
}

void CTargetManager::RegisterTarget(CAutoPtr<ITarget,int> piTarget, EMapItem eItemType, bool bShowArrow) {
	STarget t;
	fixed_vector<CTargetManager::STarget,32,ri::fuz_container_failure_policy> *this;
	size_t index;
	fixed_vector<CTargetManager::STarget,32,ri::fuz_container_failure_policy> *this;
}

void CTargetManager::RemoveParticleEffect(SObjectiveIcon &objectiveIcon) {}

void CTargetManager::RegisterTargetCharacter(CAutoPtr<CLifeInstance_Character,int> pCharacterActor) {
	fixed_vector<hamster::CAutoPtr<CLifeInstance_Character,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<CLifeInstance_Character,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<CLifeInstance_Character,int>,32,ri::fuz_container_failure_policy> *this;
	fixed_vector<hamster::CAutoPtr<CLifeInstance_Character,int>,32,ri::fuz_container_failure_policy> *this;
}

void CTargetManager::RegisterTargetVehicle(CAutoPtr<CLifeInstance_Vehicle,int> pVehicleInstance) {
	fixed_vector<hamster::CAutoPtr<CLifeInstance_Vehicle,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
}

void CTargetManager::RegisterTargetProp(CAutoPtr<ILifeActor_Prop,int> pPropActor) {
	fixed_vector<hamster::CAutoPtr<ILifeActor_Prop,int>,32,ri::fuz_container_failure_policy> *this;
	size_t index;
}

void CTargetManager::RegisterTargetHelicopter(CAutoPtr<CLifeActor_Helicopter,int> pHelicopterActor) {
	fixed_vector<hamster::CAutoPtr<CLifeActor_Helicopter,int>,1,ri::fuz_container_failure_policy> *this;
	size_t index;
}

TTargetableCharacters& CTargetManager::GetTargetableLifeSystemCharacters() {}

TTargetableVehicles& CTargetManager::GetTargetableLifeSystemVehicles() {}

TTargetableProps& CTargetManager::GetTargetableLifeSystemProps() {}

TTargetableHelicopters& CTargetManager::GetTargetableLifeSystemHelicopters() {}

void ri::singleton<SLifeEventDebugging>::destroy_node() {}

creator_function_return_type hamster::CHamsterObjectCreator<CTargetManager, CTargetManager>::Create() {}

void ri_detail::singleton::delete_all() {
	deleter_node *p;
	deleter_type del;
}

SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_TargetManager.cpplAbaaa() {}
