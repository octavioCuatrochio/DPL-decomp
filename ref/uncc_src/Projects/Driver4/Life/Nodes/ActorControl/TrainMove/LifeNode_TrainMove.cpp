// STATUS: NOT STARTED

#include "LifeNode_TrainMove.h"

struct CAutoPtr<CLifeActor_Train,int> {
	CLifeActor_Train *m_pPointer;
	
	CAutoPtr<CLifeActor_Train,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CLifeActor_Train,int>& operator=();
	CLifeActor_Train* operator->();
	CLifeActor_Train* operator CLifeActor_Train *();
	bool operator<();
};

struct CLifeNode_TrainMove : BaseLifeNode {
private:
	CAutoPtr<CLifeActor_Train,int> m_pTrainActor;
	MAreal m_topSpeed;
	MAreal m_targetParameter;
	bool m_bDone;
	
public:
	CLifeNode_TrainMove& operator=();
	CLifeNode_TrainMove();
	CLifeNode_TrainMove();
	/* vtable[1] */ virtual CLifeNode_TrainMove(CLifeNode_TrainMove*, int, void);
	/* vtable[12] */ virtual void OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream);
	/* vtable[13] */ virtual void OnEnable(bool &enabled, eNodeFireWire &wireToFire);
	/* vtable[15] */ virtual void OnDisable();
	/* vtable[16] */ virtual int OnUpdate(bool &enabled, eNodeFireWire &wireToFire);
};

struct SHamsterObject_InCage<CLifeNode_TrainMove,hamster::EFactoryType,EFactoryType_LifeNode_TrainMove,ILifeNode,ECageType_MissionNodes_Small> {
	SHamsterObject_InCage<CLifeNode_TrainMove,hamster::EFactoryType,EFactoryType_LifeNode_TrainMove,ILifeNode,ECageType_MissionNodes_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_TrainMove,hamster::EFactoryType,EFactoryType_LifeNode_TrainMove,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_TrainMove,hamster::EFactoryType,EFactoryType_LifeNode_TrainMove,ILifeNode,ECageType_MissionNodes_Small> > : SHamsterObject_InCage<CLifeNode_TrainMove,hamster::EFactoryType,EFactoryType_LifeNode_TrainMove,ILifeNode,ECageType_MissionNodes_Small> {
};

struct CHamsterObject<CLifeNode_TrainMove,hamster::EFactoryType,EFactoryType_LifeNode_TrainMove,ILifeNode,ECageType_MissionNodes_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_TrainMove,hamster::EFactoryType,EFactoryType_LifeNode_TrainMove,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_TrainMove,hamster::EFactoryType,EFactoryType_LifeNode_TrainMove,ILifeNode,ECageType_MissionNodes_Small> > {
};

struct CFactory<CLifeNode_TrainMove,EFactoryType_LifeNode_TrainMove,ECageType_MissionNodes_Small> : CHamsterObject<CLifeNode_TrainMove,hamster::EFactoryType,EFactoryType_LifeNode_TrainMove,ILifeNode,ECageType_MissionNodes_Small> {
};

__vtbl_ptr_type CLifeNode_TrainMove virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_TrainMove::~CLifeNode_TrainMove,
		/* .__delta2 = */ 31440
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
		/* .__pfn = */ &CLifeNode_TrainMove::OnInitialise,
		/* .__delta2 = */ 31928
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_TrainMove::OnEnable,
		/* .__delta2 = */ 32080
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
		/* .__pfn = */ &CLifeNode_TrainMove::OnDisable,
		/* .__delta2 = */ 32168
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_TrainMove::OnUpdate,
		/* .__delta2 = */ 32216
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

CFactory<CLifeNode_TrainMove,EFactoryType_LifeNode_TrainMove,ECageType_MissionNodes_Small> factorytype_lifenode_TrainMove;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<8>::value;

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

void CLifeNode_TrainMove::~CLifeNode_TrainMove(int __in_chrg) {}

void CLifeNode_TrainMove::OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream) {
	CAutoPtr<ILifeActor,int> pActor;
	ILifeActor *p;
	ILifeActor *p;
}

void CLifeNode_TrainMove::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {}

void CLifeNode_TrainMove::OnDisable() {}

int CLifeNode_TrainMove::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_TrainMove, ILifeNode, 38>::Create() {}

void _GLOBAL_$I$DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Nodes_ActorControl_TrainMove_LifeNode_TrainMove.cppDCaaaa() {}
