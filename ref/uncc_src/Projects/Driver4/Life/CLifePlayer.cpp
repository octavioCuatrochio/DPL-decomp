// STATUS: NOT STARTED

#include "CLifePlayer.h"

struct CLifePlayer : ILifePlayer {
private:
	CAutoPtr<ILifeInstance_Character,int> m_piCharacter;
	CAutoPtr<IPlayerDriverBehaviour,int> m_piDriverBehaviour;
	bool m_bEnabled;
	
public:
	CLifePlayer& operator=();
	CLifePlayer();
	CLifePlayer();
	/* vtable[1] */ virtual CLifePlayer(CLifePlayer*, int, void);
	/* vtable[22] */ virtual CAutoPtr<ILifePlayer,int> Initialise(CAutoPtr<ILifeInstance_Character,int> piCharacter);
	/* vtable[23] */ virtual void Enable();
	/* vtable[24] */ virtual void Disable();
	/* vtable[21] */ virtual bool GetEnabled();
	/* vtable[25] */ virtual float GetMaxHealth();
	/* vtable[14] */ virtual void Step();
	/* vtable[15] */ virtual void OverrideShootingCoordinates(CAutoPtr<const IGetShootingCoordinates,int> pi);
	/* vtable[16] */ virtual CAutoPtr<const CCharacter,int> GetCharacter();
	/* vtable[17] */ virtual CAutoPtr<CCharacter,int> GetCharacter();
	/* vtable[18] */ virtual void SetPlayerPosition(MAv4ref position);
	/* vtable[19] */ virtual CAutoPtr<ILifeInstance_Character,int> GetPlayerInstance();
	/* vtable[20] */ virtual CAutoPtr<IPlayerDriverBehaviour,int> GetDriverBehaviour();
	/* vtable[3] */ virtual MAv4 GetPosition();
	/* vtable[5] */ virtual MAreal GetHeading();
	/* vtable[7] */ virtual MAreal GetSpeed();
	/* vtable[8] */ virtual MAv4 GetVelocity();
	/* vtable[4] */ virtual MAm4 GetMatrix();
	/* vtable[11] */ virtual float movingObjectWidth();
	/* vtable[12] */ virtual float movingObjectLength();
	/* vtable[13] */ virtual float movingObjectHeight();
};

struct SHamsterObject_OnHeap<CLifePlayer,hamster::EFactoryType,EFactoryType_LifePlayer,ILifePlayer> {
	SHamsterObject_OnHeap<CLifePlayer,hamster::EFactoryType,EFactoryType_LifePlayer,ILifePlayer>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CLifePlayer,hamster::EFactoryType,EFactoryType_LifePlayer,ILifePlayer>,hamster::SHamsterObject_InCage<CLifePlayer,hamster::EFactoryType,EFactoryType_LifePlayer,ILifePlayer,ECageType_End> > : SHamsterObject_OnHeap<CLifePlayer,hamster::EFactoryType,EFactoryType_LifePlayer,ILifePlayer> {
};

struct CHamsterObject<CLifePlayer,hamster::EFactoryType,EFactoryType_LifePlayer,ILifePlayer,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CLifePlayer,hamster::EFactoryType,EFactoryType_LifePlayer,ILifePlayer>,hamster::SHamsterObject_InCage<CLifePlayer,hamster::EFactoryType,EFactoryType_LifePlayer,ILifePlayer,ECageType_End> > {
};

struct CFactory<CLifePlayer,EFactoryType_LifePlayer,ECageType_End> : CHamsterObject<CLifePlayer,hamster::EFactoryType,EFactoryType_LifePlayer,ILifePlayer,ECageType_End> {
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

list_entry<LifePlayerCreationEvent> fuz_detail::event::list_entry<LifePlayerCreationEvent>::end = {
	/* .next = */ &fuz_detail::event::list_entry<LifePlayerCreationEvent>::end,
	/* .prev = */ &fuz_detail::event::list_entry<LifePlayerCreationEvent>::end,
	/* .pmf = */ {
		/* .__delta = */ 0,
		/* .__index = */ -1,
		/* .__pfn_or_delta2 = */ {
			/* .__pfn = */ &fuz_detail::event::list_entry<LifePlayerCreationEvent>::fuz_event_receiver_call,
			/* .__delta2 = */ -3016
		}
	}
};

__vtbl_ptr_type CLifePlayer virtual table[27] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifePlayer::~CLifePlayer,
		/* .__delta2 = */ 8120
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IGetPosition::GetPosition,
		/* .__delta2 = */ -18576
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifePlayer::GetPosition,
		/* .__delta2 = */ 8688
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifePlayer::GetMatrix,
		/* .__delta2 = */ -3224
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifePlayer::GetHeading,
		/* .__delta2 = */ -3368
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IMovingObject::GetHeadingVector,
		/* .__delta2 = */ 30088
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifePlayer::GetSpeed,
		/* .__delta2 = */ -3320
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifePlayer::GetVelocity,
		/* .__delta2 = */ -3272
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IMovingObject::GetTopSpeed,
		/* .__delta2 = */ -18536
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IMovingObject::GetBoundingRadius,
		/* .__delta2 = */ 30176
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifePlayer::movingObjectWidth,
		/* .__delta2 = */ -3160
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifePlayer::movingObjectLength,
		/* .__delta2 = */ -3112
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifePlayer::movingObjectHeight,
		/* .__delta2 = */ -3064
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifePlayer::Step,
		/* .__delta2 = */ 8520
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifePlayer::OverrideShootingCoordinates,
		/* .__delta2 = */ 8584
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifePlayer::GetCharacter,
		/* .__delta2 = */ 8640
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifePlayer::GetCharacter,
		/* .__delta2 = */ 8592
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifePlayer::SetPlayerPosition,
		/* .__delta2 = */ 8744
	},
	/* [19] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifePlayer::GetPlayerInstance,
		/* .__delta2 = */ 8864
	},
	/* [20] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifePlayer::GetDriverBehaviour,
		/* .__delta2 = */ -3376
	},
	/* [21] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifePlayer::GetEnabled,
		/* .__delta2 = */ 8456
	},
	/* [22] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifePlayer::Initialise,
		/* .__delta2 = */ 7584
	},
	/* [23] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifePlayer::Enable,
		/* .__delta2 = */ 8272
	},
	/* [24] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifePlayer::Disable,
		/* .__delta2 = */ 8368
	},
	/* [25] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifePlayer::GetMaxHealth,
		/* .__delta2 = */ 8464
	},
	/* [26] = */ {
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
CFactory<CLifePlayer,EFactoryType_LifePlayer,ECageType_End> factory_lifePlayer;
deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;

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

SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

CAutoPtr<ILifePlayer,int> CLifePlayer::Initialise(CAutoPtr<ILifeInstance_Character,int> piCharacter) {
	IMovingObject &movingObject;
	IMovingObject *pToCopy;
	IMovingObject *from;
	IMovingObject *p;
	IMovingObject *from;
	creator_function_return_type p;
	LifePlayerCreationEvent *this;
	CLifePlayer *pToCopy;
	CLifePlayer *from;
	CLifePlayer *p;
	ILifePlayer *from;
}

SLifeEventDebugging* ri::singleton<SLifeEventDebugging>::create_node() {}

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

MAv4 IGetPosition::GetPosition() {}

MAv4 IMovingObject::GetHeadingVector() {
	MAreal fHeading;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	uint128_t t1;
	uint128_t t2;
}

MAreal IMovingObject::GetTopSpeed() {}

MAreal IMovingObject::GetBoundingRadius() {}

void SLifeEventDebugging::Reset() {}

CAutoPtr<IPlayerDriverBehaviour,int> CLifePlayer::GetDriverBehaviour() {}

MAreal CLifePlayer::GetHeading() {}

MAreal CLifePlayer::GetSpeed() {}

MAv4 CLifePlayer::GetVelocity() {}

MAm4 CLifePlayer::GetMatrix() {}

float CLifePlayer::movingObjectWidth() {}

float CLifePlayer::movingObjectLength() {}

float CLifePlayer::movingObjectHeight() {}

void CLifePlayer::~CLifePlayer(int __in_chrg) {
	SHamsterDelete d;
	IMovingObject &movingObject;
	IMovingObject *pToCopy;
	IMovingObject *from;
	IMovingObject *p;
	IMovingObject *from;
	ILifePlayer *this;
	int __in_chrg;
	int __in_chrg;
	IPlayer *this;
	IMovingObject *this;
	int __in_chrg;
	int __in_chrg;
	IGetMatrix *this;
	IGetPosition *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

void CLifePlayer::Enable() {}

void CLifePlayer::Disable() {}

bool CLifePlayer::GetEnabled() {}

float CLifePlayer::GetMaxHealth() {}

void CLifePlayer::Step() {}

void CLifePlayer::OverrideShootingCoordinates(CAutoPtr<const IGetShootingCoordinates,int> pi) {}

CAutoPtr<CCharacter,int> CLifePlayer::GetCharacter() {}

CAutoPtr<const CCharacter,int> CLifePlayer::GetCharacter() {}

MAv4 CLifePlayer::GetPosition() {
	ILifeInstance_Character *p;
}

void CLifePlayer::SetPlayerPosition(MAv4ref position) {
	MAm4 matrix;
}

CAutoPtr<ILifeInstance_Character,int> CLifePlayer::GetPlayerInstance() {}

void ri::singleton<SLifeEventDebugging>::destroy_node() {}

void fuz_detail::event::list_entry<LifePlayerCreationEvent>::fuz_event_receiver_call() {}

creator_function_return_type hamster::CHamsterObjectCreator<CLifePlayer, ILifePlayer>::Create() {}

void ri_detail::singleton::delete_all() {
	deleter_node *p;
	deleter_type del;
}

SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get() {}

void void hamster::SHamsterDelete::operator()<IPlayerDriverBehaviour>(IPlayerDriverBehaviour *pPointer) {
	ECageType eCage;
	IPlayerDriverBehaviour *ptr;
	ECageType eCage;
}

void _GLOBAL_$I$z__Projects_Driver4_Life_CLifePlayer.cppuwaaaa() {}
