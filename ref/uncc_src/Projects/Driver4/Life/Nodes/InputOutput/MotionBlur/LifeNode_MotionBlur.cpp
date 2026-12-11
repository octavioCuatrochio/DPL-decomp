// STATUS: NOT STARTED

#include "LifeNode_MotionBlur.h"

struct CLifeNode_MotionBlur : BaseLifeNode {
private:
	float m_motionBlur;
	float m_FOV_Adjust;
	bool m_singleShot;
	bool m_includeInitialSuccess;
	bool m_includeInitialFail;
	bool m_used;
	
public:
	CLifeNode_MotionBlur& operator=();
	CLifeNode_MotionBlur();
	CLifeNode_MotionBlur();
	/* vtable[1] */ virtual CLifeNode_MotionBlur(CLifeNode_MotionBlur*, int, void);
	/* vtable[12] */ virtual void OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream);
	/* vtable[13] */ virtual void OnEnable(bool &enabled, eNodeFireWire &wireToFire);
	/* vtable[15] */ virtual void OnDisable();
	/* vtable[16] */ virtual int OnUpdate(bool &enabled, eNodeFireWire &wireToFire);
};

struct SHamsterObject_InCage<CLifeNode_MotionBlur,hamster::EFactoryType,EFactoryType_LifeNode_MotionBlur,ILifeNode,ECageType_MissionNodes_Small> {
	SHamsterObject_InCage<CLifeNode_MotionBlur,hamster::EFactoryType,EFactoryType_LifeNode_MotionBlur,ILifeNode,ECageType_MissionNodes_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_MotionBlur,hamster::EFactoryType,EFactoryType_LifeNode_MotionBlur,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_MotionBlur,hamster::EFactoryType,EFactoryType_LifeNode_MotionBlur,ILifeNode,ECageType_MissionNodes_Small> > : SHamsterObject_InCage<CLifeNode_MotionBlur,hamster::EFactoryType,EFactoryType_LifeNode_MotionBlur,ILifeNode,ECageType_MissionNodes_Small> {
};

struct CHamsterObject<CLifeNode_MotionBlur,hamster::EFactoryType,EFactoryType_LifeNode_MotionBlur,ILifeNode,ECageType_MissionNodes_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_MotionBlur,hamster::EFactoryType,EFactoryType_LifeNode_MotionBlur,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_MotionBlur,hamster::EFactoryType,EFactoryType_LifeNode_MotionBlur,ILifeNode,ECageType_MissionNodes_Small> > {
};

struct CFactory<CLifeNode_MotionBlur,EFactoryType_LifeNode_MotionBlur,ECageType_MissionNodes_Small> : CHamsterObject<CLifeNode_MotionBlur,hamster::EFactoryType,EFactoryType_LifeNode_MotionBlur,ILifeNode,ECageType_MissionNodes_Small> {
};

__vtbl_ptr_type CLifeNode_MotionBlur virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_MotionBlur::~CLifeNode_MotionBlur,
		/* .__delta2 = */ 1664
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
		/* .__pfn = */ &CLifeNode_MotionBlur::OnInitialise,
		/* .__delta2 = */ 1736
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_MotionBlur::OnEnable,
		/* .__delta2 = */ 2024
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
		/* .__pfn = */ &CLifeNode_MotionBlur::OnDisable,
		/* .__delta2 = */ 2128
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_MotionBlur::OnUpdate,
		/* .__delta2 = */ 2136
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

CFactory<CLifeNode_MotionBlur,EFactoryType_LifeNode_MotionBlur,ECageType_MissionNodes_Small> factorytype_lifenode_MotionBlur;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CLifeNode_MotionBlur::~CLifeNode_MotionBlur(int __in_chrg) {}

void CLifeNode_MotionBlur::OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream) {
	int flags;
}

void CLifeNode_MotionBlur::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	float fovAdjust;
	float blur;
}

void CLifeNode_MotionBlur::OnDisable() {}

int CLifeNode_MotionBlur::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_MotionBlur, ILifeNode, 38>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_InputOutput_MotionBlur_LifeNode_MotionBlur.cppqnaaaa() {}
