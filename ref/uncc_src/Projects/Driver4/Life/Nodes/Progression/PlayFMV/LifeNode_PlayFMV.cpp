// STATUS: NOT STARTED

#include "LifeNode_PlayFMV.h"

struct CLifeNode_PlayFMV : BaseLifeNode {
private:
	WireCollection m_wireCollection;
	char *m_fmvFilename;
	
public:
	CLifeNode_PlayFMV& operator=();
	CLifeNode_PlayFMV();
	CLifeNode_PlayFMV();
	/* vtable[1] */ virtual CLifeNode_PlayFMV(CLifeNode_PlayFMV*, int, void);
	/* vtable[12] */ virtual void OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream);
	/* vtable[14] */ virtual void OnEnable();
	/* vtable[15] */ virtual void OnDisable();
	/* vtable[17] */ virtual int OnUpdate();
};

struct SHamsterObject_InCage<CLifeNode_PlayFMV,hamster::EFactoryType,EFactoryType_LifeNode_PlayFMV,ILifeNode,ECageType_MissionNodes_Small> {
	SHamsterObject_InCage<CLifeNode_PlayFMV,hamster::EFactoryType,EFactoryType_LifeNode_PlayFMV,ILifeNode,ECageType_MissionNodes_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_PlayFMV,hamster::EFactoryType,EFactoryType_LifeNode_PlayFMV,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_PlayFMV,hamster::EFactoryType,EFactoryType_LifeNode_PlayFMV,ILifeNode,ECageType_MissionNodes_Small> > : SHamsterObject_InCage<CLifeNode_PlayFMV,hamster::EFactoryType,EFactoryType_LifeNode_PlayFMV,ILifeNode,ECageType_MissionNodes_Small> {
};

struct CHamsterObject<CLifeNode_PlayFMV,hamster::EFactoryType,EFactoryType_LifeNode_PlayFMV,ILifeNode,ECageType_MissionNodes_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_PlayFMV,hamster::EFactoryType,EFactoryType_LifeNode_PlayFMV,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_PlayFMV,hamster::EFactoryType,EFactoryType_LifeNode_PlayFMV,ILifeNode,ECageType_MissionNodes_Small> > {
};

struct CFactory<CLifeNode_PlayFMV,EFactoryType_LifeNode_PlayFMV,ECageType_MissionNodes_Small> : CHamsterObject<CLifeNode_PlayFMV,hamster::EFactoryType,EFactoryType_LifeNode_PlayFMV,ILifeNode,ECageType_MissionNodes_Small> {
};

__vtbl_ptr_type CLifeNode_PlayFMV virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_PlayFMV::~CLifeNode_PlayFMV,
		/* .__delta2 = */ 29336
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
		/* .__pfn = */ &CLifeNode_PlayFMV::OnInitialise,
		/* .__delta2 = */ 16336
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
		/* .__pfn = */ &CLifeNode_PlayFMV::OnEnable,
		/* .__delta2 = */ 16424
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_PlayFMV::OnDisable,
		/* .__delta2 = */ 16520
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
		/* .__pfn = */ &CLifeNode_PlayFMV::OnUpdate,
		/* .__delta2 = */ 16528
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<CLifeNode_PlayFMV,EFactoryType_LifeNode_PlayFMV,ECageType_MissionNodes_Small> factorytype_lifenode_PlayFMV;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CLifeNode_PlayFMV::~CLifeNode_PlayFMV(int __in_chrg) {}

void CLifeNode_PlayFMV::OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream) {}

void CLifeNode_PlayFMV::OnEnable() {
	char c[256];
}

void CLifeNode_PlayFMV::OnDisable() {}

int CLifeNode_PlayFMV::OnUpdate() {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_PlayFMV, ILifeNode, 38>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Progression_PlayFMV_LifeNode_PlayFMV.cppPAaaaa() {}
