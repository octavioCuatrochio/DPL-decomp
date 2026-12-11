// STATUS: NOT STARTED

#include "LifeNode_DestroyCivilianTraffic.h"

struct CLifeNode_DestroyCivilianTraffic : BaseLifeNode {
private:
	CAutoPtr<ILifeActor,int> m_pVolume;
	int m_activity;
	
public:
	CLifeNode_DestroyCivilianTraffic& operator=();
	CLifeNode_DestroyCivilianTraffic();
	CLifeNode_DestroyCivilianTraffic();
	/* vtable[1] */ virtual CLifeNode_DestroyCivilianTraffic(CLifeNode_DestroyCivilianTraffic*, int, void);
	/* vtable[12] */ virtual void OnInitialise(CAutoPtr<CLifePropertyStream,int> propStream);
	/* vtable[13] */ virtual void OnEnable(bool &enabled, eNodeFireWire &wireToFire);
	/* vtable[15] */ virtual void OnDisable();
	/* vtable[16] */ virtual int OnUpdate();
};

struct SHamsterObject_InCage<CLifeNode_DestroyCivilianTraffic,hamster::EFactoryType,EFactoryType_LifeNode_DestroyCivilianTraffic,ILifeNode,ECageType_MissionNodes_Small> {
	SHamsterObject_InCage<CLifeNode_DestroyCivilianTraffic,hamster::EFactoryType,EFactoryType_LifeNode_DestroyCivilianTraffic,ILifeNode,ECageType_MissionNodes_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_DestroyCivilianTraffic,hamster::EFactoryType,EFactoryType_LifeNode_DestroyCivilianTraffic,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_DestroyCivilianTraffic,hamster::EFactoryType,EFactoryType_LifeNode_DestroyCivilianTraffic,ILifeNode,ECageType_MissionNodes_Small> > : SHamsterObject_InCage<CLifeNode_DestroyCivilianTraffic,hamster::EFactoryType,EFactoryType_LifeNode_DestroyCivilianTraffic,ILifeNode,ECageType_MissionNodes_Small> {
};

struct CHamsterObject<CLifeNode_DestroyCivilianTraffic,hamster::EFactoryType,EFactoryType_LifeNode_DestroyCivilianTraffic,ILifeNode,ECageType_MissionNodes_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_DestroyCivilianTraffic,hamster::EFactoryType,EFactoryType_LifeNode_DestroyCivilianTraffic,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_DestroyCivilianTraffic,hamster::EFactoryType,EFactoryType_LifeNode_DestroyCivilianTraffic,ILifeNode,ECageType_MissionNodes_Small> > {
};

struct CFactory<CLifeNode_DestroyCivilianTraffic,EFactoryType_LifeNode_DestroyCivilianTraffic,ECageType_MissionNodes_Small> : CHamsterObject<CLifeNode_DestroyCivilianTraffic,hamster::EFactoryType,EFactoryType_LifeNode_DestroyCivilianTraffic,ILifeNode,ECageType_MissionNodes_Small> {
};

void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

__vtbl_ptr_type CLifeNode_DestroyCivilianTraffic virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_DestroyCivilianTraffic::~CLifeNode_DestroyCivilianTraffic,
		/* .__delta2 = */ -32736
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::Update,
		/* .__delta2 = */ -31008
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::Render,
		/* .__delta2 = */ -31016
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::Enable,
		/* .__delta2 = */ -32024
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::Disable,
		/* .__delta2 = */ -31592
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::IsEnabled,
		/* .__delta2 = */ -31048
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::Initialise,
		/* .__delta2 = */ -31216
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::SetNodeName,
		/* .__delta2 = */ -30832
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::GetNodeName,
		/* .__delta2 = */ -30824
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::GetOwnerID,
		/* .__delta2 = */ -30808
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::GetUID,
		/* .__delta2 = */ -30768
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_DestroyCivilianTraffic::OnInitialise,
		/* .__delta2 = */ -20840
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_DestroyCivilianTraffic::OnEnable,
		/* .__delta2 = */ -22224
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::OnEnable,
		/* .__delta2 = */ 19968
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_DestroyCivilianTraffic::OnDisable,
		/* .__delta2 = */ -20752
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_DestroyCivilianTraffic::OnUpdate,
		/* .__delta2 = */ -20744
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::OnUpdate,
		/* .__delta2 = */ 19992
	},
	/* [18] = */ {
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
CFactory<CLifeNode_DestroyCivilianTraffic,EFactoryType_LifeNode_DestroyCivilianTraffic,ECageType_MissionNodes_Small> factorytype_lifenode_DestroyCivilianTraffic;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;
size_t boost::mpl::size_t<8>::value;

void CLifeNode_DestroyCivilianTraffic::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	CAutoPtr<IVehicle,int> pPlayerVehicle;
	CAutoPtr<IVehicle,int> pPlayerEnteringVehicle;
	CAutoPtr<const QueryGameInterface<IMovingObject>,int> testVolumeMovingObjectPtr;
	MAm4 matrix;
	MAreal radius;
	MAreal height;
	QueryGameInterface<IMovingObject> *result;
	CAutoPtr<IVehicle,int> pPlayerVehicle;
	CAutoPtr<IVehicle,int> pPlayerEnteringVehicle;
	AIVehicleClass *pVehicles[128];
	uint number;
	MAreal result;
	MAreal result;
	MAreal result;
	uint i;
	bool doDelete;
	CAutoPtr<AIFelonySystemPatrolVehicleClass,int> PatrolVehicleList[5];
	uint32 numPatrolVehiclesInVolume;
	uint32 patrolVehicleIndex;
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

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
}

void CLifeNode_DestroyCivilianTraffic::~CLifeNode_DestroyCivilianTraffic(int __in_chrg) {}

void CLifeNode_DestroyCivilianTraffic::OnInitialise(CAutoPtr<CLifePropertyStream,int> propStream) {}

void CLifeNode_DestroyCivilianTraffic::OnDisable() {}

int CLifeNode_DestroyCivilianTraffic::OnUpdate() {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_DestroyCivilianTraffic, ILifeNode, 38>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Environment_DestroyCivilianTraffic_LifeNode_DestroyCivilianTraffic.cppvxaaaa() {}
