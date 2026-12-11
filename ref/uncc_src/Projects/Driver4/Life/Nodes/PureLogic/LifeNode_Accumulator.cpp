// STATUS: NOT STARTED

#include "LifeNode_Accumulator.h"

struct CLifeNode_Accumulator : BaseLifeNode {
private:
	bool m_bValid;
	WireCollection m_wires;
	int m_iThreshHold;
	int m_iCount;
	int m_iReusable;
	
public:
	CLifeNode_Accumulator& operator=();
	CLifeNode_Accumulator();
	CLifeNode_Accumulator();
	/* vtable[1] */ virtual CLifeNode_Accumulator(CLifeNode_Accumulator*, int, void);
	/* vtable[12] */ virtual void OnInitialise(CAutoPtr<CLifePropertyStream,int> piStream);
	/* vtable[14] */ virtual void OnEnable();
	/* vtable[15] */ virtual void OnDisable();
};

struct SHamsterObject_InCage<CLifeNode_Accumulator,hamster::EFactoryType,EFactoryType_LifeNode_Accumulator,ILifeNode,ECageType_MissionNodes_Small> {
	SHamsterObject_InCage<CLifeNode_Accumulator,hamster::EFactoryType,EFactoryType_LifeNode_Accumulator,ILifeNode,ECageType_MissionNodes_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_Accumulator,hamster::EFactoryType,EFactoryType_LifeNode_Accumulator,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_Accumulator,hamster::EFactoryType,EFactoryType_LifeNode_Accumulator,ILifeNode,ECageType_MissionNodes_Small> > : SHamsterObject_InCage<CLifeNode_Accumulator,hamster::EFactoryType,EFactoryType_LifeNode_Accumulator,ILifeNode,ECageType_MissionNodes_Small> {
};

struct CHamsterObject<CLifeNode_Accumulator,hamster::EFactoryType,EFactoryType_LifeNode_Accumulator,ILifeNode,ECageType_MissionNodes_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_Accumulator,hamster::EFactoryType,EFactoryType_LifeNode_Accumulator,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_Accumulator,hamster::EFactoryType,EFactoryType_LifeNode_Accumulator,ILifeNode,ECageType_MissionNodes_Small> > {
};

struct CFactory<CLifeNode_Accumulator,EFactoryType_LifeNode_Accumulator,ECageType_MissionNodes_Small> : CHamsterObject<CLifeNode_Accumulator,hamster::EFactoryType,EFactoryType_LifeNode_Accumulator,ILifeNode,ECageType_MissionNodes_Small> {
};

__vtbl_ptr_type CLifeNode_Accumulator virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_Accumulator::~CLifeNode_Accumulator,
		/* .__delta2 = */ 21760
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
		/* .__pfn = */ &CLifeNode_Accumulator::OnInitialise,
		/* .__delta2 = */ 8600
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::OnEnable,
		/* .__delta2 = */ 19952
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_Accumulator::OnEnable,
		/* .__delta2 = */ 8760
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_Accumulator::OnDisable,
		/* .__delta2 = */ 8928
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::OnUpdate,
		/* .__delta2 = */ 19976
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

CFactory<CLifeNode_Accumulator,EFactoryType_LifeNode_Accumulator,ECageType_MissionNodes_Small> factory_lifenode_accumulator;
bool boost::mpl::bool_<false>::value;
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

void CLifeNode_Accumulator::~CLifeNode_Accumulator(int __in_chrg) {}

void CLifeNode_Accumulator::OnInitialise(CAutoPtr<CLifePropertyStream,int> piStream) {}

void CLifeNode_Accumulator::OnEnable() {}

void CLifeNode_Accumulator::OnDisable() {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_Accumulator, ILifeNode, 38>::Create() {}

void _GLOBAL_$I$DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Nodes_PureLogic_LifeNode_Accumulator.cppqHaaaa() {}
