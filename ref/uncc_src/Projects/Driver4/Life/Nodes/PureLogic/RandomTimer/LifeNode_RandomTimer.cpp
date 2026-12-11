// STATUS: NOT STARTED

#include "LifeNode_RandomTimer.h"

struct CLifeNode_RandomTimer : BaseLifeNode {
private:
	MAreal m_minInterval;
	MAreal m_maxInterval;
	MAreal m_referenceTime;
	MAreal m_duration;
	bool m_bSingleShot;
	
public:
	CLifeNode_RandomTimer& operator=();
	CLifeNode_RandomTimer();
	CLifeNode_RandomTimer();
	/* vtable[1] */ virtual CLifeNode_RandomTimer(CLifeNode_RandomTimer*, int, void);
	/* vtable[12] */ virtual void OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream, CAutoPtr<CLifeEventData,int> pOwningLifeEvent);
	/* vtable[13] */ virtual void OnEnable(bool &enabled, eNodeFireWire &wireToFire);
	/* vtable[15] */ virtual void OnDisable();
	/* vtable[16] */ virtual int OnUpdate(bool &enabled, eNodeFireWire &wireToFire);
};

struct SHamsterObject_InCage<CLifeNode_RandomTimer,hamster::EFactoryType,EFactoryType_LifeNode_RandomTimer,ILifeNode,ECageType_MissionNodes_Small> {
	SHamsterObject_InCage<CLifeNode_RandomTimer,hamster::EFactoryType,EFactoryType_LifeNode_RandomTimer,ILifeNode,ECageType_MissionNodes_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_RandomTimer,hamster::EFactoryType,EFactoryType_LifeNode_RandomTimer,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_RandomTimer,hamster::EFactoryType,EFactoryType_LifeNode_RandomTimer,ILifeNode,ECageType_MissionNodes_Small> > : SHamsterObject_InCage<CLifeNode_RandomTimer,hamster::EFactoryType,EFactoryType_LifeNode_RandomTimer,ILifeNode,ECageType_MissionNodes_Small> {
};

struct CHamsterObject<CLifeNode_RandomTimer,hamster::EFactoryType,EFactoryType_LifeNode_RandomTimer,ILifeNode,ECageType_MissionNodes_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_RandomTimer,hamster::EFactoryType,EFactoryType_LifeNode_RandomTimer,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_RandomTimer,hamster::EFactoryType,EFactoryType_LifeNode_RandomTimer,ILifeNode,ECageType_MissionNodes_Small> > {
};

struct CFactory<CLifeNode_RandomTimer,EFactoryType_LifeNode_RandomTimer,ECageType_MissionNodes_Small> : CHamsterObject<CLifeNode_RandomTimer,hamster::EFactoryType,EFactoryType_LifeNode_RandomTimer,ILifeNode,ECageType_MissionNodes_Small> {
};

__vtbl_ptr_type CLifeNode_RandomTimer virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_RandomTimer::~CLifeNode_RandomTimer,
		/* .__delta2 = */ 23088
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
		/* .__pfn = */ &CLifeNode_RandomTimer::OnInitialise,
		/* .__delta2 = */ 12608
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_RandomTimer::OnEnable,
		/* .__delta2 = */ 12232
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
		/* .__pfn = */ &CLifeNode_RandomTimer::OnDisable,
		/* .__delta2 = */ 12752
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_RandomTimer::OnUpdate,
		/* .__delta2 = */ 12760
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

CFactory<CLifeNode_RandomTimer,EFactoryType_LifeNode_RandomTimer,ECageType_MissionNodes_Small> factorytype_lifenode_RandomTimer;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

void CLifeNode_RandomTimer::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	MAreal offset;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CLifeNode_RandomTimer::~CLifeNode_RandomTimer(int __in_chrg) {}

void CLifeNode_RandomTimer::OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream, CAutoPtr<CLifeEventData,int> pOwningLifeEvent) {
	int flags;
}

void CLifeNode_RandomTimer::OnDisable() {}

int CLifeNode_RandomTimer::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_RandomTimer, ILifeNode, 38>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_PureLogic_RandomTimer_LifeNode_RandomTimer.cppGAaaaa() {}
