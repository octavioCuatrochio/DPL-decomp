// STATUS: NOT STARTED

#include "SetTimeNode.h"

// warning: multiple differing types with the same name (size not equal)
struct Class : BaseLifeNode {
private:
	WireCollection m_wires;
	int m_hours;
	int m_mins;
	int m_seconds;
	
public:
	Class& operator=();
	Class();
	Class();
	/* vtable[1] */ virtual Class(Class*, int, void);
	/* vtable[12] */ virtual void OnInitialise();
	/* vtable[13] */ virtual void OnEnable();
	/* vtable[15] */ virtual void OnDisable();
	/* vtable[17] */ virtual int OnUpdate();
};

struct SHamsterObject_InCage<Life::Node::Environment::SetTimeNode::Class,hamster::EFactoryType,EFactoryType_SetTimeLifeNode,ILifeNode,ECageType_MissionNodes_Small> {
	SHamsterObject_InCage<Life::Node::Environment::SetTimeNode::Class,hamster::EFactoryType,EFactoryType_SetTimeLifeNode,ILifeNode,ECageType_MissionNodes_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<Life::Node::Environment::SetTimeNode::Class,hamster::EFactoryType,EFactoryType_SetTimeLifeNode,ILifeNode>,hamster::SHamsterObject_InCage<Life::Node::Environment::SetTimeNode::Class,hamster::EFactoryType,EFactoryType_SetTimeLifeNode,ILifeNode,ECageType_MissionNodes_Small> > : SHamsterObject_InCage<Life::Node::Environment::SetTimeNode::Class,hamster::EFactoryType,EFactoryType_SetTimeLifeNode,ILifeNode,ECageType_MissionNodes_Small> {
};

struct CHamsterObject<Life::Node::Environment::SetTimeNode::Class,hamster::EFactoryType,EFactoryType_SetTimeLifeNode,ILifeNode,ECageType_MissionNodes_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<Life::Node::Environment::SetTimeNode::Class,hamster::EFactoryType,EFactoryType_SetTimeLifeNode,ILifeNode>,hamster::SHamsterObject_InCage<Life::Node::Environment::SetTimeNode::Class,hamster::EFactoryType,EFactoryType_SetTimeLifeNode,ILifeNode,ECageType_MissionNodes_Small> > {
};

struct CFactory<Life::Node::Environment::SetTimeNode::Class,EFactoryType_SetTimeLifeNode,ECageType_MissionNodes_Small> : CHamsterObject<Life::Node::Environment::SetTimeNode::Class,hamster::EFactoryType,EFactoryType_SetTimeLifeNode,ILifeNode,ECageType_MissionNodes_Small> {
};

__vtbl_ptr_type Life::Node::Environment::SetTimeNode::Class virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Environment::SetTimeNode::Class::~Class,
		/* .__delta2 = */ -25992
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
		/* .__pfn = */ &Life::Node::Environment::SetTimeNode::Class::OnInitialise,
		/* .__delta2 = */ -25912
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Environment::SetTimeNode::Class::OnEnable,
		/* .__delta2 = */ -25784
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
		/* .__pfn = */ &Life::Node::Environment::SetTimeNode::Class::OnDisable,
		/* .__delta2 = */ -25696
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
		/* .__pfn = */ &Life::Node::Environment::SetTimeNode::Class::OnUpdate,
		/* .__delta2 = */ -25656
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<Life::Node::Environment::SetTimeNode::Class,EFactoryType_SetTimeLifeNode,ECageType_MissionNodes_Small> Life::Node::Environment::SetTimeNode::factory;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

Class* Life::Node::Environment::SetTimeNode::Class::Class() {}

void Life::Node::Environment::SetTimeNode::Class::~Class(int __in_chrg) {}

void Life::Node::Environment::SetTimeNode::Class::OnInitialise(CAutoPtr<CLifePropertyStream,int> lifePropertyStreamPtr, CAutoPtr<CLifeEventData,int> pOwningLifeEvent) {}

void Life::Node::Environment::SetTimeNode::Class::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {}

void Life::Node::Environment::SetTimeNode::Class::OnDisable() {}

int Life::Node::Environment::SetTimeNode::Class::OnUpdate() {}

creator_function_return_type hamster::CCagedObjectCreator<Life::Node::Environment::SetTimeNode::Class, ILifeNode, 38>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Environment_SetTime_SetTimeNode.cppEOaaaa() {}
