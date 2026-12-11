// STATUS: NOT STARTED

#include "StatusControl.h"

struct CStatusControlNode : BaseLifeNode {
private:
	WireCollection m_wireCollection;
	int m_subEventID;
	int m_status;
	
public:
	CStatusControlNode& operator=();
	CStatusControlNode();
	CStatusControlNode();
	/* vtable[1] */ virtual CStatusControlNode(CStatusControlNode*, int, void);
	/* vtable[12] */ virtual void OnInitialise(CAutoPtr<CLifePropertyStream,int> properties);
	/* vtable[13] */ virtual void OnEnable(bool &enabled, eNodeFireWire &wireToFire);
	/* vtable[15] */ virtual void OnDisable();
};

struct SHamsterObject_InCage<CStatusControlNode,hamster::EFactoryType,EFactoryType_StatusControlNode,ILifeNode,ECageType_MissionNodes_Small> {
	SHamsterObject_InCage<CStatusControlNode,hamster::EFactoryType,EFactoryType_StatusControlNode,ILifeNode,ECageType_MissionNodes_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CStatusControlNode,hamster::EFactoryType,EFactoryType_StatusControlNode,ILifeNode>,hamster::SHamsterObject_InCage<CStatusControlNode,hamster::EFactoryType,EFactoryType_StatusControlNode,ILifeNode,ECageType_MissionNodes_Small> > : SHamsterObject_InCage<CStatusControlNode,hamster::EFactoryType,EFactoryType_StatusControlNode,ILifeNode,ECageType_MissionNodes_Small> {
};

struct CHamsterObject<CStatusControlNode,hamster::EFactoryType,EFactoryType_StatusControlNode,ILifeNode,ECageType_MissionNodes_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CStatusControlNode,hamster::EFactoryType,EFactoryType_StatusControlNode,ILifeNode>,hamster::SHamsterObject_InCage<CStatusControlNode,hamster::EFactoryType,EFactoryType_StatusControlNode,ILifeNode,ECageType_MissionNodes_Small> > {
};

struct CFactory<CStatusControlNode,EFactoryType_StatusControlNode,ECageType_MissionNodes_Small> : CHamsterObject<CStatusControlNode,hamster::EFactoryType,EFactoryType_StatusControlNode,ILifeNode,ECageType_MissionNodes_Small> {
};

__vtbl_ptr_type CStatusControlNode virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStatusControlNode::~CStatusControlNode,
		/* .__delta2 = */ 20112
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
		/* .__pfn = */ &CStatusControlNode::OnInitialise,
		/* .__delta2 = */ -29320
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CStatusControlNode::OnEnable,
		/* .__delta2 = */ -29216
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
		/* .__pfn = */ &CStatusControlNode::OnDisable,
		/* .__delta2 = */ -29112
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

CFactory<CStatusControlNode,EFactoryType_StatusControlNode,ECageType_MissionNodes_Small> factory_statusControlNode;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CStatusControlNode::~CStatusControlNode(int __in_chrg) {}

void CStatusControlNode::OnInitialise(CAutoPtr<CLifePropertyStream,int> properties) {}

void CStatusControlNode::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {}

void CStatusControlNode::OnDisable() {}

creator_function_return_type hamster::CCagedObjectCreator<CStatusControlNode, ILifeNode, 38>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_StatusControl.cppsGaaaa() {}
