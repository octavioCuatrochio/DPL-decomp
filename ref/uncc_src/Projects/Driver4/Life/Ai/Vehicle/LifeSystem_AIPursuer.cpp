// STATUS: NOT STARTED

#include "LifeSystem_AIPursuer.h"

struct SHamsterObject_InCage<CLife_AIPursuer,hamster::EFactoryType,EFactoryType_Life_AIPursuer,CLife_AIPursuer,ECageType_Life_AIPursuer> {
	SHamsterObject_InCage<CLife_AIPursuer,hamster::EFactoryType,EFactoryType_Life_AIPursuer,CLife_AIPursuer,ECageType_Life_AIPursuer>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLife_AIPursuer,hamster::EFactoryType,EFactoryType_Life_AIPursuer,CLife_AIPursuer>,hamster::SHamsterObject_InCage<CLife_AIPursuer,hamster::EFactoryType,EFactoryType_Life_AIPursuer,CLife_AIPursuer,ECageType_Life_AIPursuer> > : SHamsterObject_InCage<CLife_AIPursuer,hamster::EFactoryType,EFactoryType_Life_AIPursuer,CLife_AIPursuer,ECageType_Life_AIPursuer> {
};

struct CHamsterObject<CLife_AIPursuer,hamster::EFactoryType,EFactoryType_Life_AIPursuer,CLife_AIPursuer,ECageType_Life_AIPursuer> : iif_c<false,hamster::SHamsterObject_OnHeap<CLife_AIPursuer,hamster::EFactoryType,EFactoryType_Life_AIPursuer,CLife_AIPursuer>,hamster::SHamsterObject_InCage<CLife_AIPursuer,hamster::EFactoryType,EFactoryType_Life_AIPursuer,CLife_AIPursuer,ECageType_Life_AIPursuer> > {
};

struct CFactory<CLife_AIPursuer,EFactoryType_Life_AIPursuer,ECageType_Life_AIPursuer> : CHamsterObject<CLife_AIPursuer,hamster::EFactoryType,EFactoryType_Life_AIPursuer,CLife_AIPursuer,ECageType_Life_AIPursuer> {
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

__vtbl_ptr_type CLife_AIPursuer::IVirtualObject virtual table[7] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLife_AIPursuer::~CLife_AIPursuer,
		/* .__delta2 = */ 19968
	},
	/* [2] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLife_AIPursuer::CreateVirtualObject,
		/* .__delta2 = */ 21064
	},
	/* [3] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLife_AIPursuer::DeleteVirtualObject,
		/* .__delta2 = */ 21256
	},
	/* [4] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLife_AIPursuer::SafeToDevirtualise,
		/* .__delta2 = */ 21912
	},
	/* [5] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLife_AIPursuer::GetVirtualMovingObject,
		/* .__delta2 = */ 21960
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLife_AIPursuer virtual table[15] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLife_AIPursuer::~CLife_AIPursuer,
		/* .__delta2 = */ 19968
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLife_AIPursuer::Create,
		/* .__delta2 = */ 21848
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLife_AIPursuer::Delete,
		/* .__delta2 = */ 20736
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLife_AIPursuer::IsCoreCreatePossible,
		/* .__delta2 = */ 21856
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLife_AIPursuer::CoreCreate,
		/* .__delta2 = */ 21864
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLife_AIPursuer::CoreDelete,
		/* .__delta2 = */ 21872
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLife_AIPursuer::SetUnowned,
		/* .__delta2 = */ 21880
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLife_AIPursuer::IsOwned,
		/* .__delta2 = */ 21888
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
		/* .__pfn = */ &CLife_AIPursuer::IsWorldObjectCreated,
		/* .__delta2 = */ 21896
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLife_AIPursuer::IsCreated,
		/* .__delta2 = */ -29088
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLife_AIPursuer::GetSpoolHandler,
		/* .__delta2 = */ 21904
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

static MAv4 ShootPositionOffset_Standing;
static MAv4 ShootPositionOffset_Crouched;
static MAv4 ShootPositionOffset_Seated;
static MAv4 TargetPositionOffset_Standing;
static MAv4 TargetPositionOffset_Crouched;
static MAv4 TargetPositionOffset_Seated;
static MAv4 TargetPositionOffset_DeadOnFloor;
static PI_HANDLE GadgetLookup::PI_HANDLE_INVALID;
CFactory<CLife_AIPursuer,EFactoryType_Life_AIPursuer,ECageType_Life_AIPursuer> factory_life_aipursuer;
deleter_node *_Q39ri_detail9singleton45deleter_list_begin__Q29ri_detail9singletonv.0$del;
SLifeEventDebugging *_Q32rit9singleton1Z19SLifeEventDebugging46get__Q22rit9singleton1Z19SLifeEventDebugging.0$node;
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

void CLife_AIPursuer::~CLife_AIPursuer(int __in_chrg) {
	SHamsterDelete d;
	ISpoolableMissionObject *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

void CLife_AIPursuer::Initialise(CAutoPtr<ILifeActor,int> pActor) {
	EFactoryType type;
	creator_function_return_type p;
	ILifeInstance_Character *result;
	CLife_AIPursuer *pToCopy;
	CLife_AIPursuer *from;
	CLife_AIPursuer *p;
	ISpoolableMissionObject *from;
	ILifeInstance_Character *p;
	CLife_AIPursuer *pToCopy;
	CLife_AIPursuer *from;
	CLife_AIPursuer *p;
}

bool CLife_AIPursuer::IsInPursuit() {
	bool inPursuit;
	ILifeActor *p;
	ILifeActor *p;
}

void CLife_AIPursuer::Delete() {
	Helper h;
	SLifeEventDebugging &r;
	short unsigned int utfBuffer[256];
	UTF16 *dest;
	SLifeEventDebugging *this;
}

void CLife_AIPursuer::CreateVirtualObject() {
	CVirtualVehicle *this;
}

void CLife_AIPursuer::DeleteVirtualObject() {
	ILifeInstance_Character *result;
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

creator_function_return_type hamster::CCagedObjectCreator<CLife_AIPursuer, CLife_AIPursuer, 43>::Create() {}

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

SLifeEventDebugging& ri::singleton<SLifeEventDebugging>::get() {}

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

bool CLife_AIPursuer::IsCreated() {}

CAutoPtr<AIChasePursuerClass,int> CLife_AIPursuer::GetAIObject() {}

CAutoPtr<ILifeActor,int> CLife_AIPursuer::GetActor() {}

CLife_AIPursuer* CLife_AIPursuer::CLife_AIPursuer() {
	ISpoolableMissionObject *this;
	IInterface *this;
}

bool CLife_AIPursuer::IsUsed() {}

void CLife_AIPursuer::SetUsed() {}

void CLife_AIPursuer::SetUnused() {}

MAv4 CLife_AIPursuer::GetPosition() {}

bool CLife_AIPursuer::Create() {}

bool CLife_AIPursuer::IsCoreCreatePossible() {}

void CLife_AIPursuer::CoreCreate() {}

void CLife_AIPursuer::CoreDelete() {}

void CLife_AIPursuer::SetUnowned() {}

bool CLife_AIPursuer::IsOwned() {}

bool CLife_AIPursuer::IsWorldObjectCreated() {}

CSpoolableMissionObject* CLife_AIPursuer::GetSpoolHandler() {}

bool CLife_AIPursuer::SafeToDevirtualise() {}

IMovingObject* CLife_AIPursuer::GetVirtualMovingObject() {}

void ri::singleton<SLifeEventDebugging>::destroy_node() {}

void void hamster::SHamsterDelete::operator()<AIChasePursuerClass>(AIChasePursuerClass *pPointer) {
	ECageType eCage;
	AIChasePursuerClass *ptr;
	ECageType eCage;
}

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

MAv4 AIChasePursuerClass::GetPursuerPosition() {
	CAutoPtr<CCharacter,int> *this;
	CAutoPtr<CCharacter,int> *this;
	CAutoPtr<CCharacter,int> *this;
	uint128_t t1;
	uint128_t t2;
}

void _GLOBAL_$I$z__Projects_Driver4_Life_Ai_Vehicle_LifeSystem_AIPursuer.cppyCaaaa() {}
