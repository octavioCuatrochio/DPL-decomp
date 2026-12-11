// STATUS: NOT STARTED

#include "LifeNode_Random.h"

struct CLifeNode_Random : BaseLifeNode {
private:
	WireCollection m_wireCollection;
	uint32 m_numOutputs;
	int m_deadOutputs;
	bool m_bLatch;
	bool m_bLatchedOn;
	uint m_wireIndex;
	
public:
	CLifeNode_Random& operator=();
	CLifeNode_Random();
	CLifeNode_Random();
	/* vtable[1] */ virtual CLifeNode_Random(CLifeNode_Random*, int, void);
	/* vtable[12] */ virtual void OnInitialise(CAutoPtr<CLifePropertyStream,int> pStream, CAutoPtr<CLifeEventData,int> pOwner);
	/* vtable[14] */ virtual void OnEnable();
	/* vtable[15] */ virtual void OnDisable();
private:
	int GetRandomNumber();
};

struct SHamsterObject_InCage<CLifeNode_Random,hamster::EFactoryType,EFactoryType_LifeNode_Random,ILifeNode,ECageType_MissionNodes_Small> {
	SHamsterObject_InCage<CLifeNode_Random,hamster::EFactoryType,EFactoryType_LifeNode_Random,ILifeNode,ECageType_MissionNodes_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_Random,hamster::EFactoryType,EFactoryType_LifeNode_Random,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_Random,hamster::EFactoryType,EFactoryType_LifeNode_Random,ILifeNode,ECageType_MissionNodes_Small> > : SHamsterObject_InCage<CLifeNode_Random,hamster::EFactoryType,EFactoryType_LifeNode_Random,ILifeNode,ECageType_MissionNodes_Small> {
};

struct CHamsterObject<CLifeNode_Random,hamster::EFactoryType,EFactoryType_LifeNode_Random,ILifeNode,ECageType_MissionNodes_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_Random,hamster::EFactoryType,EFactoryType_LifeNode_Random,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_Random,hamster::EFactoryType,EFactoryType_LifeNode_Random,ILifeNode,ECageType_MissionNodes_Small> > {
};

struct CFactory<CLifeNode_Random,EFactoryType_LifeNode_Random,ECageType_MissionNodes_Small> : CHamsterObject<CLifeNode_Random,hamster::EFactoryType,EFactoryType_LifeNode_Random,ILifeNode,ECageType_MissionNodes_Small> {
};

__vtbl_ptr_type CLifeNode_Random virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_Random::~CLifeNode_Random,
		/* .__delta2 = */ 22656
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
		/* .__pfn = */ &CLifeNode_Random::OnInitialise,
		/* .__delta2 = */ 11008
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
		/* .__pfn = */ &CLifeNode_Random::OnEnable,
		/* .__delta2 = */ 11160
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_Random::OnDisable,
		/* .__delta2 = */ 11296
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

CFactory<CLifeNode_Random,EFactoryType_LifeNode_Random,ECageType_MissionNodes_Small> factorytype_lidenode_Random;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CLifeNode_Random::~CLifeNode_Random(int __in_chrg) {}

void CLifeNode_Random::OnInitialise(CAutoPtr<CLifePropertyStream,int> pStream, CAutoPtr<CLifeEventData,int> pOwner) {
	int flags;
}

void CLifeNode_Random::OnEnable() {}

void CLifeNode_Random::OnDisable() {}

int CLifeNode_Random::GetRandomNumber() {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_Random, ILifeNode, 38>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_PureLogic_LifeNode_Random.cppFNaaaa() {}
