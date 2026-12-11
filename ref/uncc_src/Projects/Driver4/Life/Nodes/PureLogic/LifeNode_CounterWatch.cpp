// STATUS: NOT STARTED

#include "LifeNode_CounterWatch.h"

struct CLifeNode_CounterWatch : BaseLifeNode {
private:
	ScriptedCounter m_scriptedCounter;
	WireCollection m_wireCollection;
	int m_condition;
	int m_threshold;
	bool m_bSingleShot;
	bool m_bReusable;
	bool m_bIncludeInitialSuccess;
	bool m_bIncludeInitialFailure;
	bool m_bState;
	
public:
	CLifeNode_CounterWatch& operator=();
	CLifeNode_CounterWatch();
	CLifeNode_CounterWatch();
	/* vtable[1] */ virtual CLifeNode_CounterWatch(CLifeNode_CounterWatch*, int, void);
	/* vtable[12] */ virtual void OnInitialise(CAutoPtr<CLifePropertyStream,int> pStream, CAutoPtr<CLifeEventData,int> pOwner);
	/* vtable[13] */ virtual void OnEnable(bool &enabled, eNodeFireWire &wireToFire);
	/* vtable[15] */ virtual void OnDisable();
	/* vtable[16] */ virtual int OnUpdate(bool &enabled, eNodeFireWire &wireToFire);
private:
	bool CheckCondition(int value);
};

struct SHamsterObject_InCage<CLifeNode_CounterWatch,hamster::EFactoryType,EFactoryType_LifeNode_CounterWatch,ILifeNode,ECageType_MissionNodes_Small> {
	SHamsterObject_InCage<CLifeNode_CounterWatch,hamster::EFactoryType,EFactoryType_LifeNode_CounterWatch,ILifeNode,ECageType_MissionNodes_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_CounterWatch,hamster::EFactoryType,EFactoryType_LifeNode_CounterWatch,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_CounterWatch,hamster::EFactoryType,EFactoryType_LifeNode_CounterWatch,ILifeNode,ECageType_MissionNodes_Small> > : SHamsterObject_InCage<CLifeNode_CounterWatch,hamster::EFactoryType,EFactoryType_LifeNode_CounterWatch,ILifeNode,ECageType_MissionNodes_Small> {
};

struct CHamsterObject<CLifeNode_CounterWatch,hamster::EFactoryType,EFactoryType_LifeNode_CounterWatch,ILifeNode,ECageType_MissionNodes_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_CounterWatch,hamster::EFactoryType,EFactoryType_LifeNode_CounterWatch,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_CounterWatch,hamster::EFactoryType,EFactoryType_LifeNode_CounterWatch,ILifeNode,ECageType_MissionNodes_Small> > {
};

struct CFactory<CLifeNode_CounterWatch,EFactoryType_LifeNode_CounterWatch,ECageType_MissionNodes_Small> : CHamsterObject<CLifeNode_CounterWatch,hamster::EFactoryType,EFactoryType_LifeNode_CounterWatch,ILifeNode,ECageType_MissionNodes_Small> {
};

__vtbl_ptr_type CLifeNode_CounterWatch virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_CounterWatch::~CLifeNode_CounterWatch,
		/* .__delta2 = */ 22208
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
		/* .__pfn = */ &CLifeNode_CounterWatch::OnInitialise,
		/* .__delta2 = */ 9864
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_CounterWatch::OnEnable,
		/* .__delta2 = */ 10048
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
		/* .__pfn = */ &CLifeNode_CounterWatch::OnDisable,
		/* .__delta2 = */ 10216
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_CounterWatch::OnUpdate,
		/* .__delta2 = */ 10224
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

CFactory<CLifeNode_CounterWatch,EFactoryType_LifeNode_CounterWatch,ECageType_MissionNodes_Small> factorytype_lidenode_CounterWatch;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CLifeNode_CounterWatch::~CLifeNode_CounterWatch(int __in_chrg) {}

void CLifeNode_CounterWatch::OnInitialise(CAutoPtr<CLifePropertyStream,int> pStream, CAutoPtr<CLifeEventData,int> pOwner) {
	int flags;
}

void CLifeNode_CounterWatch::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {}

void CLifeNode_CounterWatch::OnDisable() {}

int CLifeNode_CounterWatch::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
	bool condition;
}

bool CLifeNode_CounterWatch::CheckCondition(int value) {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_CounterWatch, ILifeNode, 38>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_PureLogic_LifeNode_CounterWatch.cpp7Faaaa() {}
