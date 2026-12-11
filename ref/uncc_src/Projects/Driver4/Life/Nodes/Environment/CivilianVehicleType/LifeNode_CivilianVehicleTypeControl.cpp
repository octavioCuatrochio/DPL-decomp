// STATUS: NOT STARTED

#include "LifeNode_CivilianVehicleTypeControl.h"

struct CLifeNode_CivilianVehicleTypeControl : BaseLifeNode {
private:
	int m_assetID;
	int m_activity;
	
public:
	CLifeNode_CivilianVehicleTypeControl& operator=();
	CLifeNode_CivilianVehicleTypeControl();
	CLifeNode_CivilianVehicleTypeControl();
	/* vtable[1] */ virtual CLifeNode_CivilianVehicleTypeControl(CLifeNode_CivilianVehicleTypeControl*, int, void);
	/* vtable[12] */ virtual void OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream);
	/* vtable[13] */ virtual void OnEnable(bool &enabled, eNodeFireWire &wireToFire);
	/* vtable[15] */ virtual void OnDisable();
	/* vtable[16] */ virtual int OnUpdate(bool &enabled, eNodeFireWire &wireToFire);
};

struct SHamsterObject_InCage<CLifeNode_CivilianVehicleTypeControl,hamster::EFactoryType,EFactoryType_LifeNode_CivilianVehicleTypeControl,ILifeNode,ECageType_MissionNodes_Small> {
	SHamsterObject_InCage<CLifeNode_CivilianVehicleTypeControl,hamster::EFactoryType,EFactoryType_LifeNode_CivilianVehicleTypeControl,ILifeNode,ECageType_MissionNodes_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_CivilianVehicleTypeControl,hamster::EFactoryType,EFactoryType_LifeNode_CivilianVehicleTypeControl,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_CivilianVehicleTypeControl,hamster::EFactoryType,EFactoryType_LifeNode_CivilianVehicleTypeControl,ILifeNode,ECageType_MissionNodes_Small> > : SHamsterObject_InCage<CLifeNode_CivilianVehicleTypeControl,hamster::EFactoryType,EFactoryType_LifeNode_CivilianVehicleTypeControl,ILifeNode,ECageType_MissionNodes_Small> {
};

struct CHamsterObject<CLifeNode_CivilianVehicleTypeControl,hamster::EFactoryType,EFactoryType_LifeNode_CivilianVehicleTypeControl,ILifeNode,ECageType_MissionNodes_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_CivilianVehicleTypeControl,hamster::EFactoryType,EFactoryType_LifeNode_CivilianVehicleTypeControl,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_CivilianVehicleTypeControl,hamster::EFactoryType,EFactoryType_LifeNode_CivilianVehicleTypeControl,ILifeNode,ECageType_MissionNodes_Small> > {
};

struct CFactory<CLifeNode_CivilianVehicleTypeControl,EFactoryType_LifeNode_CivilianVehicleTypeControl,ECageType_MissionNodes_Small> : CHamsterObject<CLifeNode_CivilianVehicleTypeControl,hamster::EFactoryType,EFactoryType_LifeNode_CivilianVehicleTypeControl,ILifeNode,ECageType_MissionNodes_Small> {
};

__vtbl_ptr_type CLifeNode_CivilianVehicleTypeControl virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_CivilianVehicleTypeControl::~CLifeNode_CivilianVehicleTypeControl,
		/* .__delta2 = */ -32472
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
		/* .__pfn = */ &CLifeNode_CivilianVehicleTypeControl::OnInitialise,
		/* .__delta2 = */ -19104
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_CivilianVehicleTypeControl::OnEnable,
		/* .__delta2 = */ -19000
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
		/* .__pfn = */ &CLifeNode_CivilianVehicleTypeControl::OnDisable,
		/* .__delta2 = */ -18848
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_CivilianVehicleTypeControl::OnUpdate,
		/* .__delta2 = */ -18840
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

CFactory<CLifeNode_CivilianVehicleTypeControl,EFactoryType_LifeNode_CivilianVehicleTypeControl,ECageType_MissionNodes_Small> factorytype_lifenode_CivilianVehicleTypeControl;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CLifeNode_CivilianVehicleTypeControl::~CLifeNode_CivilianVehicleTypeControl(int __in_chrg) {}

void CLifeNode_CivilianVehicleTypeControl::OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream) {}

void CLifeNode_CivilianVehicleTypeControl::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {}

void CLifeNode_CivilianVehicleTypeControl::OnDisable() {}

int CLifeNode_CivilianVehicleTypeControl::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_CivilianVehicleTypeControl, ILifeNode, 38>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Environment_CivilianVehicleType_LifeNode_CivilianVehicleTypeControl.cppqQaaaa() {}
