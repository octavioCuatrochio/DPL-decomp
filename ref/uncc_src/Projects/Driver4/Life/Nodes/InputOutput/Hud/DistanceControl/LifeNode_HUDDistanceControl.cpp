// STATUS: NOT STARTED

#include "LifeNode_HUDDistanceControl.h"

struct CLifeNode_HUDDistanceControl : BaseLifeNode {
private:
	int m_iActivity;
	LocalisedString m_text;
	UTF16 *m_pUTFText;
	CAutoPtr<ILifeActor,int> m_pFirstActor;
	CAutoPtr<ILifeActor,int> m_pSecondActor;
	bool m_bHasBeenEnabled;
	
public:
	CLifeNode_HUDDistanceControl& operator=();
	CLifeNode_HUDDistanceControl();
	CLifeNode_HUDDistanceControl();
	/* vtable[1] */ virtual CLifeNode_HUDDistanceControl(CLifeNode_HUDDistanceControl*, int, void);
	/* vtable[12] */ virtual void OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream, CAutoPtr<CLifeEventData,int> pOwningLifeEvent);
	/* vtable[13] */ virtual void OnEnable(bool &enabled, eNodeFireWire &wireToFire);
	/* vtable[15] */ virtual void OnDisable();
};

struct SHamsterObject_InCage<CLifeNode_HUDDistanceControl,hamster::EFactoryType,EFactoryType_LifeNode_HUDDistanceControl,ILifeNode,ECageType_MissionNodes_Small> {
	SHamsterObject_InCage<CLifeNode_HUDDistanceControl,hamster::EFactoryType,EFactoryType_LifeNode_HUDDistanceControl,ILifeNode,ECageType_MissionNodes_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_HUDDistanceControl,hamster::EFactoryType,EFactoryType_LifeNode_HUDDistanceControl,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_HUDDistanceControl,hamster::EFactoryType,EFactoryType_LifeNode_HUDDistanceControl,ILifeNode,ECageType_MissionNodes_Small> > : SHamsterObject_InCage<CLifeNode_HUDDistanceControl,hamster::EFactoryType,EFactoryType_LifeNode_HUDDistanceControl,ILifeNode,ECageType_MissionNodes_Small> {
};

struct CHamsterObject<CLifeNode_HUDDistanceControl,hamster::EFactoryType,EFactoryType_LifeNode_HUDDistanceControl,ILifeNode,ECageType_MissionNodes_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_HUDDistanceControl,hamster::EFactoryType,EFactoryType_LifeNode_HUDDistanceControl,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_HUDDistanceControl,hamster::EFactoryType,EFactoryType_LifeNode_HUDDistanceControl,ILifeNode,ECageType_MissionNodes_Small> > {
};

struct CFactory<CLifeNode_HUDDistanceControl,EFactoryType_LifeNode_HUDDistanceControl,ECageType_MissionNodes_Small> : CHamsterObject<CLifeNode_HUDDistanceControl,hamster::EFactoryType,EFactoryType_LifeNode_HUDDistanceControl,ILifeNode,ECageType_MissionNodes_Small> {
};

__vtbl_ptr_type CLifeNode_HUDDistanceControl virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_HUDDistanceControl::~CLifeNode_HUDDistanceControl,
		/* .__delta2 = */ -4600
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
		/* .__pfn = */ &CLifeNode_HUDDistanceControl::OnInitialise,
		/* .__delta2 = */ -4464
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_HUDDistanceControl::OnEnable,
		/* .__delta2 = */ -5032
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
		/* .__pfn = */ &CLifeNode_HUDDistanceControl::OnDisable,
		/* .__delta2 = */ -4336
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

CFactory<CLifeNode_HUDDistanceControl,EFactoryType_LifeNode_HUDDistanceControl,ECageType_MissionNodes_Small> factorytype_lifenode_HUDDistanceControl;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CLifeNode_HUDDistanceControl::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	RI_HTEXT hText;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CLifeNode_HUDDistanceControl::~CLifeNode_HUDDistanceControl(int __in_chrg) {}

void CLifeNode_HUDDistanceControl::OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream, CAutoPtr<CLifeEventData,int> pOwningLifeEvent) {}

void CLifeNode_HUDDistanceControl::OnDisable() {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_HUDDistanceControl, ILifeNode, 38>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_InputOutput_Hud_DistanceControl_LifeNode_HUDDistanceControl.cpp9Maaaa() {}
