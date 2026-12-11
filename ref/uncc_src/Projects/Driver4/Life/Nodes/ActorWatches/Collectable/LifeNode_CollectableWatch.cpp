// STATUS: NOT STARTED

#include "LifeNode_CollectableWatch.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb10092;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct CLifeNode_CollectableWatch : BaseLifeNode {
private:
	CAutoPtr<CLifeActor_Collectable,int> m_pCollectable;
	int m_condition;
	CLifeNodeStateChangeHelper m_stateChaneeHelper;
	bool m_bSingleShot;
	bool m_bIncludeInitialSuccess;
	bool m_bIncludeInitialFailure;
	
public:
	CLifeNode_CollectableWatch& operator=();
	CLifeNode_CollectableWatch();
	CLifeNode_CollectableWatch();
	/* vtable[1] */ virtual CLifeNode_CollectableWatch(CLifeNode_CollectableWatch*, int, void);
	/* vtable[12] */ virtual void OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream);
	/* vtable[13] */ virtual void OnEnable(bool &enabled, eNodeFireWire &wireToFire);
	/* vtable[15] */ virtual void OnDisable();
	/* vtable[16] */ virtual int OnUpdate(bool &enabled, eNodeFireWire &wireToFire);
private:
	bool StatusCheck();
};

struct SHamsterObject_InCage<CLifeNode_CollectableWatch,hamster::EFactoryType,EFactoryType_LifeNode_CollectableWatch,ILifeNode,ECageType_MissionNodes_Small> {
	SHamsterObject_InCage<CLifeNode_CollectableWatch,hamster::EFactoryType,EFactoryType_LifeNode_CollectableWatch,ILifeNode,ECageType_MissionNodes_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_CollectableWatch,hamster::EFactoryType,EFactoryType_LifeNode_CollectableWatch,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_CollectableWatch,hamster::EFactoryType,EFactoryType_LifeNode_CollectableWatch,ILifeNode,ECageType_MissionNodes_Small> > : SHamsterObject_InCage<CLifeNode_CollectableWatch,hamster::EFactoryType,EFactoryType_LifeNode_CollectableWatch,ILifeNode,ECageType_MissionNodes_Small> {
};

struct CHamsterObject<CLifeNode_CollectableWatch,hamster::EFactoryType,EFactoryType_LifeNode_CollectableWatch,ILifeNode,ECageType_MissionNodes_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_CollectableWatch,hamster::EFactoryType,EFactoryType_LifeNode_CollectableWatch,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_CollectableWatch,hamster::EFactoryType,EFactoryType_LifeNode_CollectableWatch,ILifeNode,ECageType_MissionNodes_Small> > {
};

struct CFactory<CLifeNode_CollectableWatch,EFactoryType_LifeNode_CollectableWatch,ECageType_MissionNodes_Small> : CHamsterObject<CLifeNode_CollectableWatch,hamster::EFactoryType,EFactoryType_LifeNode_CollectableWatch,ILifeNode,ECageType_MissionNodes_Small> {
};

__vtbl_ptr_type CLifeNode_CollectableWatch virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_CollectableWatch::~CLifeNode_CollectableWatch,
		/* .__delta2 = */ 28872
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
		/* .__pfn = */ &CLifeNode_CollectableWatch::OnInitialise,
		/* .__delta2 = */ 13672
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_CollectableWatch::OnEnable,
		/* .__delta2 = */ 13824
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
		/* .__pfn = */ &CLifeNode_CollectableWatch::OnDisable,
		/* .__delta2 = */ 13976
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_CollectableWatch::OnUpdate,
		/* .__delta2 = */ 13984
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

CFactory<CLifeNode_CollectableWatch,EFactoryType_LifeNode_CollectableWatch,ECageType_MissionNodes_Small> factorytype_lifenode_CollectableWatch;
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

void CLifeNode_CollectableWatch::~CLifeNode_CollectableWatch(int __in_chrg) {}

void CLifeNode_CollectableWatch::OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream) {
	CAutoPtr<ILifeActor,int> pActor;
	int flags;
	ILifeActor *p;
	ILifeActor *p;
}

void CLifeNode_CollectableWatch::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	bool status;
	bool on;
}

void CLifeNode_CollectableWatch::OnDisable() {}

int CLifeNode_CollectableWatch::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {}

bool CLifeNode_CollectableWatch::StatusCheck() {
	bool status;
}

creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_CollectableWatch, ILifeNode, 38>::Create() {}

void _GLOBAL_$I$DistributeLifeChunks__H1Z20FLifeNodeDistributor_PvX01P16SLifeDataObjects_X01z__Projects_Driver4_Life_Nodes_ActorWatches_Collectable_LifeNode_CollectableWatch.cppYpaaaa() {}
