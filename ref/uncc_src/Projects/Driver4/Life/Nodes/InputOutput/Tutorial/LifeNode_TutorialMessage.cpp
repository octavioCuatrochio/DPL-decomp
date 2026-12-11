// STATUS: NOT STARTED

#include "LifeNode_TutorialMessage.h"

enum TUTORIALTEXTSTATE {
	eTUTTEXTSTATE_DISABLED = 0,
	eTUTTEXTSTATE_INQUE = 1,
	eTUTTEXTSTATE_SLOWSIM = 2,
	eTUTTEXTSTATE_PRESSX = 3,
	eTUTTEXTSTATE_LOOPDISPLAY = 4,
	eTUTTEXTSTATE_FADEOUT = 5,
	eTUTTEXTSTATE_SPEEDSIM = 6,
	eTUTTEXTSTATE_FINISHED = 7
};

struct CLifeNode_TutorialMessage : BaseLifeNode, ITimeFrame {
private:
	CLifeNode_TutorialMessage *m_ChainNext;
	CLifeNode_TutorialMessage *m_ChainLast;
	TUTORIALTEXTSTATE m_InternalState;
	WireCollection m_wireCollection;
	MAv4 m_backColour;
	FontSpecs m_fontSpecs;
	COneTimeSound m_cSound;
	Input m_input;
	LocalisedString m_message;
	MAreal m_timer;
	MAreal m_internalTimer;
	MAreal m_positionX;
	MAreal m_displayPositionX;
	MAreal m_positionY;
	MAreal m_displayPositionY;
	MAreal m_width;
	MAreal m_displayWidth;
	bool m_permenant;
	bool m_bActive;
	bool m_bContinue;
	COneTimeSound m_Sound;
	
public:
	CLifeNode_TutorialMessage& operator=();
	CLifeNode_TutorialMessage();
	CLifeNode_TutorialMessage();
	/* vtable[1] */ virtual CLifeNode_TutorialMessage(CLifeNode_TutorialMessage*, int, void);
	/* vtable[12] */ virtual void OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream);
	/* vtable[13] */ virtual void OnEnable(bool &enabled, eNodeFireWire &wireToFire);
	/* vtable[15] */ virtual void OnDisable();
	/* vtable[16] */ virtual int OnUpdate(bool &enabled, eNodeFireWire &wireToFire);
	/* vtable[2] */ virtual void Step();
	/* vtable[3] */ virtual void Render(CAutoPtr<IViewport_Draw,int> piViewport);
private:
	void CalculateTextBox();
};

struct SHamsterObject_InCage<CLifeNode_TutorialMessage,hamster::EFactoryType,EFactoryType_LifeNode_TutorialMessage,ILifeNode,ECageType_MissionNodes_Medium> {
	SHamsterObject_InCage<CLifeNode_TutorialMessage,hamster::EFactoryType,EFactoryType_LifeNode_TutorialMessage,ILifeNode,ECageType_MissionNodes_Medium>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_TutorialMessage,hamster::EFactoryType,EFactoryType_LifeNode_TutorialMessage,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_TutorialMessage,hamster::EFactoryType,EFactoryType_LifeNode_TutorialMessage,ILifeNode,ECageType_MissionNodes_Medium> > : SHamsterObject_InCage<CLifeNode_TutorialMessage,hamster::EFactoryType,EFactoryType_LifeNode_TutorialMessage,ILifeNode,ECageType_MissionNodes_Medium> {
};

struct CHamsterObject<CLifeNode_TutorialMessage,hamster::EFactoryType,EFactoryType_LifeNode_TutorialMessage,ILifeNode,ECageType_MissionNodes_Medium> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_TutorialMessage,hamster::EFactoryType,EFactoryType_LifeNode_TutorialMessage,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_TutorialMessage,hamster::EFactoryType,EFactoryType_LifeNode_TutorialMessage,ILifeNode,ECageType_MissionNodes_Medium> > {
};

struct CFactory<CLifeNode_TutorialMessage,EFactoryType_LifeNode_TutorialMessage,ECageType_MissionNodes_Medium> : CHamsterObject<CLifeNode_TutorialMessage,hamster::EFactoryType,EFactoryType_LifeNode_TutorialMessage,ILifeNode,ECageType_MissionNodes_Medium> {
};

float g_TutorialForcedAlpha = 1.f;
CLifeNode_TutorialMessage *g_TutTextChain = NULL;
float g_TutSimSpeed = 1.f;
float m_animCounter = 0.f;
float m_animCounter2 = 0.25f;
float m_animCounter3 = 0.f;
bool m_animInc = true;
bool m_animInc2 = true;

__vtbl_ptr_type CLifeNode_TutorialMessage::ITimeFrame virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_TutorialMessage::~CLifeNode_TutorialMessage,
		/* .__delta2 = */ -15128
	},
	/* [2] = */ {
		/* .__delta = */ -32,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_TutorialMessage::Step,
		/* .__delta2 = */ -14136
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ITimeFrame::TimeUpdate,
		/* .__delta2 = */ -12992
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeNode_TutorialMessage virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_TutorialMessage::~CLifeNode_TutorialMessage,
		/* .__delta2 = */ -15128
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
		/* .__pfn = */ &CLifeNode_TutorialMessage::Render,
		/* .__delta2 = */ -13288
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
		/* .__pfn = */ &CLifeNode_TutorialMessage::OnInitialise,
		/* .__delta2 = */ -14904
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_TutorialMessage::OnEnable,
		/* .__delta2 = */ -10400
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
		/* .__pfn = */ &CLifeNode_TutorialMessage::OnDisable,
		/* .__delta2 = */ -14296
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_TutorialMessage::OnUpdate,
		/* .__delta2 = */ -10160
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

__vtbl_ptr_type ITimeFrame virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ITimeFrame::~ITimeFrame,
		/* .__delta2 = */ -13088
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ITimeFrame::TimeUpdate,
		/* .__delta2 = */ -12992
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type IInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &__pure_virtual,
		/* .__delta2 = */ 32392
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<CLifeNode_TutorialMessage,EFactoryType_LifeNode_TutorialMessage,ECageType_MissionNodes_Medium> factorytype_lifenode_TutorialMessage;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

void CLifeNode_TutorialMessage::~CLifeNode_TutorialMessage(int __in_chrg) {
	CLifeNode_TutorialMessage *pToCopy;
	CLifeNode_TutorialMessage *from;
	CLifeNode_TutorialMessage *p;
	ILifeEntity *from;
}

void CLifeNode_TutorialMessage::OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream) {
	MAv4 textColour;
	MAreal alpha;
	MAv4 *this;
	MAv4 *this;
	uint128_t t1;
	uint128_t t2;
	MAreal x;
	MAreal y;
	MAreal z;
	MAreal z;
	MAreal y;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
}

void CLifeNode_TutorialMessage::OnDisable() {
	CLifeNode_TutorialMessage *pToCopy;
	CLifeNode_TutorialMessage *from;
	CLifeNode_TutorialMessage *p;
	ILifeEntity *from;
}

void CLifeNode_TutorialMessage::Step() {
	CLifeNode_TutorialMessage *pToCopy;
	CLifeNode_TutorialMessage *from;
	CLifeNode_TutorialMessage *p;
	ILifeEntity *from;
}

void CLifeNode_TutorialMessage::Render(CAutoPtr<IViewport_Draw,int> piViewport) {
	Sprite sprites[7];
	float dropDownAlpha;
	SSpriteInstance instance[2];
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t2;
	uint128_t t2;
}

void CLifeNode_TutorialMessage::CalculateTextBox() {
	MAv2 dimensions;
	MAreal left;
	MAreal right;
	MAreal top;
	MAreal btm;
}

CLifeNode_TutorialMessage* CLifeNode_TutorialMessage::CLifeNode_TutorialMessage() {
	link<ITimeFrame,ri::chain::impl::DefaultGroupId> *this;
	uint128_t t2;
	uint128_t t1;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void ITimeFrame::~ITimeFrame(int __in_chrg) {
	IInterface *this;
	int __in_chrg;
}

void ITimeFrame::TimeUpdate() {}

void life_node_tutorialText::ResetTutorialTextChain() {}

void CLifeNode_TutorialMessage::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	CLifeNode_TutorialMessage *tuttext;
}

int CLifeNode_TutorialMessage::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {}

void void ri::chain::unlink<ITimeFrame, ri::chain::impl::DefaultGroupId>(link<ITimeFrame,ri::chain::impl::DefaultGroupId> &what) {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_TutorialMessage, ILifeNode, 39>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_InputOutput_Tutorial_LifeNode_TutorialMessage.cppDJaaaa() {}
