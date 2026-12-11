// STATUS: NOT STARTED

#include "LifeNode_VEdit.h"

struct CLifeNode_VEditLaunch : BaseLifeNode {
private:
	WireCollection m_WireCollection;
	bool m_bEnabled;
	
public:
	CLifeNode_VEditLaunch& operator=();
	CLifeNode_VEditLaunch();
	CLifeNode_VEditLaunch();
	/* vtable[1] */ virtual CLifeNode_VEditLaunch(CLifeNode_VEditLaunch*, int, void);
	/* vtable[14] */ virtual void OnEnable();
	/* vtable[15] */ virtual void OnDisable();
	/* vtable[12] */ virtual void OnInitialise(CAutoPtr<CLifePropertyStream,int> properties, CAutoPtr<CLifeEventData,int> pOwningLifeEvent);
	/* vtable[17] */ virtual int OnUpdate();
};

struct SHamsterObject_OnHeap<CLifeNode_VEditLaunch,hamster::EFactoryType,EFactoryType_LifeNode_VEditLaunch,ILifeNode> {
	SHamsterObject_OnHeap<CLifeNode_VEditLaunch,hamster::EFactoryType,EFactoryType_LifeNode_VEditLaunch,ILifeNode>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CLifeNode_VEditLaunch,hamster::EFactoryType,EFactoryType_LifeNode_VEditLaunch,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_VEditLaunch,hamster::EFactoryType,EFactoryType_LifeNode_VEditLaunch,ILifeNode,ECageType_End> > : SHamsterObject_OnHeap<CLifeNode_VEditLaunch,hamster::EFactoryType,EFactoryType_LifeNode_VEditLaunch,ILifeNode> {
};

struct CHamsterObject<CLifeNode_VEditLaunch,hamster::EFactoryType,EFactoryType_LifeNode_VEditLaunch,ILifeNode,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CLifeNode_VEditLaunch,hamster::EFactoryType,EFactoryType_LifeNode_VEditLaunch,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_VEditLaunch,hamster::EFactoryType,EFactoryType_LifeNode_VEditLaunch,ILifeNode,ECageType_End> > {
};

struct CFactory<CLifeNode_VEditLaunch,EFactoryType_LifeNode_VEditLaunch,ECageType_End> : CHamsterObject<CLifeNode_VEditLaunch,hamster::EFactoryType,EFactoryType_LifeNode_VEditLaunch,ILifeNode,ECageType_End> {
};

__vtbl_ptr_type CLifeNode_VEditLaunch virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_VEditLaunch::~CLifeNode_VEditLaunch,
		/* .__delta2 = */ 16424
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
		/* .__pfn = */ &CLifeNode_VEditLaunch::OnInitialise,
		/* .__delta2 = */ 16504
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &BaseLifeNode::OnEnable,
		/* .__delta2 = */ 19952
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_VEditLaunch::OnEnable,
		/* .__delta2 = */ 16560
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_VEditLaunch::OnDisable,
		/* .__delta2 = */ 16632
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
		/* .__pfn = */ &CLifeNode_VEditLaunch::OnUpdate,
		/* .__delta2 = */ 16640
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<CLifeNode_VEditLaunch,EFactoryType_LifeNode_VEditLaunch,ECageType_End> factory_lifenode_veditlaunch;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

CLifeNode_VEditLaunch* CLifeNode_VEditLaunch::CLifeNode_VEditLaunch() {}

void CLifeNode_VEditLaunch::~CLifeNode_VEditLaunch(int __in_chrg) {}

void CLifeNode_VEditLaunch::OnInitialise(CAutoPtr<CLifePropertyStream,int> properties, CAutoPtr<CLifeEventData,int> pOwningLifeEvent) {}

void CLifeNode_VEditLaunch::OnEnable() {}

void CLifeNode_VEditLaunch::OnDisable() {}

int CLifeNode_VEditLaunch::OnUpdate() {}

creator_function_return_type hamster::CHamsterObjectCreator<CLifeNode_VEditLaunch, ILifeNode>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Unclassified_LifeNode_VEdit.cppoAaaaa() {}
