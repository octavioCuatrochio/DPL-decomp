// STATUS: NOT STARTED

#include "LifeNode_HUDBarControl.h"

struct CLifeNode_HUDBarControl : BaseLifeNode {
private:
	CAutoPtr<IGameOverlay,int> m_piOverlay;
	int m_iActivity;
	int m_iValue;
	MAv4 m_colour;
	MAv4 m_defaultColour;
	EOverlayGroup m_eGroupIndex;
	EOverlayID m_eTextIndex;
	EOverlayID m_eFillerIndex;
	bool m_bHasChangedColour;
	
public:
	CLifeNode_HUDBarControl& operator=();
	CLifeNode_HUDBarControl();
	CLifeNode_HUDBarControl();
	/* vtable[1] */ virtual CLifeNode_HUDBarControl(CLifeNode_HUDBarControl*, int, void);
	/* vtable[12] */ virtual void OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream, CAutoPtr<CLifeEventData,int> pOwningLifeEvent);
	/* vtable[13] */ virtual void OnEnable(bool &enabled, eNodeFireWire &wireToFire);
	/* vtable[15] */ virtual void OnDisable();
};

struct SHamsterObject_InCage<CLifeNode_HUDBarControl,hamster::EFactoryType,EFactoryType_LifeNode_HUDBarControl,ILifeNode,ECageType_MissionNodes_Small> {
	SHamsterObject_InCage<CLifeNode_HUDBarControl,hamster::EFactoryType,EFactoryType_LifeNode_HUDBarControl,ILifeNode,ECageType_MissionNodes_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_HUDBarControl,hamster::EFactoryType,EFactoryType_LifeNode_HUDBarControl,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_HUDBarControl,hamster::EFactoryType,EFactoryType_LifeNode_HUDBarControl,ILifeNode,ECageType_MissionNodes_Small> > : SHamsterObject_InCage<CLifeNode_HUDBarControl,hamster::EFactoryType,EFactoryType_LifeNode_HUDBarControl,ILifeNode,ECageType_MissionNodes_Small> {
};

struct CHamsterObject<CLifeNode_HUDBarControl,hamster::EFactoryType,EFactoryType_LifeNode_HUDBarControl,ILifeNode,ECageType_MissionNodes_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_HUDBarControl,hamster::EFactoryType,EFactoryType_LifeNode_HUDBarControl,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_HUDBarControl,hamster::EFactoryType,EFactoryType_LifeNode_HUDBarControl,ILifeNode,ECageType_MissionNodes_Small> > {
};

struct CFactory<CLifeNode_HUDBarControl,EFactoryType_LifeNode_HUDBarControl,ECageType_MissionNodes_Small> : CHamsterObject<CLifeNode_HUDBarControl,hamster::EFactoryType,EFactoryType_LifeNode_HUDBarControl,ILifeNode,ECageType_MissionNodes_Small> {
};

__vtbl_ptr_type CLifeNode_HUDBarControl virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_HUDBarControl::~CLifeNode_HUDBarControl,
		/* .__delta2 = */ -9184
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
		/* .__pfn = */ &CLifeNode_HUDBarControl::OnInitialise,
		/* .__delta2 = */ -10120
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_HUDBarControl::OnEnable,
		/* .__delta2 = */ -9656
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
		/* .__pfn = */ &CLifeNode_HUDBarControl::OnDisable,
		/* .__delta2 = */ -9088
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

CFactory<CLifeNode_HUDBarControl,EFactoryType_LifeNode_HUDBarControl,ECageType_MissionNodes_Small> factorytype_lifenode_HUDBarControl;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CLifeNode_HUDBarControl::OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream, CAutoPtr<CLifeEventData,int> pOwningLifeEvent) {
	int iIndex;
	float fValue;
	EType eEra;
	long int dummy;
	uint128_t t1;
	uint128_t t2;
}

void CLifeNode_HUDBarControl::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	bool bIsAutoUpdateBar;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CLifeNode_HUDBarControl::~CLifeNode_HUDBarControl(int __in_chrg) {}

void CLifeNode_HUDBarControl::OnDisable() {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_HUDBarControl, ILifeNode, 38>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_InputOutput_Hud_Bar_Control_LifeNode_HUDBarControl.cppSLaaaa() {}
