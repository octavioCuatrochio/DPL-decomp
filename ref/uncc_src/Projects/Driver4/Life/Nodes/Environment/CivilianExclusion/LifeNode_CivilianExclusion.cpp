// STATUS: NOT STARTED

#include "LifeNode_CivilianExclusion.h"

struct CLifeNode_CivilianExclusion : BaseLifeNode {
private:
	CLifeActor_TestVolume *m_lifeActor_TestVolumePtr;
	IMovingObject *m_testVolumeInstanceMovingObjectPtr;
	
public:
	CLifeNode_CivilianExclusion& operator=();
	CLifeNode_CivilianExclusion();
	CLifeNode_CivilianExclusion();
	/* vtable[1] */ virtual CLifeNode_CivilianExclusion(CLifeNode_CivilianExclusion*, int, void);
	/* vtable[12] */ virtual void OnInitialise(CAutoPtr<CLifePropertyStream,int> propertyStreamPtr);
	/* vtable[13] */ virtual void OnEnable(bool &enabled, eNodeFireWire &wireToFire);
	/* vtable[15] */ virtual void OnDisable();
	/* vtable[16] */ virtual int OnUpdate(bool &enabled, eNodeFireWire &wireToFire);
};

struct SHamsterObject_InCage<CLifeNode_CivilianExclusion,hamster::EFactoryType,EFactoryType_LifeNode_CivilianExclusion,ILifeNode,ECageType_MissionNodes_Medium> {
	SHamsterObject_InCage<CLifeNode_CivilianExclusion,hamster::EFactoryType,EFactoryType_LifeNode_CivilianExclusion,ILifeNode,ECageType_MissionNodes_Medium>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_CivilianExclusion,hamster::EFactoryType,EFactoryType_LifeNode_CivilianExclusion,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_CivilianExclusion,hamster::EFactoryType,EFactoryType_LifeNode_CivilianExclusion,ILifeNode,ECageType_MissionNodes_Medium> > : SHamsterObject_InCage<CLifeNode_CivilianExclusion,hamster::EFactoryType,EFactoryType_LifeNode_CivilianExclusion,ILifeNode,ECageType_MissionNodes_Medium> {
};

struct CHamsterObject<CLifeNode_CivilianExclusion,hamster::EFactoryType,EFactoryType_LifeNode_CivilianExclusion,ILifeNode,ECageType_MissionNodes_Medium> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_CivilianExclusion,hamster::EFactoryType,EFactoryType_LifeNode_CivilianExclusion,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_CivilianExclusion,hamster::EFactoryType,EFactoryType_LifeNode_CivilianExclusion,ILifeNode,ECageType_MissionNodes_Medium> > {
};

struct CFactory<CLifeNode_CivilianExclusion,EFactoryType_LifeNode_CivilianExclusion,ECageType_MissionNodes_Medium> : CHamsterObject<CLifeNode_CivilianExclusion,hamster::EFactoryType,EFactoryType_LifeNode_CivilianExclusion,ILifeNode,ECageType_MissionNodes_Medium> {
};

__vtbl_ptr_type CLifeNode_CivilianExclusion virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_CivilianExclusion::~CLifeNode_CivilianExclusion,
		/* .__delta2 = */ -19352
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
		/* .__pfn = */ &CLifeNode_CivilianExclusion::OnInitialise,
		/* .__delta2 = */ -19280
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_CivilianExclusion::OnEnable,
		/* .__delta2 = */ -19936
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
		/* .__pfn = */ &CLifeNode_CivilianExclusion::OnDisable,
		/* .__delta2 = */ -19720
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_CivilianExclusion::OnUpdate,
		/* .__delta2 = */ -19616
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

CFactory<CLifeNode_CivilianExclusion,EFactoryType_LifeNode_CivilianExclusion,ECageType_MissionNodes_Medium> factorytype_lifenode_CilvilianExclusion;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<8>::value;

void CLifeNode_CivilianExclusion::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	CAutoPtr<const QueryGameInterface<IMovingObject>,int> testVolumeMovingObjectPtr;
	QueryGameInterface<IMovingObject> *result;
	IMovingObject &movingObject;
	IMovingObject *pToCopy;
	IMovingObject *from;
	IMovingObject *p;
	IMovingObject *from;
}

void CLifeNode_CivilianExclusion::OnDisable() {}

int CLifeNode_CivilianExclusion::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
	CAutoPtr<const QueryGameInterface<IMovingObject>,int> testVolumeMovingObjectPtr;
	QueryGameInterface<IMovingObject> *result;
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

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

CLifeNode_CivilianExclusion* CLifeNode_CivilianExclusion::CLifeNode_CivilianExclusion() {}

void CLifeNode_CivilianExclusion::~CLifeNode_CivilianExclusion(int __in_chrg) {}

void CLifeNode_CivilianExclusion::OnInitialise(CAutoPtr<CLifePropertyStream,int> propertyStreamPtr) {
	CAutoPtr<ILifeActor,int> actorPtr;
}

creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_CivilianExclusion, ILifeNode, 39>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Environment_CivilianExclusion_LifeNode_CivilianExclusion.cpp1Haaaa() {}
