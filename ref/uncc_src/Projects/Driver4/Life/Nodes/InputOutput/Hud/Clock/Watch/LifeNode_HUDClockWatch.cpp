// STATUS: NOT STARTED

#include "LifeNode_HUDClockWatch.h"

struct CAutoPtr<CCountdownClock,int> {
	CCountdownClock *m_pPointer;
	
	CAutoPtr<CCountdownClock,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<CCountdownClock,int>& operator=();
	CCountdownClock* operator->();
	CCountdownClock* operator CCountdownClock *();
	bool operator<();
};

struct CLifeNode_HUDClockWatch : BaseLifeNode {
private:
	int m_iCondition;
	int m_iValue;
	bool m_bSingleShot;
	bool m_bIncludeInitialSuccess;
	bool m_bIncludeInitialFailure;
	CAutoPtr<CCountdownClock,int> m_pCountdownClock;
	CLifeNodeStateChangeHelper m_stateChanger;
	
public:
	CLifeNode_HUDClockWatch& operator=();
	CLifeNode_HUDClockWatch();
	CLifeNode_HUDClockWatch();
	/* vtable[1] */ virtual CLifeNode_HUDClockWatch(CLifeNode_HUDClockWatch*, int, void);
	/* vtable[12] */ virtual void OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream, CAutoPtr<CLifeEventData,int> pOwningLifeEvent);
	/* vtable[13] */ virtual void OnEnable(bool &enabled, eNodeFireWire &wireToFire);
	/* vtable[15] */ virtual void OnDisable();
	/* vtable[16] */ virtual int OnUpdate(bool &enabled, eNodeFireWire &wireToFire);
private:
	bool StatusCheck();
};

struct SHamsterObject_InCage<CLifeNode_HUDClockWatch,hamster::EFactoryType,EFactoryType_LifeNode_HUDClockWatch,ILifeNode,ECageType_MissionNodes_Small> {
	SHamsterObject_InCage<CLifeNode_HUDClockWatch,hamster::EFactoryType,EFactoryType_LifeNode_HUDClockWatch,ILifeNode,ECageType_MissionNodes_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_HUDClockWatch,hamster::EFactoryType,EFactoryType_LifeNode_HUDClockWatch,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_HUDClockWatch,hamster::EFactoryType,EFactoryType_LifeNode_HUDClockWatch,ILifeNode,ECageType_MissionNodes_Small> > : SHamsterObject_InCage<CLifeNode_HUDClockWatch,hamster::EFactoryType,EFactoryType_LifeNode_HUDClockWatch,ILifeNode,ECageType_MissionNodes_Small> {
};

struct CHamsterObject<CLifeNode_HUDClockWatch,hamster::EFactoryType,EFactoryType_LifeNode_HUDClockWatch,ILifeNode,ECageType_MissionNodes_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_HUDClockWatch,hamster::EFactoryType,EFactoryType_LifeNode_HUDClockWatch,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_HUDClockWatch,hamster::EFactoryType,EFactoryType_LifeNode_HUDClockWatch,ILifeNode,ECageType_MissionNodes_Small> > {
};

struct CFactory<CLifeNode_HUDClockWatch,EFactoryType_LifeNode_HUDClockWatch,ECageType_MissionNodes_Small> : CHamsterObject<CLifeNode_HUDClockWatch,hamster::EFactoryType,EFactoryType_LifeNode_HUDClockWatch,ILifeNode,ECageType_MissionNodes_Small> {
};

__vtbl_ptr_type CLifeNode_HUDClockWatch virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_HUDClockWatch::~CLifeNode_HUDClockWatch,
		/* .__delta2 = */ 26816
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
		/* .__pfn = */ &CLifeNode_HUDClockWatch::OnInitialise,
		/* .__delta2 = */ -5496
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_HUDClockWatch::OnEnable,
		/* .__delta2 = */ -5864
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
		/* .__pfn = */ &CLifeNode_HUDClockWatch::OnDisable,
		/* .__delta2 = */ -5344
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_HUDClockWatch::OnUpdate,
		/* .__delta2 = */ -5336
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

CFactory<CLifeNode_HUDClockWatch,EFactoryType_LifeNode_HUDClockWatch,ECageType_MissionNodes_Small> factorytype_lifenode_HUDClockWatch;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<8>::value;

void CLifeNode_HUDClockWatch::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	bool bInitialStatus;
	bool on;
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

void CLifeNode_HUDClockWatch::~CLifeNode_HUDClockWatch(int __in_chrg) {}

void CLifeNode_HUDClockWatch::OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream, CAutoPtr<CLifeEventData,int> pOwningLifeEvent) {
	int iFlags;
}

void CLifeNode_HUDClockWatch::OnDisable() {}

int CLifeNode_HUDClockWatch::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {}

bool CLifeNode_HUDClockWatch::StatusCheck() {
	float fCurrentTime;
}

creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_HUDClockWatch, ILifeNode, 38>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_InputOutput_Hud_Clock_Watch_LifeNode_HUDClockWatch.cpppHaaaa() {}
