// STATUS: NOT STARTED

#include "LifeNode_CountdownIntro.h"

struct CLifeNode_CountdownIntro : BaseLifeNode {
private:
	COneTimeSound m_cSoundChannel;
	CAutoPtr<ILifePlayer,int> m_piPlayer;
	EType m_eEra;
	int m_iUpdateCount;
	
public:
	CLifeNode_CountdownIntro& operator=();
	CLifeNode_CountdownIntro();
	CLifeNode_CountdownIntro();
	/* vtable[1] */ virtual CLifeNode_CountdownIntro(CLifeNode_CountdownIntro*, int, void);
	/* vtable[12] */ virtual void OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream, CAutoPtr<CLifeEventData,int> pOwningLifeEvent);
	/* vtable[13] */ virtual void OnEnable(bool &enabled, eNodeFireWire &wireToFire);
	/* vtable[15] */ virtual void OnDisable();
	/* vtable[16] */ virtual int OnUpdate(bool &enabled, eNodeFireWire &wireToFire);
	/* vtable[3] */ virtual void Render(CAutoPtr<IViewport_Draw,int> viewport);
};

struct SHamsterObject_InCage<CLifeNode_CountdownIntro,hamster::EFactoryType,EFactoryType_LifeNode_CountdownIntro,ILifeNode,ECageType_MissionNodes_Medium> {
	SHamsterObject_InCage<CLifeNode_CountdownIntro,hamster::EFactoryType,EFactoryType_LifeNode_CountdownIntro,ILifeNode,ECageType_MissionNodes_Medium>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_CountdownIntro,hamster::EFactoryType,EFactoryType_LifeNode_CountdownIntro,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_CountdownIntro,hamster::EFactoryType,EFactoryType_LifeNode_CountdownIntro,ILifeNode,ECageType_MissionNodes_Medium> > : SHamsterObject_InCage<CLifeNode_CountdownIntro,hamster::EFactoryType,EFactoryType_LifeNode_CountdownIntro,ILifeNode,ECageType_MissionNodes_Medium> {
};

struct CHamsterObject<CLifeNode_CountdownIntro,hamster::EFactoryType,EFactoryType_LifeNode_CountdownIntro,ILifeNode,ECageType_MissionNodes_Medium> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_CountdownIntro,hamster::EFactoryType,EFactoryType_LifeNode_CountdownIntro,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_CountdownIntro,hamster::EFactoryType,EFactoryType_LifeNode_CountdownIntro,ILifeNode,ECageType_MissionNodes_Medium> > {
};

struct CFactory<CLifeNode_CountdownIntro,EFactoryType_LifeNode_CountdownIntro,ECageType_MissionNodes_Medium> : CHamsterObject<CLifeNode_CountdownIntro,hamster::EFactoryType,EFactoryType_LifeNode_CountdownIntro,ILifeNode,ECageType_MissionNodes_Medium> {
};

__vtbl_ptr_type CLifeNode_CountdownIntro virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_CountdownIntro::~CLifeNode_CountdownIntro,
		/* .__delta2 = */ 3696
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
		/* .__pfn = */ &CLifeNode_CountdownIntro::Render,
		/* .__delta2 = */ 4856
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
		/* .__pfn = */ &CLifeNode_CountdownIntro::OnInitialise,
		/* .__delta2 = */ 4632
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_CountdownIntro::OnEnable,
		/* .__delta2 = */ 4728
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
		/* .__pfn = */ &CLifeNode_CountdownIntro::OnDisable,
		/* .__delta2 = */ 3864
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_CountdownIntro::OnUpdate,
		/* .__delta2 = */ 4016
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

CFactory<CLifeNode_CountdownIntro,EFactoryType_LifeNode_CountdownIntro,ECageType_MissionNodes_Medium> factorytype_lifenode_CountdownIntro;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

void CLifeNode_CountdownIntro::~CLifeNode_CountdownIntro(int __in_chrg) {
	CLifeNode_CountdownIntro *pToCopy;
	CLifeNode_CountdownIntro *from;
	CLifeNode_CountdownIntro *p;
	ILifeEntity *from;
}

void CLifeNode_CountdownIntro::OnDisable() {
	CLifeNode_CountdownIntro *pToCopy;
	CLifeNode_CountdownIntro *from;
	CLifeNode_CountdownIntro *p;
	ILifeEntity *from;
	CLifeNode_CountdownIntro *pToCopy;
	CLifeNode_CountdownIntro *from;
	CLifeNode_CountdownIntro *p;
	ILifeEntity *from;
}

int CLifeNode_CountdownIntro::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
	CLifeNode_CountdownIntro *pToCopy;
	CLifeNode_CountdownIntro *from;
	CLifeNode_CountdownIntro *p;
	ILifeEntity *from;
	CLifeNode_CountdownIntro *pToCopy;
	CLifeNode_CountdownIntro *from;
	CLifeNode_CountdownIntro *p;
	ILifeEntity *from;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CLifeNode_CountdownIntro::OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream, CAutoPtr<CLifeEventData,int> pOwningLifeEvent) {}

void CLifeNode_CountdownIntro::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	CLifeNode_CountdownIntro *pToCopy;
	CLifeNode_CountdownIntro *from;
	CLifeNode_CountdownIntro *p;
	ILifeEntity *from;
}

void CLifeNode_CountdownIntro::Render(CAutoPtr<IViewport_Draw,int> viewport) {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_CountdownIntro, ILifeNode, 39>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_InputOutput_Countdown_LifeNode_CountdownIntro.cppFJaaaa() {}
