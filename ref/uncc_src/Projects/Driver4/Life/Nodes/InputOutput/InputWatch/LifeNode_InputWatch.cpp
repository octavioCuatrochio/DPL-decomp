// STATUS: NOT STARTED

#include "LifeNode_InputWatch.h"

struct CLifeNode_InputWatch : BaseLifeNode {
private:
	Input m_actionInput;
	CLifeNodeStateChangeHelper m_stateChangeHelper;
	int m_button;
	int m_inputType;
	bool m_bSingleShot;
	bool m_bIncludeInitialSuccess;
	bool m_bIncludeInitialFailure;
	
public:
	CLifeNode_InputWatch& operator=();
	CLifeNode_InputWatch();
	CLifeNode_InputWatch();
	/* vtable[1] */ virtual CLifeNode_InputWatch(CLifeNode_InputWatch*, int, void);
	/* vtable[12] */ virtual void OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream);
	/* vtable[13] */ virtual void OnEnable(bool &enabled, eNodeFireWire &wireToFire);
	/* vtable[15] */ virtual void OnDisable();
	/* vtable[16] */ virtual int OnUpdate(bool &enabled, eNodeFireWire &wireToFire);
private:
	bool StatusCheck();
};

struct SHamsterObject_InCage<CLifeNode_InputWatch,hamster::EFactoryType,EFactoryType_LifeNode_InputWatch,ILifeNode,ECageType_MissionNodes_Small> {
	SHamsterObject_InCage<CLifeNode_InputWatch,hamster::EFactoryType,EFactoryType_LifeNode_InputWatch,ILifeNode,ECageType_MissionNodes_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_InputWatch,hamster::EFactoryType,EFactoryType_LifeNode_InputWatch,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_InputWatch,hamster::EFactoryType,EFactoryType_LifeNode_InputWatch,ILifeNode,ECageType_MissionNodes_Small> > : SHamsterObject_InCage<CLifeNode_InputWatch,hamster::EFactoryType,EFactoryType_LifeNode_InputWatch,ILifeNode,ECageType_MissionNodes_Small> {
};

struct CHamsterObject<CLifeNode_InputWatch,hamster::EFactoryType,EFactoryType_LifeNode_InputWatch,ILifeNode,ECageType_MissionNodes_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_InputWatch,hamster::EFactoryType,EFactoryType_LifeNode_InputWatch,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_InputWatch,hamster::EFactoryType,EFactoryType_LifeNode_InputWatch,ILifeNode,ECageType_MissionNodes_Small> > {
};

struct CFactory<CLifeNode_InputWatch,EFactoryType_LifeNode_InputWatch,ECageType_MissionNodes_Small> : CHamsterObject<CLifeNode_InputWatch,hamster::EFactoryType,EFactoryType_LifeNode_InputWatch,ILifeNode,ECageType_MissionNodes_Small> {
};

__vtbl_ptr_type CLifeNode_InputWatch virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_InputWatch::~CLifeNode_InputWatch,
		/* .__delta2 = */ 26184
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
		/* .__pfn = */ &CLifeNode_InputWatch::OnInitialise,
		/* .__delta2 = */ -15936
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_InputWatch::OnEnable,
		/* .__delta2 = */ -15432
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
		/* .__pfn = */ &CLifeNode_InputWatch::OnDisable,
		/* .__delta2 = */ -15280
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_InputWatch::OnUpdate,
		/* .__delta2 = */ -15272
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

CFactory<CLifeNode_InputWatch,EFactoryType_LifeNode_InputWatch,ECageType_MissionNodes_Small> factorytype_lifenode_InputWatch;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CLifeNode_InputWatch::OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream) {
	int flags;
	EInputAction button;
	EInputAction action;
}

bool CLifeNode_InputWatch::StatusCheck() {
	bool status;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CLifeNode_InputWatch::~CLifeNode_InputWatch(int __in_chrg) {}

void CLifeNode_InputWatch::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	bool status;
	bool on;
}

void CLifeNode_InputWatch::OnDisable() {}

int CLifeNode_InputWatch::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_InputWatch, ILifeNode, 38>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_InputOutput_InputWatch_LifeNode_InputWatch.cppTyaaaa() {}
