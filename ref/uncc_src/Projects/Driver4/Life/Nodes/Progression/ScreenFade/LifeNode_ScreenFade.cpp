// STATUS: NOT STARTED

#include "LifeNode_ScreenFade.h"

struct CAutoPtr<fade_node_wipe,int> {
	fade_node_wipe *m_pPointer;
	
	CAutoPtr<fade_node_wipe,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<fade_node_wipe,int>& operator=();
	fade_node_wipe* operator->();
	fade_node_wipe* operator fade_node_wipe *();
	bool operator<();
};

struct CLifeNode_ScreenFade : BaseLifeNode {
private:
	MAv4 m_colour;
	MAv4 m_targetColour;
	CAutoPtr<fade_node_wipe,int> m_pWipe;
	int m_direction;
	MAreal m_duration;
	MAreal m_wantedDuration;
	bool m_bFadeToBlack;
	bool m_usingSpecificColor;
	bool m_bFadeAudio;
	
public:
	CLifeNode_ScreenFade& operator=();
	CLifeNode_ScreenFade();
	CLifeNode_ScreenFade();
	/* vtable[1] */ virtual CLifeNode_ScreenFade(CLifeNode_ScreenFade*, int, void);
	/* vtable[12] */ virtual void OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream);
	/* vtable[13] */ virtual void OnEnable(bool &enabled, eNodeFireWire &wireToFire);
	/* vtable[15] */ virtual void OnDisable();
	/* vtable[16] */ virtual int OnUpdate(bool &enabled, eNodeFireWire &wireToFire);
};

struct SHamsterObject_InCage<CLifeNode_ScreenFade,hamster::EFactoryType,EFactoryType_LifeNode_ScreenFade,ILifeNode,ECageType_MissionNodes_Small> {
	SHamsterObject_InCage<CLifeNode_ScreenFade,hamster::EFactoryType,EFactoryType_LifeNode_ScreenFade,ILifeNode,ECageType_MissionNodes_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_ScreenFade,hamster::EFactoryType,EFactoryType_LifeNode_ScreenFade,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_ScreenFade,hamster::EFactoryType,EFactoryType_LifeNode_ScreenFade,ILifeNode,ECageType_MissionNodes_Small> > : SHamsterObject_InCage<CLifeNode_ScreenFade,hamster::EFactoryType,EFactoryType_LifeNode_ScreenFade,ILifeNode,ECageType_MissionNodes_Small> {
};

struct CHamsterObject<CLifeNode_ScreenFade,hamster::EFactoryType,EFactoryType_LifeNode_ScreenFade,ILifeNode,ECageType_MissionNodes_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_ScreenFade,hamster::EFactoryType,EFactoryType_LifeNode_ScreenFade,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_ScreenFade,hamster::EFactoryType,EFactoryType_LifeNode_ScreenFade,ILifeNode,ECageType_MissionNodes_Small> > {
};

struct CFactory<CLifeNode_ScreenFade,EFactoryType_LifeNode_ScreenFade,ECageType_MissionNodes_Small> : CHamsterObject<CLifeNode_ScreenFade,hamster::EFactoryType,EFactoryType_LifeNode_ScreenFade,ILifeNode,ECageType_MissionNodes_Small> {
};

struct fade_node_wipe : IWipe {
private:
	MAv4 m_colour;
	MAv4 m_targetColour;
	float m_fDuration;
	bool m_bFadeToBlack;
	bool m_bDying;
	bool m_bFadeAudio;
	
public:
	fade_node_wipe& operator=();
	fade_node_wipe(MAv4ref colour, MAv4ref targetColour, float fFadeToDuration, bool fadeToBlack, bool fadeAudio);
	/* vtable[1] */ virtual fade_node_wipe(fade_node_wipe*, int, void);
	fade_node_wipe();
	/* vtable[2] */ virtual bool Step();
	/* vtable[3] */ virtual void Draw(WipeDrawHelper &helper);
	void Deactivate(float fFadeFromDuration);
};

int g_ScriptScreenFadeCount = 0;

__vtbl_ptr_type fade_node_wipe virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &fade_node_wipe::~fade_node_wipe,
		/* .__delta2 = */ 29832
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &fade_node_wipe::Step,
		/* .__delta2 = */ 16640
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &fade_node_wipe::Draw,
		/* .__delta2 = */ 17680
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeNode_ScreenFade virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_ScreenFade::~CLifeNode_ScreenFade,
		/* .__delta2 = */ 29800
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
		/* .__pfn = */ &CLifeNode_ScreenFade::OnInitialise,
		/* .__delta2 = */ 17024
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_ScreenFade::OnEnable,
		/* .__delta2 = */ 17376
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
		/* .__pfn = */ &CLifeNode_ScreenFade::OnDisable,
		/* .__delta2 = */ 17744
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_ScreenFade::OnUpdate,
		/* .__delta2 = */ 17808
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

CFactory<CLifeNode_ScreenFade,EFactoryType_LifeNode_ScreenFade,ECageType_MissionNodes_Small> factorytype_lifenode_ScreenFade;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;

bool fade_node_wipe::Step() {
	bool bStillActive;
	bool allComplete;
	int i;
	MAint i;
	MAint i;
	MAint i;
	MAint i;
	int i;
	MAint i;
	MAint i;
	MAint i;
	MAint i;
	MAint i;
}

void CLifeNode_ScreenFade::OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream) {
	int direction;
	int flags;
}

void CLifeNode_ScreenFade::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	float fFadeToDuration;
}

fade_node_wipe* hamster::CManualPtrImpl::ptr<fade_node_wipe>::type CWipeManager::AddWipe<fade_node_wipe>(fade_node_wipe &val, EAddWipe eAddType, bool bSpeedDependent) {
	void *new_node;
	Allocator<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	wipe_pair pair;
	void *place;
	fade_node_wipe &_ctor_arg;
	IWipe &_ctor_arg;
	IInterface &_ctor_arg;
	fixed_list<CWipeManager::wipe_pair,4,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node<CWipeManager::wipe_pair,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<CWipeManager::wipe_pair,4,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptr;
	fixed_node<CWipeManager::wipe_pair,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<CWipeManager::wipe_pair,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_list<CWipeManager::wipe_pair,4,ri::fuz_container_failure_policy> *this;
	fixed_list<CWipeManager::wipe_pair,4,ri::fuz_container_failure_policy> *this;
	fixed_list<CWipeManager::wipe_pair,4,ri::fuz_container_failure_policy> *this;
	fixed_list<CWipeManager::wipe_pair,4,ri::fuz_container_failure_policy> *this;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

void CLifeNode_ScreenFade::~CLifeNode_ScreenFade(int __in_chrg) {}

void fade_node_wipe::~fade_node_wipe(int __in_chrg) {
	IWipe *this;
	IInterface *this;
}

fade_node_wipe* fade_node_wipe::fade_node_wipe(MAv4ref colour, MAv4ref targetColour, float fFadeToDuration, bool fadeToBlack, bool fadeAudio) {
	IWipe *this;
	IInterface *this;
}

void fade_node_wipe::Draw(WipeDrawHelper &helper) {}

void fade_node_wipe::Deactivate(float fFadeFromDuration) {}

void CLifeNode_ScreenFade::OnDisable() {}

int CLifeNode_ScreenFade::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {}

fade_node_wipe* hamster::CManualPtrImpl::ptr<fade_node_wipe>::type CWipeManager::AddSpeedDependentWipe<fade_node_wipe>(fade_node_wipe &val, EAddWipe eAddType) {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_ScreenFade, ILifeNode, 38>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_Progression_ScreenFade_LifeNode_ScreenFade.cppJFaaaa() {}
