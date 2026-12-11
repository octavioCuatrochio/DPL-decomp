// STATUS: NOT STARTED

#include "LifeNode_VeditControl.h"

struct CLifeNode_VeditControl : BaseLifeNode {
private:
	int m_activity;
	int m_garage;
	int m_fired;
	int m_flags;
	int m_optionalVehicleType;
	
public:
	CLifeNode_VeditControl& operator=();
	CLifeNode_VeditControl();
	CLifeNode_VeditControl();
	/* vtable[1] */ virtual CLifeNode_VeditControl(CLifeNode_VeditControl*, int, void);
	/* vtable[12] */ virtual void OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream);
	/* vtable[13] */ virtual void OnEnable(bool &enabled, eNodeFireWire &wireToFire);
	/* vtable[15] */ virtual void OnDisable();
	/* vtable[16] */ virtual int OnUpdate(bool &enabled, eNodeFireWire &wireToFire);
};

struct SHamsterObject_InCage<CLifeNode_VeditControl,hamster::EFactoryType,EFactoryType_LifeNode_VEditControl,ILifeNode,ECageType_MissionNodes_Small> {
	SHamsterObject_InCage<CLifeNode_VeditControl,hamster::EFactoryType,EFactoryType_LifeNode_VEditControl,ILifeNode,ECageType_MissionNodes_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_VeditControl,hamster::EFactoryType,EFactoryType_LifeNode_VEditControl,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_VeditControl,hamster::EFactoryType,EFactoryType_LifeNode_VEditControl,ILifeNode,ECageType_MissionNodes_Small> > : SHamsterObject_InCage<CLifeNode_VeditControl,hamster::EFactoryType,EFactoryType_LifeNode_VEditControl,ILifeNode,ECageType_MissionNodes_Small> {
};

struct CHamsterObject<CLifeNode_VeditControl,hamster::EFactoryType,EFactoryType_LifeNode_VEditControl,ILifeNode,ECageType_MissionNodes_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_VeditControl,hamster::EFactoryType,EFactoryType_LifeNode_VEditControl,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_VeditControl,hamster::EFactoryType,EFactoryType_LifeNode_VEditControl,ILifeNode,ECageType_MissionNodes_Small> > {
};

struct CFactory<CLifeNode_VeditControl,EFactoryType_LifeNode_VEditControl,ECageType_MissionNodes_Small> : CHamsterObject<CLifeNode_VeditControl,hamster::EFactoryType,EFactoryType_LifeNode_VEditControl,ILifeNode,ECageType_MissionNodes_Small> {
};

__vtbl_ptr_type CLifeNode_VeditControl virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_VeditControl::~CLifeNode_VeditControl,
		/* .__delta2 = */ 32416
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
		/* .__pfn = */ &CLifeNode_VeditControl::OnInitialise,
		/* .__delta2 = */ -24792
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_VeditControl::OnEnable,
		/* .__delta2 = */ -25616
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
		/* .__pfn = */ &CLifeNode_VeditControl::OnDisable,
		/* .__delta2 = */ -24664
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_VeditControl::OnUpdate,
		/* .__delta2 = */ -24616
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

CFactory<CLifeNode_VeditControl,EFactoryType_LifeNode_VEditControl,ECageType_MissionNodes_Small> factorytype_lifenode_VEditControl;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CLifeNode_VeditControl::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CLifeNode_VeditControl::~CLifeNode_VeditControl(int __in_chrg) {}

void CLifeNode_VeditControl::OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream) {}

void CLifeNode_VeditControl::OnDisable() {}

int CLifeNode_VeditControl::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_VeditControl, ILifeNode, 38>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Environment_VEdit_LifeNode_VeditControl.cppDBaaaa() {}
