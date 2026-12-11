// STATUS: NOT STARTED

#include "CollectableManager.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb11205;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct SHamsterObject_OnHeap<CCollectableManager,hamster::ESingletonType,ESingletonType_CollectableManager,CCollectableManager> {
	SHamsterObject_OnHeap<CCollectableManager,hamster::ESingletonType,ESingletonType_CollectableManager,CCollectableManager>& operator=();
	SHamsterObject_OnHeap();
	SHamsterObject_OnHeap();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<true,hamster::SHamsterObject_OnHeap<CCollectableManager,hamster::ESingletonType,ESingletonType_CollectableManager,CCollectableManager>,hamster::SHamsterObject_InCage<CCollectableManager,hamster::ESingletonType,ESingletonType_CollectableManager,CCollectableManager,ECageType_End> > : SHamsterObject_OnHeap<CCollectableManager,hamster::ESingletonType,ESingletonType_CollectableManager,CCollectableManager> {
};

struct CHamsterObject<CCollectableManager,hamster::ESingletonType,ESingletonType_CollectableManager,CCollectableManager,ECageType_End> : iif_c<true,hamster::SHamsterObject_OnHeap<CCollectableManager,hamster::ESingletonType,ESingletonType_CollectableManager,CCollectableManager>,hamster::SHamsterObject_InCage<CCollectableManager,hamster::ESingletonType,ESingletonType_CollectableManager,CCollectableManager,ECageType_End> > {
};

struct CSingleton<CCollectableManager,ESingletonType_CollectableManager,ECageType_End> : CHamsterObject<CCollectableManager,hamster::ESingletonType,ESingletonType_CollectableManager,CCollectableManager,ECageType_End> {
};

struct CAutoPtr<const CLifeActor_Collectable,int> {
	CLifeActor_Collectable *m_pPointer;
	
	CAutoPtr<const CLifeActor_Collectable,int>& operator=();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr();
	CAutoPtr<const CLifeActor_Collectable,int>& operator=();
	CLifeActor_Collectable* operator->();
	CLifeActor_Collectable* operator CLifeActor_Collectable *();
	bool operator<();
};

struct Nearest<attractor::Base> : ICollector {
	Base *m_nearest;
	float m_nearest_distSq_2d;
	
	Nearest<attractor::Base>& operator=();
	Nearest();
	/* vtable[1] */ virtual Nearest(Nearest<attractor::Base>*, int, void);
	Nearest();
	/* vtable[2] */ virtual void AddResult();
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

__vtbl_ptr_type attractor::Nearest<attractor::Base> virtual table[4] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Nearest<attractor::Base>::~Nearest,
		/* .__delta2 = */ -28792
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::Nearest<attractor::Base>::AddResult,
		/* .__delta2 = */ -28744
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type wipe::fade_from_colour virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &wipe::fade_from_colour::~fade_from_colour,
		/* .__delta2 = */ -10360
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &wipe::fade_from_colour::Step,
		/* .__delta2 = */ -10312
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &wipe::fade_from_colour::Draw,
		/* .__delta2 = */ -10248
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type attractor::AccessorObject<attractor::pred::AlwaysTrue> virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &attractor::AccessorObject<attractor::pred::AlwaysTrue>::AddResult,
		/* .__delta2 = */ -3864
	},
	/* [2] = */ {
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

static PI_HANDLE GadgetLookup::PI_HANDLE_INVALID;
static MAv4 ShootPositionOffset_Standing;
static MAv4 ShootPositionOffset_Crouched;
static MAv4 ShootPositionOffset_Seated;
static MAv4 TargetPositionOffset_Standing;
static MAv4 TargetPositionOffset_Crouched;
static MAv4 TargetPositionOffset_Seated;
static MAv4 TargetPositionOffset_DeadOnFloor;
CSingleton<CCollectableManager,ESingletonType_CollectableManager,ECageType_End> singleton_collectableManaer;
deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<8>::value;
size_t boost::mpl::size_t<2>::value;

__vtbl_ptr_type CCollectableManager virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CCollectableManager::~CCollectableManager,
		/* .__delta2 = */ -28600
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &prop::ICallbackReceiver::OnRuntimePropCreate,
		/* .__delta2 = */ 26800
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &prop::ICallbackReceiver::OnRuntimePropBehaviourChange,
		/* .__delta2 = */ 26808
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &prop::ICallbackReceiver::OnRuntimePropDelete,
		/* .__delta2 = */ 26816
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &prop::ICallbackReceiver::OnRuntimePropCollision,
		/* .__delta2 = */ 26824
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &prop::ICallbackReceiver::OnRuntimePropSmashed,
		/* .__delta2 = */ 26832
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

__vtbl_ptr_type prop::ICallbackReceiver virtual table[8] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &prop::ICallbackReceiver::~ICallbackReceiver,
		/* .__delta2 = */ 26752
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &prop::ICallbackReceiver::OnRuntimePropCreate,
		/* .__delta2 = */ 26800
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &prop::ICallbackReceiver::OnRuntimePropBehaviourChange,
		/* .__delta2 = */ 26808
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &prop::ICallbackReceiver::OnRuntimePropDelete,
		/* .__delta2 = */ 26816
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &prop::ICallbackReceiver::OnRuntimePropCollision,
		/* .__delta2 = */ 26824
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &prop::ICallbackReceiver::OnRuntimePropSmashed,
		/* .__delta2 = */ 26832
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

Handle CreateProp(MAm4ref _matrix, PI_HANDLE _handle, ICallbackReceiver *pCallback) {
	CreationData creationData;
	uint128_t t2;
	uint128_t t1;
	unsigned int nContainerID;
	unsigned int nId;
}

AttractorHandle CCollectableManager::AddCollectable(MAm4ref matrix, int type, MAreal value, MAreal respawnTime, bool physical, CAutoPtr<CLifeActor_Collectable,int> pOwner) {
	Base attractorObject;
	AttractorHandle handle;
	SCollectableObject collectableObject;
	MAm4 *this;
}

void CCollectableManager::RemoveCollectable(CAutoPtr<CLifeActor_Collectable,int> toRemove) {
	fixed_list_iterator<fuz::fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > itCurrent;
	fixed_list_iterator<fuz::fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
}

MAv4 CCollectableManager::GetCollectablePosition(CAutoPtr<const CLifeActor_Collectable,int> owner) {
	fixed_list_const_iterator<fuz::fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > itCurrent;
	uint128_t t1;
	uint128_t t2;
}

void CCollectableManager::CollectCollectible(SCollectableObject &_object) {
	AttractorHandle handle;
	Handle prop_handle;
}

void CCollectableManager::Step() {
	fixed_list_iterator<fuz::fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > itCurrent;
	Nearest<attractor::Base> nearest;
	Search search;
	fixed_list_iterator<fuz::fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	SCollectableObject &object;
	CCollectableManager *this;
	SCollectableObject &_object;
	Base attractorObject;
	MAm4 *this;
	CCollectableManager *this;
	SCollectableObject &_object;
	Base attractorObject;
	MAm4 *this;
	MAm4 instWorld;
	Base attractorObject;
	Handle prop_handle;
	MAm4 *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	uint128_t t2;
	uint128_t t1;
	AccessorObject<attractor::pred::AlwaysTrue> accessor;
	Base *other;
	AttractorHandle handle;
	SHamsterDelete d;
}

void CCollectableManager::Draw(CAutoPtr<IViewport,int> piViewport) {
	fixed_list_const_iterator<fuz::fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > itCurrent;
	SLitStaticInstance instance;
	MAm4 cammat;
	MAm4 invcammatrix;
	MAv4 tpos;
	fixed_list_const_iterator<fuz::fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	fixed_list_const_iterator<fuz::fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
	uint128_t t2;
	uint128_t t1;
	uint128_t t1;
	uint128_t t2;
	uint128_t t1;
	uint128_t t2;
	MAv4 *this;
	MAreal result;
	unsigned int nContainerID;
	unsigned int nId;
	SStaticInstance tokeninstance;
	uint128_t t1;
	uint128_t t2;
	unsigned int nContainerID;
	unsigned int nId;
}

bool CCollectableManager::CollectableAction(SCollectableObject &object) {
	bool pickedUp;
	float distancetoobject;
	MAm4 *this;
	MAreal result;
}

void CCollectableManager::DeleteCollectable(SCollectableObject &object) {
	AttractorHandle handle;
	Handle prop_handle;
}

bool CCollectableManager::HealthPickup(SCollectableObject &object) {
	bool pickedUp;
	CAutoPtr<CCharacter,int> pCharacter;
	MAreal current;
	MAreal maxhealth;
}

bool CCollectableManager::WeaponPickup(SCollectableObject &object) {
	bool pickedUp;
	CAutoPtr<CCharacter,int> pCharacter;
	CAutoPtr<CCharacterWeapons,int> cw;
	CAutoPtr<CCharacter,int> pPlayerCharacter;
	IWeapon *p;
	IWeapon *p;
	uint gadgetID;
	EWeapons id;
	uint32 clips;
	MAm4 *this;
}

bool CCollectableManager::CheatTokenPickup(SCollectableObject &object) {
	CAutoPtr<IVehicle,int> v;
	MAm4 *this;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
	MAm4 *this;
	MAv4 vvel;
	MAreal result;
	MAreal result;
	MAreal result;
	uint128_t t1;
	uint128_t t2;
}

void CCollectableManager::SetupThrillCam() {
	CAutoPtr<IVehicle,int> pVehicle;
}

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

fade_from_colour* hamster::CManualPtrImpl::ptr<wipe::fade_from_colour>::type CWipeManager::AddWipe<wipe::fade_from_colour>(fade_from_colour &val, EAddWipe eAddType, bool bSpeedDependent) {
	void *new_node;
	Allocator<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	MemoryBlocks<64,4,16> *this;
	wipe_pair pair;
	void *place;
	fade_from_colour &_ctor_arg;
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

void MAm4::setYRotation(MAreal theta) {
	MAm4 *this;
	MAreal x;
	float result;
	int128_t vec1;
	MAreal x;
	float result;
	int128_t vec1;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
}

void MAm4::invertRotateTranslate(MAm4 &rhs) {
	MAm4 *this;
	MAm4 *this;
	MAm4 &rhs;
	MAm4 *this;
	MAm4 *this;
	MAm4 *this;
	MAreal dummy;
	MAm4 *this;
}

void SLifeEventDebugging::Reset() {}

void wipe::fade_from_colour::~fade_from_colour(int __in_chrg) {
	IWipe *this;
	IInterface *this;
}

bool wipe::fade_from_colour::Step() {}

void wipe::fade_from_colour::Draw(WipeDrawHelper &helper) {}

void CCollectableManager::Initialise() {}

void fuz::fixed_list<SCollectableObject, 96, ri::fuz_container_failure_policy>::push_back(SCollectableObject &val) {
	fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	SCollectableObject &val;
	fixed_node<SCollectableObject,fuz::fixed_list_node_pointers> *new_node;
	fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next_next_free;
	fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	SCollectableObject &from;
	fixed_node<SCollectableObject,fuz::fixed_list_node_pointers> *to;
	void *place;
	SCollectableObject &val;
	SCollectableObject &from;
	fixed_node<SCollectableObject,fuz::fixed_list_node_pointers> *to;
	void *place;
	SCollectableObject &val;
	fixed_list<SCollectableObject,96,ri::fuz_container_failure_policy> *this;
	fixed_list<SCollectableObject,96,ri::fuz_container_failure_policy> *this;
	fixed_list<SCollectableObject,96,ri::fuz_container_failure_policy> *this;
	fixed_list<SCollectableObject,96,ri::fuz_container_failure_policy> *this;
}

void CCollectableManager::RemoveDroppedCollectables() {
	fixed_list_iterator<fuz::fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > itCurrent;
}

void CCollectableManager::RespawnCollectible(uint64 _UID) {
	fixed_list_iterator<fuz::fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > itCurrent;
	fixed_list_iterator<fuz::fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
}

void CCollectableManager::RespawnCollectible(SCollectableObject &_object) {
	Base attractorObject;
	MAm4 *this;
}

void CCollectableManager::CollectCollectible(uint64 _UID) {
	fixed_list_iterator<fuz::fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > itCurrent;
	fixed_list_iterator<fuz::fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > result;
}

void attractor::Nearest<attractor::Base>::~Nearest(int __in_chrg) {
	ICollector *this;
	IInterface *this;
}

EWeapons ConvertFlagToWeaponEnum(uint gadgetID) {
	EWeapons id;
}

void CCollectableManager::StopThrillCam() {}

void ri::singleton<SLifeEventDebugging>::destroy_node() {}

void void hamster::SHamsterDelete::operator()<ICamera>(ICamera *pPointer) {
	ECageType eCage;
	ICamera *ptr;
	ECageType eCage;
}

void attractor::Nearest<attractor::Base>::AddResult(Base &attractor, float distSq_2d) {
	Base &rhs;
}

void attractor::AccessorObject<attractor::pred::AlwaysTrue>::AddResult(Base &attractor, float distSq) {}

creator_function_return_type hamster::CHamsterObjectCreator<CCollectableManager, CCollectableManager>::Create() {
	fixed_list<SCollectableObject,96,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_list<SCollectableObject,96,ri::fuz_container_failure_policy> *this;
	fixed_list<SCollectableObject,96,ri::fuz_container_failure_policy> *this;
	fixed_list<SCollectableObject,96,ri::fuz_container_failure_policy> *this;
	fixed_list<SCollectableObject,96,ri::fuz_container_failure_policy> *this;
	fixed_list<SCollectableObject,96,ri::fuz_container_failure_policy> *this;
}

void ri_detail::singleton::delete_all() {
	deleter_node *p;
	deleter_type del;
}

SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get() {}

void prop::ICallbackReceiver::OnRuntimePropCreate() {}

void prop::ICallbackReceiver::OnRuntimePropBehaviourChange() {}

void prop::ICallbackReceiver::OnRuntimePropDelete() {}

bool prop::ICallbackReceiver::OnRuntimePropCollision() {}

void prop::ICallbackReceiver::OnRuntimePropSmashed() {}

void CCollectableManager::~CCollectableManager(int __in_chrg) {
	fixed_list_iterator<fuz::fixed_node_allocator<SCollectableObject,96,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > from;
	ICallbackReceiver *this;
	int __in_chrg;
}

void prop::ICallbackReceiver::~ICallbackReceiver(int __in_chrg) {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Collectables_CollectableManager.cppjEaaaa() {}
