// STATUS: NOT STARTED

#include "LifeSystem_AITarget.h"

struct SHamsterObject_InCage<CLife_AITarget,hamster::EFactoryType,EFactoryType_Life_AITarget,CLife_AITarget,ECageType_Life_AITarget> {
	SHamsterObject_InCage<CLife_AITarget,hamster::EFactoryType,EFactoryType_Life_AITarget,CLife_AITarget,ECageType_Life_AITarget>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLife_AITarget,hamster::EFactoryType,EFactoryType_Life_AITarget,CLife_AITarget>,hamster::SHamsterObject_InCage<CLife_AITarget,hamster::EFactoryType,EFactoryType_Life_AITarget,CLife_AITarget,ECageType_Life_AITarget> > : SHamsterObject_InCage<CLife_AITarget,hamster::EFactoryType,EFactoryType_Life_AITarget,CLife_AITarget,ECageType_Life_AITarget> {
};

struct CHamsterObject<CLife_AITarget,hamster::EFactoryType,EFactoryType_Life_AITarget,CLife_AITarget,ECageType_Life_AITarget> : iif_c<false,hamster::SHamsterObject_OnHeap<CLife_AITarget,hamster::EFactoryType,EFactoryType_Life_AITarget,CLife_AITarget>,hamster::SHamsterObject_InCage<CLife_AITarget,hamster::EFactoryType,EFactoryType_Life_AITarget,CLife_AITarget,ECageType_Life_AITarget> > {
};

struct CFactory<CLife_AITarget,EFactoryType_Life_AITarget,ECageType_Life_AITarget> : CHamsterObject<CLife_AITarget,hamster::EFactoryType,EFactoryType_Life_AITarget,CLife_AITarget,ECageType_Life_AITarget> {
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

__vtbl_ptr_type CLife_AITarget virtual table[15] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLife_AITarget::~CLife_AITarget,
		/* .__delta2 = */ 22600
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLife_AITarget::Create,
		/* .__delta2 = */ 22896
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLife_AITarget::Delete,
		/* .__delta2 = */ 22904
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLife_AITarget::IsCoreCreatePossible,
		/* .__delta2 = */ 22912
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLife_AITarget::CoreCreate,
		/* .__delta2 = */ 22920
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLife_AITarget::CoreDelete,
		/* .__delta2 = */ 22992
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLife_AITarget::SetUnowned,
		/* .__delta2 = */ 23024
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLife_AITarget::IsOwned,
		/* .__delta2 = */ 23032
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
		/* .__pfn = */ &CLife_AITarget::IsWorldObjectCreated,
		/* .__delta2 = */ 23040
	},
	/* [12] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLife_AITarget::IsCreated,
		/* .__delta2 = */ -28984
	},
	/* [13] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLife_AITarget::GetSpoolHandler,
		/* .__delta2 = */ 23048
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<CLife_AITarget,EFactoryType_Life_AITarget,ECageType_Life_AITarget> factory_life_aitarget;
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

void CLife_AITarget::SetTarget(CAutoPtr<ILifeActor,int> pActor) {
	EFactoryType type;
	creator_function_return_type p;
}

void CLife_AITarget::SetCharacterTarget(CAutoPtr<ILifeActor,int> pCharacterActor) {
	CAutoPtr<ILifeInstance_Character,int> pCharacterInstance;
	ILifeInstance_Character *result;
	CLife_AITarget *pToCopy;
	CLife_AITarget *from;
	CLife_AITarget *p;
	ISpoolableMissionObject *from;
}

void CLife_AITarget::SetTargetMovingObject(CAutoPtr<ILifeActor,int> pMovingObject) {
	CAutoPtr<const QueryGameInterface<IMovingObject>,int> pMO;
	QueryGameInterface<IMovingObject> *result;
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

creator_function_return_type hamster::CCagedObjectCreator<CLife_AITarget, CLife_AITarget, 44>::Create() {}

static void __static_initialization_and_destruction_0(int __initialize_p, int __priority) {}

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

bool CLife_AITarget::IsCreated() {}

CLife_AITarget* CLife_AITarget::CLife_AITarget() {
	ISpoolableMissionObject *this;
	IInterface *this;
}

void CLife_AITarget::~CLife_AITarget(int __in_chrg) {
	SHamsterDelete d;
	ISpoolableMissionObject *this;
	int __in_chrg;
	int __in_chrg;
	IInterface *this;
}

CAutoPtr<ILifeActor,int> CLife_AITarget::GetCharacterActor() {}

CAutoPtr<AIChaseTargetClass,int> CLife_AITarget::GetAIObject() {}

MAv4 CLife_AITarget::GetTargetPosition() {}

void CLife_AITarget::SetUsed() {}

void CLife_AITarget::SetUnused() {}

bool CLife_AITarget::IsUsed() {}

void CLife_AITarget::SetTargetPosition(CAutoPtr<ILifeActor,int> pActor) {}

bool CLife_AITarget::Create() {}

void CLife_AITarget::Delete() {}

bool CLife_AITarget::IsCoreCreatePossible() {}

void CLife_AITarget::CoreCreate() {}

void CLife_AITarget::CoreDelete() {
	CSpoolableMissionObject *pToCopy;
	CSpoolableMissionObject *from;
	CSpoolableMissionObject *p;
	IMovingObject *from;
}

void CLife_AITarget::SetUnowned() {}

bool CLife_AITarget::IsOwned() {}

bool CLife_AITarget::IsWorldObjectCreated() {}

CSpoolableMissionObject* CLife_AITarget::GetSpoolHandler() {}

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

void void hamster::SHamsterDelete::operator()<AIChaseTargetClass>(AIChaseTargetClass *pPointer) {
	ECageType eCage;
	AIChaseTargetClass *ptr;
	ECageType eCage;
}

void _GLOBAL_$I$z__Projects_Driver4_Life_Ai_Vehicle_LifeSystem_AITarget.cppwOaaaa() {}
