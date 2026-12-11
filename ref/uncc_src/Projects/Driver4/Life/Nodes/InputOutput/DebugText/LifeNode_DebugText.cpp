// STATUS: NOT STARTED

#include "LifeNode_DebugText.h"

struct CLifeNode_DebugText : BaseLifeNode {
private:
	char *m_text;
	WireCollection m_wireCollection;
	
public:
	CLifeNode_DebugText& operator=();
	CLifeNode_DebugText();
	CLifeNode_DebugText();
	/* vtable[1] */ virtual CLifeNode_DebugText(CLifeNode_DebugText*, int, void);
	/* vtable[12] */ virtual void OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream, CAutoPtr<CLifeEventData,int> pOwningLifeEvent);
	/* vtable[13] */ virtual void OnEnable(bool &enabled, eNodeFireWire &wireToFire);
	/* vtable[15] */ virtual void OnDisable();
};

struct SHamsterObject_InCage<CLifeNode_DebugText,hamster::EFactoryType,EFactoryType_LifeNode_DebugText,ILifeNode,ECageType_MissionNodes_Small> {
	SHamsterObject_InCage<CLifeNode_DebugText,hamster::EFactoryType,EFactoryType_LifeNode_DebugText,ILifeNode,ECageType_MissionNodes_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_DebugText,hamster::EFactoryType,EFactoryType_LifeNode_DebugText,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_DebugText,hamster::EFactoryType,EFactoryType_LifeNode_DebugText,ILifeNode,ECageType_MissionNodes_Small> > : SHamsterObject_InCage<CLifeNode_DebugText,hamster::EFactoryType,EFactoryType_LifeNode_DebugText,ILifeNode,ECageType_MissionNodes_Small> {
};

struct CHamsterObject<CLifeNode_DebugText,hamster::EFactoryType,EFactoryType_LifeNode_DebugText,ILifeNode,ECageType_MissionNodes_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_DebugText,hamster::EFactoryType,EFactoryType_LifeNode_DebugText,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_DebugText,hamster::EFactoryType,EFactoryType_LifeNode_DebugText,ILifeNode,ECageType_MissionNodes_Small> > {
};

struct CFactory<CLifeNode_DebugText,EFactoryType_LifeNode_DebugText,ECageType_MissionNodes_Small> : CHamsterObject<CLifeNode_DebugText,hamster::EFactoryType,EFactoryType_LifeNode_DebugText,ILifeNode,ECageType_MissionNodes_Small> {
};

__vtbl_ptr_type CLifeNode_DebugText virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_DebugText::~CLifeNode_DebugText,
		/* .__delta2 = */ 25888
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
		/* .__pfn = */ &CLifeNode_DebugText::OnInitialise,
		/* .__delta2 = */ -18936
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_DebugText::OnEnable,
		/* .__delta2 = */ -18928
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
		/* .__pfn = */ &CLifeNode_DebugText::OnDisable,
		/* .__delta2 = */ -18920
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

CFactory<CLifeNode_DebugText,EFactoryType_LifeNode_DebugText,ECageType_MissionNodes_Small> factorytype_lifenode_DebugText;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CLifeNode_DebugText::~CLifeNode_DebugText(int __in_chrg) {}

void CLifeNode_DebugText::OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream, CAutoPtr<CLifeEventData,int> pOwningLifeEvent) {}

void CLifeNode_DebugText::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {}

void CLifeNode_DebugText::OnDisable() {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_DebugText, ILifeNode, 38>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_InputOutput_DebugText_LifeNode_DebugText.cppIwaaaa() {}
