// STATUS: NOT STARTED

#include "LifeNode_HUDClockControl.h"

struct CLifeNode_HUDClockControl : BaseLifeNode {
private:
	int m_iActivity;
	int m_iValue;
	bool m_bPaused;
	LocalisedString m_text;
	UTF16 *m_pUTFText;
	EOverlayGroup m_eGroupID;
	bool m_bHasBeenEnabled;
	
public:
	CLifeNode_HUDClockControl& operator=();
	CLifeNode_HUDClockControl();
	CLifeNode_HUDClockControl();
	/* vtable[1] */ virtual CLifeNode_HUDClockControl(CLifeNode_HUDClockControl*, int, void);
	/* vtable[12] */ virtual void OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream, CAutoPtr<CLifeEventData,int> pOwningLifeEvent);
	/* vtable[16] */ virtual int OnUpdate(bool &enabled, eNodeFireWire &wireToFire);
	/* vtable[13] */ virtual void OnEnable(bool &enabled, eNodeFireWire &wireToFire);
	/* vtable[15] */ virtual void OnDisable();
};

struct SHamsterObject_InCage<CLifeNode_HUDClockControl,hamster::EFactoryType,EFactoryType_LifeNode_HUDClockControl,ILifeNode,ECageType_MissionNodes_Small> {
	SHamsterObject_InCage<CLifeNode_HUDClockControl,hamster::EFactoryType,EFactoryType_LifeNode_HUDClockControl,ILifeNode,ECageType_MissionNodes_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_HUDClockControl,hamster::EFactoryType,EFactoryType_LifeNode_HUDClockControl,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_HUDClockControl,hamster::EFactoryType,EFactoryType_LifeNode_HUDClockControl,ILifeNode,ECageType_MissionNodes_Small> > : SHamsterObject_InCage<CLifeNode_HUDClockControl,hamster::EFactoryType,EFactoryType_LifeNode_HUDClockControl,ILifeNode,ECageType_MissionNodes_Small> {
};

struct CHamsterObject<CLifeNode_HUDClockControl,hamster::EFactoryType,EFactoryType_LifeNode_HUDClockControl,ILifeNode,ECageType_MissionNodes_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_HUDClockControl,hamster::EFactoryType,EFactoryType_LifeNode_HUDClockControl,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_HUDClockControl,hamster::EFactoryType,EFactoryType_LifeNode_HUDClockControl,ILifeNode,ECageType_MissionNodes_Small> > {
};

struct CFactory<CLifeNode_HUDClockControl,EFactoryType_LifeNode_HUDClockControl,ECageType_MissionNodes_Small> : CHamsterObject<CLifeNode_HUDClockControl,hamster::EFactoryType,EFactoryType_LifeNode_HUDClockControl,ILifeNode,ECageType_MissionNodes_Small> {
};

__vtbl_ptr_type CLifeNode_HUDClockControl virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_HUDClockControl::~CLifeNode_HUDClockControl,
		/* .__delta2 = */ -7088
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
		/* .__pfn = */ &CLifeNode_HUDClockControl::OnInitialise,
		/* .__delta2 = */ -6248
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_HUDClockControl::OnEnable,
		/* .__delta2 = */ -6912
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
		/* .__pfn = */ &CLifeNode_HUDClockControl::OnDisable,
		/* .__delta2 = */ -5904
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_HUDClockControl::OnUpdate,
		/* .__delta2 = */ -6064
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

CFactory<CLifeNode_HUDClockControl,EFactoryType_LifeNode_HUDClockControl,ECageType_MissionNodes_Small> factorytype_lifenode_HUDClockControl;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

void CLifeNode_HUDClockControl::~CLifeNode_HUDClockControl(int __in_chrg) {}

void CLifeNode_HUDClockControl::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	RI_HTEXT hText;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CLifeNode_HUDClockControl::OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream, CAutoPtr<CLifeEventData,int> pOwningLifeEvent) {
	EType eEra;
}

int CLifeNode_HUDClockControl::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {}

void CLifeNode_HUDClockControl::OnDisable() {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_HUDClockControl, ILifeNode, 38>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_InputOutput_Hud_Clock_Control_LifeNode_HUDClockControl.cpp8xaaaa() {}
