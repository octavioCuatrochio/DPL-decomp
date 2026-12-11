// STATUS: NOT STARTED

#include "LifeNode_Converter.h"

struct CLifeNode_Converter : BaseLifeNode {
private:
	WireCollection m_wires;
	
public:
	CLifeNode_Converter& operator=();
	CLifeNode_Converter();
	CLifeNode_Converter();
	/* vtable[1] */ virtual CLifeNode_Converter(CLifeNode_Converter*, int, void);
	/* vtable[12] */ virtual void OnInitialise(CAutoPtr<CLifePropertyStream,int> pStream, CAutoPtr<CLifeEventData,int> pO);
	/* vtable[14] */ virtual void OnEnable();
	/* vtable[15] */ virtual void OnDisable();
};

struct SHamsterObject_InCage<CLifeNode_Converter,hamster::EFactoryType,EFactoryType_LifeNode_Converter,ILifeNode,ECageType_MissionNodes_Small> {
	SHamsterObject_InCage<CLifeNode_Converter,hamster::EFactoryType,EFactoryType_LifeNode_Converter,ILifeNode,ECageType_MissionNodes_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_Converter,hamster::EFactoryType,EFactoryType_LifeNode_Converter,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_Converter,hamster::EFactoryType,EFactoryType_LifeNode_Converter,ILifeNode,ECageType_MissionNodes_Small> > : SHamsterObject_InCage<CLifeNode_Converter,hamster::EFactoryType,EFactoryType_LifeNode_Converter,ILifeNode,ECageType_MissionNodes_Small> {
};

struct CHamsterObject<CLifeNode_Converter,hamster::EFactoryType,EFactoryType_LifeNode_Converter,ILifeNode,ECageType_MissionNodes_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_Converter,hamster::EFactoryType,EFactoryType_LifeNode_Converter,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_Converter,hamster::EFactoryType,EFactoryType_LifeNode_Converter,ILifeNode,ECageType_MissionNodes_Small> > {
};

struct CFactory<CLifeNode_Converter,EFactoryType_LifeNode_Converter,ECageType_MissionNodes_Small> : CHamsterObject<CLifeNode_Converter,hamster::EFactoryType,EFactoryType_LifeNode_Converter,ILifeNode,ECageType_MissionNodes_Small> {
};

__vtbl_ptr_type CLifeNode_Converter virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_Converter::~CLifeNode_Converter,
		/* .__delta2 = */ 21904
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
		/* .__pfn = */ &CLifeNode_Converter::OnInitialise,
		/* .__delta2 = */ 9160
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
		/* .__pfn = */ &CLifeNode_Converter::OnEnable,
		/* .__delta2 = */ 9200
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_Converter::OnDisable,
		/* .__delta2 = */ 9232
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

CFactory<CLifeNode_Converter,EFactoryType_LifeNode_Converter,ECageType_MissionNodes_Small> factory_lifenode_converter;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CLifeNode_Converter::~CLifeNode_Converter(int __in_chrg) {}

void CLifeNode_Converter::OnInitialise(CAutoPtr<CLifePropertyStream,int> pStream, CAutoPtr<CLifeEventData,int> pO) {}

void CLifeNode_Converter::OnEnable() {}

void CLifeNode_Converter::OnDisable() {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_Converter, ILifeNode, 38>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_PureLogic_LifeNode_Converter.cpp5Eaaaa() {}
