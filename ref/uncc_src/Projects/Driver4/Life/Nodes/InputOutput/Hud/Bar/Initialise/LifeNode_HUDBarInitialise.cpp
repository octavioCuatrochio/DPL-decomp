// STATUS: NOT STARTED

#include "LifeNode_HUDBarInitialise.h"

struct CLifeNode_HUDBarInitialise : BaseLifeNode {
private:
	int m_iInitialValue;
	LocalisedString m_text;
	UTF16 *m_pUTFText;
	CAutoPtr<ILifeActor,int> m_pLinkedActor;
	EOverlayGroup m_eGroupIndex;
	EOverlayID m_eTextIndex;
	EOverlayID m_eFillerIndex;
	bool m_bHasBeenEnabled;
	
public:
	CLifeNode_HUDBarInitialise& operator=();
	CLifeNode_HUDBarInitialise();
	CLifeNode_HUDBarInitialise();
	/* vtable[1] */ virtual CLifeNode_HUDBarInitialise(CLifeNode_HUDBarInitialise*, int, void);
	/* vtable[12] */ virtual void OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream, CAutoPtr<CLifeEventData,int> pOwningLifeEvent);
	/* vtable[13] */ virtual void OnEnable(bool &enabled, eNodeFireWire &wireToFire);
	/* vtable[15] */ virtual void OnDisable();
};

struct SHamsterObject_InCage<CLifeNode_HUDBarInitialise,hamster::EFactoryType,EFactoryType_LifeNode_HUDBarInitialise,ILifeNode,ECageType_MissionNodes_Medium> {
	SHamsterObject_InCage<CLifeNode_HUDBarInitialise,hamster::EFactoryType,EFactoryType_LifeNode_HUDBarInitialise,ILifeNode,ECageType_MissionNodes_Medium>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_HUDBarInitialise,hamster::EFactoryType,EFactoryType_LifeNode_HUDBarInitialise,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_HUDBarInitialise,hamster::EFactoryType,EFactoryType_LifeNode_HUDBarInitialise,ILifeNode,ECageType_MissionNodes_Medium> > : SHamsterObject_InCage<CLifeNode_HUDBarInitialise,hamster::EFactoryType,EFactoryType_LifeNode_HUDBarInitialise,ILifeNode,ECageType_MissionNodes_Medium> {
};

struct CHamsterObject<CLifeNode_HUDBarInitialise,hamster::EFactoryType,EFactoryType_LifeNode_HUDBarInitialise,ILifeNode,ECageType_MissionNodes_Medium> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_HUDBarInitialise,hamster::EFactoryType,EFactoryType_LifeNode_HUDBarInitialise,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_HUDBarInitialise,hamster::EFactoryType,EFactoryType_LifeNode_HUDBarInitialise,ILifeNode,ECageType_MissionNodes_Medium> > {
};

struct CFactory<CLifeNode_HUDBarInitialise,EFactoryType_LifeNode_HUDBarInitialise,ECageType_MissionNodes_Medium> : CHamsterObject<CLifeNode_HUDBarInitialise,hamster::EFactoryType,EFactoryType_LifeNode_HUDBarInitialise,ILifeNode,ECageType_MissionNodes_Medium> {
};

__vtbl_ptr_type CLifeNode_HUDBarInitialise virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_HUDBarInitialise::~CLifeNode_HUDBarInitialise,
		/* .__delta2 = */ -8064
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
		/* .__pfn = */ &CLifeNode_HUDBarInitialise::OnInitialise,
		/* .__delta2 = */ -9048
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_HUDBarInitialise::OnEnable,
		/* .__delta2 = */ -8648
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
		/* .__pfn = */ &CLifeNode_HUDBarInitialise::OnDisable,
		/* .__delta2 = */ -7896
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

CFactory<CLifeNode_HUDBarInitialise,EFactoryType_LifeNode_HUDBarInitialise,ECageType_MissionNodes_Medium> factorytype_lifenode_HUDBarInitialise;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CLifeNode_HUDBarInitialise::OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream, CAutoPtr<CLifeEventData,int> pOwningLifeEvent) {
	int iIndex;
	float fInitialValue;
	EType eEra;
	CAutoPtr<ILifeActor,int> *this;
}

void CLifeNode_HUDBarInitialise::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	RI_HTEXT hText;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CLifeNode_HUDBarInitialise::~CLifeNode_HUDBarInitialise(int __in_chrg) {}

void CLifeNode_HUDBarInitialise::OnDisable() {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_HUDBarInitialise, ILifeNode, 39>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_InputOutput_Hud_Bar_Initialise_LifeNode_HUDBarInitialise.cppsHaaaa() {}
