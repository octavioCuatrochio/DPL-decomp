// STATUS: NOT STARTED

#include "LifeNode_ScreenShake.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb10008;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct CLifeNode_ScreenShake : BaseLifeNode {
private:
	CAutoPtr<ILifeActor_Prop,int> m_lifeActor_targetPropPtr;
	float m_strength;
	float m_duration;
	bool m_singleShot;
	bool m_usingActor;
	
public:
	CLifeNode_ScreenShake& operator=();
	CLifeNode_ScreenShake();
	CLifeNode_ScreenShake();
	/* vtable[1] */ virtual CLifeNode_ScreenShake(CLifeNode_ScreenShake*, int, void);
	/* vtable[12] */ virtual void OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream);
	/* vtable[13] */ virtual void OnEnable(bool &enabled, eNodeFireWire &wireToFire);
	/* vtable[15] */ virtual void OnDisable();
	/* vtable[16] */ virtual int OnUpdate(bool &enabled, eNodeFireWire &wireToFire);
};

struct SHamsterObject_InCage<CLifeNode_ScreenShake,hamster::EFactoryType,EFactoryType_LifeNode_ScreenShake,ILifeNode,ECageType_MissionNodes_Small> {
	SHamsterObject_InCage<CLifeNode_ScreenShake,hamster::EFactoryType,EFactoryType_LifeNode_ScreenShake,ILifeNode,ECageType_MissionNodes_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_ScreenShake,hamster::EFactoryType,EFactoryType_LifeNode_ScreenShake,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_ScreenShake,hamster::EFactoryType,EFactoryType_LifeNode_ScreenShake,ILifeNode,ECageType_MissionNodes_Small> > : SHamsterObject_InCage<CLifeNode_ScreenShake,hamster::EFactoryType,EFactoryType_LifeNode_ScreenShake,ILifeNode,ECageType_MissionNodes_Small> {
};

struct CHamsterObject<CLifeNode_ScreenShake,hamster::EFactoryType,EFactoryType_LifeNode_ScreenShake,ILifeNode,ECageType_MissionNodes_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_ScreenShake,hamster::EFactoryType,EFactoryType_LifeNode_ScreenShake,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_ScreenShake,hamster::EFactoryType,EFactoryType_LifeNode_ScreenShake,ILifeNode,ECageType_MissionNodes_Small> > {
};

struct CFactory<CLifeNode_ScreenShake,EFactoryType_LifeNode_ScreenShake,ECageType_MissionNodes_Small> : CHamsterObject<CLifeNode_ScreenShake,hamster::EFactoryType,EFactoryType_LifeNode_ScreenShake,ILifeNode,ECageType_MissionNodes_Small> {
};

__vtbl_ptr_type CLifeNode_ScreenShake virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_ScreenShake::~CLifeNode_ScreenShake,
		/* .__delta2 = */ 5168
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
		/* .__pfn = */ &CLifeNode_ScreenShake::OnInitialise,
		/* .__delta2 = */ 4936
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_ScreenShake::OnEnable,
		/* .__delta2 = */ 5240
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
		/* .__pfn = */ &CLifeNode_ScreenShake::OnDisable,
		/* .__delta2 = */ 5416
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_ScreenShake::OnUpdate,
		/* .__delta2 = */ 5424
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

CFactory<CLifeNode_ScreenShake,EFactoryType_LifeNode_ScreenShake,ECageType_MissionNodes_Small> factorytype_lifenode_ScreenShake;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<8>::value;

void CLifeNode_ScreenShake::OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream) {
	int flags;
	CAutoPtr<ILifeActor,int> prop;
	ILifeActor *p;
	ILifeActor *p;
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

void CLifeNode_ScreenShake::~CLifeNode_ScreenShake(int __in_chrg) {}

void CLifeNode_ScreenShake::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	MAv4 psoition;
}

void CLifeNode_ScreenShake::OnDisable() {}

int CLifeNode_ScreenShake::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_ScreenShake, ILifeNode, 38>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_InputOutput_ScreenShake_LifeNode_ScreenShake.cppczaaaa() {}
