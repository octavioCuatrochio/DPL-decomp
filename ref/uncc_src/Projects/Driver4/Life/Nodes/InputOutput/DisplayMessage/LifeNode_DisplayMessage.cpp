// STATUS: NOT STARTED

#include "LifeNode_DisplayMessage.h"

struct CLifeNode_DisplayMessage : BaseLifeNode {
private:
	WireCollection m_wireCollection;
	LocalisedString m_message;
	char *m_tempText;
	MAreal m_timer;
	MAreal m_currentTimer;
	bool m_bStayOnScreen;
	bool m_bHasBeenDisplayed;
	
public:
	CLifeNode_DisplayMessage& operator=();
	CLifeNode_DisplayMessage();
	CLifeNode_DisplayMessage();
	/* vtable[1] */ virtual CLifeNode_DisplayMessage(CLifeNode_DisplayMessage*, int, void);
	/* vtable[12] */ virtual void OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream);
	/* vtable[14] */ virtual void OnEnable();
	/* vtable[15] */ virtual void OnDisable();
	/* vtable[17] */ virtual int OnUpdate();
};

struct SHamsterObject_InCage<CLifeNode_DisplayMessage,hamster::EFactoryType,EFactoryType_LifeNode_DisplayMessage,ILifeNode,ECageType_MissionNodes_Small> {
	SHamsterObject_InCage<CLifeNode_DisplayMessage,hamster::EFactoryType,EFactoryType_LifeNode_DisplayMessage,ILifeNode,ECageType_MissionNodes_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_DisplayMessage,hamster::EFactoryType,EFactoryType_LifeNode_DisplayMessage,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_DisplayMessage,hamster::EFactoryType,EFactoryType_LifeNode_DisplayMessage,ILifeNode,ECageType_MissionNodes_Small> > : SHamsterObject_InCage<CLifeNode_DisplayMessage,hamster::EFactoryType,EFactoryType_LifeNode_DisplayMessage,ILifeNode,ECageType_MissionNodes_Small> {
};

struct CHamsterObject<CLifeNode_DisplayMessage,hamster::EFactoryType,EFactoryType_LifeNode_DisplayMessage,ILifeNode,ECageType_MissionNodes_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_DisplayMessage,hamster::EFactoryType,EFactoryType_LifeNode_DisplayMessage,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_DisplayMessage,hamster::EFactoryType,EFactoryType_LifeNode_DisplayMessage,ILifeNode,ECageType_MissionNodes_Small> > {
};

struct CFactory<CLifeNode_DisplayMessage,EFactoryType_LifeNode_DisplayMessage,ECageType_MissionNodes_Small> : CHamsterObject<CLifeNode_DisplayMessage,hamster::EFactoryType,EFactoryType_LifeNode_DisplayMessage,ILifeNode,ECageType_MissionNodes_Small> {
};

__vtbl_ptr_type CLifeNode_DisplayMessage virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_DisplayMessage::~CLifeNode_DisplayMessage,
		/* .__delta2 = */ -18608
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
		/* .__pfn = */ &CLifeNode_DisplayMessage::OnInitialise,
		/* .__delta2 = */ -18464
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
		/* .__pfn = */ &CLifeNode_DisplayMessage::OnEnable,
		/* .__delta2 = */ -18248
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_DisplayMessage::OnDisable,
		/* .__delta2 = */ -18152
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
		/* .__pfn = */ &CLifeNode_DisplayMessage::OnUpdate,
		/* .__delta2 = */ -18880
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<CLifeNode_DisplayMessage,EFactoryType_LifeNode_DisplayMessage,ECageType_MissionNodes_Small> factorytype_lifenode_DisplayMessage;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

int CLifeNode_DisplayMessage::OnUpdate() {
	int timeTillNextUpdate;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CLifeNode_DisplayMessage::~CLifeNode_DisplayMessage(int __in_chrg) {}

void CLifeNode_DisplayMessage::OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream) {}

void CLifeNode_DisplayMessage::OnEnable() {}

void CLifeNode_DisplayMessage::OnDisable() {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_DisplayMessage, ILifeNode, 38>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_InputOutput_DisplayMessage_LifeNode_DisplayMessage.cpplSaaaa() {}
