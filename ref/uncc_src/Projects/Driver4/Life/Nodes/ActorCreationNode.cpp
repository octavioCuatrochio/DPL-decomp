// STATUS: NOT STARTED

#include "ActorCreationNode.h"

// warning: multiple differing types with the same name (enum constant not equal)
enum EState {
	EState_Invalid = 0,
	EState_Reusable = 1,
	EState_NotUsed = 2,
	EState_Used = 3
};

struct CActorCreationNode : BaseLifeNode {
private:
	WireCollection m_wires;
	CAutoPtr<ILifeActor,int> m_piActor;
	bool m_bActivate;
	EState m_eState;
	
public:
	CActorCreationNode& operator=();
	CActorCreationNode();
	CActorCreationNode();
	/* vtable[1] */ virtual CActorCreationNode(CActorCreationNode*, int, void);
	/* vtable[12] */ virtual void OnInitialise(CAutoPtr<CLifePropertyStream,int> piStream, CAutoPtr<CLifeEventData,int> pOwningLifeEvent);
	/* vtable[15] */ virtual void OnDisable();
	/* vtable[13] */ virtual void OnEnable(bool &enabled, eNodeFireWire &wireToFire);
	/* vtable[16] */ virtual int OnUpdate(bool &enabled, eNodeFireWire &wireToFire);
};

struct SHamsterObject_InCage<CActorCreationNode,hamster::EFactoryType,EFactoryType_ActorCreationLifeNode,ILifeNode,ECageType_MissionNodes_Small> {
	SHamsterObject_InCage<CActorCreationNode,hamster::EFactoryType,EFactoryType_ActorCreationLifeNode,ILifeNode,ECageType_MissionNodes_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CActorCreationNode,hamster::EFactoryType,EFactoryType_ActorCreationLifeNode,ILifeNode>,hamster::SHamsterObject_InCage<CActorCreationNode,hamster::EFactoryType,EFactoryType_ActorCreationLifeNode,ILifeNode,ECageType_MissionNodes_Small> > : SHamsterObject_InCage<CActorCreationNode,hamster::EFactoryType,EFactoryType_ActorCreationLifeNode,ILifeNode,ECageType_MissionNodes_Small> {
};

struct CHamsterObject<CActorCreationNode,hamster::EFactoryType,EFactoryType_ActorCreationLifeNode,ILifeNode,ECageType_MissionNodes_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CActorCreationNode,hamster::EFactoryType,EFactoryType_ActorCreationLifeNode,ILifeNode>,hamster::SHamsterObject_InCage<CActorCreationNode,hamster::EFactoryType,EFactoryType_ActorCreationLifeNode,ILifeNode,ECageType_MissionNodes_Small> > {
};

struct CFactory<CActorCreationNode,EFactoryType_ActorCreationLifeNode,ECageType_MissionNodes_Small> : CHamsterObject<CActorCreationNode,hamster::EFactoryType,EFactoryType_ActorCreationLifeNode,ILifeNode,ECageType_MissionNodes_Small> {
};

__vtbl_ptr_type CActorCreationNode virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CActorCreationNode::~CActorCreationNode,
		/* .__delta2 = */ 19664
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
		/* .__pfn = */ &CActorCreationNode::OnInitialise,
		/* .__delta2 = */ 32000
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CActorCreationNode::OnEnable,
		/* .__delta2 = */ 32208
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
		/* .__pfn = */ &CActorCreationNode::OnDisable,
		/* .__delta2 = */ 32424
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CActorCreationNode::OnUpdate,
		/* .__delta2 = */ 32432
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

CFactory<CActorCreationNode,EFactoryType_ActorCreationLifeNode,ECageType_MissionNodes_Small> factory_actorCreationLifeNode;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CActorCreationNode::~CActorCreationNode(int __in_chrg) {}

void CActorCreationNode::OnInitialise(CAutoPtr<CLifePropertyStream,int> piStream, CAutoPtr<CLifeEventData,int> pOwningLifeEvent) {
	int nActivate;
	int nFlags;
	CAutoPtr<ILifeActor,int> piActor;
}

void CActorCreationNode::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {}

void CActorCreationNode::OnDisable() {}

int CActorCreationNode::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {}

creator_function_return_type hamster::CCagedObjectCreator<CActorCreationNode, ILifeNode, 38>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_ActorCreationNode.cppqFaaaa() {}
