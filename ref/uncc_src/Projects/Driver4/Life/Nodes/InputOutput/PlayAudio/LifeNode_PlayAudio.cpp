// STATUS: NOT STARTED

#include "LifeNode_PlayAudio.h"

struct CLifeNode_PlayAudio : BaseLifeNode {
private:
	MAv4 m_v4Position;
	MAv4 m_v4Velocity;
	COneTimeSpooledSound m_cChannel;
	CAutoPtr<ILifeActor,int> m_pActor;
	SAudioClipProperty m_audioClip;
	float m_fTimeout;
	float m_fVolume;
	float m_fActivationTime;
	int m_flags;
	bool m_b3DSound;
	
public:
	CLifeNode_PlayAudio& operator=();
	CLifeNode_PlayAudio();
	CLifeNode_PlayAudio();
	/* vtable[1] */ virtual CLifeNode_PlayAudio(CLifeNode_PlayAudio*, int, void);
	/* vtable[12] */ virtual void OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream, CAutoPtr<CLifeEventData,int> pOwningLifeEvent);
	/* vtable[13] */ virtual void OnEnable(bool &enabled, eNodeFireWire &wireToFire);
	/* vtable[15] */ virtual void OnDisable();
	/* vtable[16] */ virtual int OnUpdate(bool &enabled, eNodeFireWire &wireToFire);
private:
	void PlaySound();
	void StopSound();
	/* vtable[3] */ virtual void Render(CAutoPtr<IViewport_Draw,int> piViewport);
};

struct SHamsterObject_InCage<CLifeNode_PlayAudio,hamster::EFactoryType,EFactoryType_LifeNode_PlayAudio,ILifeNode,ECageType_MissionNodes_Medium> {
	SHamsterObject_InCage<CLifeNode_PlayAudio,hamster::EFactoryType,EFactoryType_LifeNode_PlayAudio,ILifeNode,ECageType_MissionNodes_Medium>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_PlayAudio,hamster::EFactoryType,EFactoryType_LifeNode_PlayAudio,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_PlayAudio,hamster::EFactoryType,EFactoryType_LifeNode_PlayAudio,ILifeNode,ECageType_MissionNodes_Medium> > : SHamsterObject_InCage<CLifeNode_PlayAudio,hamster::EFactoryType,EFactoryType_LifeNode_PlayAudio,ILifeNode,ECageType_MissionNodes_Medium> {
};

struct CHamsterObject<CLifeNode_PlayAudio,hamster::EFactoryType,EFactoryType_LifeNode_PlayAudio,ILifeNode,ECageType_MissionNodes_Medium> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeNode_PlayAudio,hamster::EFactoryType,EFactoryType_LifeNode_PlayAudio,ILifeNode>,hamster::SHamsterObject_InCage<CLifeNode_PlayAudio,hamster::EFactoryType,EFactoryType_LifeNode_PlayAudio,ILifeNode,ECageType_MissionNodes_Medium> > {
};

struct CFactory<CLifeNode_PlayAudio,EFactoryType_LifeNode_PlayAudio,ECageType_MissionNodes_Medium> : CHamsterObject<CLifeNode_PlayAudio,hamster::EFactoryType,EFactoryType_LifeNode_PlayAudio,ILifeNode,ECageType_MissionNodes_Medium> {
};

typed_node<SLifeEventDebugging> _Q32rit9singleton1Z19SLifeEventDebugging54create_node__Q22rit9singleton1Z19SLifeEventDebugging.0$t = {
	/* .node = */ {
		/* .del = */ NULL,
		/* .next = */ NULL
	},
	/* .type = */ {
		/* .x = */ {
			/* [0] = */ {
				/* .a = */ 0
			},
			/* [1] = */ {
				/* .a = */ 0
			},
			/* [2] = */ {
				/* .a = */ 0
			},
			/* [3] = */ {
				/* .a = */ 0
			},
			/* [4] = */ {
				/* .a = */ 0
			},
			/* [5] = */ {
				/* .a = */ 0
			},
			/* [6] = */ {
				/* .a = */ 0
			},
			/* [7] = */ {
				/* .a = */ 0
			},
			/* [8] = */ {
				/* .a = */ 0
			},
			/* [9] = */ {
				/* .a = */ 0
			},
			/* [10] = */ {
				/* .a = */ 0
			},
			/* [11] = */ {
				/* .a = */ 0
			},
			/* [12] = */ {
				/* .a = */ 0
			},
			/* [13] = */ {
				/* .a = */ 0
			},
			/* [14] = */ {
				/* .a = */ 0
			},
			/* [15] = */ {
				/* .a = */ 0
			},
			/* [16] = */ {
				/* .a = */ 0
			},
			/* [17] = */ {
				/* .a = */ 0
			},
			/* [18] = */ {
				/* .a = */ 0
			},
			/* [19] = */ {
				/* .a = */ 0
			},
			/* [20] = */ {
				/* .a = */ 0
			},
			/* [21] = */ {
				/* .a = */ 0
			},
			/* [22] = */ {
				/* .a = */ 0
			},
			/* [23] = */ {
				/* .a = */ 0
			},
			/* [24] = */ {
				/* .a = */ 0
			},
			/* [25] = */ {
				/* .a = */ 0
			},
			/* [26] = */ {
				/* .a = */ 0
			},
			/* [27] = */ {
				/* .a = */ 0
			},
			/* [28] = */ {
				/* .a = */ 0
			},
			/* [29] = */ {
				/* .a = */ 0
			},
			/* [30] = */ {
				/* .a = */ 0
			},
			/* [31] = */ {
				/* .a = */ 0
			},
			/* [32] = */ {
				/* .a = */ 0
			},
			/* [33] = */ {
				/* .a = */ 0
			},
			/* [34] = */ {
				/* .a = */ 0
			},
			/* [35] = */ {
				/* .a = */ 0
			},
			/* [36] = */ {
				/* .a = */ 0
			},
			/* [37] = */ {
				/* .a = */ 0
			},
			/* [38] = */ {
				/* .a = */ 0
			},
			/* [39] = */ {
				/* .a = */ 0
			},
			/* [40] = */ {
				/* .a = */ 0
			},
			/* [41] = */ {
				/* .a = */ 0
			},
			/* [42] = */ {
				/* .a = */ 0
			},
			/* [43] = */ {
				/* .a = */ 0
			},
			/* [44] = */ {
				/* .a = */ 0
			},
			/* [45] = */ {
				/* .a = */ 0
			},
			/* [46] = */ {
				/* .a = */ 0
			},
			/* [47] = */ {
				/* .a = */ 0
			},
			/* [48] = */ {
				/* .a = */ 0
			},
			/* [49] = */ {
				/* .a = */ 0
			},
			/* [50] = */ {
				/* .a = */ 0
			},
			/* [51] = */ {
				/* .a = */ 0
			},
			/* [52] = */ {
				/* .a = */ 0
			},
			/* [53] = */ {
				/* .a = */ 0
			},
			/* [54] = */ {
				/* .a = */ 0
			},
			/* [55] = */ {
				/* .a = */ 0
			},
			/* [56] = */ {
				/* .a = */ 0
			},
			/* [57] = */ {
				/* .a = */ 0
			},
			/* [58] = */ {
				/* .a = */ 0
			},
			/* [59] = */ {
				/* .a = */ 0
			},
			/* [60] = */ {
				/* .a = */ 0
			},
			/* [61] = */ {
				/* .a = */ 0
			},
			/* [62] = */ {
				/* .a = */ 0
			},
			/* [63] = */ {
				/* .a = */ 0
			},
			/* [64] = */ {
				/* .a = */ 0
			}
		}
	}
};

__vtbl_ptr_type CLifeNode_PlayAudio virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_PlayAudio::~CLifeNode_PlayAudio,
		/* .__delta2 = */ -16576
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
		/* .__pfn = */ &CLifeNode_PlayAudio::Render,
		/* .__delta2 = */ -17176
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
		/* .__pfn = */ &CLifeNode_PlayAudio::OnInitialise,
		/* .__delta2 = */ -16488
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_PlayAudio::OnEnable,
		/* .__delta2 = */ -16248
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
		/* .__pfn = */ &CLifeNode_PlayAudio::OnDisable,
		/* .__delta2 = */ -16120
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeNode_PlayAudio::OnUpdate,
		/* .__delta2 = */ -18056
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

CFactory<CLifeNode_PlayAudio,EFactoryType_LifeNode_PlayAudio,ECageType_MissionNodes_Medium> factorytype_lifenode_PlayAudio;
deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

int CLifeNode_PlayAudio::OnUpdate(bool &enabled, eNodeFireWire &wireToFire) {
	COneTimeSpooledSound *this;
	CAutoPtr<const QueryGameInterface<IMovingObject>,int> piMovingObject;
	QueryGameInterface<IMovingObject> *result;
	CAutoPtr<const QueryGameInterface<IGetPosition>,int> piGetPosition;
	QueryGameInterface<IGetPosition> *result;
	uint128_t t1;
	uint128_t t2;
}

void CLifeNode_PlayAudio::PlaySound() {
	CAutoPtr<const QueryGameInterface<IMovingObject>,int> piMovingObject;
	uint128_t t1;
	uint128_t t2;
	QueryGameInterface<IMovingObject> *result;
	CAutoPtr<const QueryGameInterface<IGetPosition>,int> piGetPosition;
	QueryGameInterface<IGetPosition> *result;
}

void CLifeNode_PlayAudio::Render(CAutoPtr<IViewport_Draw,int> piViewport) {
	FontSpecs fs;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
}

SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node() {}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

deleter_node*& ri_detail::singleton::deleter_list_begin() {}

void SLifeEventDebugging::Reset() {}

void CLifeNode_PlayAudio::~CLifeNode_PlayAudio(int __in_chrg) {}

void CLifeNode_PlayAudio::OnInitialise(CAutoPtr<CLifePropertyStream,int> propertiesStream, CAutoPtr<CLifeEventData,int> pOwningLifeEvent) {
	CAutoPtr<ILifeActor,int> *this;
}

void CLifeNode_PlayAudio::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	CLifeNode_PlayAudio *pToCopy;
	CLifeNode_PlayAudio *from;
	CLifeNode_PlayAudio *p;
	ILifeEntity *from;
}

void CLifeNode_PlayAudio::OnDisable() {
	CLifeNode_PlayAudio *pToCopy;
	CLifeNode_PlayAudio *from;
	CLifeNode_PlayAudio *p;
	ILifeEntity *from;
}

void CLifeNode_PlayAudio::StopSound() {}

void ri::singleton<SLifeEventDebugging>::destroy_node() {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeNode_PlayAudio, ILifeNode, 39>::Create() {}

void ri_detail::singleton::delete_all() {
	deleter_node *p;
	deleter_type del;
}

SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_InputOutput_PlayAudio_LifeNode_PlayAudio.cppSJaaaa() {}
