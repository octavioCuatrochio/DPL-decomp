// STATUS: NOT STARTED

#include "LifeNode_MissionComplete.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb9894;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct CLifeNode_MissionComplete : BaseLifeNode {
	LocalisedString m_localisedReason;
private:
	bool m_bStopLogic;
	
public:
	CLifeNode_MissionComplete& operator=();
	CLifeNode_MissionComplete();
	CLifeNode_MissionComplete();
	/* vtable[1] */ virtual CLifeNode_MissionComplete(CLifeNode_MissionComplete*, int, void);
	/* vtable[14] */ virtual void OnEnable();
	/* vtable[15] */ virtual void OnDisable();
	/* vtable[12] */ virtual void OnInitialise(CAutoPtr<CLifePropertyStream,int> properties, CAutoPtr<CLifeEventData,int> pOwningLifeEvent);
};

struct SHamsterObject_InCage<CLifeNode_MissionComplete,hamster::EFactoryType,EFactoryType_LifeNode_MissionComplete,ILifeNode,ECageType_MissionNodes_Small> {
	SHamsterObject_InCage<CLifeNode_MissionComplete,hamster::EFactoryType,EFactoryType_LifeNode_MissionComplete,ILifeNode,ECageType_MissionNodes_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_MissionComplete,hamster::EFactoryType,EFactoryType_LifeNode_MissionComplete,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_MissionComplete,hamster::EFactoryType,EFactoryType_LifeNode_MissionComplete,ILifeNode,ECageType_MissionNodes_Small> > : SHamsterObject_InCage<CLifeNode_MissionComplete,hamster::EFactoryType,EFactoryType_LifeNode_MissionComplete,ILifeNode,ECageType_MissionNodes_Small> {
};

struct CHamsterObject<CLifeNode_MissionComplete,hamster::EFactoryType,EFactoryType_LifeNode_MissionComplete,ILifeNode,ECageType_MissionNodes_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_MissionComplete,hamster::EFactoryType,EFactoryType_LifeNode_MissionComplete,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_MissionComplete,hamster::EFactoryType,EFactoryType_LifeNode_MissionComplete,ILifeNode,ECageType_MissionNodes_Small> > {
};

struct CFactory<CLifeNode_MissionComplete,EFactoryType_LifeNode_MissionComplete,ECageType_MissionNodes_Small> : CHamsterObject<CLifeNode_MissionComplete,hamster::EFactoryType,EFactoryType_LifeNode_MissionComplete,ILifeNode,ECageType_MissionNodes_Small> {
};

__vtbl_ptr_type CLifeNode_MissionComplete virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_MissionComplete::~CLifeNode_MissionComplete,
		/* .__delta2 = */ 13440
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
		/* .__pfn = */ &CLifeNode_MissionComplete::OnInitialise,
		/* .__delta2 = */ 13520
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
		/* .__pfn = */ &CLifeNode_MissionComplete::OnEnable,
		/* .__delta2 = */ 13592
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_MissionComplete::OnDisable,
		/* .__delta2 = */ 13736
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

CFactory<CLifeNode_MissionComplete,EFactoryType_LifeNode_MissionComplete,ECageType_MissionNodes_Small> factory_lifenode_missioncomplete;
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

CLifeNode_MissionComplete* CLifeNode_MissionComplete::CLifeNode_MissionComplete() {}

void CLifeNode_MissionComplete::~CLifeNode_MissionComplete(int __in_chrg) {}

void CLifeNode_MissionComplete::OnInitialise(CAutoPtr<CLifePropertyStream,int> properties, CAutoPtr<CLifeEventData,int> pOwningLifeEvent) {
	int flags;
}

void CLifeNode_MissionComplete::OnEnable() {}

void CLifeNode_MissionComplete::OnDisable() {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_MissionComplete, ILifeNode, 38>::Create() {}

void _GLOBAL_$I$DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Nodes_ScriptLimits_LifeNode_MissionComplete.cppaNaaaa() {}
