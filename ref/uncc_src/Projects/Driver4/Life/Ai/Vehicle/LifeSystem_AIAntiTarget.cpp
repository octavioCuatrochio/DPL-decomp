// STATUS: NOT STARTED

#include "LifeSystem_AIAntiTarget.h"

struct SHamsterObject_InCage<CLife_AIAntiTarget,hamster::EFactoryType,EFactoryType_Life_AIAntiTarget,CLife_AIAntiTarget,ECageType_Life_AIAntiTarget> {
	SHamsterObject_InCage<CLife_AIAntiTarget,hamster::EFactoryType,EFactoryType_Life_AIAntiTarget,CLife_AIAntiTarget,ECageType_Life_AIAntiTarget>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLife_AIAntiTarget,hamster::EFactoryType,EFactoryType_Life_AIAntiTarget,CLife_AIAntiTarget>,hamster::SHamsterObject_InCage<CLife_AIAntiTarget,hamster::EFactoryType,EFactoryType_Life_AIAntiTarget,CLife_AIAntiTarget,ECageType_Life_AIAntiTarget> > : SHamsterObject_InCage<CLife_AIAntiTarget,hamster::EFactoryType,EFactoryType_Life_AIAntiTarget,CLife_AIAntiTarget,ECageType_Life_AIAntiTarget> {
};

struct CHamsterObject<CLife_AIAntiTarget,hamster::EFactoryType,EFactoryType_Life_AIAntiTarget,CLife_AIAntiTarget,ECageType_Life_AIAntiTarget> : iif_c<false,hamster::SHamsterObject_OnHeap<CLife_AIAntiTarget,hamster::EFactoryType,EFactoryType_Life_AIAntiTarget,CLife_AIAntiTarget>,hamster::SHamsterObject_InCage<CLife_AIAntiTarget,hamster::EFactoryType,EFactoryType_Life_AIAntiTarget,CLife_AIAntiTarget,ECageType_Life_AIAntiTarget> > {
};

struct CFactory<CLife_AIAntiTarget,EFactoryType_Life_AIAntiTarget,ECageType_Life_AIAntiTarget> : CHamsterObject<CLife_AIAntiTarget,hamster::EFactoryType,EFactoryType_Life_AIAntiTarget,CLife_AIAntiTarget,ECageType_Life_AIAntiTarget> {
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

__vtbl_ptr_type CLife_AIAntiTarget virtual table[15] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLife_AIAntiTarget::~CLife_AIAntiTarget,
		/* .__delta2 = */ 16240
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLife_AIAntiTarget::Create,
		/* .__delta2 = */ 16488
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLife_AIAntiTarget::Delete,
		/* .__delta2 = */ 16496
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLife_AIAntiTarget::IsCoreCreatePossible,
		/* .__delta2 = */ 16504
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLife_AIAntiTarget::CoreCreate,
		/* .__delta2 = */ 16512
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLife_AIAntiTarget::CoreDelete,
		/* .__delta2 = */ 16584
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLife_AIAntiTarget::SetUnowned,
		/* .__delta2 = */ 16616
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLife_AIAntiTarget::IsOwned,
		/* .__delta2 = */ 16624
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ISpoolableMissionObject::GetOwnerLifeEventID,
		/* .__delta2 = */ 12944
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &ISpoolableMissionObject::SetOwnerLifeEventID,
		/* .__delta2 = */ 12952
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLife_AIAntiTarget::IsWorldObjectCreated,
		/* .__delta2 = */ 16632
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLife_AIAntiTarget::IsCreated,
		/* .__delta2 = */ -29584
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLife_AIAntiTarget::GetSpoolHandler,
		/* .__delta2 = */ 16640
	},
	/* [14] = */ {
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
CFactory<CLife_AIAntiTarget,EFactoryType_Life_AIAntiTarget,ECageType_Life_AIAntiTarget> factory_life_aiAntitarget;
deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<8>::value;

__vtbl_ptr_type CVirtualVehicle virtual table[27] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVirtualVehicle::~CVirtualVehicle,
		/* .__delta2 = */ 23728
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
		/* .__pfn = */ &CVirtualVehicle::GetPosition,
		/* .__delta2 = */ 24128
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVirtualVehicle::GetMatrix,
		/* .__delta2 = */ 24040
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVirtualVehicle::GetHeading,
		/* .__delta2 = */ 23776
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVirtualVehicle::GetHeadingVector,
		/* .__delta2 = */ 23784
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVirtualVehicle::GetSpeed,
		/* .__delta2 = */ 23904
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVirtualVehicle::GetVelocity,
		/* .__delta2 = */ 23952
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVirtualVehicle::GetTopSpeed,
		/* .__delta2 = */ 23960
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVirtualVehicle::GetBoundingRadius,
		/* .__delta2 = */ 23976
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVirtualVehicle::movingObjectWidth,
		/* .__delta2 = */ 23992
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVirtualVehicle::movingObjectLength,
		/* .__delta2 = */ 24008
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVirtualVehicle::movingObjectHeight,
		/* .__delta2 = */ 24024
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVirtualVehicle::SetPosition,
		/* .__delta2 = */ 24136
	},
	/* [15] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVirtualVehicle::SetVelocity,
		/* .__delta2 = */ 24152
	},
	/* [16] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVirtualVehicle::SetHeading,
		/* .__delta2 = */ 24168
	},
	/* [17] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVirtualVehicle::SetIsSafeToDevirtualise,
		/* .__delta2 = */ 24176
	},
	/* [18] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVirtualVehicle::GetIsSafeToDevirtualise,
		/* .__delta2 = */ 24184
	},
	/* [19] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVirtualVehicle::SetIsSafeToDevirtualise2,
		/* .__delta2 = */ 24192
	},
	/* [20] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVirtualVehicle::GetIsSafeToDevirtualise2,
		/* .__delta2 = */ 24200
	},
	/* [21] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVirtualVehicle::SetIsSafeToDevirtualise3,
		/* .__delta2 = */ 24208
	},
	/* [22] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVirtualVehicle::GetIsSafeToDevirtualise3,
		/* .__delta2 = */ 24216
	},
	/* [23] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVirtualVehicle::SetIsSafeToDevirtualise4,
		/* .__delta2 = */ 24224
	},
	/* [24] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVirtualVehicle::GetIsSafeToDevirtualise4,
		/* .__delta2 = */ 24232
	},
	/* [25] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CVirtualVehicle::GetDamageBufferPtr,
		/* .__delta2 = */ 24240
	},
	/* [26] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CSpoolableMissionObject virtual table[15] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpoolableMissionObject::~CSpoolableMissionObject,
		/* .__delta2 = */ 10968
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
		/* .__pfn = */ &CSpoolableMissionObject::GetPosition,
		/* .__delta2 = */ 11016
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpoolableMissionObject::GetMatrix,
		/* .__delta2 = */ 11416
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpoolableMissionObject::GetHeading,
		/* .__delta2 = */ 11104
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpoolableMissionObject::GetHeadingVector,
		/* .__delta2 = */ 11192
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpoolableMissionObject::GetSpeed,
		/* .__delta2 = */ 11672
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpoolableMissionObject::GetVelocity,
		/* .__delta2 = */ 11320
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
		/* .__pfn = */ &CSpoolableMissionObject::GetBoundingRadius,
		/* .__delta2 = */ 11752
	},
	/* [11] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpoolableMissionObject::movingObjectWidth,
		/* .__delta2 = */ 11832
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpoolableMissionObject::movingObjectLength,
		/* .__delta2 = */ 11912
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CSpoolableMissionObject::movingObjectHeight,
		/* .__delta2 = */ 11992
	},
	/* [14] = */ {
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

SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;

void CLife_AIAntiTarget::SetTarget(CAutoPtr<ILifeActor,int> pActor) {
	EFactoryType type;
	creator_function_return_type p;
}

void CLife_AIAntiTarget::SetCharacterTarget(CAutoPtr<ILifeActor,int> pCharacterActor) {
	CAutoPtr<ILifeInstance_Character,int> pCharacterInstance;
	ILifeInstance_Character *result;
	CLife_AIAntiTarget *pToCopy;
	CLife_AIAntiTarget *from;
	CLife_AIAntiTarget *p;
	ISpoolableMissionObject *from;
}

void CLife_AIAntiTarget::SetTargetMovingObject(CAutoPtr<ILifeActor,int> pMovingObject) {
	CAutoPtr<const QueryGameInterface<IMovingObject>,int> pMO;
	QueryGameInterface<IMovingObject> *result;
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

creator_function_return_type hamster::CCagedObjectCreator<CLife_AIAntiTarget, CLife_AIAntiTarget, 45>::Create() {}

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

int ISpoolableMissionObject::GetOwnerLifeEventID() {}

void ISpoolableMissionObject::SetOwnerLifeEventID() {}

CVirtualVehicle* CVirtualVehicle::CVirtualVehicle() {
	IVirtualVehicle *this;
	IMovingObject *this;
	IGetMatrix *this;
	IGetPosition *this;
	IInterface *this;
	uint128_t t1;
	uint128_t t2;
}

void SLifeEventDebugging::Reset() {}

bool CLife_AIAntiTarget::IsCreated() {}

CLife_AIAntiTarget* CLife_AIAntiTarget::CLife_AIAntiTarget() {
	ISpoolableMissionObject *this;
	IInterface *this;
}

void CLife_AIAntiTarget::~CLife_AIAntiTarget(int __in_chrg) {
	SHamsterDelete d;
	ISpoolableMissionObject *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

CAutoPtr<ILifeActor,int> CLife_AIAntiTarget::GetCharacterActor() {}

CAutoPtr<AIChaseAntiTargetClass,int> CLife_AIAntiTarget::GetAIObject() {}

MAv4 CLife_AIAntiTarget::GetTargetPosition() {}

void CLife_AIAntiTarget::SetUsed() {}

void CLife_AIAntiTarget::SetUnused() {}

bool CLife_AIAntiTarget::IsUsed() {}

void CLife_AIAntiTarget::SetTargetPosition(CAutoPtr<ILifeActor,int> pActor) {}

bool CLife_AIAntiTarget::Create() {}

void CLife_AIAntiTarget::Delete() {}

bool CLife_AIAntiTarget::IsCoreCreatePossible() {}

void CLife_AIAntiTarget::CoreCreate() {}

void CLife_AIAntiTarget::CoreDelete() {
	CSpoolableMissionObject *pToCopy;
	CSpoolableMissionObject *from;
	CSpoolableMissionObject *p;
	IMovingObject *from;
}

void CLife_AIAntiTarget::SetUnowned() {}

bool CLife_AIAntiTarget::IsOwned() {}

bool CLife_AIAntiTarget::IsWorldObjectCreated() {}

CSpoolableMissionObject* CLife_AIAntiTarget::GetSpoolHandler() {}

void ri::singleton<SLifeEventDebugging>::destroy_node() {}

void ri_detail::singleton::delete_all() {
	deleter_node *p;
	deleter_type del;
}

MAv4 IGetPosition::GetPosition() {}

MAreal IMovingObject::GetTopSpeed() {}

void CSpoolableMissionObject::~CSpoolableMissionObject(int __in_chrg) {
	IMovingObject *this;
	IGetMatrix *this;
	IGetPosition *this;
	IInterface *this;
}

MAv4 CSpoolableMissionObject::GetPosition() {
	SDependentObjectReference r;
	CDependencyList *this;
}

MAreal CSpoolableMissionObject::GetHeading() {
	SDependentObjectReference r;
	CDependencyList *this;
}

MAv4 CSpoolableMissionObject::GetHeadingVector() {
	SDependentObjectReference r;
	CDependencyList *this;
	MAreal x;
	float result;
	int128_t vec1;
	float result;
	int128_t vec1;
	uint128_t t1;
	uint128_t t2;
}

MAv4 CSpoolableMissionObject::GetVelocity() {
	SDependentObjectReference r;
	CDependencyList *this;
	uint128_t t1;
	uint128_t t2;
}

MAm4 CSpoolableMissionObject::GetMatrix() {
	SDependentObjectReference r;
	CDependencyList *this;
	MAm4 m4;
	CSpoolableMissionObject *this;
	SDependentObjectReference r;
	CDependencyList *this;
}

MAreal CSpoolableMissionObject::GetSpeed() {
	SDependentObjectReference r;
	CDependencyList *this;
}

MAreal CSpoolableMissionObject::GetBoundingRadius() {
	SDependentObjectReference r;
	CDependencyList *this;
}

float CSpoolableMissionObject::movingObjectWidth() {
	SDependentObjectReference r;
	CDependencyList *this;
}

float CSpoolableMissionObject::movingObjectLength() {
	SDependentObjectReference r;
	CDependencyList *this;
}

float CSpoolableMissionObject::movingObjectHeight() {
	SDependentObjectReference r;
	CDependencyList *this;
}

void CVirtualVehicle::~CVirtualVehicle(int __in_chrg) {
	IVirtualVehicle *this;
	IMovingObject *this;
	IGetMatrix *this;
	IGetPosition *this;
	IInterface *this;
}

MAreal CVirtualVehicle::GetHeading() {}

MAv4 CVirtualVehicle::GetHeadingVector() {
	MAreal result;
}

MAreal CVirtualVehicle::GetSpeed() {
	MAreal result;
}

MAv4 CVirtualVehicle::GetVelocity() {}

MAreal CVirtualVehicle::GetTopSpeed() {}

MAreal CVirtualVehicle::GetBoundingRadius() {}

float CVirtualVehicle::movingObjectWidth() {}

float CVirtualVehicle::movingObjectLength() {}

float CVirtualVehicle::movingObjectHeight() {}

MAm4 CVirtualVehicle::GetMatrix() {
	MAm4 temp;
}

MAv4 CVirtualVehicle::GetPosition() {}

void CVirtualVehicle::SetPosition(MAv4 &v4position) {}

void CVirtualVehicle::SetVelocity(MAv4 &v4velocity) {}

void CVirtualVehicle::SetHeading(MAreal fHeading) {}

void CVirtualVehicle::SetIsSafeToDevirtualise(bool inIsSafe) {}

bool CVirtualVehicle::GetIsSafeToDevirtualise() {}

void CVirtualVehicle::SetIsSafeToDevirtualise2(bool inIsSafe) {}

bool CVirtualVehicle::GetIsSafeToDevirtualise2() {}

void CVirtualVehicle::SetIsSafeToDevirtualise3(bool inIsSafe) {}

bool CVirtualVehicle::GetIsSafeToDevirtualise3() {}

void CVirtualVehicle::SetIsSafeToDevirtualise4(bool inIsSafe) {}

bool CVirtualVehicle::GetIsSafeToDevirtualise4() {}

void* CVirtualVehicle::GetDamageBufferPtr() {}

SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get() {}

MAv4 AIChaseAntiTargetClass::GetAntiTargetPosition() {
	CAutoPtr<const CCharacter,int> *this;
	uint128_t t1;
	uint128_t t2;
}

void void hamster::SHamsterDelete::operator()<AIChaseAntiTargetClass>(AIChaseAntiTargetClass *pPointer) {
	ECageType eCage;
	AIChaseAntiTargetClass *ptr;
	ECageType eCage;
}

void _GLOBAL_$I$z__Projects_Driver4_Life_Ai_Vehicle_LifeSystem_AIAntiTarget.cpplBaaaa() {}
