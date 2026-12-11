// STATUS: NOT STARTED

#include "LifeActor_Helicopter.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb9999;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct SHamsterObject_InCage<CLifeActor_Helicopter,hamster::EFactoryType,EFactoryType_LifeActor_Helicopter,ILifeActor,ECageType_LifeSystemActors_Small> {
	SHamsterObject_InCage<CLifeActor_Helicopter,hamster::EFactoryType,EFactoryType_LifeActor_Helicopter,ILifeActor,ECageType_LifeSystemActors_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeActor_Helicopter,hamster::EFactoryType,EFactoryType_LifeActor_Helicopter,ILifeActor>,hamster::SHamsterObject_InCage<CLifeActor_Helicopter,hamster::EFactoryType,EFactoryType_LifeActor_Helicopter,ILifeActor,ECageType_LifeSystemActors_Small> > : SHamsterObject_InCage<CLifeActor_Helicopter,hamster::EFactoryType,EFactoryType_LifeActor_Helicopter,ILifeActor,ECageType_LifeSystemActors_Small> {
};

struct CHamsterObject<CLifeActor_Helicopter,hamster::EFactoryType,EFactoryType_LifeActor_Helicopter,ILifeActor,ECageType_LifeSystemActors_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeActor_Helicopter,hamster::EFactoryType,EFactoryType_LifeActor_Helicopter,ILifeActor>,hamster::SHamsterObject_InCage<CLifeActor_Helicopter,hamster::EFactoryType,EFactoryType_LifeActor_Helicopter,ILifeActor,ECageType_LifeSystemActors_Small> > {
};

struct CFactory<CLifeActor_Helicopter,EFactoryType_LifeActor_Helicopter,ECageType_LifeSystemActors_Small> : CHamsterObject<CLifeActor_Helicopter,hamster::EFactoryType,EFactoryType_LifeActor_Helicopter,ILifeActor,ECageType_LifeSystemActors_Small> {
};

struct helper<const CLifeActor_Helicopter *> {
	helper<const CLifeActor_Helicopter *>& operator=();
	helper();
	helper();
	static CLifeActor_Helicopter* make(/* parameters unknown */);
	static yes f(/* parameters unknown */);
	static char f(/* parameters unknown */);
};

void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

__vtbl_ptr_type CLifeActor_Helicopter::IQueryActorInterface virtual table[3] = {
	/* [0] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -8,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Helicopter::~CLifeActor_Helicopter,
		/* .__delta2 = */ -25376
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeActor_Helicopter::QueryGameInterface<IGetPosition> virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Helicopter::~CLifeActor_Helicopter,
		/* .__delta2 = */ -25376
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &IGetPosition::GetPosition,
		/* .__delta2 = */ -18576
	},
	/* [3] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Helicopter::GetPosition,
		/* .__delta2 = */ -24928
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeActor_Helicopter virtual table[11] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Helicopter::~CLifeActor_Helicopter,
		/* .__delta2 = */ -25376
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Helicopter::Initialise,
		/* .__delta2 = */ -25216
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Helicopter::GetUID,
		/* .__delta2 = */ 9976
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Helicopter::CreateInstance,
		/* .__delta2 = */ 9968
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Helicopter::Create,
		/* .__delta2 = */ -25992
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Helicopter::Delete,
		/* .__delta2 = */ -25056
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Helicopter::hamsterFactoryType,
		/* .__delta2 = */ 9984
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Helicopter::QueryInterface,
		/* .__delta2 = */ -24880
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Helicopter::QueryInterface,
		/* .__delta2 = */ -24840
	},
	/* [10] = */ {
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
CFactory<CLifeActor_Helicopter,EFactoryType_LifeActor_Helicopter,ECageType_LifeSystemActors_Small> factorytype_lifeactor_Helicopter;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<8>::value;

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

bool CLifeActor_Helicopter::Create() {
	MAv4 headingVector;
	creator_function_return_type p;
	uint128_t t1;
	uint128_t t2;
	CLifeActor_Helicopter *pToCopy;
	CLifeActor_Helicopter *from;
	CLifeActor_Helicopter *p;
	CLifeActor_Helicopter *from;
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

creator_function_return_type hamster::CCagedObjectCreator<CLifeActor_Helicopter, ILifeActor, 30>::Create() {}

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

CAutoPtr<ISpoolableMissionObject,int> CLifeActor_Helicopter::CreateInstance() {}

uint64 CLifeActor_Helicopter::GetUID() {}

EFactoryType CLifeActor_Helicopter::hamsterFactoryType() {}

void CLifeActor_Helicopter::~CLifeActor_Helicopter(int __in_chrg) {
	ILifeActor *this;
	int __in_chrg;
	int __in_chrg;
	IQueryActorInterface *this;
	IInterface *this;
	int __in_chrg;
}

CAutoPtr<ILifeActor,int> CLifeActor_Helicopter::Initialise(CAutoPtr<CLifePropertyStream,int> propertyStream, uint64 uid, SLifeDataObjects *pDataObjects) {
	CLifeActor_Helicopter *pToCopy;
	CLifeActor_Helicopter *from;
	CLifeActor_Helicopter *p;
	ILifeActor *from;
}

void CLifeActor_Helicopter::Delete() {
	SHamsterDelete d;
	CLifeActor_Helicopter *pToCopy;
	CLifeActor_Helicopter *from;
	CLifeActor_Helicopter *p;
	CLifeActor_Helicopter *from;
}

CAutoPtr<AIHelicopterClass,int> CLifeActor_Helicopter::GetAIHelicopterObject() {}

MAv4 CLifeActor_Helicopter::GetPosition() {}

CAutoPtr<IQueryActorInterface,int> CLifeActor_Helicopter::QueryInterface(EActorInterface eInterface) {
	CLifeActor_Helicopter *pToCopy;
	CLifeActor_Helicopter *from;
	CLifeActor_Helicopter *p;
}

CAutoPtr<const IQueryActorInterface,int> CLifeActor_Helicopter::QueryInterface(EActorInterface eInterface) {
	CLifeActor_Helicopter *pToCopy;
	CLifeActor_Helicopter *from;
	CLifeActor_Helicopter *p;
}

void void hamster::SHamsterDelete::operator()<AIHelicopterClass>(AIHelicopterClass *pPointer) {
	ECageType eCage;
	AIHelicopterClass *ptr;
	ECageType eCage;
}

void _GLOBAL_$I$z__Projects_Driver4_Life_Actors_Helicopter_LifeActor_Helicopter.cpptIaaaa() {}
