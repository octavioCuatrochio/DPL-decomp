// STATUS: NOT STARTED

#include "LifeNode_LogicStop.h"

struct CLifeNode_LogicStop : BaseLifeNode {
	CLifeNode_LogicStop& operator=();
	CLifeNode_LogicStop();
	CLifeNode_LogicStop();
	/* vtable[1] */ virtual CLifeNode_LogicStop(CLifeNode_LogicStop*, int, void);
	/* vtable[12] */ virtual void OnInitialise(CAutoPtr<CLifePropertyStream,int> pStream, CAutoPtr<CLifeEventData,int> pOwner);
	/* vtable[14] */ virtual void OnEnable();
	/* vtable[15] */ virtual void OnDisable();
};

struct SHamsterObject_InCage<CLifeNode_LogicStop,hamster::EFactoryType,EFactoryType_LifeNode_LogicStop,ILifeNode,ECageType_MissionNodes_Small> {
	SHamsterObject_InCage<CLifeNode_LogicStop,hamster::EFactoryType,EFactoryType_LifeNode_LogicStop,ILifeNode,ECageType_MissionNodes_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_LogicStop,hamster::EFactoryType,EFactoryType_LifeNode_LogicStop,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_LogicStop,hamster::EFactoryType,EFactoryType_LifeNode_LogicStop,ILifeNode,ECageType_MissionNodes_Small> > : SHamsterObject_InCage<CLifeNode_LogicStop,hamster::EFactoryType,EFactoryType_LifeNode_LogicStop,ILifeNode,ECageType_MissionNodes_Small> {
};

struct CHamsterObject<CLifeNode_LogicStop,hamster::EFactoryType,EFactoryType_LifeNode_LogicStop,ILifeNode,ECageType_MissionNodes_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_LogicStop,hamster::EFactoryType,EFactoryType_LifeNode_LogicStop,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_LogicStop,hamster::EFactoryType,EFactoryType_LifeNode_LogicStop,ILifeNode,ECageType_MissionNodes_Small> > {
};

struct CFactory<CLifeNode_LogicStop,EFactoryType_LifeNode_LogicStop,ECageType_MissionNodes_Small> : CHamsterObject<CLifeNode_LogicStop,hamster::EFactoryType,EFactoryType_LifeNode_LogicStop,ILifeNode,ECageType_MissionNodes_Small> {
};

__vtbl_ptr_type CLifeNode_LogicStop virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_LogicStop::~CLifeNode_LogicStop,
		/* .__delta2 = */ 23280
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
		/* .__pfn = */ &CLifeNode_LogicStop::OnInitialise,
		/* .__delta2 = */ 13248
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
		/* .__pfn = */ &CLifeNode_LogicStop::OnEnable,
		/* .__delta2 = */ 13256
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_LogicStop::OnDisable,
		/* .__delta2 = */ 13328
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

CFactory<CLifeNode_LogicStop,EFactoryType_LifeNode_LogicStop,ECageType_MissionNodes_Small> factory_lifenode_logicstop;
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

void CLifeNode_LogicStop::~CLifeNode_LogicStop(int __in_chrg) {}

void CLifeNode_LogicStop::OnInitialise(CAutoPtr<CLifePropertyStream,int> pStream, CAutoPtr<CLifeEventData,int> pOwner) {}

void CLifeNode_LogicStop::OnEnable() {}

void CLifeNode_LogicStop::OnDisable() {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_LogicStop, ILifeNode, 38>::Create() {}

void _GLOBAL_$I$DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Nodes_ScriptLimits_LifeNode_LogicStop.cppuEaaaa() {}
