// STATUS: NOT STARTED

#include "LifeActor_Train.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb11717;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct SHamsterObject_InCage<CLifeActor_Train,hamster::EFactoryType,EFactoryType_LifeActor_Train,ILifeActor,ECageType_LifeSystemActors_Small> {
	SHamsterObject_InCage<CLifeActor_Train,hamster::EFactoryType,EFactoryType_LifeActor_Train,ILifeActor,ECageType_LifeSystemActors_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeActor_Train,hamster::EFactoryType,EFactoryType_LifeActor_Train,ILifeActor>,hamster::SHamsterObject_InCage<CLifeActor_Train,hamster::EFactoryType,EFactoryType_LifeActor_Train,ILifeActor,ECageType_LifeSystemActors_Small> > : SHamsterObject_InCage<CLifeActor_Train,hamster::EFactoryType,EFactoryType_LifeActor_Train,ILifeActor,ECageType_LifeSystemActors_Small> {
};

struct CHamsterObject<CLifeActor_Train,hamster::EFactoryType,EFactoryType_LifeActor_Train,ILifeActor,ECageType_LifeSystemActors_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeActor_Train,hamster::EFactoryType,EFactoryType_LifeActor_Train,ILifeActor>,hamster::SHamsterObject_InCage<CLifeActor_Train,hamster::EFactoryType,EFactoryType_LifeActor_Train,ILifeActor,ECageType_LifeSystemActors_Small> > {
};

struct CFactory<CLifeActor_Train,EFactoryType_LifeActor_Train,ECageType_LifeSystemActors_Small> : CHamsterObject<CLifeActor_Train,hamster::EFactoryType,EFactoryType_LifeActor_Train,ILifeActor,ECageType_LifeSystemActors_Small> {
};

void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

__vtbl_ptr_type CLifeActor_Train::QueryGameInterface<IMovingObject>::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -20,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Train::~CLifeActor_Train,
		/* .__delta2 = */ -24544
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeActor_Train::QueryGameInterface<IMovingObject> virtual table[15] = {
	/* [0] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Train::~CLifeActor_Train,
		/* .__delta2 = */ -24544
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IGetPosition::GetPosition,
		/* .__delta2 = */ -18576
	},
	/* [3] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Train::GetPosition,
		/* .__delta2 = */ 10016
	},
	/* [4] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Train::GetMatrix,
		/* .__delta2 = */ -21056
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IMovingObject::GetHeading,
		/* .__delta2 = */ 30032
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IMovingObject::GetHeadingVector,
		/* .__delta2 = */ 30088
	},
	/* [7] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Train::GetSpeed,
		/* .__delta2 = */ -21016
	},
	/* [8] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Train::GetVelocity,
		/* .__delta2 = */ -22464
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
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Train::movingObjectWidth,
		/* .__delta2 = */ -21008
	},
	/* [12] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Train::movingObjectLength,
		/* .__delta2 = */ -20984
	},
	/* [13] = */ {
		/* .__delta = */ -16,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Train::movingObjectHeight,
		/* .__delta2 = */ -20960
	},
	/* [14] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeActor_Train::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -12,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Train::~CLifeActor_Train,
		/* .__delta2 = */ -24544
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeActor_Train::QueryGameInterface<IGetPosition> virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Train::~CLifeActor_Train,
		/* .__delta2 = */ -24544
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IGetPosition::GetPosition,
		/* .__delta2 = */ -18576
	},
	/* [3] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Train::GetPosition,
		/* .__delta2 = */ 10016
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeActor_Train::ILifeEntity virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Train::~CLifeActor_Train,
		/* .__delta2 = */ -24544
	},
	/* [2] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Train::Update,
		/* .__delta2 = */ -21528
	},
	/* [3] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Train::Render,
		/* .__delta2 = */ 10024
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeActor_Train virtual table[11] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Train::~CLifeActor_Train,
		/* .__delta2 = */ -24544
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Train::Initialise,
		/* .__delta2 = */ -21992
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Train::GetUID,
		/* .__delta2 = */ 10000
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Train::CreateInstance,
		/* .__delta2 = */ 9992
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Train::Create,
		/* .__delta2 = */ -24352
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Train::Delete,
		/* .__delta2 = */ -23816
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Train::hamsterFactoryType,
		/* .__delta2 = */ 10008
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Train::QueryInterface,
		/* .__delta2 = */ -22560
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Train::QueryInterface,
		/* .__delta2 = */ -22512
	},
	/* [10] = */ {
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
CFactory<CLifeActor_Train,EFactoryType_LifeActor_Train,ECageType_LifeSystemActors_Small> factorytype_lifeactor_Train;
bool boost::mpl::bool_<false>::value;
bool boost::mpl::bool_<true>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<8>::value;
size_t boost::mpl::size_t<2>::value;

CLifeActor_Train* CLifeActor_Train::CLifeActor_Train() {
	ILifeActor *this;
	IQueryActorInterface *this;
	IInterface *this;
	fixed_node<const CLifeActor_Train *,fuz::fixed_list_node_pointers> *new_node;
	fixed_list_node_pointers *next_next_free;
	fixed_node<const CLifeActor_Train *,fuz::fixed_list_node_pointers> *to;
	void *place;
	fixed_node<const CLifeActor_Train *,fuz::fixed_list_node_pointers> *to;
	void *place;
}

void CLifeActor_Train::~CLifeActor_Train(int __in_chrg) {
	ILifeActor *this;
	int __in_chrg;
	int __in_chrg;
	IQueryActorInterface *this;
	IInterface *this;
	int __in_chrg;
}

bool CLifeActor_Train::Create() {
	MAreal distSq;
	MAv4 closestPos;
	CreationData creationData;
	MAm4 *this;
	uint128_t t2;
	uint128_t t1;
	Handle prop_handle;
	CLifeActor_Train *pToCopy;
	CLifeActor_Train *from;
	CLifeActor_Train *p;
}

void CLifeActor_Train::Delete() {
	Handle prop_handle;
	CLifeActor_Train *pToCopy;
	CLifeActor_Train *from;
	CLifeActor_Train *p;
}

void CLifeActor_Train::UpdatePosition() {
	MAv2 spool_centre;
	MAv2 to_spool_centre;
	float t;
	MAm4 *this;
	MAv2 result;
	MAreal s1;
	MAreal s2;
	CLifeActor_Train *this;
	MAreal dummy;
	uint128_t t1;
	uint128_t t2;
	CLifeActor_Train *this;
	CLifeActor_Train *this;
	uint128_t t2;
	uint128_t t1;
	MAreal s;
	MAreal dummy;
	MAreal dummy;
	uint128_t t1;
	uint128_t t1;
	uint128_t t1;
	uint128_t t2;
}

CAutoPtr<IQueryActorInterface,int> CLifeActor_Train::QueryInterface(EActorInterface eInterface) {
	CLifeActor_Train *pToCopy;
	CLifeActor_Train *from;
	CLifeActor_Train *p;
	CLifeActor_Train *pToCopy;
	CLifeActor_Train *from;
	CLifeActor_Train *p;
}

CAutoPtr<const IQueryActorInterface,int> CLifeActor_Train::QueryInterface(EActorInterface eInterface) {
	CLifeActor_Train *pToCopy;
	CLifeActor_Train *from;
	CLifeActor_Train *p;
	CLifeActor_Train *pToCopy;
	CLifeActor_Train *from;
	CLifeActor_Train *p;
}

MAv4 CLifeActor_Train::GetVelocity() {
	MAm4 temp;
	uint128_t t1;
	uint128_t t2;
	MAreal s;
	MAreal s;
	MAreal dummy;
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

MAv4 IGetPosition::GetPosition() {}

MAreal IMovingObject::GetHeading() {
	MAv4 fHeadingVector;
}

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

CAutoPtr<ISpoolableMissionObject,int> CLifeActor_Train::CreateInstance() {}

uint64 CLifeActor_Train::GetUID() {}

EFactoryType CLifeActor_Train::hamsterFactoryType() {}

MAv4 CLifeActor_Train::GetPosition() {}

MAreal CLifeActor_Train::GetCurrentPathParameter() {}

void CLifeActor_Train::Render() {}

void fuz::fixed_list<CLifeActor_Train *, 32, ri::fuz_container_failure_policy>::remove(CLifeActor_Train *&val) {
	fixed_list_iterator<fuz::fixed_node_allocator<const CLifeActor_Train *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> > i;
	fixed_list<const CLifeActor_Train *,32,ri::fuz_container_failure_policy> *this;
	fixed_list<const CLifeActor_Train *,32,ri::fuz_container_failure_policy> *this;
	fixed_list<const CLifeActor_Train *,32,ri::fuz_container_failure_policy> *this;
	fixed_list<const CLifeActor_Train *,32,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *ptrs;
	fixed_list<const CLifeActor_Train *,32,ri::fuz_container_failure_policy> *this;
	fixed_list_node_pointers *next;
	fixed_list_node_pointers *prev;
	fixed_node_allocator<const CLifeActor_Train *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
	fixed_node_allocator<const CLifeActor_Train *,32,fuz::fixed_list_node_pointers,ri::fuz_container_failure_policy> *this;
}

CAutoPtr<ILifeActor,int> CLifeActor_Train::Initialise(CAutoPtr<CLifePropertyStream,int> propertyStream, uint64 uid, SLifeDataObjects *pDataObjects) {
	unsigned int nContainerID;
	unsigned int nId;
	CLifeActor_Train *pToCopy;
	CLifeActor_Train *from;
	CLifeActor_Train *p;
	ILifeActor *from;
}

void CLifeActor_Train::SetTargetParameter(MAreal targetParameter) {
	MAreal x;
	MAreal x;
}

void CLifeActor_Train::SetTopSpeed(MAreal top_speed) {
	MAreal minimum_stopping_distance;
	MAreal dist_from_end;
}

int CLifeActor_Train::Update() {}

MAv4 CLifeActor_Train::GetJourneyPosition(MAreal spline_time) {}

void CLifeActor_Train::UpdateSplinePosition() {
	MAreal parameterUpdate;
}

void CLifeActor_Train::UpdateVelocity() {
	MAreal target_speed;
	MAreal dist_from_end;
	MAreal y;
	MAreal y;
}

MAm4 CLifeActor_Train::GetMatrix() {}

MAreal CLifeActor_Train::GetSpeed() {}

float CLifeActor_Train::movingObjectWidth() {}

float CLifeActor_Train::movingObjectLength() {}

float CLifeActor_Train::movingObjectHeight() {}

bool CLifeActor_Train::IsVisible() {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeActor_Train, ILifeActor, 30>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Actors_Train_LifeActor_Train.cppHHaaaa() {}
