// STATUS: NOT STARTED

#include "WatchTargetedByPlayerNode.h"

// warning: multiple differing types with the same name (size not equal)
struct Class : BaseLifeNode {
private:
	TargetType targetType;
	WireCollection m_wires;
	CAutoPtr<ILifeActor,int> m_targetedActor;
	CAutoPtr<CLifeActor_Character,int> m_lifeActor_targetCharacterPtr;
	CAutoPtr<CLifeActor_Vehicle,int> m_lifeActor_targetVehiclePtr;
	CAutoPtr<ILifeActor_Prop,int> m_lifeActor_targetPropPtr;
	CAutoPtr<CLifeActor_Marker,int> m_lifeActor_targetMarkerPtr;
	CAutoPtr<CLifeActor_Character,int> m_lifeActor_Targeter;
	bool m_singleShot;
	bool m_includeInitialSuccess;
	bool m_includeInitialFail;
	bool m_usingGunManHack;
	bool m_gunManHackShouldReturnSuccess;
	CLifeNodeStateChangeHelper m_stateChanger;
	int m_aimingType;
	int m_numberOfUpdatesSinceGunmanTargetHackWasSuccessFul;
	
public:
	Class& operator=();
	Class();
private:
	bool StatusCheck();
public:
	Class();
	/* vtable[1] */ virtual Class(Class*, int, void);
	/* vtable[12] */ virtual void OnInitialise();
	/* vtable[13] */ virtual void OnEnable();
	/* vtable[15] */ virtual void OnDisable();
	/* vtable[17] */ virtual int OnUpdate();
	bool lifeActorWatchTargetedByPlayerCallBack(unsigned int gameStepIndex);
};

struct SHamsterObject_InCage<Life::Node::Watch::TargetedByPlayer::Class,hamster::EFactoryType,EFactoryType_CharacterWatchTargetedByPlayer,ILifeNode,ECageType_MissionNodes_Small> {
	SHamsterObject_InCage<Life::Node::Watch::TargetedByPlayer::Class,hamster::EFactoryType,EFactoryType_CharacterWatchTargetedByPlayer,ILifeNode,ECageType_MissionNodes_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<Life::Node::Watch::TargetedByPlayer::Class,hamster::EFactoryType,EFactoryType_CharacterWatchTargetedByPlayer,ILifeNode>,hamster::SHamsterObject_InCage<Life::Node::Watch::TargetedByPlayer::Class,hamster::EFactoryType,EFactoryType_CharacterWatchTargetedByPlayer,ILifeNode,ECageType_MissionNodes_Small> > : SHamsterObject_InCage<Life::Node::Watch::TargetedByPlayer::Class,hamster::EFactoryType,EFactoryType_CharacterWatchTargetedByPlayer,ILifeNode,ECageType_MissionNodes_Small> {
};

struct CHamsterObject<Life::Node::Watch::TargetedByPlayer::Class,hamster::EFactoryType,EFactoryType_CharacterWatchTargetedByPlayer,ILifeNode,ECageType_MissionNodes_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<Life::Node::Watch::TargetedByPlayer::Class,hamster::EFactoryType,EFactoryType_CharacterWatchTargetedByPlayer,ILifeNode>,hamster::SHamsterObject_InCage<Life::Node::Watch::TargetedByPlayer::Class,hamster::EFactoryType,EFactoryType_CharacterWatchTargetedByPlayer,ILifeNode,ECageType_MissionNodes_Small> > {
};

struct CFactory<Life::Node::Watch::TargetedByPlayer::Class,EFactoryType_CharacterWatchTargetedByPlayer,ECageType_MissionNodes_Small> : CHamsterObject<Life::Node::Watch::TargetedByPlayer::Class,hamster::EFactoryType,EFactoryType_CharacterWatchTargetedByPlayer,ILifeNode,ECageType_MissionNodes_Small> {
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

void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

__vtbl_ptr_type Life::Node::Watch::TargetedByPlayer::Class virtual table[19] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Watch::TargetedByPlayer::Class::~Class,
		/* .__delta2 = */ 19240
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
		/* .__pfn = */ &Life::Node::Watch::TargetedByPlayer::Class::OnInitialise,
		/* .__delta2 = */ 17376
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &Life::Node::Watch::TargetedByPlayer::Class::OnEnable,
		/* .__delta2 = */ 19320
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
		/* .__pfn = */ &Life::Node::Watch::TargetedByPlayer::Class::OnDisable,
		/* .__delta2 = */ 19472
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
		/* .__pfn = */ &Life::Node::Watch::TargetedByPlayer::Class::OnUpdate,
		/* .__delta2 = */ 19512
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

static MAv4 ShootPositionOffset_Standing;
static MAv4 ShootPositionOffset_Crouched;
static MAv4 ShootPositionOffset_Seated;
static MAv4 TargetPositionOffset_Standing;
static MAv4 TargetPositionOffset_Crouched;
static MAv4 TargetPositionOffset_Seated;
static MAv4 TargetPositionOffset_DeadOnFloor;
CFactory<Life::Node::Watch::TargetedByPlayer::Class,EFactoryType_CharacterWatchTargetedByPlayer,ECageType_MissionNodes_Small> Life::Node::Watch::TargetedByPlayer::factory;
deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<8>::value;
size_t boost::mpl::size_t<2>::value;
SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

void Life::Node::Watch::TargetedByPlayer::Class::OnInitialise(CAutoPtr<CLifePropertyStream,int> lifePropertyStreamPtr, CAutoPtr<CLifeEventData,int> pOwningLifeEvent) {
	CAutoPtr<ILifeActor,int> targeterLifeActorPtr;
	CAutoPtr<ILifeActor,int> targetedLifeActorPtr;
	int flags;
	ILifeActor *p;
	ILifeActor *p;
	ILifeActor *p;
	ILifeActor *p;
	ILifeActor *p;
	ILifeActor *p;
	ILifeActor *p;
	ILifeActor *p;
	ILifeActor *p;
	ILifeActor *p;
}

bool Life::Node::Watch::TargetedByPlayer::Class::StatusCheck() {
	MAv4 targeterPositionMaV4;
	MAv4 targeterTargetPositionMaV4;
	MAv4 m_actorCharacterTargetPosition;
	bool playerIsTargeter;
	float rawRightX;
	float rawRightY;
	bool strafing;
	bool centreCamera;
	bool freeAim;
	bool validTarget;
	bool originalFreeAim;
	IPlayer *piPlayer;
	MAv4 targeterLineOfSightMaV4;
	float radius;
	CAutoPtr<CTarget,int> playersTarget;
	MAv4 playersPos;
	float heading;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	uint128_t t1;
	uint128_t t2;
	MAreal dummy;
	MAv2 linePositionMinusCirclePositionMaV2;
	MAv2 targeterLineOfSightMaV2;
	float returnIntersectionParameter0;
	float returnIntersectionParameter1;
	bool Targeting;
	bool targetIsDead;
	CAutoPtr<ILifeInstance_Vehicle,int> piVehicleInstance;
	ILifeInstance_Vehicle *result;
	MAreal result;
	MAreal result;
	MAv2 result;
	MAreal x;
	MAreal y;
	MAreal y;
	MAreal x;
	MAv2 result;
}

SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node() {}

FLifeActorDistributor FLifeActorDistributor DistributeLifeChunks<FLifeActorDistributor>(void *pData, FLifeActorDistributor distributor, SLifeDataObjects *pCreatedData) {
	CFileChunker chunky;
	int nNumberOfTastyNutritiousChunks;
	int nCurrentTastyNutritiousChunk;
	int nChunkIndex;
	SLifeDataObjects *pCreatedData;
}

FLifeNodeDistributor FLifeNodeDistributor DistributeLifeChunks<FLifeNodeDistributor>(void *pData, FLifeNodeDistributor distributor, SLifeDataObjects *pCreatedData) {
	CFileChunker chunky;
	int nNumberOfTastyNutritiousChunks;
	int nCurrentTastyNutritiousChunk;
	int nChunkIndex;
	SLifeDataObjects *pCreatedData;
}

char* __default_alloc_template<false, 0>::_S_chunk_alloc(size_t __size, int &__nobjs) {
	char *__result;
	size_t __total_bytes;
	size_t __bytes_left;
	size_t __bytes_to_get;
	_Obj **__my_free_list;
	size_t __bytes;
	size_t __i;
	_Obj **__my_free_list;
	_Obj *__p;
	size_t __bytes;
	size_t __n;
	void *__result;
	size_t __n;
	void (*__my_malloc_handler)(/* parameters unknown */);
	void *__result;
}

void* __default_alloc_template<false, 0>::allocate(size_t __n) {
	_Obj **__my_free_list;
	_Obj *__result;
	size_t __n;
	void *__result;
	size_t __n;
	void (*__my_malloc_handler)(/* parameters unknown */);
	void *__result;
	size_t __bytes;
	size_t __bytes;
	int __i;
	_Obj *__next_obj;
	_Obj *__current_obj;
	_Obj **__my_free_list;
	char *__chunk;
	int __nobjs;
}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
}

deleter_node*& ri_detail::singleton::deleter_list_begin() {}

void SLifeEventDebugging::Reset() {}

bool Life::Node::Watch::TargetedByPlayer::Class::lifeActorWatchTargetedByPlayerCallBack(unsigned int gameStepIndex) {}

Class* Life::Node::Watch::TargetedByPlayer::Class::Class() {}

void Life::Node::Watch::TargetedByPlayer::Class::~Class(int __in_chrg) {}

void Life::Node::Watch::TargetedByPlayer::Class::OnEnable(bool &enabled, eNodeFireWire &wireToFire) {
	bool initialStatus;
	bool on;
}

void Life::Node::Watch::TargetedByPlayer::Class::OnDisable() {}

int Life::Node::Watch::TargetedByPlayer::Class::OnUpdate() {}

void ri::singleton<SLifeEventDebugging>::destroy_node() {}

creator_function_return_type hamster::CCagedObjectCreator<Life::Node::Watch::TargetedByPlayer::Class, ILifeNode, 38>::Create() {}

void ri_detail::singleton::delete_all() {
	deleter_node *p;
	deleter_type del;
}

SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Nodes_CharacterWatch_TargetedByPlayer_WatchTargetedByPlayerNode.cppvHaaaa() {}
