// STATUS: NOT STARTED

#include "LifeNode_GoonVehicleControl.h"

struct CLifeNode_GoonVehicleControl : BaseLifeNode {
private:
	int m_maxChasers;
	int m_vehicleType;
	int m_characterType_1;
	int m_characterType_2;
	int m_weapon1;
	int m_weapon2;
	MAreal m_impactSoftness;
	MAreal m_speed;
	MAreal m_acceleration;
	MAreal m_traction;
	MAreal m_handOfTom;
	int m_pursuitMode;
	int m_flags;
	
public:
	CLifeNode_GoonVehicleControl& operator=();
	CLifeNode_GoonVehicleControl();
	CLifeNode_GoonVehicleControl();
	/* vtable[1] */ virtual CLifeNode_GoonVehicleControl(CLifeNode_GoonVehicleControl*, int, void);
	/* vtable[12] */ virtual void OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream);
	/* vtable[13] */ virtual void OnEnable(bool &enabled, eNodeFireWire &wireToFire);
	/* vtable[15] */ virtual void OnDisable();
	/* vtable[16] */ virtual int OnUpdate(bool &enabled, eNodeFireWire &wireToFire);
};

struct SHamsterObject_InCage<CLifeNode_GoonVehicleControl,hamster::EFactoryType,EFactoryType_LifeNode_GoonVehicleControl,ILifeNode,ECageType_MissionNodes_Small> {
	SHamsterObject_InCage<CLifeNode_GoonVehicleControl,hamster::EFactoryType,EFactoryType_LifeNode_GoonVehicleControl,ILifeNode,ECageType_MissionNodes_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_GoonVehicleControl,hamster::EFactoryType,EFactoryType_LifeNode_GoonVehicleControl,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_GoonVehicleControl,hamster::EFactoryType,EFactoryType_LifeNode_GoonVehicleControl,ILifeNode,ECageType_MissionNodes_Small> > : SHamsterObject_InCage<CLifeNode_GoonVehicleControl,hamster::EFactoryType,EFactoryType_LifeNode_GoonVehicleControl,ILifeNode,ECageType_MissionNodes_Small> {
};

struct CHamsterObject<CLifeNode_GoonVehicleControl,hamster::EFactoryType,EFactoryType_LifeNode_GoonVehicleControl,ILifeNode,ECageType_MissionNodes_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_GoonVehicleControl,hamster::EFactoryType,EFactoryType_LifeNode_GoonVehicleControl,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_GoonVehicleControl,hamster::EFactoryType,EFactoryType_LifeNode_GoonVehicleControl,ILifeNode,ECageType_MissionNodes_Small> > {
};

struct CFactory<CLifeNode_GoonVehicleControl,EFactoryType_LifeNode_GoonVehicleControl,ECageType_MissionNodes_Small> : CHamsterObject<CLifeNode_GoonVehicleControl,hamster::EFactoryType,EFactoryType_LifeNode_GoonVehicleControl,ILifeNode,ECageType_MissionNodes_Small> {
};

__vtbl_ptr_type CLifeNode_GoonVehicleControl virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_GoonVehicleControl::~CLifeNode_GoonVehicleControl,
		/* .__delta2 = */ 32704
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
		/* .__pfn = */ &CLifeNode_GoonVehicleControl::OnInitialise,
		/* .__delta2 = */ -22976
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_GoonVehicleControl::OnEnable,
		/* .__delta2 = */ -22664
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
		/* .__pfn = */ &CLifeNode_GoonVehicleControl::OnDisable,
		/* .__delta2 = */ -22272
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_GoonVehicleControl::OnUpdate,
		/* .__delta2 = */ -22264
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

CFactory<CLifeNode_GoonVehicleControl,EFactoryType_LifeNode_GoonVehicleControl,ECageType_MissionNodes_Small> factorytype_lifenode_GoonVehicleControl;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CLifeNode_GoonVehicleControl::OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream) {}

void CLifeNode_GoonVehicleControl::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CLifeNode_GoonVehicleControl::~CLifeNode_GoonVehicleControl(int __in_chrg) {}

void CLifeNode_GoonVehicleControl::OnDisable() {}

int CLifeNode_GoonVehicleControl::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_GoonVehicleControl, ILifeNode, 38>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Environment_GoonVehicleControl_LifeNode_GoonVehicleControl.cppWGaaaa() {}
