// STATUS: NOT STARTED

#include "LifeNode_ChaserWatch.h"

struct CLifeNode_ChaserWatch : BaseLifeNode {
private:
	int m_iChaserType;
	CAutoPtr<ILifeActor,int> m_pVolumeActor;
	bool m_bSingleShot;
	bool m_bIncludeInitialSuccess;
	bool m_bIncludeInitialFailure;
	CLifeNodeStateChangeHelper m_stateChanger;
	
public:
	CLifeNode_ChaserWatch& operator=();
	CLifeNode_ChaserWatch();
	CLifeNode_ChaserWatch();
	/* vtable[1] */ virtual CLifeNode_ChaserWatch(CLifeNode_ChaserWatch*, int, void);
	/* vtable[12] */ virtual void OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream, CAutoPtr<CLifeEventData,int> pOwningLifeEvent);
	/* vtable[13] */ virtual void OnEnable(bool &enabled, eNodeFireWire &wireToFire);
	/* vtable[15] */ virtual void OnDisable();
	/* vtable[16] */ virtual int OnUpdate(bool &enabled, eNodeFireWire &wireToFire);
private:
	bool StatusCheck();
};

struct SHamsterObject_InCage<CLifeNode_ChaserWatch,hamster::EFactoryType,EFactoryType_LifeNode_ChaserWatch,ILifeNode,ECageType_MissionNodes_Small> {
	SHamsterObject_InCage<CLifeNode_ChaserWatch,hamster::EFactoryType,EFactoryType_LifeNode_ChaserWatch,ILifeNode,ECageType_MissionNodes_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_ChaserWatch,hamster::EFactoryType,EFactoryType_LifeNode_ChaserWatch,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_ChaserWatch,hamster::EFactoryType,EFactoryType_LifeNode_ChaserWatch,ILifeNode,ECageType_MissionNodes_Small> > : SHamsterObject_InCage<CLifeNode_ChaserWatch,hamster::EFactoryType,EFactoryType_LifeNode_ChaserWatch,ILifeNode,ECageType_MissionNodes_Small> {
};

struct CHamsterObject<CLifeNode_ChaserWatch,hamster::EFactoryType,EFactoryType_LifeNode_ChaserWatch,ILifeNode,ECageType_MissionNodes_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_ChaserWatch,hamster::EFactoryType,EFactoryType_LifeNode_ChaserWatch,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_ChaserWatch,hamster::EFactoryType,EFactoryType_LifeNode_ChaserWatch,ILifeNode,ECageType_MissionNodes_Small> > {
};

struct CFactory<CLifeNode_ChaserWatch,EFactoryType_LifeNode_ChaserWatch,ECageType_MissionNodes_Small> : CHamsterObject<CLifeNode_ChaserWatch,hamster::EFactoryType,EFactoryType_LifeNode_ChaserWatch,ILifeNode,ECageType_MissionNodes_Small> {
};

__vtbl_ptr_type CLifeNode_ChaserWatch virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_ChaserWatch::~CLifeNode_ChaserWatch,
		/* .__delta2 = */ 29232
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
		/* .__pfn = */ &CLifeNode_ChaserWatch::OnInitialise,
		/* .__delta2 = */ 15816
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_ChaserWatch::OnEnable,
		/* .__delta2 = */ 15960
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
		/* .__pfn = */ &CLifeNode_ChaserWatch::OnDisable,
		/* .__delta2 = */ 16120
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_ChaserWatch::OnUpdate,
		/* .__delta2 = */ 16128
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

CFactory<CLifeNode_ChaserWatch,EFactoryType_LifeNode_ChaserWatch,ECageType_MissionNodes_Small> factorytype_lifenode_ChaserWatch;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

bool CLifeNode_ChaserWatch::StatusCheck() {
	CAutoPtr<const QueryGameInterface<IMovingObject>,int> pVolume;
	QueryGameInterface<IMovingObject> *result;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CLifeNode_ChaserWatch::~CLifeNode_ChaserWatch(int __in_chrg) {}

void CLifeNode_ChaserWatch::OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream, CAutoPtr<CLifeEventData,int> pOwningLifeEvent) {
	int iFlags;
}

void CLifeNode_ChaserWatch::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	bool bInitialStatus;
	bool on;
}

void CLifeNode_ChaserWatch::OnDisable() {}

int CLifeNode_ChaserWatch::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_ChaserWatch, ILifeNode, 38>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_ActorWatches_Chaser_LifeNode_ChaserWatch.cpppDaaaa() {}
