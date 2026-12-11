// STATUS: NOT STARTED

#include "LifeNode_HUDBarWatch.h"

struct CLifeNode_HUDBarWatch : BaseLifeNode {
private:
	int m_iCondition;
	int m_iValue;
	EOverlayID m_eFillerIndex;
	bool m_bSingleShot;
	bool m_bIncludeInitialSuccess;
	bool m_bIncludeInitialFailure;
	CLifeNodeStateChangeHelper m_stateChanger;
	
public:
	CLifeNode_HUDBarWatch& operator=();
	CLifeNode_HUDBarWatch();
	CLifeNode_HUDBarWatch();
	/* vtable[1] */ virtual CLifeNode_HUDBarWatch(CLifeNode_HUDBarWatch*, int, void);
	/* vtable[12] */ virtual void OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream, CAutoPtr<CLifeEventData,int> pOwningLifeEvent);
	/* vtable[13] */ virtual void OnEnable(bool &enabled, eNodeFireWire &wireToFire);
	/* vtable[15] */ virtual void OnDisable();
	/* vtable[16] */ virtual int OnUpdate(bool &enabled, eNodeFireWire &wireToFire);
private:
	bool StatusCheck();
};

struct SHamsterObject_InCage<CLifeNode_HUDBarWatch,hamster::EFactoryType,EFactoryType_LifeNode_HUDBarWatch,ILifeNode,ECageType_MissionNodes_Small> {
	SHamsterObject_InCage<CLifeNode_HUDBarWatch,hamster::EFactoryType,EFactoryType_LifeNode_HUDBarWatch,ILifeNode,ECageType_MissionNodes_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_HUDBarWatch,hamster::EFactoryType,EFactoryType_LifeNode_HUDBarWatch,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_HUDBarWatch,hamster::EFactoryType,EFactoryType_LifeNode_HUDBarWatch,ILifeNode,ECageType_MissionNodes_Small> > : SHamsterObject_InCage<CLifeNode_HUDBarWatch,hamster::EFactoryType,EFactoryType_LifeNode_HUDBarWatch,ILifeNode,ECageType_MissionNodes_Small> {
};

struct CHamsterObject<CLifeNode_HUDBarWatch,hamster::EFactoryType,EFactoryType_LifeNode_HUDBarWatch,ILifeNode,ECageType_MissionNodes_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_HUDBarWatch,hamster::EFactoryType,EFactoryType_LifeNode_HUDBarWatch,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_HUDBarWatch,hamster::EFactoryType,EFactoryType_LifeNode_HUDBarWatch,ILifeNode,ECageType_MissionNodes_Small> > {
};

struct CFactory<CLifeNode_HUDBarWatch,EFactoryType_LifeNode_HUDBarWatch,ECageType_MissionNodes_Small> : CHamsterObject<CLifeNode_HUDBarWatch,hamster::EFactoryType,EFactoryType_LifeNode_HUDBarWatch,ILifeNode,ECageType_MissionNodes_Small> {
};

__vtbl_ptr_type CLifeNode_HUDBarWatch virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_HUDBarWatch::~CLifeNode_HUDBarWatch,
		/* .__delta2 = */ 26640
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
		/* .__pfn = */ &CLifeNode_HUDBarWatch::OnInitialise,
		/* .__delta2 = */ -7856
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_HUDBarWatch::OnEnable,
		/* .__delta2 = */ -7400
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
		/* .__pfn = */ &CLifeNode_HUDBarWatch::OnDisable,
		/* .__delta2 = */ -7240
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_HUDBarWatch::OnUpdate,
		/* .__delta2 = */ -7232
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

CFactory<CLifeNode_HUDBarWatch,EFactoryType_LifeNode_HUDBarWatch,ECageType_MissionNodes_Small> factorytype_lifenode_HUDBarWatch;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CLifeNode_HUDBarWatch::OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream, CAutoPtr<CLifeEventData,int> pOwningLifeEvent) {
	int iIndex;
	float fValue;
	int iFlags;
}

bool CLifeNode_HUDBarWatch::StatusCheck() {
	int iCurrentValue;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CLifeNode_HUDBarWatch::~CLifeNode_HUDBarWatch(int __in_chrg) {}

void CLifeNode_HUDBarWatch::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	bool bInitialStatus;
	bool on;
}

void CLifeNode_HUDBarWatch::OnDisable() {}

int CLifeNode_HUDBarWatch::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_HUDBarWatch, ILifeNode, 38>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_InputOutput_Hud_Bar_Watch_LifeNode_HUDBarWatch.cppZAaaaa() {}
