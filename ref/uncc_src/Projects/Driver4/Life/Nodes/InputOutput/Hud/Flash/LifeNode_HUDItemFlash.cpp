// STATUS: NOT STARTED

#include "LifeNode_HUDItemFlash.h"

struct CLifeNode_HUDItemFlash : BaseLifeNode {
private:
	int m_iItem;
	int m_iActivity;
	
public:
	CLifeNode_HUDItemFlash& operator=();
	CLifeNode_HUDItemFlash();
	CLifeNode_HUDItemFlash();
	/* vtable[1] */ virtual CLifeNode_HUDItemFlash(CLifeNode_HUDItemFlash*, int, void);
	/* vtable[12] */ virtual void OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream, CAutoPtr<CLifeEventData,int> pOwningLifeEvent);
	/* vtable[13] */ virtual void OnEnable(bool &enabled, eNodeFireWire &wireToFire);
	/* vtable[15] */ virtual void OnDisable();
};

struct SHamsterObject_InCage<CLifeNode_HUDItemFlash,hamster::EFactoryType,EFactoryType_LifeNode_HUDItemFlash,ILifeNode,ECageType_MissionNodes_Small> {
	SHamsterObject_InCage<CLifeNode_HUDItemFlash,hamster::EFactoryType,EFactoryType_LifeNode_HUDItemFlash,ILifeNode,ECageType_MissionNodes_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_HUDItemFlash,hamster::EFactoryType,EFactoryType_LifeNode_HUDItemFlash,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_HUDItemFlash,hamster::EFactoryType,EFactoryType_LifeNode_HUDItemFlash,ILifeNode,ECageType_MissionNodes_Small> > : SHamsterObject_InCage<CLifeNode_HUDItemFlash,hamster::EFactoryType,EFactoryType_LifeNode_HUDItemFlash,ILifeNode,ECageType_MissionNodes_Small> {
};

struct CHamsterObject<CLifeNode_HUDItemFlash,hamster::EFactoryType,EFactoryType_LifeNode_HUDItemFlash,ILifeNode,ECageType_MissionNodes_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_HUDItemFlash,hamster::EFactoryType,EFactoryType_LifeNode_HUDItemFlash,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_HUDItemFlash,hamster::EFactoryType,EFactoryType_LifeNode_HUDItemFlash,ILifeNode,ECageType_MissionNodes_Small> > {
};

struct CFactory<CLifeNode_HUDItemFlash,EFactoryType_LifeNode_HUDItemFlash,ECageType_MissionNodes_Small> : CHamsterObject<CLifeNode_HUDItemFlash,hamster::EFactoryType,EFactoryType_LifeNode_HUDItemFlash,ILifeNode,ECageType_MissionNodes_Small> {
};

__vtbl_ptr_type CLifeNode_HUDItemFlash virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_HUDItemFlash::~CLifeNode_HUDItemFlash,
		/* .__delta2 = */ 27608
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
		/* .__pfn = */ &CLifeNode_HUDItemFlash::OnInitialise,
		/* .__delta2 = */ 1464
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_HUDItemFlash::OnEnable,
		/* .__delta2 = */ 1192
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
		/* .__pfn = */ &CLifeNode_HUDItemFlash::OnDisable,
		/* .__delta2 = */ 1560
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

CFactory<CLifeNode_HUDItemFlash,EFactoryType_LifeNode_HUDItemFlash,ECageType_MissionNodes_Small> factorytype_LifeNode_HUDItemFlash;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CLifeNode_HUDItemFlash::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CLifeNode_HUDItemFlash::~CLifeNode_HUDItemFlash(int __in_chrg) {}

void CLifeNode_HUDItemFlash::OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream, CAutoPtr<CLifeEventData,int> pOwningLifeEvent) {}

void CLifeNode_HUDItemFlash::OnDisable() {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_HUDItemFlash, ILifeNode, 38>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_InputOutput_Hud_Flash_LifeNode_HUDItemFlash.cppZxaaaa() {}
