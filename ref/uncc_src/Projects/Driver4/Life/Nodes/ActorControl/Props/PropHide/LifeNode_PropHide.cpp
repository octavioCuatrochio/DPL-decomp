// STATUS: NOT STARTED

#include "LifeNode_PropHide.h"

struct CLifeNode_PropHide : BaseLifeNode {
private:
	CAutoPtr<ILifeActor_Prop,int> m_pPropActor;
	bool m_hide;
	
public:
	CLifeNode_PropHide& operator=();
	CLifeNode_PropHide();
	CLifeNode_PropHide();
	/* vtable[1] */ virtual CLifeNode_PropHide(CLifeNode_PropHide*, int, void);
	/* vtable[12] */ virtual void OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream);
	/* vtable[13] */ virtual void OnEnable(bool &enabled, eNodeFireWire &wireToFire);
	/* vtable[15] */ virtual void OnDisable();
	/* vtable[16] */ virtual int OnUpdate(bool &enabled, eNodeFireWire &wireToFire);
};

struct SHamsterObject_InCage<CLifeNode_PropHide,hamster::EFactoryType,EFactoryType_LifeNode_PropHide,ILifeNode,ECageType_MissionNodes_Small> {
	SHamsterObject_InCage<CLifeNode_PropHide,hamster::EFactoryType,EFactoryType_LifeNode_PropHide,ILifeNode,ECageType_MissionNodes_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_PropHide,hamster::EFactoryType,EFactoryType_LifeNode_PropHide,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_PropHide,hamster::EFactoryType,EFactoryType_LifeNode_PropHide,ILifeNode,ECageType_MissionNodes_Small> > : SHamsterObject_InCage<CLifeNode_PropHide,hamster::EFactoryType,EFactoryType_LifeNode_PropHide,ILifeNode,ECageType_MissionNodes_Small> {
};

struct CHamsterObject<CLifeNode_PropHide,hamster::EFactoryType,EFactoryType_LifeNode_PropHide,ILifeNode,ECageType_MissionNodes_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_PropHide,hamster::EFactoryType,EFactoryType_LifeNode_PropHide,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_PropHide,hamster::EFactoryType,EFactoryType_LifeNode_PropHide,ILifeNode,ECageType_MissionNodes_Small> > {
};

struct CFactory<CLifeNode_PropHide,EFactoryType_LifeNode_PropHide,ECageType_MissionNodes_Small> : CHamsterObject<CLifeNode_PropHide,hamster::EFactoryType,EFactoryType_LifeNode_PropHide,ILifeNode,ECageType_MissionNodes_Small> {
};

__vtbl_ptr_type CLifeNode_PropHide virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_PropHide::~CLifeNode_PropHide,
		/* .__delta2 = */ 30024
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
		/* .__pfn = */ &CLifeNode_PropHide::OnInitialise,
		/* .__delta2 = */ 30120
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_PropHide::OnEnable,
		/* .__delta2 = */ 30232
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
		/* .__pfn = */ &CLifeNode_PropHide::OnDisable,
		/* .__delta2 = */ 30352
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_PropHide::OnUpdate,
		/* .__delta2 = */ 30360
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

CFactory<CLifeNode_PropHide,EFactoryType_LifeNode_PropHide,ECageType_MissionNodes_Small> factorytype_lifenode_PropHide;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CLifeNode_PropHide::~CLifeNode_PropHide(int __in_chrg) {}

void CLifeNode_PropHide::OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream) {
	CAutoPtr<ILifeActor,int> pActor;
	int activity;
	ILifeActor *p;
	ILifeActor *p;
}

void CLifeNode_PropHide::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {}

void CLifeNode_PropHide::OnDisable() {}

int CLifeNode_PropHide::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_PropHide, ILifeNode, 38>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_ActorControl_Props_PropHide_LifeNode_PropHide.cppmKaaaa() {}
