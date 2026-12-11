// STATUS: NOT STARTED

#include "TimeWatchNode.h"

// warning: multiple differing types with the same name (size not equal)
struct Class : BaseLifeNode {
private:
	WireCollection m_wires;
	int m_startHours;
	int m_startMins;
	int m_endHours;
	int m_endMins;
	int m_condition;
	bool m_singleShot;
	bool m_includeInitialSuccess;
	bool m_includeInitialFail;
	CLifeNodeStateChangeHelper m_stateChanger;
	bool m_value;
	
public:
	Class& operator=();
	Class();
private:
	bool StatusCheck();
public:
	Class();
	/* vtable[1] */ virtual Class(Class*, int, void);
	/* vtable[12] */ virtual void OnInitialise();
	/* vtable[13] */ virtual void OnEnable();
	/* vtable[15] */ virtual void OnDisable();
	/* vtable[17] */ virtual int OnUpdate();
	bool value();
};

struct SHamsterObject_InCage<Life::Node::Envrionment::TimeWatchNode::Class,hamster::EFactoryType,EFactoryType_TimeWatchNode,ILifeNode,ECageType_MissionNodes_Small> {
	SHamsterObject_InCage<Life::Node::Envrionment::TimeWatchNode::Class,hamster::EFactoryType,EFactoryType_TimeWatchNode,ILifeNode,ECageType_MissionNodes_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<Life::Node::Envrionment::TimeWatchNode::Class,hamster::EFactoryType,EFactoryType_TimeWatchNode,ILifeNode>,hamster::SHamsterObject_InCage<Life::Node::Envrionment::TimeWatchNode::Class,hamster::EFactoryType,EFactoryType_TimeWatchNode,ILifeNode,ECageType_MissionNodes_Small> > : SHamsterObject_InCage<Life::Node::Envrionment::TimeWatchNode::Class,hamster::EFactoryType,EFactoryType_TimeWatchNode,ILifeNode,ECageType_MissionNodes_Small> {
};

struct CHamsterObject<Life::Node::Envrionment::TimeWatchNode::Class,hamster::EFactoryType,EFactoryType_TimeWatchNode,ILifeNode,ECageType_MissionNodes_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<Life::Node::Envrionment::TimeWatchNode::Class,hamster::EFactoryType,EFactoryType_TimeWatchNode,ILifeNode>,hamster::SHamsterObject_InCage<Life::Node::Envrionment::TimeWatchNode::Class,hamster::EFactoryType,EFactoryType_TimeWatchNode,ILifeNode,ECageType_MissionNodes_Small> > {
};

struct CFactory<Life::Node::Envrionment::TimeWatchNode::Class,EFactoryType_TimeWatchNode,ECageType_MissionNodes_Small> : CHamsterObject<Life::Node::Envrionment::TimeWatchNode::Class,hamster::EFactoryType,EFactoryType_TimeWatchNode,ILifeNode,ECageType_MissionNodes_Small> {
};

__vtbl_ptr_type Life::Node::Envrionment::TimeWatchNode::Class virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Envrionment::TimeWatchNode::Class::~Class,
		/* .__delta2 = */ -26488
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
		/* .__pfn = */ &Life::Node::Envrionment::TimeWatchNode::Class::OnInitialise,
		/* .__delta2 = */ -27168
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Envrionment::TimeWatchNode::Class::OnEnable,
		/* .__delta2 = */ -26408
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
		/* .__pfn = */ &Life::Node::Envrionment::TimeWatchNode::Class::OnDisable,
		/* .__delta2 = */ -26256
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
		/* .__pfn = */ &Life::Node::Envrionment::TimeWatchNode::Class::OnUpdate,
		/* .__delta2 = */ -26216
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<Life::Node::Envrionment::TimeWatchNode::Class,EFactoryType_TimeWatchNode,ECageType_MissionNodes_Small> Life::Node::Envrionment::TimeWatchNode::factory;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void Life::Node::Envrionment::TimeWatchNode::Class::OnInitialise(CAutoPtr<CLifePropertyStream,int> lifePropertyStreamPtr, CAutoPtr<CLifeEventData,int> pOwningLifeEvent) {
	int condition;
	int flags;
}

bool Life::Node::Envrionment::TimeWatchNode::Class::StatusCheck() {
	SLifeTime &Time;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

bool Life::Node::Envrionment::TimeWatchNode::Class::value() {}

Class* Life::Node::Envrionment::TimeWatchNode::Class::Class() {}

void Life::Node::Envrionment::TimeWatchNode::Class::~Class(int __in_chrg) {}

void Life::Node::Envrionment::TimeWatchNode::Class::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	bool initialStatus;
	bool on;
}

void Life::Node::Envrionment::TimeWatchNode::Class::OnDisable() {}

int Life::Node::Envrionment::TimeWatchNode::Class::OnUpdate() {}

creator_function_return_type hamster::CCagedObjectCreator<Life::Node::Envrionment::TimeWatchNode::Class, ILifeNode, 38>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Environment_TimeWatch_TimeWatchNode.cppuAaaaa() {}
