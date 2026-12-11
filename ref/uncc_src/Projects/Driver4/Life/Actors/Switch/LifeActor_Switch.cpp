// STATUS: NOT STARTED

#include "LifeActor_Switch.h"

// warning: multiple differing types with the same name (name not equal)
struct IChunkDataReceiverTemplate<IChunkDataModule> : IChunkDataManager, IChunkDataModule, private virtual CChunkDataReceiver {
	CChunkDataReceiver *$vb10900;
	
	IChunkDataReceiverTemplate<IChunkDataModule>& operator=();
	IChunkDataReceiverTemplate();
	IChunkDataReceiverTemplate();
	/* vtable[1] */ virtual IChunkDataReceiverTemplate(IChunkDataReceiverTemplate<IChunkDataModule>*, int, void);
	/* vtable[2] */ virtual CAutoPtr<IChunkDataModule,int> CreateModule();
	/* vtable[3] */ virtual void DeleteModule();
	/* vtable[4] */ virtual bool AreYouDoneYet();
	/* vtable[5] */ virtual uint32 GetChunkID();
};

struct SHamsterObject_InCage<CLifeActor_Switch,hamster::EFactoryType,EFactoryType_LifeActor_Switch,ILifeActor,ECageType_LifeSystemActors_Small> {
	SHamsterObject_InCage<CLifeActor_Switch,hamster::EFactoryType,EFactoryType_LifeActor_Switch,ILifeActor,ECageType_LifeSystemActors_Small>& operator=();
	SHamsterObject_InCage();
	SHamsterObject_InCage();
	static void Register(/* parameters unknown */);
	static void Unregister(/* parameters unknown */);
};

struct iif_c<false,hamster::SHamsterObject_OnHeap<CLifeActor_Switch,hamster::EFactoryType,EFactoryType_LifeActor_Switch,ILifeActor>,hamster::SHamsterObject_InCage<CLifeActor_Switch,hamster::EFactoryType,EFactoryType_LifeActor_Switch,ILifeActor,ECageType_LifeSystemActors_Small> > : SHamsterObject_InCage<CLifeActor_Switch,hamster::EFactoryType,EFactoryType_LifeActor_Switch,ILifeActor,ECageType_LifeSystemActors_Small> {
};

struct CHamsterObject<CLifeActor_Switch,hamster::EFactoryType,EFactoryType_LifeActor_Switch,ILifeActor,ECageType_LifeSystemActors_Small> : iif_c<false,hamster::SHamsterObject_OnHeap<CLifeActor_Switch,hamster::EFactoryType,EFactoryType_LifeActor_Switch,ILifeActor>,hamster::SHamsterObject_InCage<CLifeActor_Switch,hamster::EFactoryType,EFactoryType_LifeActor_Switch,ILifeActor,ECageType_LifeSystemActors_Small> > {
};

struct CFactory<CLifeActor_Switch,EFactoryType_LifeActor_Switch,ECageType_LifeSystemActors_Small> : CHamsterObject<CLifeActor_Switch,hamster::EFactoryType,EFactoryType_LifeActor_Switch,ILifeActor,ECageType_LifeSystemActors_Small> {
};

void (*__malloc_alloc_template<0>::__malloc_alloc_oom_handler)(/* parameters unknown */);
_Obj *__default_alloc_template<false, 0>::_S_free_list[16];
char *__default_alloc_template<false, 0>::_S_start_free;
char *__default_alloc_template<false, 0>::_S_end_free;
size_t __default_alloc_template<false, 0>::_S_heap_size;
Rep basic_string<char, string_char_traits<char>, __default_alloc_template<false, 0> >::nilRep;

__vtbl_ptr_type CLifeActor_Switch::ILifeEntity virtual table[5] = {
	/* [0] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Switch::~CLifeActor_Switch,
		/* .__delta2 = */ 10288
	},
	/* [2] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Switch::Update,
		/* .__delta2 = */ -19432
	},
	/* [3] = */ {
		/* .__delta = */ -4,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Switch::Render,
		/* .__delta2 = */ 10368
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

__vtbl_ptr_type CLifeActor_Switch virtual table[11] = {
	/* [0] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	},
	/* [1] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Switch::~CLifeActor_Switch,
		/* .__delta2 = */ 10288
	},
	/* [2] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Switch::Initialise,
		/* .__delta2 = */ -18688
	},
	/* [3] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Switch::GetUID,
		/* .__delta2 = */ 10352
	},
	/* [4] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Switch::CreateInstance,
		/* .__delta2 = */ 10344
	},
	/* [5] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Switch::Create,
		/* .__delta2 = */ -18528
	},
	/* [6] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Switch::Delete,
		/* .__delta2 = */ -18472
	},
	/* [7] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Switch::hamsterFactoryType,
		/* .__delta2 = */ 10360
	},
	/* [8] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Switch::QueryInterface,
		/* .__delta2 = */ -18416
	},
	/* [9] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ &CLifeActor_Switch::QueryInterface,
		/* .__delta2 = */ -18408
	},
	/* [10] = */ {
		/* .__delta = */ 0,
		/* .__index = */ 0,
		/* .__pfn = */ NULL,
		/* .__delta2 = */ 0
	}
};

CFactory<CLifeActor_Switch,EFactoryType_LifeActor_Switch,ECageType_LifeSystemActors_Small> factorytype_lifeactor_Switch;
static MAv4 ShootPositionOffset_Standing;
static MAv4 ShootPositionOffset_Crouched;
static MAv4 ShootPositionOffset_Seated;
static MAv4 TargetPositionOffset_Standing;
static MAv4 TargetPositionOffset_Crouched;
static MAv4 TargetPositionOffset_Seated;
static MAv4 TargetPositionOffset_DeadOnFloor;
bool boost::mpl::bool_<false>::value;
size_t boost::mpl::size_t<0>::value;
size_t boost::mpl::size_t<4>::value;
size_t boost::mpl::size_t<16>::value;
size_t boost::mpl::size_t<2>::value;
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

int CLifeActor_Switch::Update() {
	int updateRate;
	MAv4 playerHeading;
	MAv4 playerPosition;
	float dx;
	float dz;
	MAreal x;
	MAreal z;
	MAreal z;
	MAreal x;
	uint128_t t1;
	uint128_t t2;
	MAreal result;
	MAreal result;
	MAreal result;
	CLifeActor_Switch *pToCopy;
	CLifeActor_Switch *from;
	CLifeActor_Switch *p;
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

void CLifeActor_Switch::~CLifeActor_Switch(int __in_chrg) {
	ILifeActor *this;
	IQueryActorInterface *this;
	IInterface *this;
}

CAutoPtr<ISpoolableMissionObject,int> CLifeActor_Switch::CreateInstance() {}

uint64 CLifeActor_Switch::GetUID() {}

EFactoryType CLifeActor_Switch::hamsterFactoryType() {}

bool CLifeActor_Switch::IsPressed() {}

void CLifeActor_Switch::Render() {}

CAutoPtr<ILifeActor,int> CLifeActor_Switch::Initialise(CAutoPtr<CLifePropertyStream,int> propertyStream, uint64 uid, SLifeDataObjects *pDataObjects) {
	CLifeActor_Switch *pToCopy;
	CLifeActor_Switch *from;
	CLifeActor_Switch *p;
	CLifeActor_Switch *pToCopy;
	CLifeActor_Switch *from;
	CLifeActor_Switch *p;
	ILifeActor *from;
}

bool CLifeActor_Switch::Create() {}

void CLifeActor_Switch::Delete() {}

CAutoPtr<IQueryActorInterface,int> CLifeActor_Switch::QueryInterface() {}

CAutoPtr<const IQueryActorInterface,int> CLifeActor_Switch::QueryInterface() {}

creator_function_return_type hamster::CCagedObjectCreator<CLifeActor_Switch, ILifeActor, 30>::Create() {}

void _GLOBAL_$I$z__Projects_Driver4_Life_Actors_Switch_LifeActor_Switch.cppwQaaaa() {}
