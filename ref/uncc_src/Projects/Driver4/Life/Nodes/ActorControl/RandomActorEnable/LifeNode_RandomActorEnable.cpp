// STATUS: NOT STARTED

#include "LifeNode_RandomActorEnable.h"

struct CAutoPtr<IZone,int> {
	IZone *m_pPointer;
	
	CAutoPtr<IZone,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<IZone,int>& operator=();
	IZone* operator->();
	IZone* operator IZone *();
	bool operator<();
};

struct CLifeNode_RandomActorEnable : BaseLifeNode {
private:
	MAv4 m_volumePosition;
	HamsterRandomClass m_hamsterRandom;
	time m_time;
	TargetType m_targetType;
	CAutoPtr<CLifeActor_Character,int> m_lifeActor_targetCharacterPtr;
	CAutoPtr<CLifeActor_Vehicle,int> m_lifeActor_targetVehiclePtr;
	CAutoPtr<IZone,int> m_piZone;
	float m_creationRadius;
	MAv4 NewLocation;
	float m_newHeading;
	
public:
	CLifeNode_RandomActorEnable& operator=();
	CLifeNode_RandomActorEnable();
	CLifeNode_RandomActorEnable();
	/* vtable[1] */ virtual CLifeNode_RandomActorEnable(CLifeNode_RandomActorEnable*, int, void);
	/* vtable[12] */ virtual void OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream);
	/* vtable[13] */ virtual void OnEnable(bool &enabled, eNodeFireWire &wireToFire);
	/* vtable[15] */ virtual void OnDisable();
	/* vtable[16] */ virtual int OnUpdate(bool &enabled, eNodeFireWire &wireToFire);
};

struct SHamsterObject_InCage<CLifeNode_RandomActorEnable,hamster::EFactoryType,EFactoryType_LifeNode_RandomActorEnable,ILifeNode,ECageType_MissionNodes_Medium> {
	SHamsterObject_InCage<CLifeNode_RandomActorEnable,hamster::EFactoryType,EFactoryType_LifeNode_RandomActorEnable,ILifeNode,ECageType_MissionNodes_Medium>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_RandomActorEnable,hamster::EFactoryType,EFactoryType_LifeNode_RandomActorEnable,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_RandomActorEnable,hamster::EFactoryType,EFactoryType_LifeNode_RandomActorEnable,ILifeNode,ECageType_MissionNodes_Medium> > : SHamsterObject_InCage<CLifeNode_RandomActorEnable,hamster::EFactoryType,EFactoryType_LifeNode_RandomActorEnable,ILifeNode,ECageType_MissionNodes_Medium> {
};

struct CHamsterObject<CLifeNode_RandomActorEnable,hamster::EFactoryType,EFactoryType_LifeNode_RandomActorEnable,ILifeNode,ECageType_MissionNodes_Medium> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_RandomActorEnable,hamster::EFactoryType,EFactoryType_LifeNode_RandomActorEnable,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_RandomActorEnable,hamster::EFactoryType,EFactoryType_LifeNode_RandomActorEnable,ILifeNode,ECageType_MissionNodes_Medium> > {
};

struct CFactory<CLifeNode_RandomActorEnable,EFactoryType_LifeNode_RandomActorEnable,ECageType_MissionNodes_Medium> : CHamsterObject<CLifeNode_RandomActorEnable,hamster::EFactoryType,EFactoryType_LifeNode_RandomActorEnable,ILifeNode,ECageType_MissionNodes_Medium> {
};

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

__vtbl_ptr_type CLifeNode_RandomActorEnable virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_RandomActorEnable::~CLifeNode_RandomActorEnable,
		/* .__delta2 = */ 31536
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
		/* .__pfn = */ &CLifeNode_RandomActorEnable::OnInitialise,
		/* .__delta2 = */ 32352
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_RandomActorEnable::OnEnable,
		/* .__delta2 = */ 32704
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
		/* .__pfn = */ &CLifeNode_RandomActorEnable::OnDisable,
		/* .__delta2 = */ -31776
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_RandomActorEnable::OnUpdate,
		/* .__delta2 = */ -31768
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

CFactory<CLifeNode_RandomActorEnable,EFactoryType_LifeNode_RandomActorEnable,ECageType_MissionNodes_Medium> factorytype_lifenode_RandomActorEnable;
deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<8>::value;
size_t boost::mpl::size_t<2>::value;
SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

void CLifeNode_RandomActorEnable::OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream) {
	CAutoPtr<ILifeActor,int> lifeActor;
	ILifeActor *p;
	ILifeActor *p;
	ILifeActor *p;
	ILifeActor *p;
	CAutoPtr<const QueryGameInterface<IGetPosition>,int> piGetPosition;
	QueryGameInterface<IGetPosition> *result;
}

void CLifeNode_RandomActorEnable::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	float heading;
	MAv4 point;
	float radius;
	int radiusInt;
	int radiusIntDoubled;
	int randNumX;
	int randNumZ;
	MAv4 direction;
	uint32 t;
	HamsterRandomClass *this;
	int seed;
	int i;
	uint128_t t1;
	uint128_t t2;
	float pavementParameter;
	float pavementDistanceSquared;
	MAv4 pavementPosition;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	float pavementParameter;
	float pavementDistanceSquared;
	MAv4 pavementPosition;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
}

SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node() {}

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

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

deleter_node*& ri_detail::singleton::deleter_list_begin() {}

int32 HamsterRandomClass::asInt32() {}

void SLifeEventDebugging::Reset() {}

void CLifeNode_RandomActorEnable::~CLifeNode_RandomActorEnable(int __in_chrg) {}

void CLifeNode_RandomActorEnable::OnDisable() {}

int CLifeNode_RandomActorEnable::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {}

void ri::singleton<SLifeEventDebugging>::destroy_node() {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_RandomActorEnable, ILifeNode, 39>::Create() {}

void ri_detail::singleton::delete_all() {
	deleter_node *p;
	deleter_type del;
}

void HamsterRandomClass::seed(int seed) {
	int i;
}

SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_ActorControl_RandomActorEnable_LifeNode_RandomActorEnable.cpp3Caaaa() {}
