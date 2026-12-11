// STATUS: NOT STARTED

#include "LifeNode_VehicleAiConvoy.h"

struct CLifeNode_VehicleAiConvoy : BaseLifeNode {
private:
	CAutoPtr<CLife_AIPursuer,int> m_pursuer[5];
	CAutoPtr<CLife_AITarget,int> m_target[5];
	CAutoPtr<ILifeActor,int> m_pChaser[5];
	CAutoPtr<ILifeActor,int> m_pTargetActor;
	MAreal m_speed;
	MAreal m_acceleration;
	MAreal m_traction;
	MAreal m_handOfTom;
	MAreal m_triggerRadius;
	bool m_bIgnoreMajorRoads;
	bool m_bIgnoreMinorRoads;
	bool m_bIgnoreOneWarWrongWay;
	bool m_bIgnoreFootPaths;
	bool m_bIgnoreLanelessRoads;
	bool m_bStopAtTarget;
	bool m_bUseHandbrakeToStop;
	
public:
	CLifeNode_VehicleAiConvoy& operator=();
	CLifeNode_VehicleAiConvoy();
	CLifeNode_VehicleAiConvoy();
	/* vtable[1] */ virtual CLifeNode_VehicleAiConvoy(CLifeNode_VehicleAiConvoy*, int, void);
	/* vtable[12] */ virtual void OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream);
	/* vtable[13] */ virtual void OnEnable(bool &enabled, eNodeFireWire &wireToFire);
	/* vtable[15] */ virtual void OnDisable();
	/* vtable[16] */ virtual int OnUpdate(bool &enabled, eNodeFireWire &wireToFire);
private:
	void SetupPursuer(TPursuerPointer pursuer, TTargetPointer target, bool driveAsCiv);
};

struct SHamsterObject_InCage<CLifeNode_VehicleAiConvoy,hamster::EFactoryType,EFactoryType_LifeNode_VehicleAIConvoy,ILifeNode,ECageType_MissionNodes_Medium> {
	SHamsterObject_InCage<CLifeNode_VehicleAiConvoy,hamster::EFactoryType,EFactoryType_LifeNode_VehicleAIConvoy,ILifeNode,ECageType_MissionNodes_Medium>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_VehicleAiConvoy,hamster::EFactoryType,EFactoryType_LifeNode_VehicleAIConvoy,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_VehicleAiConvoy,hamster::EFactoryType,EFactoryType_LifeNode_VehicleAIConvoy,ILifeNode,ECageType_MissionNodes_Medium> > : SHamsterObject_InCage<CLifeNode_VehicleAiConvoy,hamster::EFactoryType,EFactoryType_LifeNode_VehicleAIConvoy,ILifeNode,ECageType_MissionNodes_Medium> {
};

struct CHamsterObject<CLifeNode_VehicleAiConvoy,hamster::EFactoryType,EFactoryType_LifeNode_VehicleAIConvoy,ILifeNode,ECageType_MissionNodes_Medium> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_VehicleAiConvoy,hamster::EFactoryType,EFactoryType_LifeNode_VehicleAIConvoy,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_VehicleAiConvoy,hamster::EFactoryType,EFactoryType_LifeNode_VehicleAIConvoy,ILifeNode,ECageType_MissionNodes_Medium> > {
};

struct CFactory<CLifeNode_VehicleAiConvoy,EFactoryType_LifeNode_VehicleAIConvoy,ECageType_MissionNodes_Medium> : CHamsterObject<CLifeNode_VehicleAiConvoy,hamster::EFactoryType,EFactoryType_LifeNode_VehicleAIConvoy,ILifeNode,ECageType_MissionNodes_Medium> {
};

void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

__vtbl_ptr_type CLifeNode_VehicleAiConvoy virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_VehicleAiConvoy::~CLifeNode_VehicleAiConvoy,
		/* .__delta2 = */ -25760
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
		/* .__pfn = */ &CLifeNode_VehicleAiConvoy::OnInitialise,
		/* .__delta2 = */ -27224
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_VehicleAiConvoy::OnEnable,
		/* .__delta2 = */ -26800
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
		/* .__pfn = */ &CLifeNode_VehicleAiConvoy::OnDisable,
		/* .__delta2 = */ -25688
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_VehicleAiConvoy::OnUpdate,
		/* .__delta2 = */ -25544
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
static PI_HANDLE GadgetLookup::PI_HANDLE_INVALID;
CFactory<CLifeNode_VehicleAiConvoy,EFactoryType_LifeNode_VehicleAIConvoy,ECageType_MissionNodes_Medium> factorytype_lifenode_VehicleAiConvoy;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CLifeNode_VehicleAiConvoy::OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream) {
	int flags;
	int i;
}

void CLifeNode_VehicleAiConvoy::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	int i;
}

void CLifeNode_VehicleAiConvoy::SetupPursuer(TPursuerPointer pursuer, TTargetPointer target, bool driveAsCiv) {
	MAreal inDesiredChaseSpeed;
	MAreal inAccelerationMultiplier;
	MAreal inTractionMultiplier;
	MAreal inHOGMultiplier;
	bool inDriveAsCiv;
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

void CLifeNode_VehicleAiConvoy::~CLifeNode_VehicleAiConvoy(int __in_chrg) {}

void CLifeNode_VehicleAiConvoy::OnDisable() {
	int i;
}

int CLifeNode_VehicleAiConvoy::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
	MAv4 position;
	MAreal dist;
	MAreal distanceCheck;
	MAreal result;
}

creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_VehicleAiConvoy, ILifeNode, 39>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Vehicle_Ai_Convoy_LifeNode_VehicleAiConvoy.cppJFaaaa() {}
