// STATUS: NOT STARTED

#include "LifeNode_Timer.h"

struct CLifeNode_Timer : BaseLifeNode {
private:
	bool m_bValid;
	WireCollection m_wires;
	bool m_bSingleShot;
	float m_fDuration;
	float m_fReferenceTime;
	
public:
	CLifeNode_Timer& operator=();
	CLifeNode_Timer();
	CLifeNode_Timer();
	/* vtable[1] */ virtual CLifeNode_Timer(CLifeNode_Timer*, int, void);
	/* vtable[12] */ virtual void OnInitialise(CAutoPtr<CLifePropertyStream,int> properties, CAutoPtr<CLifeEventData,int> pOwningLifeEvent);
	/* vtable[14] */ virtual void OnEnable();
	/* vtable[15] */ virtual void OnDisable();
	/* vtable[17] */ virtual int OnUpdate();
};

struct SHamsterObject_InCage<CLifeNode_Timer,hamster::EFactoryType,EFactoryType_LifeNode_Timer,ILifeNode,ECageType_MissionNodes_Small> {
	SHamsterObject_InCage<CLifeNode_Timer,hamster::EFactoryType,EFactoryType_LifeNode_Timer,ILifeNode,ECageType_MissionNodes_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_Timer,hamster::EFactoryType,EFactoryType_LifeNode_Timer,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_Timer,hamster::EFactoryType,EFactoryType_LifeNode_Timer,ILifeNode,ECageType_MissionNodes_Small> > : SHamsterObject_InCage<CLifeNode_Timer,hamster::EFactoryType,EFactoryType_LifeNode_Timer,ILifeNode,ECageType_MissionNodes_Small> {
};

struct CHamsterObject<CLifeNode_Timer,hamster::EFactoryType,EFactoryType_LifeNode_Timer,ILifeNode,ECageType_MissionNodes_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_Timer,hamster::EFactoryType,EFactoryType_LifeNode_Timer,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_Timer,hamster::EFactoryType,EFactoryType_LifeNode_Timer,ILifeNode,ECageType_MissionNodes_Small> > {
};

struct CFactory<CLifeNode_Timer,EFactoryType_LifeNode_Timer,ECageType_MissionNodes_Small> : CHamsterObject<CLifeNode_Timer,hamster::EFactoryType,EFactoryType_LifeNode_Timer,ILifeNode,ECageType_MissionNodes_Small> {
};

__vtbl_ptr_type CLifeNode_Timer virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_Timer::~CLifeNode_Timer,
		/* .__delta2 = */ 22944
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
		/* .__pfn = */ &CLifeNode_Timer::OnInitialise,
		/* .__delta2 = */ 11808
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
		/* .__pfn = */ &CLifeNode_Timer::OnEnable,
		/* .__delta2 = */ 11952
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_Timer::OnDisable,
		/* .__delta2 = */ 12064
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
		/* .__pfn = */ &CLifeNode_Timer::OnUpdate,
		/* .__delta2 = */ 12072
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<CLifeNode_Timer,EFactoryType_LifeNode_Timer,ECageType_MissionNodes_Small> factory_timerNode;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CLifeNode_Timer::~CLifeNode_Timer(int __in_chrg) {}

void CLifeNode_Timer::OnInitialise(CAutoPtr<CLifePropertyStream,int> properties, CAutoPtr<CLifeEventData,int> pOwningLifeEvent) {
	float fInterval;
	int nFlags;
}

void CLifeNode_Timer::OnEnable() {}

void CLifeNode_Timer::OnDisable() {}

int CLifeNode_Timer::OnUpdate() {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_Timer, ILifeNode, 38>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_PureLogic_LifeNode_Timer.cpp3Gaaaa() {}
