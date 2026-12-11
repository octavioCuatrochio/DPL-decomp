// STATUS: NOT STARTED

#include "LifeNode_PropMove.h"

struct CLifeNode_PropMove : BaseLifeNode {
private:
	CAutoPtr<ILifeActor_Prop,int> m_pPropActor;
	CAutoPtr<const Life::Actor::Path::Class,int> m_pPathActor;
	MAreal m_speed;
	MAreal m_pathParameter;
	MAreal m_pathParameterUpdate;
	MAreal m_pathLength;
	MAreal m_pathOffset;
	
public:
	CLifeNode_PropMove& operator=();
	CLifeNode_PropMove();
	CLifeNode_PropMove();
	/* vtable[1] */ virtual CLifeNode_PropMove(CLifeNode_PropMove*, int, void);
	/* vtable[12] */ virtual void OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream, CAutoPtr<CLifeEventData,int> pOwningLifeEvent);
	/* vtable[13] */ virtual void OnEnable(bool &enabled, eNodeFireWire &wireToFire);
	/* vtable[15] */ virtual void OnDisable();
	/* vtable[16] */ virtual int OnUpdate(bool &enabled, eNodeFireWire &wireToFire);
};

struct SHamsterObject_InCage<CLifeNode_PropMove,hamster::EFactoryType,EFactoryType_LifeNode_PropMove,ILifeNode,ECageType_MissionNodes_Small> {
	SHamsterObject_InCage<CLifeNode_PropMove,hamster::EFactoryType,EFactoryType_LifeNode_PropMove,ILifeNode,ECageType_MissionNodes_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_PropMove,hamster::EFactoryType,EFactoryType_LifeNode_PropMove,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_PropMove,hamster::EFactoryType,EFactoryType_LifeNode_PropMove,ILifeNode,ECageType_MissionNodes_Small> > : SHamsterObject_InCage<CLifeNode_PropMove,hamster::EFactoryType,EFactoryType_LifeNode_PropMove,ILifeNode,ECageType_MissionNodes_Small> {
};

struct CHamsterObject<CLifeNode_PropMove,hamster::EFactoryType,EFactoryType_LifeNode_PropMove,ILifeNode,ECageType_MissionNodes_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_PropMove,hamster::EFactoryType,EFactoryType_LifeNode_PropMove,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_PropMove,hamster::EFactoryType,EFactoryType_LifeNode_PropMove,ILifeNode,ECageType_MissionNodes_Small> > {
};

struct CFactory<CLifeNode_PropMove,EFactoryType_LifeNode_PropMove,ECageType_MissionNodes_Small> : CHamsterObject<CLifeNode_PropMove,hamster::EFactoryType,EFactoryType_LifeNode_PropMove,ILifeNode,ECageType_MissionNodes_Small> {
};

__vtbl_ptr_type CLifeNode_PropMove virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_PropMove::~CLifeNode_PropMove,
		/* .__delta2 = */ 31248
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
		/* .__pfn = */ &CLifeNode_PropMove::OnInitialise,
		/* .__delta2 = */ 31424
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_PropMove::OnEnable,
		/* .__delta2 = */ 30968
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
		/* .__pfn = */ &CLifeNode_PropMove::OnDisable,
		/* .__delta2 = */ 31544
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_PropMove::OnUpdate,
		/* .__delta2 = */ 31168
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

CFactory<CLifeNode_PropMove,EFactoryType_LifeNode_PropMove,ECageType_MissionNodes_Small> factorytype_lifenode_PropMove;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<8>::value;

void CLifeNode_PropMove::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	MAm4 propMatrix;
	MAreal closestDistanceSquared;
	MAreal closestAISplineLineParameter;
	MAv4 closestPosition;
	unsigned char closestAISplineLineIndex;
	MAv4 closestAISplineLineStartPosition;
}

int CLifeNode_PropMove::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
	MAv4 position;
	MAv4 tangent;
	MAv4 normal;
	MAv4 binormal;
	MAm4 matrix;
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

void CLifeNode_PropMove::~CLifeNode_PropMove(int __in_chrg) {}

void CLifeNode_PropMove::OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream, CAutoPtr<CLifeEventData,int> pOwningLifeEvent) {
	CAutoPtr<ILifeActor,int> actor;
	ILifeActor *p;
	ILifeActor *p;
	ILifeActor *p;
	ILifeActor *p;
}

void CLifeNode_PropMove::OnDisable() {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_PropMove, ILifeNode, 38>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_ActorControl_Props_PropMove_LifeNode_PropMove.cpppCaaaa() {}
