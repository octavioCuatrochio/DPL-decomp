// STATUS: NOT STARTED

#include "LifeNode_PlayerProfileControl.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb11137;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct CLifeNode_PlayerProfileControl : BaseLifeNode {
private:
	int m_action;
	int m_value;
	COneTimeSound m_cSound;
	
public:
	CLifeNode_PlayerProfileControl& operator=();
	CLifeNode_PlayerProfileControl();
	CLifeNode_PlayerProfileControl();
	/* vtable[1] */ virtual CLifeNode_PlayerProfileControl(CLifeNode_PlayerProfileControl*, int, void);
	/* vtable[12] */ virtual void OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream);
	/* vtable[13] */ virtual void OnEnable(bool &enabled, eNodeFireWire &wireToFire);
	/* vtable[15] */ virtual void OnDisable();
	/* vtable[16] */ virtual int OnUpdate(bool &enabled, eNodeFireWire &wireToFire);
};

struct SHamsterObject_InCage<CLifeNode_PlayerProfileControl,hamster::EFactoryType,EFactoryType_LifeNode_PlayerProfileControl,ILifeNode,ECageType_MissionNodes_Small> {
	SHamsterObject_InCage<CLifeNode_PlayerProfileControl,hamster::EFactoryType,EFactoryType_LifeNode_PlayerProfileControl,ILifeNode,ECageType_MissionNodes_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_PlayerProfileControl,hamster::EFactoryType,EFactoryType_LifeNode_PlayerProfileControl,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_PlayerProfileControl,hamster::EFactoryType,EFactoryType_LifeNode_PlayerProfileControl,ILifeNode,ECageType_MissionNodes_Small> > : SHamsterObject_InCage<CLifeNode_PlayerProfileControl,hamster::EFactoryType,EFactoryType_LifeNode_PlayerProfileControl,ILifeNode,ECageType_MissionNodes_Small> {
};

struct CHamsterObject<CLifeNode_PlayerProfileControl,hamster::EFactoryType,EFactoryType_LifeNode_PlayerProfileControl,ILifeNode,ECageType_MissionNodes_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_PlayerProfileControl,hamster::EFactoryType,EFactoryType_LifeNode_PlayerProfileControl,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_PlayerProfileControl,hamster::EFactoryType,EFactoryType_LifeNode_PlayerProfileControl,ILifeNode,ECageType_MissionNodes_Small> > {
};

struct CFactory<CLifeNode_PlayerProfileControl,EFactoryType_LifeNode_PlayerProfileControl,ECageType_MissionNodes_Small> : CHamsterObject<CLifeNode_PlayerProfileControl,hamster::EFactoryType,EFactoryType_LifeNode_PlayerProfileControl,ILifeNode,ECageType_MissionNodes_Small> {
};

__vtbl_ptr_type CLifeNode_PlayerProfileControl virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_PlayerProfileControl::~CLifeNode_PlayerProfileControl,
		/* .__delta2 = */ 30048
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
		/* .__pfn = */ &CLifeNode_PlayerProfileControl::OnInitialise,
		/* .__delta2 = */ 20728
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_PlayerProfileControl::OnEnable,
		/* .__delta2 = */ 19040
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
		/* .__pfn = */ &CLifeNode_PlayerProfileControl::OnDisable,
		/* .__delta2 = */ 20816
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_PlayerProfileControl::OnUpdate,
		/* .__delta2 = */ 20856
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

CFactory<CLifeNode_PlayerProfileControl,EFactoryType_LifeNode_PlayerProfileControl,ECageType_MissionNodes_Small> factorytype_lifenode_PlayerProfileControl;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<8>::value;

void CLifeNode_PlayerProfileControl::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	int32 money;
	char movecommand[100];
	uint32 level;
	STime sNewTime;
	STime sOldTime;
	int nPosition;
	int nTempPosition;
	int32 nMinutes;
	int32 nSeconds;
	int32 nMiliseconds;
	int32 nBlank;
	float fValue;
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

void CLifeNode_PlayerProfileControl::~CLifeNode_PlayerProfileControl(int __in_chrg) {}

void CLifeNode_PlayerProfileControl::OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream) {}

void CLifeNode_PlayerProfileControl::OnDisable() {}

int CLifeNode_PlayerProfileControl::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_PlayerProfileControl, ILifeNode, 38>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Progression_PlayerProfileControl_LifeNode_PlayerProfileControl.cppHFaaaa() {}
